// +build windows

/* ----------------------------------------------------------------
 * Copyright (c) 2001-2025 Aspose Pty Ltd. All Rights Reserved.
 * Powered by Aspose.Cells.
 * ---------------------------------------------------------------*/


package asposecells

// #cgo CXXFLAGS: -std=c++11
// #cgo CFLAGS: -I.
// #cgo LDFLAGS: -Wl,-rpath,"${SRCDIR}/lib/win_x86_64" -L"${SRCDIR}/lib/win_x86_64" -lAspose.Cells.CWrapper
// #include <CellsFunctionMap.h>
import "C"
import (
	"unsafe"
	"archive/zip"
	"fmt"
	"io"
	"net/http"
	"os"
	"path/filepath"
)
var Version string = "v26.12.0"
func ShowVersion() string {
	println("---Version: v26.12.0---")
} 

var GlobalVar bool = false
func init() {
	if !libsExist() {
		fmt.Println("Aspose.Cells library not founds. Downloading...")
		if err := downloadAndExtract(); err != nil {
			fmt.Printf("Failed to download libraries: %v\n", err)
		} else {
			fmt.Println("Aspose.Cells library downloaded successfully.")
		}
	}

	if GlobalVar == false {
		GlobalVar = true
		C.Startup()
	}
}


func Cleanup() {
    C.Cleanup()
}
type UUID struct {
	ptr unsafe.Pointer
}

func libsExist() bool {
	var libFile string
	goMosPath := os.Getenv("GOPATH")
	if goMosPath != ""{
		libFile = filepath.Join(goMosPath,  "github.com", "aspose-cells", "aspose-cells-go-cpp",  fmt.Sprintf("v%s@v%s", Version, Version), "lib", "win_x86_64", "Aspose.Cells.dll")
	}
	_, err := os.Stat(libFile)
	if( err == nil) {
		return true
	}
	libFile = filepath.Join("lib", "win_x86_64", "Aspose.Cells.dll")	
	_, err = os.Stat(libFile)
	if( err == nil) {
		return true
	}
	_, err = os.Stat("Aspose.Cells.dll")
	return err == nil
}

func downloadAndExtract() error {
	libZipURL := fmt.Sprintf(
        "https://github.com/aspose-cells/aspose-cells-go-cpp/releases/download/libs-%s/aspose-cells-libs-%s.zip",
        Version, Version,
    )
	resp, err := http.Get(libZipURL)
	if err != nil {
		return err
	}
	defer resp.Body.Close()
	
	tmpFile, err := os.CreateTemp("", "libs-*.zip")
	if err != nil {
		return err
	}
	defer os.Remove(tmpFile.Name())

	if _, err := io.Copy(tmpFile, resp.Body); err != nil {
		return err
	}
	tmpFile.Close()

	return unzip(tmpFile.Name(), ".")
}

func unzip(src, dest string) error {
	reader, err := zip.OpenReader(src)
	if err != nil {
		return err
	}
	defer reader.Close()

	for _, f := range reader.File {
		path := filepath.Join(dest, f.Name)
		
		if f.FileInfo().IsDir() {
			os.MkdirAll(path, os.ModePerm)
			continue
		}

		if err := os.MkdirAll(filepath.Dir(path), os.ModePerm); err != nil {
			return err
		}
		
		outFile, err := os.OpenFile(path, os.O_WRONLY|os.O_CREATE|os.O_TRUNC, f.Mode())
		if err != nil {
			return err
		}
		
		rc, err := f.Open()
		if err != nil {
			outFile.Close()
			return err
		}
		
		_, err = io.Copy(outFile, rc)
		outFile.Close()
		rc.Close()
		if err != nil {
			return err
		}
	}
	return nil
}
