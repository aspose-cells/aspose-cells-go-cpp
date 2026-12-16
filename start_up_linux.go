//go:build linux
// +build linux

/* ----------------------------------------------------------------
 * Copyright (c) 2001-2025 Aspose Pty Ltd. All Rights Reserved.
 * Powered by Aspose.Cells.
 * ---------------------------------------------------------------*/

package asposecells

// #cgo CXXFLAGS: -std=c++11
// #cgo CFLAGS: -I.
// #cgo LDFLAGS: -ldl
// #include <CellsFunctionMap.h>
// #include "aspose_loader_api.h"
import "C"
import (
	"fmt"
	"unsafe"
)

var Version string = "v26.12.0"

func ShowVersion() {
	println("---Version: v26.12.0---")
}

var GlobalVar bool = false

func init() {
	println("Initializing Aspose.Cells for Go...")
	if !GlobalVar {
		GlobalVar = true
		libDir, err := ensureNativeLibs()
		if err != nil {
			panic(fmt.Sprintf("Aspose.Cells: failed to prepare native libraries: %v", err))
		}
		cLibDir := C.CString(libDir)
		defer C.free(unsafe.Pointer(cLibDir))
		if rc := C.aspose_load_libs(cLibDir); rc != 0 {
			panic(fmt.Sprintf("Aspose.Cells: failed to load native libraries from %q: %s",
				libDir, C.GoString(C.aspose_load_error())))
		}
		C.Startup()
	}
	println("Initialized Aspose.Cells for Go...")
}

func Cleanup() {
	C.Cleanup()
}

type UUID struct {
	ptr unsafe.Pointer
}
