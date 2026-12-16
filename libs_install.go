// Copyright (c) 2001-2025 Aspose Pty Ltd. All Rights Reserved.
// Powered by Aspose.Cells.

package asposecells

import (
	"archive/zip"
	"crypto/sha256"
	"encoding/hex"
	"fmt"
	"io"
	"io/ioutil"
	"net/http"
	"os"
	"path"
	"path/filepath"
	"runtime"
	"strings"
	"time"
)

const (
	libDirEnv      = "ASPOSE_CELLS_LIB_DIR"
	cacheDirEnv    = "ASPOSE_CELLS_CACHE_DIR"
	downloadURLEnv = "ASPOSE_CELLS_DOWNLOAD_URL"
	archiveSHAEnv  = "ASPOSE_CELLS_ARCHIVE_SHA256"

	libsMarkerName = ".aspose-libs-ok"

	downloadTimeout   = 15 * time.Minute
	downloadAttempts  = 3
	lockTimeout       = 3 * time.Minute
	lockStaleAfter    = 10 * time.Minute
	maxArchiveBytes   = int64(1) << 30
	maxExtractedBytes = int64(1) << 31
)

func requiredLibs() []string {
	if runtime.GOOS == "windows" {
		return []string{"Aspose.Cells.dll", "Aspose.Cells.CWrapper.dll"}
	}
	return []string{"libAspose.Cells.so", "libAspose.Cells.CWrapper.so"}
}

func legacyLibDirName() string {
	if runtime.GOOS == "windows" {
		return "win_x86_64"
	}
	return "linux_x86_64"
}

func libPlatformKey() string {
	return runtime.GOOS + "/" + runtime.GOARCH
}

func filesPresent(dir string) bool {
	if dir == "" {
		return false
	}
	for _, name := range requiredLibs() {
		fi, err := os.Stat(filepath.Join(dir, name))
		if err != nil || fi.IsDir() || fi.Size() == 0 {
			return false
		}
	}
	return true
}

func packageLibDir() string {
	_, file, _, ok := runtime.Caller(0)
	if !ok {
		return ""
	}
	return filepath.Join(filepath.Dir(file), "lib", legacyLibDirName())
}

func executableDir() string {
	exe, err := os.Executable()
	if err != nil {
		return ""
	}
	return filepath.Dir(exe)
}

func libCacheDir() (string, error) {
	base := strings.TrimSpace(os.Getenv(cacheDirEnv))
	if base == "" {
		userCache, err := os.UserCacheDir()
		if err != nil {
			return "", fmt.Errorf("cannot determine user cache directory: %v", err)
		}
		base = filepath.Join(userCache, "aspose", "cells-go")
	}
	return filepath.Join(base, Version, runtime.GOOS+"_"+runtime.GOARCH), nil
}

func libsArchiveURL() string {
	if u := strings.TrimSpace(os.Getenv(downloadURLEnv)); u != "" {
		return u
	}
	return fmt.Sprintf(defaultReleaseAssetURL, Version, Version)
}

func libsArchiveSHA256() string {
	if h := strings.TrimSpace(os.Getenv(archiveSHAEnv)); h != "" {
		return strings.ToLower(h)
	}
	return strings.ToLower(expectedArchiveSHA256[libPlatformKey()])
}

// ensureNativeLibs locates the native Aspose.Cells libraries, downloading them
// into the user cache directory when they are not installed locally.
func ensureNativeLibs() (string, error) {
	if dir := strings.TrimSpace(os.Getenv(libDirEnv)); dir != "" {
		if filesPresent(dir) {
			return dir, nil
		}
		return "", fmt.Errorf("%s=%q does not contain the required libraries %v", libDirEnv, dir, requiredLibs())
	}

	candidates := []string{
		packageLibDir(),
		executableDir(),
	}
	if wd, err := os.Getwd(); err == nil {
		candidates = append(candidates, filepath.Join(wd, "lib", legacyLibDirName()))
	}
	for _, dir := range candidates {
		if filesPresent(dir) {
			return dir, nil
		}
	}

	cacheDir, err := libCacheDir()
	if err != nil {
		return "", err
	}
	if filesPresent(cacheDir) {
		return cacheDir, nil
	}
	if err := downloadAndInstall(cacheDir); err != nil {
		return "", err
	}
	if !filesPresent(cacheDir) {
		return "", fmt.Errorf("native libraries were not installed to %s", cacheDir)
	}
	return cacheDir, nil
}

type fileLock struct {
	path string
}

func (l *fileLock) release() {
	if l.path != "" {
		os.Remove(l.path)
	}
}

func acquireLock(lockPath, destDir string, timeout time.Duration) (*fileLock, error) {
	deadline := time.Now().Add(timeout)
	for {
		f, err := os.OpenFile(lockPath, os.O_CREATE|os.O_EXCL|os.O_WRONLY, 0600)
		if err == nil {
			fmt.Fprintf(f, "%d\n", os.Getpid())
			f.Close()
			return &fileLock{path: lockPath}, nil
		}
		if !os.IsExist(err) {
			return nil, fmt.Errorf("failed to create lock file %s: %v", lockPath, err)
		}
		// Another process is downloading. If it has finished, reuse its result.
		if filesPresent(destDir) {
			return &fileLock{}, nil
		}
		if fi, statErr := os.Stat(lockPath); statErr == nil && time.Since(fi.ModTime()) > lockStaleAfter {
			os.Remove(lockPath)
			continue
		}
		if time.Now().After(deadline) {
			return nil, fmt.Errorf("timed out waiting for download lock %s", lockPath)
		}
		time.Sleep(500 * time.Millisecond)
	}
}

func downloadAndInstall(destDir string) error {
	parent := filepath.Dir(destDir)
	if err := os.MkdirAll(parent, 0755); err != nil {
		return fmt.Errorf("failed to create cache directory %s: %v", parent, err)
	}
	lockPath := filepath.Join(parent, "."+filepath.Base(destDir)+".lock")
	lock, err := acquireLock(lockPath, destDir, lockTimeout)
	if err != nil {
		return err
	}
	defer lock.release()

	if filesPresent(destDir) {
		return nil
	}
	if err := os.MkdirAll(destDir, 0755); err != nil {
		return fmt.Errorf("failed to create library cache %s: %v", destDir, err)
	}

	tmpZip, err := ioutil.TempFile(parent, ".aspose-download-*.zip")
	if err != nil {
		return fmt.Errorf("failed to create temporary download file: %v", err)
	}
	zipPath := tmpZip.Name()
	tmpZip.Close()
	defer os.Remove(zipPath)

	url := libsArchiveURL()
	fmt.Printf("Aspose.Cells: native libraries not found; downloading %s\n", url)
	digest, err := downloadArchive(url, zipPath)
	if err != nil {
		return err
	}

	expected := libsArchiveSHA256()
	if expected != "" {
		if !strings.EqualFold(expected, digest) {
			return fmt.Errorf("SHA-256 mismatch for %s: got %s, want %s", url, digest, expected)
		}
	} else {
		fmt.Printf("Aspose.Cells: warning: no pinned SHA-256 for %s; downloaded archive %s was not verified\n",
			libPlatformKey(), digest)
	}

	if err := extractRequiredLibs(zipPath, destDir); err != nil {
		return fmt.Errorf("failed to extract %s: %v", url, err)
	}

	marker := fmt.Sprintf("version=%s\nplatform=%s\nsha256=%s\n", Version, libPlatformKey(), digest)
	if err := ioutil.WriteFile(filepath.Join(destDir, libsMarkerName), []byte(marker), 0644); err != nil {
		return fmt.Errorf("failed to write cache marker: %v", err)
	}
	fmt.Printf("Aspose.Cells: native libraries installed to %s\n", destDir)
	return nil
}

func downloadArchive(url, dest string) (string, error) {
	var lastErr error
	for attempt := 1; attempt <= downloadAttempts; attempt++ {
		digest, err := downloadAttempt(url, dest)
		if err == nil {
			return digest, nil
		}
		lastErr = err
		if attempt < downloadAttempts {
			time.Sleep(time.Duration(attempt) * 2 * time.Second)
		}
	}
	return "", fmt.Errorf("failed to download %s: %v", url, lastErr)
}

func downloadAttempt(url, dest string) (string, error) {
	client := &http.Client{Timeout: downloadTimeout}
	req, err := http.NewRequest("GET", url, nil)
	if err != nil {
		return "", err
	}
	req.Header.Set("User-Agent", "aspose-cells-go/"+Version)
	resp, err := client.Do(req)
	if err != nil {
		return "", err
	}
	defer resp.Body.Close()
	if resp.StatusCode != http.StatusOK {
		return "", fmt.Errorf("HTTP %s", resp.Status)
	}
	if resp.ContentLength > maxArchiveBytes {
		return "", fmt.Errorf("archive is too large (%d bytes)", resp.ContentLength)
	}

	f, err := os.OpenFile(dest, os.O_CREATE|os.O_WRONLY|os.O_TRUNC, 0644)
	if err != nil {
		return "", err
	}
	h := sha256.New()
	n, copyErr := io.Copy(io.MultiWriter(f, h), io.LimitReader(resp.Body, maxArchiveBytes+1))
	closeErr := f.Close()
	if copyErr != nil {
		return "", copyErr
	}
	if closeErr != nil {
		return "", closeErr
	}
	if n == 0 {
		return "", fmt.Errorf("empty response body")
	}
	if n > maxArchiveBytes {
		return "", fmt.Errorf("archive is too large (> %d bytes)", maxArchiveBytes)
	}
	return hex.EncodeToString(h.Sum(nil)), nil
}

func extractRequiredLibs(zipPath, destDir string) error {
	reader, err := zip.OpenReader(zipPath)
	if err != nil {
		return fmt.Errorf("invalid zip archive: %v", err)
	}
	defer reader.Close()

	required := requiredLibs()
	needed := make(map[string]bool, len(required))
	for _, name := range required {
		needed[name] = true
	}
	found := make(map[string]bool, len(required))

	for _, f := range reader.File {
		if f.FileInfo().IsDir() {
			continue
		}
		// Zip entries always use forward slashes; only the base name is used
		// for the destination, so archive paths cannot escape destDir.
		base := path.Base(strings.Replace(f.Name, "\\", "/", -1))
		if !needed[base] || found[base] {
			continue
		}
		if f.UncompressedSize64 > uint64(maxExtractedBytes) {
			return fmt.Errorf("zip entry %s is too large", f.Name)
		}
		perm := os.FileMode(0644)
		if runtime.GOOS != "windows" && strings.HasSuffix(base, ".so") {
			perm = 0755
		}
		if err := extractZipEntry(f, filepath.Join(destDir, base), perm); err != nil {
			return err
		}
		found[base] = true
	}

	for _, name := range required {
		if !found[name] {
			return fmt.Errorf("archive does not contain %s", name)
		}
	}
	return nil
}

func extractZipEntry(f *zip.File, dest string, perm os.FileMode) error {
	rc, err := f.Open()
	if err != nil {
		return err
	}
	defer rc.Close()

	tmp, err := ioutil.TempFile(filepath.Dir(dest), "."+filepath.Base(dest)+".tmp-*")
	if err != nil {
		return err
	}
	tmpName := tmp.Name()
	defer os.Remove(tmpName)

	n, copyErr := io.Copy(tmp, io.LimitReader(rc, maxExtractedBytes+1))
	closeErr := tmp.Close()
	if copyErr != nil {
		return copyErr
	}
	if closeErr != nil {
		return closeErr
	}
	if n > maxExtractedBytes {
		return fmt.Errorf("zip entry %s is too large", f.Name)
	}
	if runtime.GOOS != "windows" {
		if err := os.Chmod(tmpName, perm); err != nil {
			return err
		}
	}
	// os.Rename does not replace an existing file on Windows.
	os.Remove(dest)
	if err := os.Rename(tmpName, dest); err != nil {
		return err
	}
	return nil
}
