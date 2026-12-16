// Copyright (c) 2001-2025 Aspose Pty Ltd. All Rights Reserved.
// Powered by Aspose.Cells.

#ifndef ASPOSE_CELLS_LOADER_API_H
#define ASPOSE_CELLS_LOADER_API_H

#ifdef __cplusplus
extern "C" {
#endif

/* Loads the native Aspose.Cells libraries from lib_dir and resolves all
 * symbols required by the Go binding. Returns 0 on success, non-zero on
 * failure (see aspose_load_error()). */
int aspose_load_libs(const char* lib_dir);

/* Returns a human-readable description of the last loader error. */
const char* aspose_load_error(void);

#ifdef __cplusplus
}
#endif

#endif /* ASPOSE_CELLS_LOADER_API_H */
