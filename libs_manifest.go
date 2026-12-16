// Copyright (c) 2001-2025 Aspose Pty Ltd. All Rights Reserved.
// Powered by Aspose.Cells.

package asposecells

// defaultReleaseAssetURL is the GitHub Release asset URL template.
// The two %s placeholders are both Format-ed with Version:
//
//	https://github.com/<org>/<repo>/releases/download/<tag>/<asset>
//
// Override the full URL with the ASPOSE_CELLS_DOWNLOAD_URL environment
// variable (for example to use a mirror).
const defaultReleaseAssetURL = "https://github.com/aspose-cells/aspose-cells-go-cpp/releases/download/%s/lib.%s.zip"

// expectedArchiveSHA256 maps "GOOS/GOARCH" to the expected SHA-256 digest of
// the release archive. The release pipeline must populate these values after
// uploading the archive asset (see docs/RELEASE.md). An empty value disables
// verification and prints a warning during the first download.
var expectedArchiveSHA256 = map[string]string{
	"windows/amd64": "",
	"linux/amd64":   "",
}
