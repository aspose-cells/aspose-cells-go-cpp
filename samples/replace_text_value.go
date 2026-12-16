package main

import (
	. "github.com/aspose-cells/aspose-cells-go-cpp/v26"
)

func ReplaceCellValue( workbook *Workbook,worksheet *Worksheet, cells *Cells) {

	// workbook, _, _ := create_table_data()
	// println("create_table_data: ", workbook)
	replaceOption, _ := NewReplaceOptions()
	replaceOption.SetCaseSensitive(false)
	replaceOption.SetRegexKey(true)
	replaceOption.SetMatchEntireCellContents(false)
	println("replaceOption: ")
	workbook.Replace_String_String_ReplaceOptions("China", "^^^^^^^^", replaceOption)
	println("Replace_String_String_ReplaceOptions")
	// workbook.Save_String("Data/Output/Book1.pdf")
	println("ok.Save_String")
}
