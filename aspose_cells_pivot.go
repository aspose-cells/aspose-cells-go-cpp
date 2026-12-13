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
	"fmt"  
	"time"  	
	"errors"	
	"runtime"
	"unsafe" 
)

/**************Enum PivotAreaType *****************/

// Indicates the type of rule being used to describe an area or aspect of the PivotTable.
type PivotAreaType int32

const(
// No Pivot area.
PivotAreaType_None PivotAreaType = 0 

// Represents a header or item.
PivotAreaType_Normal PivotAreaType = 1 

// Represents something in the data area.
PivotAreaType_Data PivotAreaType = 2 

// Represents the whole PivotTable.
PivotAreaType_All PivotAreaType = 3 

// Represents the blank cells at the top-left of the PivotTable (top-right for RTL sheets).
PivotAreaType_Origin PivotAreaType = 4 

// Represents a field button.
PivotAreaType_Button PivotAreaType = 5 

// Represents the blank cells at the top-right of the PivotTable (top-left for RTL sheets).
PivotAreaType_TopRight PivotAreaType = 6 
)

func Int32ToPivotAreaType(value int32)(PivotAreaType ,error){
	switch value {
		case 0:  return PivotAreaType_None, nil  
		case 1:  return PivotAreaType_Normal, nil  
		case 2:  return PivotAreaType_Data, nil  
		case 3:  return PivotAreaType_All, nil  
		case 4:  return PivotAreaType_Origin, nil  
		case 5:  return PivotAreaType_Button, nil  
		case 6:  return PivotAreaType_TopRight, nil  
		default:
			return 0 ,fmt.Errorf("invalid PivotAreaType value: %d", value)
	}
}

/**************Enum PivotConditionFormatRuleType *****************/

// Represents PivotTable condition formatting rule type.
type PivotConditionFormatRuleType int32

const(
// Indicates that Top N conditional formatting is not evaluated
PivotConditionFormatRuleType_None PivotConditionFormatRuleType = 0 

// Indicates that Top N conditional formatting is
// evaluated across the entire scope range.
PivotConditionFormatRuleType_All PivotConditionFormatRuleType = 1 

// Indicates that Top N conditional formatting is evaluated for each row.
PivotConditionFormatRuleType_Row PivotConditionFormatRuleType = 2 

// Indicates that Top N conditional formatting is
// evaluated for each column.
PivotConditionFormatRuleType_Column PivotConditionFormatRuleType = 3 
)

func Int32ToPivotConditionFormatRuleType(value int32)(PivotConditionFormatRuleType ,error){
	switch value {
		case 0:  return PivotConditionFormatRuleType_None, nil  
		case 1:  return PivotConditionFormatRuleType_All, nil  
		case 2:  return PivotConditionFormatRuleType_Row, nil  
		case 3:  return PivotConditionFormatRuleType_Column, nil  
		default:
			return 0 ,fmt.Errorf("invalid PivotConditionFormatRuleType value: %d", value)
	}
}

/**************Enum PivotConditionFormatScopeType *****************/

// Represents PivotTable condition formatting scope type.
type PivotConditionFormatScopeType int32

const(
// Indicates that conditional formatting is applied to the selected data fields.
PivotConditionFormatScopeType_Data PivotConditionFormatScopeType = 0 

// Indicates that conditional formatting is applied to the selected PivotTable field intersections.
PivotConditionFormatScopeType_Field PivotConditionFormatScopeType = 1 

// Indicates that conditional formatting is applied to the selected cells.
PivotConditionFormatScopeType_Selection PivotConditionFormatScopeType = 2 
)

func Int32ToPivotConditionFormatScopeType(value int32)(PivotConditionFormatScopeType ,error){
	switch value {
		case 0:  return PivotConditionFormatScopeType_Data, nil  
		case 1:  return PivotConditionFormatScopeType_Field, nil  
		case 2:  return PivotConditionFormatScopeType_Selection, nil  
		default:
			return 0 ,fmt.Errorf("invalid PivotConditionFormatScopeType value: %d", value)
	}
}

/**************Enum PivotFieldDataDisplayFormat *****************/

// Represents data display format in the PivotTable data field.
type PivotFieldDataDisplayFormat int32

const(
// Represents normal display format.
PivotFieldDataDisplayFormat_Normal PivotFieldDataDisplayFormat = 0 

// Represents difference from display format.
PivotFieldDataDisplayFormat_DifferenceFrom PivotFieldDataDisplayFormat = 1 

// Represents percentage of display format.
PivotFieldDataDisplayFormat_PercentageOf PivotFieldDataDisplayFormat = 2 

// Represents percentage difference from  display format.
PivotFieldDataDisplayFormat_PercentageDifferenceFrom PivotFieldDataDisplayFormat = 3 

// Represents running total in display format.
PivotFieldDataDisplayFormat_RunningTotalIn PivotFieldDataDisplayFormat = 4 

// Represents percentage of row display format.
PivotFieldDataDisplayFormat_PercentageOfRow PivotFieldDataDisplayFormat = 5 

// Represents percentage of column display format.
PivotFieldDataDisplayFormat_PercentageOfColumn PivotFieldDataDisplayFormat = 6 

// Represents percentage of total display format.
PivotFieldDataDisplayFormat_PercentageOfTotal PivotFieldDataDisplayFormat = 7 

// Represents index display format.
PivotFieldDataDisplayFormat_Index PivotFieldDataDisplayFormat = 8 

// Represents percentage of parent row total display format.
PivotFieldDataDisplayFormat_PercentageOfParentRowTotal PivotFieldDataDisplayFormat = 9 

// Represents percentage of parent column total display format.
PivotFieldDataDisplayFormat_PercentageOfParentColumnTotal PivotFieldDataDisplayFormat = 10 

// Represents percentage of parent total display format.
PivotFieldDataDisplayFormat_PercentageOfParentTotal PivotFieldDataDisplayFormat = 11 

// Represents percentage of running total in display format.
PivotFieldDataDisplayFormat_PercentageOfRunningTotalIn PivotFieldDataDisplayFormat = 12 

// Represents smallest to largest display format.
PivotFieldDataDisplayFormat_RankSmallestToLargest PivotFieldDataDisplayFormat = 13 

// Represents largest to smallest display format.
PivotFieldDataDisplayFormat_RankLargestToSmallest PivotFieldDataDisplayFormat = 14 
)

func Int32ToPivotFieldDataDisplayFormat(value int32)(PivotFieldDataDisplayFormat ,error){
	switch value {
		case 0:  return PivotFieldDataDisplayFormat_Normal, nil  
		case 1:  return PivotFieldDataDisplayFormat_DifferenceFrom, nil  
		case 2:  return PivotFieldDataDisplayFormat_PercentageOf, nil  
		case 3:  return PivotFieldDataDisplayFormat_PercentageDifferenceFrom, nil  
		case 4:  return PivotFieldDataDisplayFormat_RunningTotalIn, nil  
		case 5:  return PivotFieldDataDisplayFormat_PercentageOfRow, nil  
		case 6:  return PivotFieldDataDisplayFormat_PercentageOfColumn, nil  
		case 7:  return PivotFieldDataDisplayFormat_PercentageOfTotal, nil  
		case 8:  return PivotFieldDataDisplayFormat_Index, nil  
		case 9:  return PivotFieldDataDisplayFormat_PercentageOfParentRowTotal, nil  
		case 10:  return PivotFieldDataDisplayFormat_PercentageOfParentColumnTotal, nil  
		case 11:  return PivotFieldDataDisplayFormat_PercentageOfParentTotal, nil  
		case 12:  return PivotFieldDataDisplayFormat_PercentageOfRunningTotalIn, nil  
		case 13:  return PivotFieldDataDisplayFormat_RankSmallestToLargest, nil  
		case 14:  return PivotFieldDataDisplayFormat_RankLargestToSmallest, nil  
		default:
			return 0 ,fmt.Errorf("invalid PivotFieldDataDisplayFormat value: %d", value)
	}
}

/**************Enum PivotFieldGroupType *****************/

// Represents the group type of pivot field.
type PivotFieldGroupType int32

const(
// No group
PivotFieldGroupType_None PivotFieldGroupType = 0 

// Grouped by DateTime range.
PivotFieldGroupType_DateTimeRange PivotFieldGroupType = 1 

// Grouped by numeric range.
PivotFieldGroupType_NumericRange PivotFieldGroupType = 2 

// Grouped by discrete points.
PivotFieldGroupType_Discrete PivotFieldGroupType = 3 
)

func Int32ToPivotFieldGroupType(value int32)(PivotFieldGroupType ,error){
	switch value {
		case 0:  return PivotFieldGroupType_None, nil  
		case 1:  return PivotFieldGroupType_DateTimeRange, nil  
		case 2:  return PivotFieldGroupType_NumericRange, nil  
		case 3:  return PivotFieldGroupType_Discrete, nil  
		default:
			return 0 ,fmt.Errorf("invalid PivotFieldGroupType value: %d", value)
	}
}

/**************Enum PivotFieldSubtotalType *****************/

// Summary description for PivotFieldSubtotalType.
type PivotFieldSubtotalType int32

const(
// Represents None subtotal type.
PivotFieldSubtotalType_None PivotFieldSubtotalType = 0 

// Represents Automatic subtotal type.
PivotFieldSubtotalType_Automatic PivotFieldSubtotalType = 1 

// Represents Sum subtotal type.
PivotFieldSubtotalType_Sum PivotFieldSubtotalType = 2 

// Represents Count subtotal type.
PivotFieldSubtotalType_Count PivotFieldSubtotalType = 4 

// Represents Average subtotal type.
PivotFieldSubtotalType_Average PivotFieldSubtotalType = 8 

// Represents Max subtotal type.
PivotFieldSubtotalType_Max PivotFieldSubtotalType = 16 

// Represents Min subtotal type.
PivotFieldSubtotalType_Min PivotFieldSubtotalType = 32 

// Represents Product subtotal type.
PivotFieldSubtotalType_Product PivotFieldSubtotalType = 64 

// Represents Count Nums subtotal type.
PivotFieldSubtotalType_CountNums PivotFieldSubtotalType = 128 

// Represents Standard Deviation subtotal type.
PivotFieldSubtotalType_Stdev PivotFieldSubtotalType = 256 

// Represents Standard Deviation of a Population subtotal type.
PivotFieldSubtotalType_Stdevp PivotFieldSubtotalType = 512 

// Represents Variance subtotal type.
PivotFieldSubtotalType_Var PivotFieldSubtotalType = 1024 

// Represents Variance of a Population subtotal type.
PivotFieldSubtotalType_Varp PivotFieldSubtotalType = 2048 
)

func Int32ToPivotFieldSubtotalType(value int32)(PivotFieldSubtotalType ,error){
	switch value {
		case 0:  return PivotFieldSubtotalType_None, nil  
		case 1:  return PivotFieldSubtotalType_Automatic, nil  
		case 2:  return PivotFieldSubtotalType_Sum, nil  
		case 4:  return PivotFieldSubtotalType_Count, nil  
		case 8:  return PivotFieldSubtotalType_Average, nil  
		case 16:  return PivotFieldSubtotalType_Max, nil  
		case 32:  return PivotFieldSubtotalType_Min, nil  
		case 64:  return PivotFieldSubtotalType_Product, nil  
		case 128:  return PivotFieldSubtotalType_CountNums, nil  
		case 256:  return PivotFieldSubtotalType_Stdev, nil  
		case 512:  return PivotFieldSubtotalType_Stdevp, nil  
		case 1024:  return PivotFieldSubtotalType_Var, nil  
		case 2048:  return PivotFieldSubtotalType_Varp, nil  
		default:
			return 0 ,fmt.Errorf("invalid PivotFieldSubtotalType value: %d", value)
	}
}

/**************Enum PivotFieldType *****************/

// Represents PivotTable field type.
type PivotFieldType int32

const(
// Presents base pivot field type.
PivotFieldType_Undefined PivotFieldType = 0 

// Presents row pivot field type.
PivotFieldType_Row PivotFieldType = 1 

// Presents column pivot field type.
PivotFieldType_Column PivotFieldType = 2 

// Presents page pivot field type.
PivotFieldType_Page PivotFieldType = 4 

// Presents data pivot field type.
PivotFieldType_Data PivotFieldType = 8 
)

func Int32ToPivotFieldType(value int32)(PivotFieldType ,error){
	switch value {
		case 0:  return PivotFieldType_Undefined, nil  
		case 1:  return PivotFieldType_Row, nil  
		case 2:  return PivotFieldType_Column, nil  
		case 4:  return PivotFieldType_Page, nil  
		case 8:  return PivotFieldType_Data, nil  
		default:
			return 0 ,fmt.Errorf("invalid PivotFieldType value: %d", value)
	}
}

/**************Enum PivotFilterType *****************/

// Represents the filter type of the pivot table.
type PivotFilterType int32

const(
// Indicates the "begins with" filter for field captions.
PivotFilterType_CaptionBeginsWith PivotFilterType = 0 

// Indicates the "is between" filter for field captions.
PivotFilterType_CaptionBetween PivotFilterType = 1 

// Indicates the "contains" filter for field captions.
PivotFilterType_CaptionContains PivotFilterType = 2 

// Indicates the "ends with" filter for field captions.
PivotFilterType_CaptionEndsWith PivotFilterType = 3 

// Indicates the "equal" filter for field captions.
PivotFilterType_CaptionEqual PivotFilterType = 4 

// Indicates the "is greater than" filter for field captions.
PivotFilterType_CaptionGreaterThan PivotFilterType = 5 

// Indicates the "is greater than or equal to" filter for field captions.
PivotFilterType_CaptionGreaterThanOrEqual PivotFilterType = 6 

// Indicates the "is less than" filter for field captions.
PivotFilterType_CaptionLessThan PivotFilterType = 7 

// Indicates the "is less than or equal to" filter for field captions.
PivotFilterType_CaptionLessThanOrEqual PivotFilterType = 8 

// Indicates the "does not begin with" filter for field captions.
PivotFilterType_CaptionNotBeginsWith PivotFilterType = 9 

// Indicates the "is not between" filter for field captions.
PivotFilterType_CaptionNotBetween PivotFilterType = 10 

// Indicates the "does not contain" filter for field captions.
PivotFilterType_CaptionNotContains PivotFilterType = 11 

// Indicates the "does not end with" filter for field captions.
PivotFilterType_CaptionNotEndsWith PivotFilterType = 12 

// Indicates the "not equal" filter for field captions.
PivotFilterType_CaptionNotEqual PivotFilterType = 13 

// Indicates the "count" filter.
PivotFilterType_Count PivotFilterType = 14 

// Indicates the "between" filter for date values.
PivotFilterType_DateBetween PivotFilterType = 15 

// Indicates the "equals" filter for date values.
PivotFilterType_DateEqual PivotFilterType = 16 

// Indicates the "after" filter for date values.
PivotFilterType_DateAfter PivotFilterType = 17 

// Indicates the "after or equal to" filter for date values.
PivotFilterType_DateAfterOrEqual PivotFilterType = 18 

// Indicates the "not between" filter for date values.
PivotFilterType_DateNotBetween PivotFilterType = 19 

// Indicates the "does not equal" filter for date values.
PivotFilterType_DateNotEqual PivotFilterType = 20 

// Indicates the "before" filter for date values.
PivotFilterType_DateBefore PivotFilterType = 21 

// Indicates the "before or equal to" filter for date values.
PivotFilterType_DateBeforeOrEqual PivotFilterType = 22 

// Indicates the "last month" filter for date values.
PivotFilterType_LastMonth PivotFilterType = 23 

// Indicates the "last quarter" filter for date values.
PivotFilterType_LastQuarter PivotFilterType = 24 

// Indicates the "last week" filter for date values.
PivotFilterType_LastWeek PivotFilterType = 25 

// Indicates the "last year" filter for date values.
PivotFilterType_LastYear PivotFilterType = 26 

// Indicates the "January" filter for date values.
PivotFilterType_January PivotFilterType = 27 

// Indicates the "February" filter for date values.
PivotFilterType_February PivotFilterType = 28 

// Indicates the "March" filter for date values.
PivotFilterType_March PivotFilterType = 29 

// Indicates the "April" filter for date values.
PivotFilterType_April PivotFilterType = 30 

// Indicates the "May" filter for date values.
PivotFilterType_May PivotFilterType = 31 

// Indicates the "June" filter for date values.
PivotFilterType_June PivotFilterType = 32 

// Indicates the "July" filter for date values.
PivotFilterType_July PivotFilterType = 33 

// Indicates the "August" filter for date values.
PivotFilterType_August PivotFilterType = 34 

// Indicates the "September" filter for date values.
PivotFilterType_September PivotFilterType = 35 

// Indicates the "October" filter for date values.
PivotFilterType_October PivotFilterType = 36 

// Indicates the "November" filter for date values.
PivotFilterType_November PivotFilterType = 37 

// Indicates the "December" filter for date values.
PivotFilterType_December PivotFilterType = 38 

// Indicates the "next month" filter for date values.
PivotFilterType_NextMonth PivotFilterType = 39 

// Indicates the "next quarter" for date values.
PivotFilterType_NextQuarter PivotFilterType = 40 

// Indicates the "next week" for date values.
PivotFilterType_NextWeek PivotFilterType = 41 

// Indicates the "next year" filter for date values.
PivotFilterType_NextYear PivotFilterType = 42 

// Indicates the "percent" filter for numeric values.
PivotFilterType_Percent PivotFilterType = 43 

// Indicates the "first quarter" filter for date values.
PivotFilterType_Quarter1 PivotFilterType = 44 

// Indicates the "second quarter" filter for date values.
PivotFilterType_Quarter2 PivotFilterType = 45 

// Indicates the "third quarter" filter for date values.
PivotFilterType_Quarter3 PivotFilterType = 46 

// Indicates the "fourth quarter" filter for date values.
PivotFilterType_Quarter4 PivotFilterType = 47 

// Indicates the "sum" filter for numeric values.
PivotFilterType_Sum PivotFilterType = 48 

// Indicates the "this month" filter for date values.
PivotFilterType_ThisMonth PivotFilterType = 49 

// Indicates the "this quarter" filter for date values.
PivotFilterType_ThisQuarter PivotFilterType = 50 

// Indicates the "this week" filter for date values.
PivotFilterType_ThisWeek PivotFilterType = 51 

// Indicate the "this year" filter for date values.
PivotFilterType_ThisYear PivotFilterType = 52 

// Indicates the "today" filter for date values.
PivotFilterType_Today PivotFilterType = 53 

// Indicates the "tomorrow" filter for date values.
PivotFilterType_Tomorrow PivotFilterType = 54 

// Indicates the PivotTable filter is unknown to the application.
PivotFilterType_Unknown PivotFilterType = 55 

// Indicates the "Value between" filter for text and numeric values.
PivotFilterType_ValueBetween PivotFilterType = 56 

// Indicates the "value equal" filter for text and numeric values.
PivotFilterType_ValueEqual PivotFilterType = 57 

// Indicates the "value greater than" filter for text and numeric values.
PivotFilterType_ValueGreaterThan PivotFilterType = 58 

// Indicates the "value greater than or equal to" filter for text and numeric values.
PivotFilterType_ValueGreaterThanOrEqual PivotFilterType = 59 

// Indicates the "value less than" filter for text and numeric values.
PivotFilterType_ValueLessThan PivotFilterType = 60 

// Indicates the "value less than or equal to" filter for text and numeric values.
PivotFilterType_ValueLessThanOrEqual PivotFilterType = 61 

// Indicates the "value not between" filter for text and numeric values.
PivotFilterType_ValueNotBetween PivotFilterType = 62 

// Indicates the "value not equal" filter for text and numeric values.
PivotFilterType_ValueNotEqual PivotFilterType = 63 

// Indicates the "year-to-date" filter for date values.
PivotFilterType_YearToDate PivotFilterType = 64 

// Indicates the "yesterday" filter for date values.
PivotFilterType_Yesterday PivotFilterType = 65 

// No filter.
PivotFilterType_None PivotFilterType = 255 
)

func Int32ToPivotFilterType(value int32)(PivotFilterType ,error){
	switch value {
		case 0:  return PivotFilterType_CaptionBeginsWith, nil  
		case 1:  return PivotFilterType_CaptionBetween, nil  
		case 2:  return PivotFilterType_CaptionContains, nil  
		case 3:  return PivotFilterType_CaptionEndsWith, nil  
		case 4:  return PivotFilterType_CaptionEqual, nil  
		case 5:  return PivotFilterType_CaptionGreaterThan, nil  
		case 6:  return PivotFilterType_CaptionGreaterThanOrEqual, nil  
		case 7:  return PivotFilterType_CaptionLessThan, nil  
		case 8:  return PivotFilterType_CaptionLessThanOrEqual, nil  
		case 9:  return PivotFilterType_CaptionNotBeginsWith, nil  
		case 10:  return PivotFilterType_CaptionNotBetween, nil  
		case 11:  return PivotFilterType_CaptionNotContains, nil  
		case 12:  return PivotFilterType_CaptionNotEndsWith, nil  
		case 13:  return PivotFilterType_CaptionNotEqual, nil  
		case 14:  return PivotFilterType_Count, nil  
		case 15:  return PivotFilterType_DateBetween, nil  
		case 16:  return PivotFilterType_DateEqual, nil  
		case 17:  return PivotFilterType_DateAfter, nil  
		case 18:  return PivotFilterType_DateAfterOrEqual, nil  
		case 19:  return PivotFilterType_DateNotBetween, nil  
		case 20:  return PivotFilterType_DateNotEqual, nil  
		case 21:  return PivotFilterType_DateBefore, nil  
		case 22:  return PivotFilterType_DateBeforeOrEqual, nil  
		case 23:  return PivotFilterType_LastMonth, nil  
		case 24:  return PivotFilterType_LastQuarter, nil  
		case 25:  return PivotFilterType_LastWeek, nil  
		case 26:  return PivotFilterType_LastYear, nil  
		case 27:  return PivotFilterType_January, nil  
		case 28:  return PivotFilterType_February, nil  
		case 29:  return PivotFilterType_March, nil  
		case 30:  return PivotFilterType_April, nil  
		case 31:  return PivotFilterType_May, nil  
		case 32:  return PivotFilterType_June, nil  
		case 33:  return PivotFilterType_July, nil  
		case 34:  return PivotFilterType_August, nil  
		case 35:  return PivotFilterType_September, nil  
		case 36:  return PivotFilterType_October, nil  
		case 37:  return PivotFilterType_November, nil  
		case 38:  return PivotFilterType_December, nil  
		case 39:  return PivotFilterType_NextMonth, nil  
		case 40:  return PivotFilterType_NextQuarter, nil  
		case 41:  return PivotFilterType_NextWeek, nil  
		case 42:  return PivotFilterType_NextYear, nil  
		case 43:  return PivotFilterType_Percent, nil  
		case 44:  return PivotFilterType_Quarter1, nil  
		case 45:  return PivotFilterType_Quarter2, nil  
		case 46:  return PivotFilterType_Quarter3, nil  
		case 47:  return PivotFilterType_Quarter4, nil  
		case 48:  return PivotFilterType_Sum, nil  
		case 49:  return PivotFilterType_ThisMonth, nil  
		case 50:  return PivotFilterType_ThisQuarter, nil  
		case 51:  return PivotFilterType_ThisWeek, nil  
		case 52:  return PivotFilterType_ThisYear, nil  
		case 53:  return PivotFilterType_Today, nil  
		case 54:  return PivotFilterType_Tomorrow, nil  
		case 55:  return PivotFilterType_Unknown, nil  
		case 56:  return PivotFilterType_ValueBetween, nil  
		case 57:  return PivotFilterType_ValueEqual, nil  
		case 58:  return PivotFilterType_ValueGreaterThan, nil  
		case 59:  return PivotFilterType_ValueGreaterThanOrEqual, nil  
		case 60:  return PivotFilterType_ValueLessThan, nil  
		case 61:  return PivotFilterType_ValueLessThanOrEqual, nil  
		case 62:  return PivotFilterType_ValueNotBetween, nil  
		case 63:  return PivotFilterType_ValueNotEqual, nil  
		case 64:  return PivotFilterType_YearToDate, nil  
		case 65:  return PivotFilterType_Yesterday, nil  
		case 255:  return PivotFilterType_None, nil  
		default:
			return 0 ,fmt.Errorf("invalid PivotFilterType value: %d", value)
	}
}

/**************Enum PivotGroupByType *****************/

// Represents group by type.
type PivotGroupByType int32

const(
// Group by numbers.
PivotGroupByType_Numbers PivotGroupByType = 1 

// Presents Seconds groupby type.
PivotGroupByType_Seconds PivotGroupByType = 2 

// Presents Minutes groupby type.
PivotGroupByType_Minutes PivotGroupByType = 4 

// Presents Hours groupby type.
PivotGroupByType_Hours PivotGroupByType = 8 

// Presents Days groupby type.
PivotGroupByType_Days PivotGroupByType = 16 

// Presents Months groupby type.
PivotGroupByType_Months PivotGroupByType = 32 

// Presents Quarters groupby type.
PivotGroupByType_Quarters PivotGroupByType = 64 

// Presents Years groupby type.
PivotGroupByType_Years PivotGroupByType = 128 

// Presents all group type of date times.
PivotGroupByType_DateTimes PivotGroupByType = 254 
)

func Int32ToPivotGroupByType(value int32)(PivotGroupByType ,error){
	switch value {
		case 1:  return PivotGroupByType_Numbers, nil  
		case 2:  return PivotGroupByType_Seconds, nil  
		case 4:  return PivotGroupByType_Minutes, nil  
		case 8:  return PivotGroupByType_Hours, nil  
		case 16:  return PivotGroupByType_Days, nil  
		case 32:  return PivotGroupByType_Months, nil  
		case 64:  return PivotGroupByType_Quarters, nil  
		case 128:  return PivotGroupByType_Years, nil  
		case 254:  return PivotGroupByType_DateTimes, nil  
		default:
			return 0 ,fmt.Errorf("invalid PivotGroupByType value: %d", value)
	}
}

/**************Enum PivotItemPositionType *****************/

// Represents the position type of the pivot base item in the base field when the ShowDataAs calculation is in use.
type PivotItemPositionType int32

const(
// Represents the previous pivot item in the PivotField.
PivotItemPositionType_Previous PivotItemPositionType = 0 

// Represents the next pivot item in the PivotField.
PivotItemPositionType_Next PivotItemPositionType = 1 

// Shows values as the different format based the index of pivot item in the PivotField.
PivotItemPositionType_Custom PivotItemPositionType = 2 
)

func Int32ToPivotItemPositionType(value int32)(PivotItemPositionType ,error){
	switch value {
		case 0:  return PivotItemPositionType_Previous, nil  
		case 1:  return PivotItemPositionType_Next, nil  
		case 2:  return PivotItemPositionType_Custom, nil  
		default:
			return 0 ,fmt.Errorf("invalid PivotItemPositionType value: %d", value)
	}
}

/**************Enum PivotLineType *****************/

// Specifies the type of the PivotLine.
type PivotLineType int32

const(
// Regular PivotLine with pivot items.
PivotLineType_Regular PivotLineType = 0 

// Subtotal line.
PivotLineType_Subtotal PivotLineType = 1 

// Grand Total line.
PivotLineType_GrandTotal PivotLineType = 2 

// Blank line after each group.
PivotLineType_Blank PivotLineType = 3 
)

func Int32ToPivotLineType(value int32)(PivotLineType ,error){
	switch value {
		case 0:  return PivotLineType_Regular, nil  
		case 1:  return PivotLineType_Subtotal, nil  
		case 2:  return PivotLineType_GrandTotal, nil  
		case 3:  return PivotLineType_Blank, nil  
		default:
			return 0 ,fmt.Errorf("invalid PivotLineType value: %d", value)
	}
}

/**************Enum PivotMissingItemLimitType *****************/

// Represents number of items to retain per field.
type PivotMissingItemLimitType int32

const(
// The default number of unique items per PivotField allowed.
PivotMissingItemLimitType_Automatic PivotMissingItemLimitType = 0 

// The maximum number of unique items per PivotField allowed (>32,500).
PivotMissingItemLimitType_Max PivotMissingItemLimitType = 1 

// No unique items per PivotField allowed.
PivotMissingItemLimitType_None PivotMissingItemLimitType = 2 
)

func Int32ToPivotMissingItemLimitType(value int32)(PivotMissingItemLimitType ,error){
	switch value {
		case 0:  return PivotMissingItemLimitType_Automatic, nil  
		case 1:  return PivotMissingItemLimitType_Max, nil  
		case 2:  return PivotMissingItemLimitType_None, nil  
		default:
			return 0 ,fmt.Errorf("invalid PivotMissingItemLimitType value: %d", value)
	}
}

/**************Enum PivotRefreshState *****************/

// The state for refreshing pivot tables.
type PivotRefreshState int32

const(
// Successfully refreshed
PivotRefreshState_Success PivotRefreshState = 0 

// Refresh failed because the data source is external.
PivotRefreshState_UnsupportedExternalDataSource PivotRefreshState = 1 
)

func Int32ToPivotRefreshState(value int32)(PivotRefreshState ,error){
	switch value {
		case 0:  return PivotRefreshState_Success, nil  
		case 1:  return PivotRefreshState_UnsupportedExternalDataSource, nil  
		default:
			return 0 ,fmt.Errorf("invalid PivotRefreshState value: %d", value)
	}
}

/**************Enum PivotShowValuesAsType *****************/

// Represents the calculation type for the "Show Values As" feature of pivot field values.
type PivotShowValuesAsType int32

const(
// Represents raw value, no custom calculation.
PivotShowValuesAsType_Normal PivotShowValuesAsType = 0 

// Shows the value as the difference from a specified base item.
PivotShowValuesAsType_DifferenceFrom PivotShowValuesAsType = 1 

// Shows the value as a percentage of a specified base item.
PivotShowValuesAsType_PercentageOf PivotShowValuesAsType = 2 

// Shows the value as percentage difference from a specified base item.
PivotShowValuesAsType_PercentageDifferenceFrom PivotShowValuesAsType = 3 

// Shows the value as a running total along the specified base field.
PivotShowValuesAsType_RunningTotalIn PivotShowValuesAsType = 4 

// Shows the value as percentage of the row total.
PivotShowValuesAsType_PercentageOfRow PivotShowValuesAsType = 5 

// Shows the value as percentage of the column total.
PivotShowValuesAsType_PercentageOfColumn PivotShowValuesAsType = 6 

// Shows the value as percentage of the grand total.
PivotShowValuesAsType_PercentageOfTotal PivotShowValuesAsType = 7 

// Index calculation: (Cell Value × Grand Total of Grand Totals) / (Row Grand Total × Column Grand Total).
PivotShowValuesAsType_Index PivotShowValuesAsType = 8 

// Shows the value as percentage of its parent row item total.
PivotShowValuesAsType_PercentageOfParentRowTotal PivotShowValuesAsType = 9 

// Shows the value as percentage of its parent column item total.
PivotShowValuesAsType_PercentageOfParentColumnTotal PivotShowValuesAsType = 10 

// Shows the value as percentage of its parent item total in the specified base field.
PivotShowValuesAsType_PercentageOfParentTotal PivotShowValuesAsType = 11 

// Shows the value as percentage running total along the specified base field.
PivotShowValuesAsType_PercentageOfRunningTotalIn PivotShowValuesAsType = 12 

// Ranks values from smallest to largest within the specified base field.
PivotShowValuesAsType_RankSmallestToLargest PivotShowValuesAsType = 13 

// Ranks values from largest to smallest within the specified base field.
PivotShowValuesAsType_RankLargestToSmallest PivotShowValuesAsType = 14 
)

func Int32ToPivotShowValuesAsType(value int32)(PivotShowValuesAsType ,error){
	switch value {
		case 0:  return PivotShowValuesAsType_Normal, nil  
		case 1:  return PivotShowValuesAsType_DifferenceFrom, nil  
		case 2:  return PivotShowValuesAsType_PercentageOf, nil  
		case 3:  return PivotShowValuesAsType_PercentageDifferenceFrom, nil  
		case 4:  return PivotShowValuesAsType_RunningTotalIn, nil  
		case 5:  return PivotShowValuesAsType_PercentageOfRow, nil  
		case 6:  return PivotShowValuesAsType_PercentageOfColumn, nil  
		case 7:  return PivotShowValuesAsType_PercentageOfTotal, nil  
		case 8:  return PivotShowValuesAsType_Index, nil  
		case 9:  return PivotShowValuesAsType_PercentageOfParentRowTotal, nil  
		case 10:  return PivotShowValuesAsType_PercentageOfParentColumnTotal, nil  
		case 11:  return PivotShowValuesAsType_PercentageOfParentTotal, nil  
		case 12:  return PivotShowValuesAsType_PercentageOfRunningTotalIn, nil  
		case 13:  return PivotShowValuesAsType_RankSmallestToLargest, nil  
		case 14:  return PivotShowValuesAsType_RankLargestToSmallest, nil  
		default:
			return 0 ,fmt.Errorf("invalid PivotShowValuesAsType value: %d", value)
	}
}

/**************Enum PivotTableAutoFormatType *****************/

// Represents PivotTable auto format type.
type PivotTableAutoFormatType int32

const(
// Represents None format type.
PivotTableAutoFormatType_None PivotTableAutoFormatType = 0 

// Represents Classic auto format type.
PivotTableAutoFormatType_Classic PivotTableAutoFormatType = 1 

// Represents Report1 format type.
PivotTableAutoFormatType_Report1 PivotTableAutoFormatType = 2 

// Represents Report2 format type.
PivotTableAutoFormatType_Report2 PivotTableAutoFormatType = 3 

// Represents Report3 format type.
PivotTableAutoFormatType_Report3 PivotTableAutoFormatType = 4 

// Represents Report4 format type.
PivotTableAutoFormatType_Report4 PivotTableAutoFormatType = 5 

// Represents Report5 format type.
PivotTableAutoFormatType_Report5 PivotTableAutoFormatType = 6 

// Represents Report6 format type.
PivotTableAutoFormatType_Report6 PivotTableAutoFormatType = 7 

// Represents Report7 format type.
PivotTableAutoFormatType_Report7 PivotTableAutoFormatType = 8 

// Represents Report8 format type.
PivotTableAutoFormatType_Report8 PivotTableAutoFormatType = 9 

// Represents Report9 format type.
PivotTableAutoFormatType_Report9 PivotTableAutoFormatType = 10 

// Represents Report10 format type.
PivotTableAutoFormatType_Report10 PivotTableAutoFormatType = 11 

// Represents Table1 format type.
PivotTableAutoFormatType_Table1 PivotTableAutoFormatType = 12 

// Represents Table2 format type.
PivotTableAutoFormatType_Table2 PivotTableAutoFormatType = 13 

// Represents Table3 format type.
PivotTableAutoFormatType_Table3 PivotTableAutoFormatType = 14 

// Represents Table4 format type.
PivotTableAutoFormatType_Table4 PivotTableAutoFormatType = 15 

// Represents Table5 format type.
PivotTableAutoFormatType_Table5 PivotTableAutoFormatType = 16 

// Represents Table6 format type.
PivotTableAutoFormatType_Table6 PivotTableAutoFormatType = 17 

// Represents Table7 format type.
PivotTableAutoFormatType_Table7 PivotTableAutoFormatType = 18 

// Represents Table8 format type.
PivotTableAutoFormatType_Table8 PivotTableAutoFormatType = 19 

// Represents Table9 format type.
PivotTableAutoFormatType_Table9 PivotTableAutoFormatType = 20 

// Represents Table10 format type.
PivotTableAutoFormatType_Table10 PivotTableAutoFormatType = 21 
)

func Int32ToPivotTableAutoFormatType(value int32)(PivotTableAutoFormatType ,error){
	switch value {
		case 0:  return PivotTableAutoFormatType_None, nil  
		case 1:  return PivotTableAutoFormatType_Classic, nil  
		case 2:  return PivotTableAutoFormatType_Report1, nil  
		case 3:  return PivotTableAutoFormatType_Report2, nil  
		case 4:  return PivotTableAutoFormatType_Report3, nil  
		case 5:  return PivotTableAutoFormatType_Report4, nil  
		case 6:  return PivotTableAutoFormatType_Report5, nil  
		case 7:  return PivotTableAutoFormatType_Report6, nil  
		case 8:  return PivotTableAutoFormatType_Report7, nil  
		case 9:  return PivotTableAutoFormatType_Report8, nil  
		case 10:  return PivotTableAutoFormatType_Report9, nil  
		case 11:  return PivotTableAutoFormatType_Report10, nil  
		case 12:  return PivotTableAutoFormatType_Table1, nil  
		case 13:  return PivotTableAutoFormatType_Table2, nil  
		case 14:  return PivotTableAutoFormatType_Table3, nil  
		case 15:  return PivotTableAutoFormatType_Table4, nil  
		case 16:  return PivotTableAutoFormatType_Table5, nil  
		case 17:  return PivotTableAutoFormatType_Table6, nil  
		case 18:  return PivotTableAutoFormatType_Table7, nil  
		case 19:  return PivotTableAutoFormatType_Table8, nil  
		case 20:  return PivotTableAutoFormatType_Table9, nil  
		case 21:  return PivotTableAutoFormatType_Table10, nil  
		default:
			return 0 ,fmt.Errorf("invalid PivotTableAutoFormatType value: %d", value)
	}
}

/**************Enum PivotTableSelectionType *****************/

// Specifies what can be selected in a PivotTable during a structured selection.
// These constants can be combined to select multiple types.
type PivotTableSelectionType int32

const(
// Data and labels
PivotTableSelectionType_DataAndLabel PivotTableSelectionType = 0 

// Only selects data
PivotTableSelectionType_DataOnly PivotTableSelectionType = 2 

// Only selects labels
PivotTableSelectionType_LabelOnly PivotTableSelectionType = 1 
)

func Int32ToPivotTableSelectionType(value int32)(PivotTableSelectionType ,error){
	switch value {
		case 0:  return PivotTableSelectionType_DataAndLabel, nil  
		case 2:  return PivotTableSelectionType_DataOnly, nil  
		case 1:  return PivotTableSelectionType_LabelOnly, nil  
		default:
			return 0 ,fmt.Errorf("invalid PivotTableSelectionType value: %d", value)
	}
}

/**************Enum PivotTableSourceType *****************/

// Represents data source type of the pivot table.
type PivotTableSourceType int32

const(
// Specifies that the source data is a range.
PivotTableSourceType_Sheet PivotTableSourceType = 1 

// Specifies that external source data is used.
PivotTableSourceType_External PivotTableSourceType = 2 

// Specifies that multiple consolidation ranges are used as the source data.
PivotTableSourceType_Consolidation PivotTableSourceType = 4 

// The source data is populated from a temporary internal structure.
PivotTableSourceType_Scenario PivotTableSourceType = 8 

// Unknown data source.
PivotTableSourceType_Unknown PivotTableSourceType = 9 
)

func Int32ToPivotTableSourceType(value int32)(PivotTableSourceType ,error){
	switch value {
		case 1:  return PivotTableSourceType_Sheet, nil  
		case 2:  return PivotTableSourceType_External, nil  
		case 4:  return PivotTableSourceType_Consolidation, nil  
		case 8:  return PivotTableSourceType_Scenario, nil  
		case 9:  return PivotTableSourceType_Unknown, nil  
		default:
			return 0 ,fmt.Errorf("invalid PivotTableSourceType value: %d", value)
	}
}

/**************Enum PivotTableStyleType *****************/

// Represents the pivot table style type.
type PivotTableStyleType int32

const(
PivotTableStyleType_None PivotTableStyleType = 0 


PivotTableStyleType_PivotTableStyleLight1 PivotTableStyleType = 1 


PivotTableStyleType_PivotTableStyleLight2 PivotTableStyleType = 2 


PivotTableStyleType_PivotTableStyleLight3 PivotTableStyleType = 3 


PivotTableStyleType_PivotTableStyleLight4 PivotTableStyleType = 4 


PivotTableStyleType_PivotTableStyleLight5 PivotTableStyleType = 5 


PivotTableStyleType_PivotTableStyleLight6 PivotTableStyleType = 6 


PivotTableStyleType_PivotTableStyleLight7 PivotTableStyleType = 7 


PivotTableStyleType_PivotTableStyleLight8 PivotTableStyleType = 8 


PivotTableStyleType_PivotTableStyleLight9 PivotTableStyleType = 9 


PivotTableStyleType_PivotTableStyleLight10 PivotTableStyleType = 10 


PivotTableStyleType_PivotTableStyleLight11 PivotTableStyleType = 11 


PivotTableStyleType_PivotTableStyleLight12 PivotTableStyleType = 12 


PivotTableStyleType_PivotTableStyleLight13 PivotTableStyleType = 13 


PivotTableStyleType_PivotTableStyleLight14 PivotTableStyleType = 14 


PivotTableStyleType_PivotTableStyleLight15 PivotTableStyleType = 15 


PivotTableStyleType_PivotTableStyleLight16 PivotTableStyleType = 16 


PivotTableStyleType_PivotTableStyleLight17 PivotTableStyleType = 17 


PivotTableStyleType_PivotTableStyleLight18 PivotTableStyleType = 18 


PivotTableStyleType_PivotTableStyleLight19 PivotTableStyleType = 19 


PivotTableStyleType_PivotTableStyleLight20 PivotTableStyleType = 20 


PivotTableStyleType_PivotTableStyleLight21 PivotTableStyleType = 21 


PivotTableStyleType_PivotTableStyleLight22 PivotTableStyleType = 22 


PivotTableStyleType_PivotTableStyleLight23 PivotTableStyleType = 23 


PivotTableStyleType_PivotTableStyleLight24 PivotTableStyleType = 24 


PivotTableStyleType_PivotTableStyleLight25 PivotTableStyleType = 25 


PivotTableStyleType_PivotTableStyleLight26 PivotTableStyleType = 26 


PivotTableStyleType_PivotTableStyleLight27 PivotTableStyleType = 27 


PivotTableStyleType_PivotTableStyleLight28 PivotTableStyleType = 28 


PivotTableStyleType_PivotTableStyleMedium1 PivotTableStyleType = 29 


PivotTableStyleType_PivotTableStyleMedium2 PivotTableStyleType = 30 


PivotTableStyleType_PivotTableStyleMedium3 PivotTableStyleType = 31 


PivotTableStyleType_PivotTableStyleMedium4 PivotTableStyleType = 32 


PivotTableStyleType_PivotTableStyleMedium5 PivotTableStyleType = 33 


PivotTableStyleType_PivotTableStyleMedium6 PivotTableStyleType = 34 


PivotTableStyleType_PivotTableStyleMedium7 PivotTableStyleType = 35 


PivotTableStyleType_PivotTableStyleMedium8 PivotTableStyleType = 36 


PivotTableStyleType_PivotTableStyleMedium9 PivotTableStyleType = 37 


PivotTableStyleType_PivotTableStyleMedium10 PivotTableStyleType = 38 


PivotTableStyleType_PivotTableStyleMedium11 PivotTableStyleType = 39 


PivotTableStyleType_PivotTableStyleMedium12 PivotTableStyleType = 40 


PivotTableStyleType_PivotTableStyleMedium13 PivotTableStyleType = 41 


PivotTableStyleType_PivotTableStyleMedium14 PivotTableStyleType = 42 


PivotTableStyleType_PivotTableStyleMedium15 PivotTableStyleType = 43 


PivotTableStyleType_PivotTableStyleMedium16 PivotTableStyleType = 44 


PivotTableStyleType_PivotTableStyleMedium17 PivotTableStyleType = 45 


PivotTableStyleType_PivotTableStyleMedium18 PivotTableStyleType = 46 


PivotTableStyleType_PivotTableStyleMedium19 PivotTableStyleType = 47 


PivotTableStyleType_PivotTableStyleMedium20 PivotTableStyleType = 48 


PivotTableStyleType_PivotTableStyleMedium21 PivotTableStyleType = 49 


PivotTableStyleType_PivotTableStyleMedium22 PivotTableStyleType = 50 


PivotTableStyleType_PivotTableStyleMedium23 PivotTableStyleType = 51 


PivotTableStyleType_PivotTableStyleMedium24 PivotTableStyleType = 52 


PivotTableStyleType_PivotTableStyleMedium25 PivotTableStyleType = 53 


PivotTableStyleType_PivotTableStyleMedium26 PivotTableStyleType = 54 


PivotTableStyleType_PivotTableStyleMedium27 PivotTableStyleType = 55 


PivotTableStyleType_PivotTableStyleMedium28 PivotTableStyleType = 56 


PivotTableStyleType_PivotTableStyleDark1 PivotTableStyleType = 57 


PivotTableStyleType_PivotTableStyleDark2 PivotTableStyleType = 58 


PivotTableStyleType_PivotTableStyleDark3 PivotTableStyleType = 59 


PivotTableStyleType_PivotTableStyleDark4 PivotTableStyleType = 60 


PivotTableStyleType_PivotTableStyleDark5 PivotTableStyleType = 61 


PivotTableStyleType_PivotTableStyleDark6 PivotTableStyleType = 62 


PivotTableStyleType_PivotTableStyleDark7 PivotTableStyleType = 63 


PivotTableStyleType_PivotTableStyleDark8 PivotTableStyleType = 64 


PivotTableStyleType_PivotTableStyleDark9 PivotTableStyleType = 65 


PivotTableStyleType_PivotTableStyleDark10 PivotTableStyleType = 66 


PivotTableStyleType_PivotTableStyleDark11 PivotTableStyleType = 67 


PivotTableStyleType_PivotTableStyleDark12 PivotTableStyleType = 68 


PivotTableStyleType_PivotTableStyleDark13 PivotTableStyleType = 69 


PivotTableStyleType_PivotTableStyleDark14 PivotTableStyleType = 70 


PivotTableStyleType_PivotTableStyleDark15 PivotTableStyleType = 71 


PivotTableStyleType_PivotTableStyleDark16 PivotTableStyleType = 72 


PivotTableStyleType_PivotTableStyleDark17 PivotTableStyleType = 73 


PivotTableStyleType_PivotTableStyleDark18 PivotTableStyleType = 74 


PivotTableStyleType_PivotTableStyleDark19 PivotTableStyleType = 75 


PivotTableStyleType_PivotTableStyleDark20 PivotTableStyleType = 76 


PivotTableStyleType_PivotTableStyleDark21 PivotTableStyleType = 77 


PivotTableStyleType_PivotTableStyleDark22 PivotTableStyleType = 78 


PivotTableStyleType_PivotTableStyleDark23 PivotTableStyleType = 79 


PivotTableStyleType_PivotTableStyleDark24 PivotTableStyleType = 80 


PivotTableStyleType_PivotTableStyleDark25 PivotTableStyleType = 81 


PivotTableStyleType_PivotTableStyleDark26 PivotTableStyleType = 82 


PivotTableStyleType_PivotTableStyleDark27 PivotTableStyleType = 83 


PivotTableStyleType_PivotTableStyleDark28 PivotTableStyleType = 84 


PivotTableStyleType_Custom PivotTableStyleType = 85 
)

func Int32ToPivotTableStyleType(value int32)(PivotTableStyleType ,error){
	switch value {
		case 0:  return PivotTableStyleType_None, nil  
		case 1:  return PivotTableStyleType_PivotTableStyleLight1, nil  
		case 2:  return PivotTableStyleType_PivotTableStyleLight2, nil  
		case 3:  return PivotTableStyleType_PivotTableStyleLight3, nil  
		case 4:  return PivotTableStyleType_PivotTableStyleLight4, nil  
		case 5:  return PivotTableStyleType_PivotTableStyleLight5, nil  
		case 6:  return PivotTableStyleType_PivotTableStyleLight6, nil  
		case 7:  return PivotTableStyleType_PivotTableStyleLight7, nil  
		case 8:  return PivotTableStyleType_PivotTableStyleLight8, nil  
		case 9:  return PivotTableStyleType_PivotTableStyleLight9, nil  
		case 10:  return PivotTableStyleType_PivotTableStyleLight10, nil  
		case 11:  return PivotTableStyleType_PivotTableStyleLight11, nil  
		case 12:  return PivotTableStyleType_PivotTableStyleLight12, nil  
		case 13:  return PivotTableStyleType_PivotTableStyleLight13, nil  
		case 14:  return PivotTableStyleType_PivotTableStyleLight14, nil  
		case 15:  return PivotTableStyleType_PivotTableStyleLight15, nil  
		case 16:  return PivotTableStyleType_PivotTableStyleLight16, nil  
		case 17:  return PivotTableStyleType_PivotTableStyleLight17, nil  
		case 18:  return PivotTableStyleType_PivotTableStyleLight18, nil  
		case 19:  return PivotTableStyleType_PivotTableStyleLight19, nil  
		case 20:  return PivotTableStyleType_PivotTableStyleLight20, nil  
		case 21:  return PivotTableStyleType_PivotTableStyleLight21, nil  
		case 22:  return PivotTableStyleType_PivotTableStyleLight22, nil  
		case 23:  return PivotTableStyleType_PivotTableStyleLight23, nil  
		case 24:  return PivotTableStyleType_PivotTableStyleLight24, nil  
		case 25:  return PivotTableStyleType_PivotTableStyleLight25, nil  
		case 26:  return PivotTableStyleType_PivotTableStyleLight26, nil  
		case 27:  return PivotTableStyleType_PivotTableStyleLight27, nil  
		case 28:  return PivotTableStyleType_PivotTableStyleLight28, nil  
		case 29:  return PivotTableStyleType_PivotTableStyleMedium1, nil  
		case 30:  return PivotTableStyleType_PivotTableStyleMedium2, nil  
		case 31:  return PivotTableStyleType_PivotTableStyleMedium3, nil  
		case 32:  return PivotTableStyleType_PivotTableStyleMedium4, nil  
		case 33:  return PivotTableStyleType_PivotTableStyleMedium5, nil  
		case 34:  return PivotTableStyleType_PivotTableStyleMedium6, nil  
		case 35:  return PivotTableStyleType_PivotTableStyleMedium7, nil  
		case 36:  return PivotTableStyleType_PivotTableStyleMedium8, nil  
		case 37:  return PivotTableStyleType_PivotTableStyleMedium9, nil  
		case 38:  return PivotTableStyleType_PivotTableStyleMedium10, nil  
		case 39:  return PivotTableStyleType_PivotTableStyleMedium11, nil  
		case 40:  return PivotTableStyleType_PivotTableStyleMedium12, nil  
		case 41:  return PivotTableStyleType_PivotTableStyleMedium13, nil  
		case 42:  return PivotTableStyleType_PivotTableStyleMedium14, nil  
		case 43:  return PivotTableStyleType_PivotTableStyleMedium15, nil  
		case 44:  return PivotTableStyleType_PivotTableStyleMedium16, nil  
		case 45:  return PivotTableStyleType_PivotTableStyleMedium17, nil  
		case 46:  return PivotTableStyleType_PivotTableStyleMedium18, nil  
		case 47:  return PivotTableStyleType_PivotTableStyleMedium19, nil  
		case 48:  return PivotTableStyleType_PivotTableStyleMedium20, nil  
		case 49:  return PivotTableStyleType_PivotTableStyleMedium21, nil  
		case 50:  return PivotTableStyleType_PivotTableStyleMedium22, nil  
		case 51:  return PivotTableStyleType_PivotTableStyleMedium23, nil  
		case 52:  return PivotTableStyleType_PivotTableStyleMedium24, nil  
		case 53:  return PivotTableStyleType_PivotTableStyleMedium25, nil  
		case 54:  return PivotTableStyleType_PivotTableStyleMedium26, nil  
		case 55:  return PivotTableStyleType_PivotTableStyleMedium27, nil  
		case 56:  return PivotTableStyleType_PivotTableStyleMedium28, nil  
		case 57:  return PivotTableStyleType_PivotTableStyleDark1, nil  
		case 58:  return PivotTableStyleType_PivotTableStyleDark2, nil  
		case 59:  return PivotTableStyleType_PivotTableStyleDark3, nil  
		case 60:  return PivotTableStyleType_PivotTableStyleDark4, nil  
		case 61:  return PivotTableStyleType_PivotTableStyleDark5, nil  
		case 62:  return PivotTableStyleType_PivotTableStyleDark6, nil  
		case 63:  return PivotTableStyleType_PivotTableStyleDark7, nil  
		case 64:  return PivotTableStyleType_PivotTableStyleDark8, nil  
		case 65:  return PivotTableStyleType_PivotTableStyleDark9, nil  
		case 66:  return PivotTableStyleType_PivotTableStyleDark10, nil  
		case 67:  return PivotTableStyleType_PivotTableStyleDark11, nil  
		case 68:  return PivotTableStyleType_PivotTableStyleDark12, nil  
		case 69:  return PivotTableStyleType_PivotTableStyleDark13, nil  
		case 70:  return PivotTableStyleType_PivotTableStyleDark14, nil  
		case 71:  return PivotTableStyleType_PivotTableStyleDark15, nil  
		case 72:  return PivotTableStyleType_PivotTableStyleDark16, nil  
		case 73:  return PivotTableStyleType_PivotTableStyleDark17, nil  
		case 74:  return PivotTableStyleType_PivotTableStyleDark18, nil  
		case 75:  return PivotTableStyleType_PivotTableStyleDark19, nil  
		case 76:  return PivotTableStyleType_PivotTableStyleDark20, nil  
		case 77:  return PivotTableStyleType_PivotTableStyleDark21, nil  
		case 78:  return PivotTableStyleType_PivotTableStyleDark22, nil  
		case 79:  return PivotTableStyleType_PivotTableStyleDark23, nil  
		case 80:  return PivotTableStyleType_PivotTableStyleDark24, nil  
		case 81:  return PivotTableStyleType_PivotTableStyleDark25, nil  
		case 82:  return PivotTableStyleType_PivotTableStyleDark26, nil  
		case 83:  return PivotTableStyleType_PivotTableStyleDark27, nil  
		case 84:  return PivotTableStyleType_PivotTableStyleDark28, nil  
		case 85:  return PivotTableStyleType_Custom, nil  
		default:
			return 0 ,fmt.Errorf("invalid PivotTableStyleType value: %d", value)
	}
}

/**************Enum ReserveMissingPivotItemType *****************/

// Represents how to keep the missing pivot items.
type ReserveMissingPivotItemType int32

const(
// Removes old missing pivot items and reserves deleted items of new data source as missing items.
ReserveMissingPivotItemType_Default ReserveMissingPivotItemType = 0 

// Reserves all missing items.
ReserveMissingPivotItemType_All ReserveMissingPivotItemType = 1 

// Removes all missing pivot items.
ReserveMissingPivotItemType_None ReserveMissingPivotItemType = 2 
)

func Int32ToReserveMissingPivotItemType(value int32)(ReserveMissingPivotItemType ,error){
	switch value {
		case 0:  return ReserveMissingPivotItemType_Default, nil  
		case 1:  return ReserveMissingPivotItemType_All, nil  
		case 2:  return ReserveMissingPivotItemType_None, nil  
		default:
			return 0 ,fmt.Errorf("invalid ReserveMissingPivotItemType value: %d", value)
	}
}
// Class CustomPiovtFieldGroupItem 

// Represents an item of custom grouped field.
type CustomPiovtFieldGroupItem struct {
	ptr unsafe.Pointer
}

// The constructor of custom group item of pivot field.
// Parameters:
//   name - string 
//   itemIndexes - []int32_t 
func NewCustomPiovtFieldGroupItem(name string, itemindexes []int32) ( *CustomPiovtFieldGroupItem, error) {
	custompiovtfieldgroupitem := &CustomPiovtFieldGroupItem{}
	CGoReturnPtr := C.CellsGoFunctoinZZNQ(C.CString("New_CustomPiovtFieldGroupItem"),C.CString(name), unsafe.Pointer(&itemindexes[0]), C.int( len(itemindexes)))
	if CGoReturnPtr.error_no == 0 {
		custompiovtfieldgroupitem.ptr = CGoReturnPtr.return_value
		runtime.SetFinalizer(custompiovtfieldgroupitem, DeleteCustomPiovtFieldGroupItem)
		return custompiovtfieldgroupitem, nil
	} else {
		custompiovtfieldgroupitem.ptr = nil
		err := errors.New(C.GoString(CGoReturnPtr.error_message))
		return custompiovtfieldgroupitem, err
	}	
}

// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *CustomPiovtFieldGroupItem) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("CustomPiovtFieldGroupItem_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}



func DeleteCustomPiovtFieldGroupItem(custompiovtfieldgroupitem *CustomPiovtFieldGroupItem){
	println("Delete custompiovtfieldgroupitem")
	if custompiovtfieldgroupitem == nil || custompiovtfieldgroupitem.ptr == nil {
		return
	}
	runtime.SetFinalizer(custompiovtfieldgroupitem, nil)
	C.Delete_CObject(C.CString("Delete_CustomPiovtFieldGroupItem"),custompiovtfieldgroupitem.ptr)
	custompiovtfieldgroupitem.ptr = nil
}

// Class DiscreteGroupItem 

// Represents an item of custom grouped field.
type DiscreteGroupItem struct {
	ptr unsafe.Pointer
}

// The constructor of custom group item of pivot field.
// Parameters:
//   name - string 
//   itemIndexes - []int32_t 
func NewDiscreteGroupItem_String_int32Array(name string, itemindexes []int32) ( *DiscreteGroupItem, error) {
	discretegroupitem := &DiscreteGroupItem{}
	CGoReturnPtr := C.CellsGoFunctoinZZNQ(C.CString("New_DiscreteGroupItem_String_int32_tArray"),C.CString(name), unsafe.Pointer(&itemindexes[0]), C.int( len(itemindexes)))
	if CGoReturnPtr.error_no == 0 {
		discretegroupitem.ptr = CGoReturnPtr.return_value
		runtime.SetFinalizer(discretegroupitem, DeleteDiscreteGroupItem)
		return discretegroupitem, nil
	} else {
		discretegroupitem.ptr = nil
		err := errors.New(C.GoString(CGoReturnPtr.error_message))
		return discretegroupitem, err
	}	
}
// The constructor of custom group item of pivot field.
// Parameters:
//   name - string 
//   items - []U16String 
func NewDiscreteGroupItem_String_stringArray(name string, items []string) ( *DiscreteGroupItem, error) {
	discretegroupitem := &DiscreteGroupItem{}
	vector_items := make([]*C.char, len(items))
	for i, str := range items {
	cStr := C.CString(str)
	defer C.free(unsafe.Pointer(cStr))
	vector_items[i] = cStr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZNQ(C.CString("New_DiscreteGroupItem_String_U16StringArray"),C.CString(name), unsafe.Pointer(&vector_items[0]), C.int( len(items)))
	if CGoReturnPtr.error_no == 0 {
		discretegroupitem.ptr = CGoReturnPtr.return_value
		runtime.SetFinalizer(discretegroupitem, DeleteDiscreteGroupItem)
		return discretegroupitem, nil
	} else {
		discretegroupitem.ptr = nil
		err := errors.New(C.GoString(CGoReturnPtr.error_message))
		return discretegroupitem, err
	}	
}

// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *DiscreteGroupItem) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("DiscreteGroupItem_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}



func DeleteDiscreteGroupItem(discretegroupitem *DiscreteGroupItem){
	println("Delete discretegroupitem")
	if discretegroupitem == nil || discretegroupitem.ptr == nil {
		return
	}
	runtime.SetFinalizer(discretegroupitem, nil)
	C.Delete_CObject(C.CString("Delete_DiscreteGroupItem"),discretegroupitem.ptr)
	discretegroupitem.ptr = nil
}

// Class PivotArea 

// Presents the selected area of the pivot table.
type PivotArea struct {
	ptr unsafe.Pointer
}

// Presents the selected area of the PivotTable.
// Parameters:
//   table - PivotTable 
func NewPivotArea(table *PivotTable) ( *PivotArea, error) {
	pivotarea := &PivotArea{}
	var table_ptr unsafe.Pointer = nil
	if table != nil {
	  table_ptr =table.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("New_PivotArea"),table_ptr)
	if CGoReturnPtr.error_no == 0 {
		pivotarea.ptr = CGoReturnPtr.return_value
		runtime.SetFinalizer(pivotarea, DeletePivotArea)
		return pivotarea, nil
	} else {
		pivotarea.ptr = nil
		err := errors.New(C.GoString(CGoReturnPtr.error_message))
		return pivotarea, err
	}	
}

// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotArea) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotArea_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets all filters for this PivotArea.
// Returns:
//   PivotAreaFilterCollection  
func (instance *PivotArea) GetFilters()  (*PivotAreaFilterCollection,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotArea_GetFilters"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotAreaFilterCollection{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotAreaFilterCollection) 

	return result, nil 
}
// Select the area with filters.
// Parameters:
//   axisType - int32 
//   fieldPosition - int32 
//   selectionType - int32 
// Returns:
//   void  
func (instance *PivotArea) Select(axistype PivotFieldType, fieldposition int32, selectiontype PivotTableSelectionType)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZNR(C.CString("PivotArea_Select"), instance.ptr, C.int( int32(axistype)), C.int(fieldposition), C.int( int32(selectiontype)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Select a field in the region as an area.
// Parameters:
//   axisType - int32 
//   fieldName - string 
// Returns:
//   void  
func (instance *PivotArea) SelectField_PivotFieldType_String(axistype PivotFieldType, fieldname string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZIS(C.CString("PivotArea_SelectField_PivotFieldType_String"), instance.ptr, C.int( int32(axistype)), C.CString(fieldname))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Select a field in the region as an area.
// Parameters:
//   axisType - int32 
//   field - PivotField 
// Returns:
//   void  
func (instance *PivotArea) SelectField_PivotFieldType_PivotField(axistype PivotFieldType, field *PivotField)  error {
	
	var field_ptr unsafe.Pointer = nil
	if field != nil {
	  field_ptr =field.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZEX(C.CString("PivotArea_SelectField_PivotFieldType_PivotField"), instance.ptr, C.int( int32(axistype)), field_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether only the data values (in the data area of the view) for an item
// selection are selected and does not include the item labels.
// Returns:
//   bool  
func (instance *PivotArea) GetOnlyData()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotArea_GetOnlyData"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether only the data values (in the data area of the view) for an item
// selection are selected and does not include the item labels.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotArea) SetOnlyData(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotArea_SetOnlyData"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether only the data labels for an item selection are selected.
// Returns:
//   bool  
func (instance *PivotArea) GetOnlyLabel()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotArea_GetOnlyLabel"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether only the data labels for an item selection are selected.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotArea) SetOnlyLabel(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotArea_SetOnlyLabel"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether the row grand total is included.
// Returns:
//   bool  
func (instance *PivotArea) IsRowGrandIncluded()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotArea_IsRowGrandIncluded"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether the row grand total is included.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotArea) SetIsRowGrandIncluded(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotArea_SetIsRowGrandIncluded"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether the column grand total is included.
// Returns:
//   bool  
func (instance *PivotArea) IsColumnGrandIncluded()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotArea_IsColumnGrandIncluded"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether the column grand total is included.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotArea) SetIsColumnGrandIncluded(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotArea_SetIsColumnGrandIncluded"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets and sets the region of the PivotTable to which this rule applies.
// Returns:
//   int32  
func (instance *PivotArea) GetAxisType()  (PivotFieldType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotArea_GetAxisType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotFieldType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Gets and sets the region of the PivotTable to which this rule applies.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotArea) SetAxisType(value PivotFieldType)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZK(C.CString("PivotArea_SetAxisType"), instance.ptr, C.int( int32(value)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets and sets the type of selection rule.
// Returns:
//   int32  
func (instance *PivotArea) GetRuleType()  (PivotAreaType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotArea_GetRuleType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotAreaType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Gets and sets the type of selection rule.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotArea) SetRuleType(value PivotAreaType)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZK(C.CString("PivotArea_SetRuleType"), instance.ptr, C.int( int32(value)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether the rule refers to an area that is in outline mode.
// Returns:
//   bool  
func (instance *PivotArea) IsOutline()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotArea_IsOutline"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether the rule refers to an area that is in outline mode.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotArea) SetIsOutline(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotArea_SetIsOutline"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets cell areas of this pivot area.
// Returns:
//   []CellArea  
func (instance *PivotArea) GetCellAreas()  ([]CellArea,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZX(C.CString("PivotArea_GetCellAreas"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result:= make([]CellArea, CGoReturnPtr.column_length)
	for i := 0; i < int(CGoReturnPtr.column_length); i++ {
	   offset := uintptr(C.size_t(i)) * uintptr(CGoReturnPtr.size)
	   goObject := &CellArea{}
	   goObject.ptr =unsafe.Pointer(uintptr( unsafe.Pointer(CGoReturnPtr.return_value)) + offset)
	   result[i] = *goObject
	}
	 

	return result, nil 
}



func DeletePivotArea(pivotarea *PivotArea){
	println("Delete pivotarea")
	if pivotarea == nil || pivotarea.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotarea, nil)
	C.Delete_CObject(C.CString("Delete_PivotArea"),pivotarea.ptr)
	pivotarea.ptr = nil
}

// Class PivotAreaCollection 

// Represents a list of pivot area.
type PivotAreaCollection struct {
	ptr unsafe.Pointer
}


// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotAreaCollection) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotAreaCollection_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Adds pivot area into this collection.
// Parameters:
//   pivotArea - PivotArea 
// Returns:
//   int32  
func (instance *PivotAreaCollection) AddPivotArea(pivotarea *PivotArea)  (int32,  error)  {
	
	var pivotarea_ptr unsafe.Pointer = nil
	if pivotarea != nil {
	  pivotarea_ptr =pivotarea.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZFN(C.CString("PivotAreaCollection_AddPivotArea"), instance.ptr, pivotarea_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Remove one pivot conditional formatted area setting.
// Parameters:
//   index - int32 
// Returns:
//   void  
func (instance *PivotAreaCollection) RemoveAt(index int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZD(C.CString("PivotAreaCollection_RemoveAt"), instance.ptr, C.int(index))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets a <see cref="PivotArea"/> object;
// Parameters:
//   index - int32 
// Returns:
//   PivotArea  
func (instance *PivotAreaCollection) Get(index int32)  (*PivotArea,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAG(C.CString("PivotAreaCollection_Get"), instance.ptr, C.int(index))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotArea{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotArea) 

	return result, nil 
}
// Adds an area based on pivot table view.
// Parameters:
//   cellArea - CellArea 
// Returns:
//   void  
func (instance *PivotAreaCollection) Add(cellarea *CellArea)  error {
	
	var cellarea_ptr unsafe.Pointer = nil
	if cellarea != nil {
	  cellarea_ptr =cellarea.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZZH(C.CString("PivotAreaCollection_Add"), instance.ptr, cellarea_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the number of elements contained in the instance.
// Returns:
//   int32  
func (instance *PivotAreaCollection) GetCount()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotAreaCollection_GetCount"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}



func DeletePivotAreaCollection(pivotareacollection *PivotAreaCollection){
	println("Delete pivotareacollection")
	if pivotareacollection == nil || pivotareacollection.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotareacollection, nil)
	C.Delete_CObject(C.CString("Delete_PivotAreaCollection"),pivotareacollection.ptr)
	pivotareacollection.ptr = nil
}

// Class PivotAreaFilter 

// Represents the filter of <see cref="PivotArea"/> for <see cref="PivotTable"/>.
type PivotAreaFilter struct {
	ptr unsafe.Pointer
}

// Default constructor.
func NewPivotAreaFilter() ( *PivotAreaFilter, error) {
	pivotareafilter := &PivotAreaFilter{}
	CGoReturnPtr := C.CellsGoFunctoinZZAA(C.CString("New_PivotAreaFilter"),)
	if CGoReturnPtr.error_no == 0 {
		pivotareafilter.ptr = CGoReturnPtr.return_value
		runtime.SetFinalizer(pivotareafilter, DeletePivotAreaFilter)
		return pivotareafilter, nil
	} else {
		pivotareafilter.ptr = nil
		err := errors.New(C.GoString(CGoReturnPtr.error_message))
		return pivotareafilter, err
	}	
}

// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotAreaFilter) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotAreaFilter_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets which subtotal is set for this filter.
// Parameters:
//   subtotalType - int32 
// Returns:
//   bool  
func (instance *PivotAreaFilter) IsSubtotalSet(subtotaltype PivotFieldSubtotalType)  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZFL(C.CString("PivotAreaFilter_IsSubtotalSet"), instance.ptr, C.int( int32(subtotaltype)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Subtotal for the filter.
// Parameters:
//   subtotalType - int32 
//   shown - bool 
// Returns:
//   void  
func (instance *PivotAreaFilter) SetSubtotals(subtotaltype PivotFieldSubtotalType, shown bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZFM(C.CString("PivotAreaFilter_SetSubtotals"), instance.ptr, C.int( int32(subtotaltype)), C.bool(shown))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the index of the field in the source fields which this filter refers to.
// A value of -2 indicates the values field.
// Returns:
//   int32  
func (instance *PivotAreaFilter) GetFieldIndex()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotAreaFilter_GetFieldIndex"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether this field has selection.
// Only works when the PivotTable is in Outline view.
// Returns:
//   bool  
func (instance *PivotAreaFilter) GetSelected()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotAreaFilter_GetSelected"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether this field has selection.
// Only works when the PivotTable is in Outline view.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotAreaFilter) SetSelected(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotAreaFilter_SetSelected"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}



func DeletePivotAreaFilter(pivotareafilter *PivotAreaFilter){
	println("Delete pivotareafilter")
	if pivotareafilter == nil || pivotareafilter.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotareafilter, nil)
	C.Delete_CObject(C.CString("Delete_PivotAreaFilter"),pivotareafilter.ptr)
	pivotareafilter.ptr = nil
}

// Class PivotAreaFilterCollection 

// Represents the list of filters for <see cref="PivotArea"/>
type PivotAreaFilterCollection struct {
	ptr unsafe.Pointer
}

// Default constructor.
func NewPivotAreaFilterCollection() ( *PivotAreaFilterCollection, error) {
	pivotareafiltercollection := &PivotAreaFilterCollection{}
	CGoReturnPtr := C.CellsGoFunctoinZZAA(C.CString("New_PivotAreaFilterCollection"),)
	if CGoReturnPtr.error_no == 0 {
		pivotareafiltercollection.ptr = CGoReturnPtr.return_value
		runtime.SetFinalizer(pivotareafiltercollection, DeletePivotAreaFilterCollection)
		return pivotareafiltercollection, nil
	} else {
		pivotareafiltercollection.ptr = nil
		err := errors.New(C.GoString(CGoReturnPtr.error_message))
		return pivotareafiltercollection, err
	}	
}

// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotAreaFilterCollection) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotAreaFilterCollection_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets filter from the list by the index.
// Parameters:
//   index - int32 
// Returns:
//   PivotAreaFilter  
func (instance *PivotAreaFilterCollection) Get(index int32)  (*PivotAreaFilter,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAG(C.CString("PivotAreaFilterCollection_Get"), instance.ptr, C.int(index))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotAreaFilter{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotAreaFilter) 

	return result, nil 
}
// Gets the number of elements contained in the instance.
// Returns:
//   int32  
func (instance *PivotAreaFilterCollection) GetCount()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotAreaFilterCollection_GetCount"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}



func DeletePivotAreaFilterCollection(pivotareafiltercollection *PivotAreaFilterCollection){
	println("Delete pivotareafiltercollection")
	if pivotareafiltercollection == nil || pivotareafiltercollection.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotareafiltercollection, nil)
	C.Delete_CObject(C.CString("Delete_PivotAreaFilterCollection"),pivotareafiltercollection.ptr)
	pivotareafiltercollection.ptr = nil
}

// Class PivotCache 

// Represents the memory cache for some PivotTable reports.
type PivotCache struct {
	ptr unsafe.Pointer
}


// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotCache) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotCache_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets or sets a value indicating whether the PivotTable refreshes automatically.
// Returns:
//   bool  
func (instance *PivotCache) GetAutoRefresh()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotCache_GetAutoRefresh"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets or sets a value indicating whether the PivotTable refreshes automatically.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotCache) SetAutoRefresh(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotCache_SetAutoRefresh"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets or sets a value indicating whether to clear all existing records from the pivot cache before refresh.
// Returns:
//   bool  
func (instance *PivotCache) GetDataSourceClean()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotCache_GetDataSourceClean"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets or sets a value indicating whether to clear all existing records from the pivot cache before refresh.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotCache) SetDataSourceClean(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotCache_SetDataSourceClean"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets and sets the number of unused items to allow before discarding unused items.
// This value MUST be greater than -2 and less than 1048577.
// <see cref="PivotCacheMissingItemsLimitConst"/>;
// Returns:
//   int32  
func (instance *PivotCache) GetMissingItemsLimit()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotCache_GetMissingItemsLimit"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets and sets the number of unused items to allow before discarding unused items.
// This value MUST be greater than -2 and less than 1048577.
// <see cref="PivotCacheMissingItemsLimitConst"/>;
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotCache) SetMissingItemsLimit(value int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZD(C.CString("PivotCache_SetMissingItemsLimit"), instance.ptr, C.int(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Refreshes data from the data source and calculates data for the view of all pivottables which data source is this pivot cache.
// Parameters:
//   option - PivotTableRefreshOption 
// Returns:
//   int32  
func (instance *PivotCache) Refresh_PivotTableRefreshOption(option *PivotTableRefreshOption)  (PivotRefreshState,  error)  {
	
	var option_ptr unsafe.Pointer = nil
	if option != nil {
	  option_ptr =option.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZNS(C.CString("PivotCache_Refresh_PivotTableRefreshOption"), instance.ptr, option_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotRefreshState(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Refreshes data from the data source and calculates data for the view of all pivottables which data source is this pivot cache.
// Returns:
//   int32  
func (instance *PivotCache) Refresh()  (PivotRefreshState,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotCache_Refresh"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotRefreshState(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Gets all pivot tables with this pivot cache.
// Returns:
//   []PivotTable  
func (instance *PivotCache) GetPivotTables()  ([]PivotTable,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZX(C.CString("PivotCache_GetPivotTables"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result:= make([]PivotTable, CGoReturnPtr.column_length)
	for i := 0; i < int(CGoReturnPtr.column_length); i++ {
	   offset := uintptr(C.size_t(i)) * uintptr(CGoReturnPtr.size)
	   goObject := &PivotTable{}
	   goObject.ptr =unsafe.Pointer(uintptr( unsafe.Pointer(CGoReturnPtr.return_value)) + offset)
	   result[i] = *goObject
	}
	 

	return result, nil 
}
// Release all resource.
// Returns:
//   void  
func (instance *PivotCache) Dispose()  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZE(C.CString("PivotCache_Dispose"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the <see cref="PivotTableSourceType"/>.
// Returns:
//   int32  
func (instance *PivotCache) GetSourceType()  (PivotTableSourceType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotCache_GetSourceType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotTableSourceType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}



func DeletePivotCache(pivotcache *PivotCache){
	println("Delete pivotcache")
	if pivotcache == nil || pivotcache.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotcache, nil)
	C.Delete_CObject(C.CString("Delete_PivotCache"),pivotcache.ptr)
	pivotcache.ptr = nil
}

// Class PivotCacheCollection 

// Represents the collection of memory caches from the PivotTable reports in a workbook.
type PivotCacheCollection struct {
	ptr unsafe.Pointer
}


// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotCacheCollection) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotCacheCollection_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Performs application-defined tasks associated with freeing, releasing, or
// resetting unmanaged resources.
// Returns:
//   void  
func (instance *PivotCacheCollection) Dispose()  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZE(C.CString("PivotCacheCollection_Dispose"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the pivot table cache at the specified index.
// Parameters:
//   index - int32 
// Returns:
//   PivotCache  
func (instance *PivotCacheCollection) Get(index int32)  (*PivotCache,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAG(C.CString("PivotCacheCollection_Get"), instance.ptr, C.int(index))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotCache{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotCache) 

	return result, nil 
}
// Gets the number of elements contained in the instance.
// Returns:
//   int32  
func (instance *PivotCacheCollection) GetCount()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotCacheCollection_GetCount"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}



func DeletePivotCacheCollection(pivotcachecollection *PivotCacheCollection){
	println("Delete pivotcachecollection")
	if pivotcachecollection == nil || pivotcachecollection.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotcachecollection, nil)
	C.Delete_CObject(C.CString("Delete_PivotCacheCollection"),pivotcachecollection.ptr)
	pivotcachecollection.ptr = nil
}

// Class PivotCacheMissingItemsLimitConst 

// Constants for PivotCache missingItemsLimit (citmGhostMax)
// 4-byte signed integer threshold for unused cache item eviction
type PivotCacheMissingItemsLimitConst struct {
	ptr unsafe.Pointer
}

// Default constructor.
func NewPivotCacheMissingItemsLimitConst() ( *PivotCacheMissingItemsLimitConst, error) {
	pivotcachemissingitemslimitconst := &PivotCacheMissingItemsLimitConst{}
	CGoReturnPtr := C.CellsGoFunctoinZZAA(C.CString("New_PivotCacheMissingItemsLimitConst"),)
	if CGoReturnPtr.error_no == 0 {
		pivotcachemissingitemslimitconst.ptr = CGoReturnPtr.return_value
		runtime.SetFinalizer(pivotcachemissingitemslimitconst, DeletePivotCacheMissingItemsLimitConst)
		return pivotcachemissingitemslimitconst, nil
	} else {
		pivotcachemissingitemslimitconst.ptr = nil
		err := errors.New(C.GoString(CGoReturnPtr.error_message))
		return pivotcachemissingitemslimitconst, err
	}	
}

// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotCacheMissingItemsLimitConst) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotCacheMissingItemsLimitConst_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}



func DeletePivotCacheMissingItemsLimitConst(pivotcachemissingitemslimitconst *PivotCacheMissingItemsLimitConst){
	println("Delete pivotcachemissingitemslimitconst")
	if pivotcachemissingitemslimitconst == nil || pivotcachemissingitemslimitconst.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotcachemissingitemslimitconst, nil)
	C.Delete_CObject(C.CString("Delete_PivotCacheMissingItemsLimitConst"),pivotcachemissingitemslimitconst.ptr)
	pivotcachemissingitemslimitconst.ptr = nil
}

// Class PivotConditionalFormat 

// Represents the conditional format of pivot table.
type PivotConditionalFormat struct {
	ptr unsafe.Pointer
}


// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotConditionalFormat) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotConditionalFormat_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets all cell areas where this conditional format applies to.
// Returns:
//   []CellArea  
func (instance *PivotConditionalFormat) GetCellAreas()  ([]CellArea,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZX(C.CString("PivotConditionalFormat_GetCellAreas"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result:= make([]CellArea, CGoReturnPtr.column_length)
	for i := 0; i < int(CGoReturnPtr.column_length); i++ {
	   offset := uintptr(C.size_t(i)) * uintptr(CGoReturnPtr.size)
	   goObject := &CellArea{}
	   goObject.ptr =unsafe.Pointer(uintptr( unsafe.Pointer(CGoReturnPtr.return_value)) + offset)
	   result[i] = *goObject
	}
	 

	return result, nil 
}
// Gets all pivot areas.
// Returns:
//   PivotAreaCollection  
func (instance *PivotConditionalFormat) GetPivotAreas()  (*PivotAreaCollection,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotConditionalFormat_GetPivotAreas"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotAreaCollection{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotAreaCollection) 

	return result, nil 
}
// Adds an area based on pivot table view.
// Parameters:
//   ca - CellArea 
// Returns:
//   void  
func (instance *PivotConditionalFormat) AddCellArea(ca *CellArea)  error {
	
	var ca_ptr unsafe.Pointer = nil
	if ca != nil {
	  ca_ptr =ca.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZZH(C.CString("PivotConditionalFormat_AddCellArea"), instance.ptr, ca_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Applies the conditional format to range which must in data region.
// Parameters:
//   row - int32 
//   column - int32 
//   scope - int32 
// Returns:
//   void  
func (instance *PivotConditionalFormat) ApplyTo(row int32, column int32, scope PivotConditionFormatScopeType)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZNT(C.CString("PivotConditionalFormat_ApplyTo"), instance.ptr, C.int(row), C.int(column), C.int( int32(scope)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Adds an area of pivot field.
// Parameters:
//   axisType - int32 
//   fieldName - string 
// Returns:
//   void  
func (instance *PivotConditionalFormat) AddFieldArea_PivotFieldType_String(axistype PivotFieldType, fieldname string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZIS(C.CString("PivotConditionalFormat_AddFieldArea_PivotFieldType_String"), instance.ptr, C.int( int32(axistype)), C.CString(fieldname))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Adds an area of pivot field.
// Parameters:
//   axisType - int32 
//   field - PivotField 
// Returns:
//   void  
func (instance *PivotConditionalFormat) AddFieldArea_PivotFieldType_PivotField(axistype PivotFieldType, field *PivotField)  error {
	
	var field_ptr unsafe.Pointer = nil
	if field != nil {
	  field_ptr =field.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZEX(C.CString("PivotConditionalFormat_AddFieldArea_PivotFieldType_PivotField"), instance.ptr, C.int( int32(axistype)), field_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Get conditions for the pivot table conditional format .
// Returns:
//   FormatConditionCollection  
func (instance *PivotConditionalFormat) GetFormatConditions()  (*FormatConditionCollection,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotConditionalFormat_GetFormatConditions"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &FormatConditionCollection{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeleteFormatConditionCollection) 

	return result, nil 
}
// Get and set scope type for the pivot table conditional format .
// Returns:
//   int32  
func (instance *PivotConditionalFormat) GetScopeType()  (PivotConditionFormatScopeType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotConditionalFormat_GetScopeType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotConditionFormatScopeType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Get and set scope type for the pivot table conditional format .
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotConditionalFormat) SetScopeType(value PivotConditionFormatScopeType)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZK(C.CString("PivotConditionalFormat_SetScopeType"), instance.ptr, C.int( int32(value)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Get and set rule type for the pivot table condition format .
// Returns:
//   int32  
func (instance *PivotConditionalFormat) GetRuleType()  (PivotConditionFormatRuleType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotConditionalFormat_GetRuleType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotConditionFormatRuleType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Get and set rule type for the pivot table condition format .
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotConditionalFormat) SetRuleType(value PivotConditionFormatRuleType)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZK(C.CString("PivotConditionalFormat_SetRuleType"), instance.ptr, C.int( int32(value)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}



func DeletePivotConditionalFormat(pivotconditionalformat *PivotConditionalFormat){
	println("Delete pivotconditionalformat")
	if pivotconditionalformat == nil || pivotconditionalformat.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotconditionalformat, nil)
	C.Delete_CObject(C.CString("Delete_PivotConditionalFormat"),pivotconditionalformat.ptr)
	pivotconditionalformat.ptr = nil
}

// Class PivotConditionalFormatCollection 

// Represents all conditional formats of pivot table.
type PivotConditionalFormatCollection struct {
	ptr unsafe.Pointer
}


// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotConditionalFormatCollection) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotConditionalFormatCollection_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Adds a pivot FormatCondition to the collection.
// Returns:
//   int32  
func (instance *PivotConditionalFormatCollection) Add()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotConditionalFormatCollection_Add"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Applies the conditional format to range which must in data region.
// Parameters:
//   row - int32 
//   column - int32 
//   scope - int32 
// Returns:
//   PivotConditionalFormat  
func (instance *PivotConditionalFormatCollection) Add_Int_Int_PivotConditionFormatScopeType(row int32, column int32, scope PivotConditionFormatScopeType)  (*PivotConditionalFormat,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZDQ(C.CString("PivotConditionalFormatCollection_Add_Integer_Integer_PivotConditionFormatScopeType"), instance.ptr, C.int(row), C.int(column), C.int( int32(scope)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotConditionalFormat{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotConditionalFormat) 

	return result, nil 
}
// Gets the pivot FormatCondition object at the specific index.
// Parameters:
//   index - int32 
// Returns:
//   PivotConditionalFormat  
func (instance *PivotConditionalFormatCollection) Get(index int32)  (*PivotConditionalFormat,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAG(C.CString("PivotConditionalFormatCollection_Get"), instance.ptr, C.int(index))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotConditionalFormat{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotConditionalFormat) 

	return result, nil 
}
// Gets the number of elements contained in the instance.
// Returns:
//   int32  
func (instance *PivotConditionalFormatCollection) GetCount()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotConditionalFormatCollection_GetCount"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}



func DeletePivotConditionalFormatCollection(pivotconditionalformatcollection *PivotConditionalFormatCollection){
	println("Delete pivotconditionalformatcollection")
	if pivotconditionalformatcollection == nil || pivotconditionalformatcollection.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotconditionalformatcollection, nil)
	C.Delete_CObject(C.CString("Delete_PivotConditionalFormatCollection"),pivotconditionalformatcollection.ptr)
	pivotconditionalformatcollection.ptr = nil
}

// Class PivotDateTimeRangeGroupSettings 

// Represents the field grouped by date time range.
type PivotDateTimeRangeGroupSettings struct {
	ptr unsafe.Pointer
}

// Constructs from a parent object.
// Parameters:
//   src - PivotFieldGroupSettings 
func NewPivotDateTimeRangeGroupSettings(src *PivotFieldGroupSettings) ( *PivotDateTimeRangeGroupSettings, error) {
	pivotdatetimerangegroupsettings := &PivotDateTimeRangeGroupSettings{}
	var src_ptr unsafe.Pointer = nil
	if src != nil {
	  src_ptr =src.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("New_PivotDateTimeRangeGroupSettings"),src_ptr)
	if CGoReturnPtr.error_no == 0 {
		pivotdatetimerangegroupsettings.ptr = CGoReturnPtr.return_value
		runtime.SetFinalizer(pivotdatetimerangegroupsettings, DeletePivotDateTimeRangeGroupSettings)
		return pivotdatetimerangegroupsettings, nil
	} else {
		pivotdatetimerangegroupsettings.ptr = nil
		err := errors.New(C.GoString(CGoReturnPtr.error_message))
		return pivotdatetimerangegroupsettings, err
	}	
}

// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotDateTimeRangeGroupSettings) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotDateTimeRangeGroupSettings_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the data time group type.
// Returns:
//   int32  
func (instance *PivotDateTimeRangeGroupSettings) GetType()  (PivotFieldGroupType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotDateTimeRangeGroupSettings_GetType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotFieldGroupType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Gets the start date time of the group.
// Returns:
//   Date  
func (instance *PivotDateTimeRangeGroupSettings) GetStart()  (time.Time,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAD(C.CString("PivotDateTimeRangeGroupSettings_GetStart"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  time.Unix(0, 0), err
	}
	result := time.Date(int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_year"), CGoReturnPtr.return_value).return_value ),time.Month(int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_month"), CGoReturnPtr.return_value).return_value )),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_day"), CGoReturnPtr.return_value).return_value ),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_hour"), CGoReturnPtr.return_value).return_value ),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_minute"), CGoReturnPtr.return_value).return_value ),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_second"), CGoReturnPtr.return_value).return_value ), 0, time.UTC) 

	return result, nil 
}
// Gets the end date time of the group.
// Returns:
//   Date  
func (instance *PivotDateTimeRangeGroupSettings) GetEnd()  (time.Time,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAD(C.CString("PivotDateTimeRangeGroupSettings_GetEnd"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  time.Unix(0, 0), err
	}
	result := time.Date(int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_year"), CGoReturnPtr.return_value).return_value ),time.Month(int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_month"), CGoReturnPtr.return_value).return_value )),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_day"), CGoReturnPtr.return_value).return_value ),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_hour"), CGoReturnPtr.return_value).return_value ),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_minute"), CGoReturnPtr.return_value).return_value ),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_second"), CGoReturnPtr.return_value).return_value ), 0, time.UTC) 

	return result, nil 
}
// Gets the internal of the group.
// Returns:
//   float64  
func (instance *PivotDateTimeRangeGroupSettings) GetInterval()  (float64,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAB(C.CString("PivotDateTimeRangeGroupSettings_GetInterval"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := float64(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the types of grouping by date time.
// Returns:
//   []PivotGroupByType  
func (instance *PivotDateTimeRangeGroupSettings) GetGroupByTypes()  ([]PivotGroupByType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZX(C.CString("PivotDateTimeRangeGroupSettings_GetGroupByTypes"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result:= make([]PivotGroupByType, CGoReturnPtr.column_length)
	for i := 0; i < int(CGoReturnPtr.column_length); i++ {
	   offset := uintptr(C.size_t(i)) * uintptr(CGoReturnPtr.size)
	   goObject, _ := Int32ToPivotGroupByType(int32(*(*C.int)(unsafe.Pointer(uintptr( unsafe.Pointer(CGoReturnPtr.return_value)) + offset))))
	   result[i] = goObject
	}
	 

	return result, nil 
}
// Check whether the field is grouped by the type.
// Parameters:
//   type - int32 
// Returns:
//   bool  
func (instance *PivotDateTimeRangeGroupSettings) IsGroupedBy(type_ PivotGroupByType)  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZFL(C.CString("PivotDateTimeRangeGroupSettings_IsGroupedBy"), instance.ptr, C.int( int32(type_)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}


func (instance *PivotDateTimeRangeGroupSettings) ToPivotFieldGroupSettings() *PivotFieldGroupSettings {
	parentClass := &PivotFieldGroupSettings{}
	parentClass.ptr = instance.ptr
	return parentClass
}

func DeletePivotDateTimeRangeGroupSettings(pivotdatetimerangegroupsettings *PivotDateTimeRangeGroupSettings){
	println("Delete pivotdatetimerangegroupsettings")
	if pivotdatetimerangegroupsettings == nil || pivotdatetimerangegroupsettings.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotdatetimerangegroupsettings, nil)
	C.Delete_CObject(C.CString("Delete_PivotDateTimeRangeGroupSettings"),pivotdatetimerangegroupsettings.ptr)
	pivotdatetimerangegroupsettings.ptr = nil
}

// Class PivotDiscreteGroupSettings 

// Rrepsents the discrete group of pivot field
type PivotDiscreteGroupSettings struct {
	ptr unsafe.Pointer
}

// Constructs from a parent object.
// Parameters:
//   src - PivotFieldGroupSettings 
func NewPivotDiscreteGroupSettings(src *PivotFieldGroupSettings) ( *PivotDiscreteGroupSettings, error) {
	pivotdiscretegroupsettings := &PivotDiscreteGroupSettings{}
	var src_ptr unsafe.Pointer = nil
	if src != nil {
	  src_ptr =src.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("New_PivotDiscreteGroupSettings"),src_ptr)
	if CGoReturnPtr.error_no == 0 {
		pivotdiscretegroupsettings.ptr = CGoReturnPtr.return_value
		runtime.SetFinalizer(pivotdiscretegroupsettings, DeletePivotDiscreteGroupSettings)
		return pivotdiscretegroupsettings, nil
	} else {
		pivotdiscretegroupsettings.ptr = nil
		err := errors.New(C.GoString(CGoReturnPtr.error_message))
		return pivotdiscretegroupsettings, err
	}	
}

// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotDiscreteGroupSettings) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotDiscreteGroupSettings_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the group type.
// Returns:
//   int32  
func (instance *PivotDiscreteGroupSettings) GetType()  (PivotFieldGroupType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotDiscreteGroupSettings_GetType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotFieldGroupType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Gets the discrete items.
// Returns:
//   []DiscreteGroupItem  
func (instance *PivotDiscreteGroupSettings) GetDiscreteItems()  ([]DiscreteGroupItem,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZX(C.CString("PivotDiscreteGroupSettings_GetDiscreteItems"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result:= make([]DiscreteGroupItem, CGoReturnPtr.column_length)
	for i := 0; i < int(CGoReturnPtr.column_length); i++ {
	   offset := uintptr(C.size_t(i)) * uintptr(CGoReturnPtr.size)
	   goObject := &DiscreteGroupItem{}
	   goObject.ptr =unsafe.Pointer(uintptr( unsafe.Pointer(CGoReturnPtr.return_value)) + offset)
	   result[i] = *goObject
	}
	 

	return result, nil 
}


func (instance *PivotDiscreteGroupSettings) ToPivotFieldGroupSettings() *PivotFieldGroupSettings {
	parentClass := &PivotFieldGroupSettings{}
	parentClass.ptr = instance.ptr
	return parentClass
}

func DeletePivotDiscreteGroupSettings(pivotdiscretegroupsettings *PivotDiscreteGroupSettings){
	println("Delete pivotdiscretegroupsettings")
	if pivotdiscretegroupsettings == nil || pivotdiscretegroupsettings.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotdiscretegroupsettings, nil)
	C.Delete_CObject(C.CString("Delete_PivotDiscreteGroupSettings"),pivotdiscretegroupsettings.ptr)
	pivotdiscretegroupsettings.ptr = nil
}

// Class PivotField 

// Represents a field in a PivotTable report.
type PivotField struct {
	ptr unsafe.Pointer
}


// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotField) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotField_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Performs application-defined tasks associated with freeing, releasing, or
// resetting unmanaged resources.
// Returns:
//   void  
func (instance *PivotField) Dispose()  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZE(C.CString("PivotField_Dispose"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the pivot items of the pivot field
// Returns:
//   PivotItemCollection  
func (instance *PivotField) GetPivotItems()  (*PivotItemCollection,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotField_GetPivotItems"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotItemCollection{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotItemCollection) 

	return result, nil 
}
// Gets the max value of this field.
// Returns:
//   CellValue  
func (instance *PivotField) GetMaxValue()  (*CellValue,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotField_GetMaxValue"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &CellValue{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeleteCellValue) 

	return result, nil 
}
// Gets the max value of this field.
// Returns:
//   CellValue  
func (instance *PivotField) GetMinValue()  (*CellValue,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotField_GetMinValue"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &CellValue{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeleteCellValue) 

	return result, nil 
}
// Gets the group settings of the pivot field.
// Returns:
//   PivotFieldGroupSettings  
func (instance *PivotField) GetGroupSettings()  (*PivotFieldGroupSettings,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotField_GetGroupSettings"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotFieldGroupSettings{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotFieldGroupSettings) 

	return result, nil 
}
// Automatically group the field.
// Returns:
//   bool  
func (instance *PivotField) Group()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotField_Group"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Groups the pivot field with options.
// Parameters:
//   options - PivotFieldGroupOptions 
// Returns:
//   bool  
func (instance *PivotField) Group_PivotFieldGroupOptions(options *PivotFieldGroupOptions)  (bool,  error)  {
	
	var options_ptr unsafe.Pointer = nil
	if options != nil {
	  options_ptr =options.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZAK(C.CString("PivotField_Group_PivotFieldGroupOptions"), instance.ptr, options_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Ungroup the pivot field.
// Returns:
//   void  
func (instance *PivotField) Ungroup()  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZE(C.CString("PivotField_Ungroup"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the pivot filter of the pivot field by type
// Parameters:
//   type - int32 
// Returns:
//   PivotFilter  
func (instance *PivotField) GetPivotFilterByType(type_ PivotFilterType)  (*PivotFilter,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAF(C.CString("PivotField_GetPivotFilterByType"), instance.ptr, C.int( int32(type_)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotFilter{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotFilter) 

	return result, nil 
}
// Gets all pivot filters applied for this pivot field.
// Returns:
//   []PivotFilter  
func (instance *PivotField) GetFilters()  ([]PivotFilter,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZX(C.CString("PivotField_GetFilters"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result:= make([]PivotFilter, CGoReturnPtr.column_length)
	for i := 0; i < int(CGoReturnPtr.column_length); i++ {
	   offset := uintptr(C.size_t(i)) * uintptr(CGoReturnPtr.size)
	   goObject := &PivotFilter{}
	   goObject.ptr =unsafe.Pointer(uintptr( unsafe.Pointer(CGoReturnPtr.return_value)) + offset)
	   result[i] = *goObject
	}
	 

	return result, nil 
}
// Clears filter setting on this pivot field.
// Returns:
//   void  
func (instance *PivotField) ClearFilter()  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZE(C.CString("PivotField_ClearFilter"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Filters by values of data pivot field.
// Parameters:
//   valueFieldIndex - int32 
//   type - int32 
//   isTop - bool 
//   itemCount - int32 
// Returns:
//   PivotFilter  
func (instance *PivotField) FilterTop10(valuefieldindex int32, type_ PivotFilterType, istop bool, itemcount int32)  (*PivotFilter,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZNU(C.CString("PivotField_FilterTop10"), instance.ptr, C.int(valuefieldindex), C.int( int32(type_)), C.bool(istop), C.int(itemcount))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotFilter{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotFilter) 

	return result, nil 
}
// Filters by values of data pivot field.
// Parameters:
//   valueFieldIndex - int32 
//   type - int32 
//   value1 - float64 
//   value2 - float64 
// Returns:
//   PivotFilter  
func (instance *PivotField) FilterByValue(valuefieldindex int32, type_ PivotFilterType, value1 float64, value2 float64)  (*PivotFilter,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZNV(C.CString("PivotField_FilterByValue"), instance.ptr, C.int(valuefieldindex), C.int( int32(type_)), C.double(value1), C.double(value2))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotFilter{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotFilter) 

	return result, nil 
}
// Filters by captions of row or column pivot field.
// Parameters:
//   type - int32 
//   label1 - string 
//   label2 - string 
// Returns:
//   PivotFilter  
func (instance *PivotField) FilterByLabel(type_ PivotFilterType, label1 string, label2 string)  (*PivotFilter,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZNW(C.CString("PivotField_FilterByLabel"), instance.ptr, C.int( int32(type_)), C.CString(label1), C.CString(label2))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotFilter{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotFilter) 

	return result, nil 
}
// Filters by date values of row or column pivot field.
// Parameters:
//   type - int32 
//   dateTime1 - Date 
//   dateTime2 - Date 
// Returns:
//   PivotFilter  
func (instance *PivotField) FilterByDate(type_ PivotFilterType, datetime1 time.Time, datetime2 time.Time)  (*PivotFilter,  error)  {
	
	time_datetime1 := C.Get_Date( C.int(datetime1.Year()), C.int(datetime1.Month()) , C.int(datetime1.Day()) , C.int(datetime1.Hour()) , C.int(datetime1.Minute()) , C.int(datetime1.Second())  )
	time_datetime2 := C.Get_Date( C.int(datetime2.Year()), C.int(datetime2.Month()) , C.int(datetime2.Day()) , C.int(datetime2.Hour()) , C.int(datetime2.Minute()) , C.int(datetime2.Second())  )

	CGoReturnPtr := C.CellsGoFunctoinZZNX(C.CString("PivotField_FilterByDate"), instance.ptr, C.int( int32(type_)), time_datetime1, time_datetime2)
	C.Delete_GetDate( time_datetime1)
	C.Delete_GetDate( time_datetime2)

	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotFilter{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotFilter) 

	return result, nil 
}
// Indicates whether the this pivot field is a calculated field.
// Returns:
//   bool  
func (instance *PivotField) IsCalculatedField()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotField_IsCalculatedField"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the formula of the calculated field .
// Only works for the calculated field.
// Returns:
//   string  
func (instance *PivotField) GetFormula()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotField_GetFormula"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether this field represents values field.
// Returns:
//   bool  
func (instance *PivotField) IsValuesField()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotField_IsValuesField"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Represents the index in the source pivot fields.
// Returns:
//   int32  
func (instance *PivotField) GetBaseIndex()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotField_GetBaseIndex"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Represents the index in the source pivot fields.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotField) SetBaseIndex(value int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZD(C.CString("PivotField_SetBaseIndex"), instance.ptr, C.int(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Represents the index of <see cref="PivotField"/> in the region.
// Returns:
//   int32  
func (instance *PivotField) GetPosition()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotField_GetPosition"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Specifies the region of the pivot table that this field is displayed.
// Returns:
//   int32  
func (instance *PivotField) GetRegionType()  (PivotFieldType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotField_GetRegionType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotFieldType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Represents the name of PivotField.
// Returns:
//   string  
func (instance *PivotField) GetName()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotField_GetName"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Represents the name of PivotField.
// Parameters:
//   value - string 
// Returns:
//   void  
func (instance *PivotField) SetName(value string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotField_SetName"), instance.ptr, C.CString(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Represents the display name of pivot field in the pivot table view.
// Returns:
//   string  
func (instance *PivotField) GetDisplayName()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotField_GetDisplayName"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Represents the display name of pivot field in the pivot table view.
// Parameters:
//   value - string 
// Returns:
//   void  
func (instance *PivotField) SetDisplayName(value string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotField_SetDisplayName"), instance.ptr, C.CString(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Sets how to subtotal the specified field.
// Parameters:
//   subtotalType - int32 
//   shown - bool 
// Returns:
//   void  
func (instance *PivotField) SetSubtotals_PivotFieldSubtotalType_Bool(subtotaltype PivotFieldSubtotalType, shown bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZFM(C.CString("PivotField_SetSubtotals_PivotFieldSubtotalType_Boolean"), instance.ptr, C.int( int32(subtotaltype)), C.bool(shown))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether to show specified subtotal for this pivot field.
// Parameters:
//   subtotalType - int32 
// Returns:
//   bool  
func (instance *PivotField) GetSubtotals_PivotFieldSubtotalType(subtotaltype PivotFieldSubtotalType)  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZFL(C.CString("PivotField_GetSubtotals_PivotFieldSubtotalType"), instance.ptr, C.int( int32(subtotaltype)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets or sets the subtotals of the field. Only for Row or Column pivot field.
// Returns:
//   int32  
func (instance *PivotField) GetSubtotals()  (PivotFieldSubtotalType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotField_GetSubtotals"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotFieldSubtotalType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Gets or sets the subtotals of the field. Only for Row or Column pivot field.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotField) SetSubtotals_PivotFieldSubtotalType(value PivotFieldSubtotalType)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZK(C.CString("PivotField_SetSubtotals_PivotFieldSubtotalType"), instance.ptr, C.int( int32(value)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether the specified field shows automatic subtotals. Default is true.
// Returns:
//   bool  
func (instance *PivotField) IsAutoSubtotals()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotField_IsAutoSubtotals"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether the specified field shows automatic subtotals. Default is true.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotField) SetIsAutoSubtotals(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotField_SetIsAutoSubtotals"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether the specified field can be dragged to the row region.
// The default value is true.
// Returns:
//   bool  
func (instance *PivotField) GetAllowDraggingToRow()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotField_GetAllowDraggingToRow"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether the specified field can be dragged to the row region.
// The default value is true.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotField) SetAllowDraggingToRow(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotField_SetAllowDraggingToRow"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether the specified field can be dragged to the column region.
// The default value is true.
// Returns:
//   bool  
func (instance *PivotField) GetAllowDraggingToColumn()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotField_GetAllowDraggingToColumn"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether the specified field can be dragged to the column region.
// The default value is true.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotField) SetAllowDraggingToColumn(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotField_SetAllowDraggingToColumn"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether the specified field can be dragged to the page region.
// The default value is true.
// Returns:
//   bool  
func (instance *PivotField) GetAllowDraggingToPage()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotField_GetAllowDraggingToPage"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether the specified field can be dragged to the page region.
// The default value is true.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotField) SetAllowDraggingToPage(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotField_SetAllowDraggingToPage"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether this pivot field can be removed from the PivotTable view.
// The default value is true.
// Returns:
//   bool  
func (instance *PivotField) GetAllowRemovingFromView()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotField_GetAllowRemovingFromView"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether this pivot field can be removed from the PivotTable view.
// The default value is true.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotField) SetAllowRemovingFromView(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotField_SetAllowRemovingFromView"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether the specified field can be dragged to the values region.
// The default value is true.
// Returns:
//   bool  
func (instance *PivotField) GetAllowDraggingToData()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotField_GetAllowDraggingToData"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether the specified field can be dragged to the values region.
// The default value is true.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotField) SetAllowDraggingToData(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotField_SetAllowDraggingToData"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether to repeat labels of the field in the row or column region.
// The default value is false.
// Returns:
//   bool  
func (instance *PivotField) IsRepeatItemLabels()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotField_IsRepeatItemLabels"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether to repeat labels of the field in the row or column region.
// The default value is false.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotField) SetIsRepeatItemLabels(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotField_SetIsRepeatItemLabels"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether to include new items to the field in manual filter.
// The default value is false.
// Returns:
//   bool  
func (instance *PivotField) IsIncludeNewItemsInFilter()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotField_IsIncludeNewItemsInFilter"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether to include new items to the field in manual filter.
// The default value is false.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotField) SetIsIncludeNewItemsInFilter(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotField_SetIsIncludeNewItemsInFilter"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether to insert page breaks after each item.
// The default value is false.
// Returns:
//   bool  
func (instance *PivotField) IsInsertPageBreaksBetweenItems()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotField_IsInsertPageBreaksBetweenItems"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether to insert page breaks after each item.
// The default value is false.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotField) SetIsInsertPageBreaksBetweenItems(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotField_SetIsInsertPageBreaksBetweenItems"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether to display all items in the PivotTable view,
// even if they don't contain summary data.
// The default value is false.
// Returns:
//   bool  
func (instance *PivotField) GetShowAllItems()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotField_GetShowAllItems"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether to display all items in the PivotTable view,
// even if they don't contain summary data.
// The default value is false.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotField) SetShowAllItems(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotField_SetShowAllItems"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Sorts this pivot field.
// Parameters:
//   sortType - int32 
// Returns:
//   void  
func (instance *PivotField) SortBy_SortOrder(sorttype SortOrder)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZK(C.CString("PivotField_SortBy_SortOrder"), instance.ptr, C.int( int32(sorttype)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Sorts this pivot field.
// Parameters:
//   sortType - int32 
//   fieldSortedBy - int32 
//   cellName - string 
// Returns:
//   void  
func (instance *PivotField) SortBy_SortOrder_Int_String(sorttype SortOrder, fieldsortedby int32, cellname string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZIC(C.CString("PivotField_SortBy_SortOrder_Integer_String"), instance.ptr, C.int( int32(sorttype)), C.int(fieldsortedby), C.CString(cellname))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Sorts this pivot field.
// Parameters:
//   sortType - int32 
//   fieldSortedBy - string 
//   cellName - string 
// Returns:
//   void  
func (instance *PivotField) SortBy_SortOrder_String_String(sorttype SortOrder, fieldsortedby string, cellname string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZKD(C.CString("PivotField_SortBy_SortOrder_String_String"), instance.ptr, C.int( int32(sorttype)), C.CString(fieldsortedby), C.CString(cellname))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets all settings of auto sorting
// Returns:
//   PivotFieldSortSetting  
func (instance *PivotField) GetSortSetting()  (*PivotFieldSortSetting,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotField_GetSortSetting"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotFieldSortSetting{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotFieldSortSetting) 

	return result, nil 
}
// Gets the Top 10 AutoShow settings for a pivot field.
// Returns:
//   PivotFieldTop10AutoShowSettings  
func (instance *PivotField) GetTop10AutoShowSettings()  (*PivotFieldTop10AutoShowSettings,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotField_GetTop10AutoShowSettings"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotFieldTop10AutoShowSettings{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotFieldTop10AutoShowSettings) 

	return result, nil 
}
// Configures Top10 AutoShow settings for this pivot field.
// Parameters:
//   isAutoShow - bool 
//   isTop - bool 
//   count - int32 
//   rankBy - int32 
// Returns:
//   void  
func (instance *PivotField) Top10AutoShow(isautoshow bool, istop bool, count int32, rankby int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZNY(C.CString("PivotField_Top10AutoShow"), instance.ptr, C.bool(isautoshow), C.bool(istop), C.int(count), C.int(rankby))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Represents the function used to summarize this PivotTable data field.
// Returns:
//   int32  
func (instance *PivotField) GetFunction()  (ConsolidationFunction,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotField_GetFunction"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToConsolidationFunction(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Represents the function used to summarize this PivotTable data field.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotField) SetFunction(value ConsolidationFunction)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZK(C.CString("PivotField_SetFunction"), instance.ptr, C.int( int32(value)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Sets the "Show Values As" calculation for this pivot field.
// Parameters:
//   showValuesAsType - int32 
//   baseField - int32 
//   baseItem - int32 
// Returns:
//   void  
func (instance *PivotField) ShowValuesAs_PivotShowValuesAsType_Int_Int(showvaluesastype PivotShowValuesAsType, basefield int32, baseitem int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZOA(C.CString("PivotField_ShowValuesAs_PivotShowValuesAsType_Integer_Integer"), instance.ptr, C.int( int32(showvaluesastype)), C.int(basefield), C.int(baseitem))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Configures the "Show Values As" calculation for this data field.
// Parameters:
//   showValuesAsType - int32 
//   baseField - string 
//   baseItem - string 
// Returns:
//   void  
func (instance *PivotField) ShowValuesAs_PivotShowValuesAsType_String_String(showvaluesastype PivotShowValuesAsType, basefield string, baseitem string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZKD(C.CString("PivotField_ShowValuesAs_PivotShowValuesAsType_String_String"), instance.ptr, C.int( int32(showvaluesastype)), C.CString(basefield), C.CString(baseitem))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the settings of showing values as when the ShowDataAs calculation is in use.
// Returns:
//   PivotShowValuesSetting  
func (instance *PivotField) GetShowValuesSetting()  (*PivotShowValuesSetting,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotField_GetShowValuesSetting"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotShowValuesSetting{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotShowValuesSetting) 

	return result, nil 
}
// Gets the display text of the current page item for this pivot field (page field only).
// Returns:
//   string  
func (instance *PivotField) GetCurrentPageItemText()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotField_GetCurrentPageItemText"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the display text of the current page item for this pivot field (page field only).
// Parameters:
//   value - string 
// Returns:
//   void  
func (instance *PivotField) SetCurrentPageItemText(value string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotField_SetCurrentPageItemText"), instance.ptr, C.CString(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether multiple items could be selected in the page field.
// The default value is false.
// Returns:
//   bool  
func (instance *PivotField) IsMultipleItemSelection()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotField_IsMultipleItemSelection"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether multiple items could be selected in the page field.
// The default value is false.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotField) SetIsMultipleItemSelection(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotField_SetIsMultipleItemSelection"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Identifies the selected entry for the page filter.
// If equal to <see cref="PivotItem.PageFilterAllItems"/>, all items are selected.
// Returns:
//   int32  
func (instance *PivotField) GetPageFilterItem()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotField_GetPageFilterItem"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Identifies the selected entry for the page filter.
// If equal to <see cref="PivotItem.PageFilterAllItems"/>, all items are selected.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotField) SetPageFilterItem(value int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZD(C.CString("PivotField_SetPageFilterItem"), instance.ptr, C.int(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether to insert a blank line after each item.
// Only for row fields.
// Returns:
//   bool  
func (instance *PivotField) GetInsertBlankRow()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotField_GetInsertBlankRow"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether to insert a blank line after each item.
// Only for row fields.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotField) SetInsertBlankRow(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotField_SetInsertBlankRow"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether to display subtotals at the top or bottom of items.
// Returns:
//   bool  
func (instance *PivotField) GetShowSubtotalAtTop()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotField_GetShowSubtotalAtTop"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether to display subtotals at the top or bottom of items.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotField) SetShowSubtotalAtTop(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotField_SetShowSubtotalAtTop"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets or sets a value indicating whether this row field uses outline layout.
// Only applies to row fields.
// Returns:
//   bool  
func (instance *PivotField) GetShowInOutlineForm()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotField_GetShowInOutlineForm"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets or sets a value indicating whether this row field uses outline layout.
// Only applies to row fields.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotField) SetShowInOutlineForm(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotField_SetShowInOutlineForm"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets or sets a value indicating whether this row field uses compact form layout.
// Only applies to row fields.
// Returns:
//   bool  
func (instance *PivotField) GetShowInCompactForm()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotField_GetShowInCompactForm"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets or sets a value indicating whether this row field uses compact form layout.
// Only applies to row fields.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotField) SetShowInCompactForm(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotField_SetShowInCompactForm"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Represents the built-in display format of numbers and dates.
// Returns:
//   int32  
func (instance *PivotField) GetNumber()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotField_GetNumber"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Represents the built-in display format of numbers and dates.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotField) SetNumber(value int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZD(C.CString("PivotField_SetNumber"), instance.ptr, C.int(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Represents the custom display format of numbers and dates.
// Returns:
//   string  
func (instance *PivotField) Get_NumberFormat()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotField_Get_NumberFormat"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Represents the custom display format of numbers and dates.
// Parameters:
//   value - string 
// Returns:
//   void  
func (instance *PivotField) SetNumberFormat(value string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotField_SetNumberFormat"), instance.ptr, C.CString(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Hides all details of each pivot item.
// Returns:
//   void  
func (instance *PivotField) HideAllDetails()  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZE(C.CString("PivotField_HideAllDetails"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Show all details of each pivot item.
// Returns:
//   void  
func (instance *PivotField) ShowAllDetails()  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZE(C.CString("PivotField_ShowAllDetails"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Get all labels of pivot items in this field.
// Returns:
//   []string  
func (instance *PivotField) GetItems()  ([]string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZX(C.CString("PivotField_GetItems"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result:= make([]string, CGoReturnPtr.column_length)
	for i := 0; i < int(CGoReturnPtr.column_length); i++ {
	   offset := uintptr(C.size_t(i)) * uintptr(CGoReturnPtr.size)
	   cObject := *(*C.char)(unsafe.Pointer( uintptr( unsafe.Pointer(CGoReturnPtr.return_value)) + offset))
	   goObject :=string(cObject)
	   result[i] = goObject
	}
	 

	return result, nil 
}
// Get the original base items;
// Returns:
//   []string  
func (instance *PivotField) GetOriginalItems()  ([]string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZX(C.CString("PivotField_GetOriginalItems"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result:= make([]string, CGoReturnPtr.column_length)
	for i := 0; i < int(CGoReturnPtr.column_length); i++ {
	   offset := uintptr(C.size_t(i)) * uintptr(CGoReturnPtr.size)
	   cObject := *(*C.char)(unsafe.Pointer( uintptr( unsafe.Pointer(CGoReturnPtr.return_value)) + offset))
	   goObject :=string(cObject)
	   result[i] = goObject
	}
	 

	return result, nil 
}
// Add a calculated formula item to the pivot field.
// Parameters:
//   name - string 
//   formula - string 
// Returns:
//   void  
func (instance *PivotField) AddCalculatedItem(name string, formula string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZFO(C.CString("PivotField_AddCalculatedItem"), instance.ptr, C.CString(name), C.CString(formula))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}



func DeletePivotField(pivotfield *PivotField){
	println("Delete pivotfield")
	if pivotfield == nil || pivotfield.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotfield, nil)
	C.Delete_CObject(C.CString("Delete_PivotField"),pivotfield.ptr)
	pivotfield.ptr = nil
}

// Class PivotFieldCollection 

// Represents a collection of all the PivotField objects in the different regions of the pivot table.
type PivotFieldCollection struct {
	ptr unsafe.Pointer
}


// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotFieldCollection) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotFieldCollection_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the PivotFields type.
// Returns:
//   int32  
func (instance *PivotFieldCollection) GetType()  (PivotFieldType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotFieldCollection_GetType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotFieldType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Gets the PivotField Object at the specific index.
// Parameters:
//   index - int32 
// Returns:
//   PivotField  
func (instance *PivotFieldCollection) Get_Int(index int32)  (*PivotField,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAG(C.CString("PivotFieldCollection_Get_Integer"), instance.ptr, C.int(index))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotField{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotField) 

	return result, nil 
}
// Gets the PivotField Object of the specific name.
// Parameters:
//   name - string 
// Returns:
//   PivotField  
func (instance *PivotFieldCollection) Get_String(name string)  (*PivotField,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZBU(C.CString("PivotFieldCollection_Get_String"), instance.ptr, C.CString(name))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotField{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotField) 

	return result, nil 
}
// Removes field by the index.
// Only for filter,row,column,data region.
// Parameters:
//   index - int32 
// Returns:
//   void  
func (instance *PivotFieldCollection) RemoveAt(index int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZD(C.CString("PivotFieldCollection_RemoveAt"), instance.ptr, C.int(index))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Adds a PivotField Object to the specific type PivotFields.
// Parameters:
//   baseFieldIndex - int32 
// Returns:
//   int32  
func (instance *PivotFieldCollection) AddByBaseIndex(basefieldindex int32)  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZCL(C.CString("PivotFieldCollection_AddByBaseIndex"), instance.ptr, C.int(basefieldindex))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Adds a PivotField Object to the specific type PivotFields.
// Parameters:
//   baseFieldName - string 
// Returns:
//   int32  
func (instance *PivotFieldCollection) Add_String(basefieldname string)  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZEM(C.CString("PivotFieldCollection_Add_String"), instance.ptr, C.CString(basefieldname))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Adds a PivotField Object to the specific type PivotFields.
// Parameters:
//   pivotField - PivotField 
// Returns:
//   int32  
func (instance *PivotFieldCollection) Add_PivotField(pivotfield *PivotField)  (int32,  error)  {
	
	var pivotfield_ptr unsafe.Pointer = nil
	if pivotfield != nil {
	  pivotfield_ptr =pivotfield.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZFN(C.CString("PivotFieldCollection_Add_PivotField"), instance.ptr, pivotfield_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Insert a pivot field at specific index.
// Parameters:
//   index - int32 
//   pivotField - PivotField 
// Returns:
//   void  
func (instance *PivotFieldCollection) Insert(index int32, pivotfield *PivotField)  error {
	
	var pivotfield_ptr unsafe.Pointer = nil
	if pivotfield != nil {
	  pivotfield_ptr =pivotfield.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZZS(C.CString("PivotFieldCollection_Insert"), instance.ptr, C.int(index), pivotfield_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// clear all fields of PivotFieldCollection
// Returns:
//   void  
func (instance *PivotFieldCollection) Clear()  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZE(C.CString("PivotFieldCollection_Clear"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Removes field from the current region.
// Parameters:
//   pivotField - PivotField 
// Returns:
//   void  
func (instance *PivotFieldCollection) Remove(pivotfield *PivotField)  error {
	
	var pivotfield_ptr unsafe.Pointer = nil
	if pivotfield != nil {
	  pivotfield_ptr =pivotfield.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZZH(C.CString("PivotFieldCollection_Remove"), instance.ptr, pivotfield_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Moves the <see cref="PivotField"/> from current position to destination position
// Parameters:
//   currPos - int32 
//   destPos - int32 
// Returns:
//   void  
func (instance *PivotFieldCollection) MoveTo(currpos int32, destpos int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZCH(C.CString("PivotFieldCollection_MoveTo"), instance.ptr, C.int(currpos), C.int(destpos))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the number of elements contained in the instance.
// Returns:
//   int32  
func (instance *PivotFieldCollection) GetCount()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotFieldCollection_GetCount"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}



func DeletePivotFieldCollection(pivotfieldcollection *PivotFieldCollection){
	println("Delete pivotfieldcollection")
	if pivotfieldcollection == nil || pivotfieldcollection.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotfieldcollection, nil)
	C.Delete_CObject(C.CString("Delete_PivotFieldCollection"),pivotfieldcollection.ptr)
	pivotfieldcollection.ptr = nil
}

// Class PivotFieldGroupOptions 

// Options for pivot field grouping settings.
type PivotFieldGroupOptions struct {
	ptr unsafe.Pointer
}

// Default constructor.
func NewPivotFieldGroupOptions() ( *PivotFieldGroupOptions, error) {
	pivotfieldgroupoptions := &PivotFieldGroupOptions{}
	CGoReturnPtr := C.CellsGoFunctoinZZAA(C.CString("New_PivotFieldGroupOptions"),)
	if CGoReturnPtr.error_no == 0 {
		pivotfieldgroupoptions.ptr = CGoReturnPtr.return_value
		runtime.SetFinalizer(pivotfieldgroupoptions, DeletePivotFieldGroupOptions)
		return pivotfieldgroupoptions, nil
	} else {
		pivotfieldgroupoptions.ptr = nil
		err := errors.New(C.GoString(CGoReturnPtr.error_message))
		return pivotfieldgroupoptions, err
	}	
}

// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotFieldGroupOptions) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotFieldGroupOptions_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets or sets a value indicating whether the start value is automatically determined.
// Returns:
//   bool  
func (instance *PivotFieldGroupOptions) IsAutoStart()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotFieldGroupOptions_IsAutoStart"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets or sets a value indicating whether the start value is automatically determined.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotFieldGroupOptions) SetIsAutoStart(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotFieldGroupOptions_SetIsAutoStart"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets or sets a value indicating whether the end value is automatically determined.
// Returns:
//   bool  
func (instance *PivotFieldGroupOptions) IsAutoEnd()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotFieldGroupOptions_IsAutoEnd"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets or sets a value indicating whether the end value is automatically determined.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotFieldGroupOptions) SetIsAutoEnd(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotFieldGroupOptions_SetIsAutoEnd"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets or sets the start value of the grouping range.
// Returns:
//   float64  
func (instance *PivotFieldGroupOptions) GetStartNumber()  (float64,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAB(C.CString("PivotFieldGroupOptions_GetStartNumber"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := float64(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets or sets the start value of the grouping range.
// Parameters:
//   value - float64 
// Returns:
//   void  
func (instance *PivotFieldGroupOptions) SetStartNumber(value float64)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAC(C.CString("PivotFieldGroupOptions_SetStartNumber"), instance.ptr, C.double(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets or sets the end value of the grouping range.
// Returns:
//   float64  
func (instance *PivotFieldGroupOptions) GetEndNumber()  (float64,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAB(C.CString("PivotFieldGroupOptions_GetEndNumber"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := float64(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets or sets the end value of the grouping range.
// Parameters:
//   value - float64 
// Returns:
//   void  
func (instance *PivotFieldGroupOptions) SetEndNumber(value float64)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAC(C.CString("PivotFieldGroupOptions_SetEndNumber"), instance.ptr, C.double(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets or sets the start value of the grouping range.
// Returns:
//   Date  
func (instance *PivotFieldGroupOptions) GetStartDate()  (time.Time,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAD(C.CString("PivotFieldGroupOptions_GetStartDate"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  time.Unix(0, 0), err
	}
	result := time.Date(int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_year"), CGoReturnPtr.return_value).return_value ),time.Month(int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_month"), CGoReturnPtr.return_value).return_value )),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_day"), CGoReturnPtr.return_value).return_value ),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_hour"), CGoReturnPtr.return_value).return_value ),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_minute"), CGoReturnPtr.return_value).return_value ),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_second"), CGoReturnPtr.return_value).return_value ), 0, time.UTC) 

	return result, nil 
}
// Gets or sets the start value of the grouping range.
// Parameters:
//   value - Date 
// Returns:
//   void  
func (instance *PivotFieldGroupOptions) SetStartDate(value time.Time)  error {
	
	time_value := C.Get_Date( C.int(value.Year()), C.int(value.Month()) , C.int(value.Day()) , C.int(value.Hour()) , C.int(value.Minute()) , C.int(value.Second())  )

	CGoReturnPtr := C.CellsGoFunctoinZZAE(C.CString("PivotFieldGroupOptions_SetStartDate"), instance.ptr, time_value)
	C.Delete_GetDate( time_value)

	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets or sets the end value of the grouping range.
// Returns:
//   Date  
func (instance *PivotFieldGroupOptions) GetEndDate()  (time.Time,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAD(C.CString("PivotFieldGroupOptions_GetEndDate"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  time.Unix(0, 0), err
	}
	result := time.Date(int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_year"), CGoReturnPtr.return_value).return_value ),time.Month(int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_month"), CGoReturnPtr.return_value).return_value )),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_day"), CGoReturnPtr.return_value).return_value ),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_hour"), CGoReturnPtr.return_value).return_value ),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_minute"), CGoReturnPtr.return_value).return_value ),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_second"), CGoReturnPtr.return_value).return_value ), 0, time.UTC) 

	return result, nil 
}
// Gets or sets the end value of the grouping range.
// Parameters:
//   value - Date 
// Returns:
//   void  
func (instance *PivotFieldGroupOptions) SetEndDate(value time.Time)  error {
	
	time_value := C.Get_Date( C.int(value.Year()), C.int(value.Month()) , C.int(value.Day()) , C.int(value.Hour()) , C.int(value.Minute()) , C.int(value.Second())  )

	CGoReturnPtr := C.CellsGoFunctoinZZAE(C.CString("PivotFieldGroupOptions_SetEndDate"), instance.ptr, time_value)
	C.Delete_GetDate( time_value)

	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets or sets the interval size for each group.
// Returns:
//   float64  
func (instance *PivotFieldGroupOptions) GetInterval()  (float64,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAB(C.CString("PivotFieldGroupOptions_GetInterval"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := float64(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets or sets the interval size for each group.
// Parameters:
//   value - float64 
// Returns:
//   void  
func (instance *PivotFieldGroupOptions) SetInterval(value float64)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAC(C.CString("PivotFieldGroupOptions_SetInterval"), instance.ptr, C.double(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets or sets the grouping type for pivot field.
// Only for grouping date time pivot field.
// Returns:
//   int32  
func (instance *PivotFieldGroupOptions) GetGroupType()  (PivotGroupByType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotFieldGroupOptions_GetGroupType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotGroupByType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Gets or sets the grouping type for pivot field.
// Only for grouping date time pivot field.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotFieldGroupOptions) SetGroupType(value PivotGroupByType)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZK(C.CString("PivotFieldGroupOptions_SetGroupType"), instance.ptr, C.int( int32(value)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets and sets discrete group items.
// Returns:
//   []DiscreteGroupItem  
func (instance *PivotFieldGroupOptions) GetDiscreteGroupItems()  ([]DiscreteGroupItem,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZX(C.CString("PivotFieldGroupOptions_GetDiscreteGroupItems"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result:= make([]DiscreteGroupItem, CGoReturnPtr.column_length)
	for i := 0; i < int(CGoReturnPtr.column_length); i++ {
	   offset := uintptr(C.size_t(i)) * uintptr(CGoReturnPtr.size)
	   goObject := &DiscreteGroupItem{}
	   goObject.ptr =unsafe.Pointer(uintptr( unsafe.Pointer(CGoReturnPtr.return_value)) + offset)
	   result[i] = *goObject
	}
	 

	return result, nil 
}
// Gets and sets discrete group items.
// Parameters:
//   value - []DiscreteGroupItem 
// Returns:
//   void  
func (instance *PivotFieldGroupOptions) SetDiscreteGroupItems(value []DiscreteGroupItem)  error {
	
	value_length := len(value)
	vector_value:= make([]unsafe.Pointer, value_length)
	for i := 0; i < value_length; i++ {
		vector_value[i] = value[i].ptr
	}


	CGoReturnPtr := C.CellsGoFunctoinZZAJ(C.CString("PivotFieldGroupOptions_SetDiscreteGroupItems"), instance.ptr, unsafe.Pointer(&vector_value[0]), C.int( len(value)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets or sets the grouping type for pivot field.
// Returns:
//   []PivotGroupByType  
func (instance *PivotFieldGroupOptions) GetGroupTypes()  ([]PivotGroupByType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZX(C.CString("PivotFieldGroupOptions_GetGroupTypes"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result:= make([]PivotGroupByType, CGoReturnPtr.column_length)
	for i := 0; i < int(CGoReturnPtr.column_length); i++ {
	   offset := uintptr(C.size_t(i)) * uintptr(CGoReturnPtr.size)
	   goObject, _ := Int32ToPivotGroupByType(int32(*(*C.int)(unsafe.Pointer(uintptr( unsafe.Pointer(CGoReturnPtr.return_value)) + offset))))
	   result[i] = goObject
	}
	 

	return result, nil 
}
// Gets or sets the grouping type for pivot field.
// Parameters:
//   value - []PivotGroupByType 
// Returns:
//   void  
func (instance *PivotFieldGroupOptions) SetGroupTypes(value []PivotGroupByType)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAJ(C.CString("PivotFieldGroupOptions_SetGroupTypes"), instance.ptr, unsafe.Pointer(&value[0]), C.int( len(value)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets or sets a value indicating whether new pivot fields should be created after grouping.
// Returns:
//   bool  
func (instance *PivotFieldGroupOptions) GetNewPivotField()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotFieldGroupOptions_GetNewPivotField"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets or sets a value indicating whether new pivot fields should be created after grouping.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotFieldGroupOptions) SetNewPivotField(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotFieldGroupOptions_SetNewPivotField"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}



func DeletePivotFieldGroupOptions(pivotfieldgroupoptions *PivotFieldGroupOptions){
	println("Delete pivotfieldgroupoptions")
	if pivotfieldgroupoptions == nil || pivotfieldgroupoptions.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotfieldgroupoptions, nil)
	C.Delete_CObject(C.CString("Delete_PivotFieldGroupOptions"),pivotfieldgroupoptions.ptr)
	pivotfieldgroupoptions.ptr = nil
}

// Class PivotFieldGroupSettings 

// Represents the group setting of pivot field.
type PivotFieldGroupSettings struct {
	ptr unsafe.Pointer
}

// Default constructor.
func NewPivotFieldGroupSettings() ( *PivotFieldGroupSettings, error) {
	pivotfieldgroupsettings := &PivotFieldGroupSettings{}
	CGoReturnPtr := C.CellsGoFunctoinZZAA(C.CString("New_PivotFieldGroupSettings"),)
	if CGoReturnPtr.error_no == 0 {
		pivotfieldgroupsettings.ptr = CGoReturnPtr.return_value
		runtime.SetFinalizer(pivotfieldgroupsettings, DeletePivotFieldGroupSettings)
		return pivotfieldgroupsettings, nil
	} else {
		pivotfieldgroupsettings.ptr = nil
		err := errors.New(C.GoString(CGoReturnPtr.error_message))
		return pivotfieldgroupsettings, err
	}	
}

// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotFieldGroupSettings) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotFieldGroupSettings_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the group type of pivot field.
// Returns:
//   int32  
func (instance *PivotFieldGroupSettings) GetType()  (PivotFieldGroupType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotFieldGroupSettings_GetType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotFieldGroupType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}



func DeletePivotFieldGroupSettings(pivotfieldgroupsettings *PivotFieldGroupSettings){
	println("Delete pivotfieldgroupsettings")
	if pivotfieldgroupsettings == nil || pivotfieldgroupsettings.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotfieldgroupsettings, nil)
	C.Delete_CObject(C.CString("Delete_PivotFieldGroupSettings"),pivotfieldgroupsettings.ptr)
	pivotfieldgroupsettings.ptr = nil
}

// Class PivotFieldSortSetting 

// Represents the setting for sorting pivot fields.
type PivotFieldSortSetting struct {
	ptr unsafe.Pointer
}


// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotFieldSortSetting) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotFieldSortSetting_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Represents the <see cref="SortOrder"/>.
// Returns:
//   int32  
func (instance *PivotFieldSortSetting) GetSortType()  (SortOrder,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotFieldSortSetting_GetSortType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToSortOrder(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Represents the <see cref="SortOrder"/>.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotFieldSortSetting) SetSortType(value SortOrder)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZK(C.CString("PivotFieldSortSetting_SetSortType"), instance.ptr, C.int( int32(value)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether to sort the field by itself or data field.
// Returns:
//   bool  
func (instance *PivotFieldSortSetting) IsSortByLabels()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotFieldSortSetting_IsSortByLabels"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Represents the index of the field sorted by.
// A value of -1 indicates sorting by the pivot item's own values.
// When greater than or equal to zero, it represents the index of data field in the data region.
// Returns:
//   int32  
func (instance *PivotFieldSortSetting) GetSortBy()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotFieldSortSetting_GetSortBy"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Represents the index of the field sorted by.
// A value of -1 indicates sorting by the pivot item's own values.
// When greater than or equal to zero, it represents the index of data field in the data region.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotFieldSortSetting) SetSortBy(value int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZD(C.CString("PivotFieldSortSetting_SetSortBy"), instance.ptr, C.int(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// The pivot line type sorted by.
// Returns:
//   int32  
func (instance *PivotFieldSortSetting) GetLineTypeSortedBy()  (PivotLineType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotFieldSortSetting_GetLineTypeSortedBy"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotLineType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Indicates whether a simple data sort operation will be applied.
// Returns:
//   bool  
func (instance *PivotFieldSortSetting) IsSimpleSort()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotFieldSortSetting_IsSimpleSort"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether a simple data sort operation will be applied.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotFieldSortSetting) SetIsSimpleSort(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotFieldSortSetting_SetIsSimpleSort"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Sorts by the values in which row or column.
// Returns:
//   string  
func (instance *PivotFieldSortSetting) GetCell()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotFieldSortSetting_GetCell"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}



func DeletePivotFieldSortSetting(pivotfieldsortsetting *PivotFieldSortSetting){
	println("Delete pivotfieldsortsetting")
	if pivotfieldsortsetting == nil || pivotfieldsortsetting.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotfieldsortsetting, nil)
	C.Delete_CObject(C.CString("Delete_PivotFieldSortSetting"),pivotfieldsortsetting.ptr)
	pivotfieldsortsetting.ptr = nil
}

// Class PivotFieldTop10AutoShowSettings 

// Represents the Top 10 AutoShow settings for a pivot field.
type PivotFieldTop10AutoShowSettings struct {
	ptr unsafe.Pointer
}


// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotFieldTop10AutoShowSettings) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotFieldTop10AutoShowSettings_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether an "Top 10 AutoShow" filter is applied to this field.
// Returns:
//   bool  
func (instance *PivotFieldTop10AutoShowSettings) IsAutoShow()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotFieldTop10AutoShowSettings_IsAutoShow"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether an "Top 10 AutoShow" filter is applied to this field.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotFieldTop10AutoShowSettings) SetIsAutoShow(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotFieldTop10AutoShowSettings_SetIsAutoShow"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether the specified PivotTable field is autoshown ascending.
// Returns:
//   bool  
func (instance *PivotFieldTop10AutoShowSettings) IsTop()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotFieldTop10AutoShowSettings_IsTop"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether the specified PivotTable field is autoshown ascending.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotFieldTop10AutoShowSettings) SetIsTop(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotFieldTop10AutoShowSettings_SetIsTop"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Represent the number of top or bottom items
// that are automatically shown in the specified PivotTable field.
// Returns:
//   int32  
func (instance *PivotFieldTop10AutoShowSettings) GetAutoShowCount()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotFieldTop10AutoShowSettings_GetAutoShowCount"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Represent the number of top or bottom items
// that are automatically shown in the specified PivotTable field.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotFieldTop10AutoShowSettings) SetAutoShowCount(value int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZD(C.CString("PivotFieldTop10AutoShowSettings_SetAutoShowCount"), instance.ptr, C.int(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Specifies the index of data field for AutoShow ranking.
// Represents auto show field index. -1 means PivotField itself.
// It should be the index of the data fields.
// Returns:
//   int32  
func (instance *PivotFieldTop10AutoShowSettings) GetRankBy()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotFieldTop10AutoShowSettings_GetRankBy"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Specifies the index of data field for AutoShow ranking.
// Represents auto show field index. -1 means PivotField itself.
// It should be the index of the data fields.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotFieldTop10AutoShowSettings) SetRankBy(value int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZD(C.CString("PivotFieldTop10AutoShowSettings_SetRankBy"), instance.ptr, C.int(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}



func DeletePivotFieldTop10AutoShowSettings(pivotfieldtop10autoshowsettings *PivotFieldTop10AutoShowSettings){
	println("Delete pivotfieldtop10autoshowsettings")
	if pivotfieldtop10autoshowsettings == nil || pivotfieldtop10autoshowsettings.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotfieldtop10autoshowsettings, nil)
	C.Delete_CObject(C.CString("Delete_PivotFieldTop10AutoShowSettings"),pivotfieldtop10autoshowsettings.ptr)
	pivotfieldtop10autoshowsettings.ptr = nil
}

// Class PivotFilter 

// Represents a PivotFilter in PivotFilter Collection.
type PivotFilter struct {
	ptr unsafe.Pointer
}


// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotFilter) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotFilter_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether to use whole days in its date filtering criteria.
// Returns:
//   bool  
func (instance *PivotFilter) GetUseWholeDay()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotFilter_GetUseWholeDay"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether to use whole days in its date filtering criteria.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotFilter) SetUseWholeDay(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotFilter_SetUseWholeDay"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the filter type of the pivot filter.
// Returns:
//   int32  
func (instance *PivotFilter) GetFilterType()  (PivotFilterType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotFilter_GetFilterType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotFilterType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Gets the index of source field which this pivot filter is applied to.
// Returns:
//   int32  
func (instance *PivotFilter) GetFieldIndex()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotFilter_GetFieldIndex"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets top 10 setting of the filter.
// Returns:
//   Top10Filter  
func (instance *PivotFilter) GetTop10Value()  (*Top10Filter,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotFilter_GetTop10Value"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &Top10Filter{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeleteTop10Filter) 

	return result, nil 
}
// Gets labels of the caption filter.
// Returns:
//   []string  
func (instance *PivotFilter) GetLabels()  ([]string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZX(C.CString("PivotFilter_GetLabels"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result:= make([]string, CGoReturnPtr.column_length)
	for i := 0; i < int(CGoReturnPtr.column_length); i++ {
	   offset := uintptr(C.size_t(i)) * uintptr(CGoReturnPtr.size)
	   cObject := *(*C.char)(unsafe.Pointer( uintptr( unsafe.Pointer(CGoReturnPtr.return_value)) + offset))
	   goObject :=string(cObject)
	   result[i] = goObject
	}
	 

	return result, nil 
}
// Gets values of the number filter.
// Returns:
//   []double  
func (instance *PivotFilter) GetNumberValues()  ([]float64,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZX(C.CString("PivotFilter_GetNumberValues"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result:= make([]float64, CGoReturnPtr.column_length)
	for i := 0; i < int(CGoReturnPtr.column_length); i++ {
	   offset := uintptr(C.size_t(i)) * uintptr(CGoReturnPtr.size)
	   cObject := *(*C.double)(unsafe.Pointer( uintptr( unsafe.Pointer(CGoReturnPtr.return_value)) + offset))
	   goObject :=float64(cObject)
	   result[i] = goObject
	}
	 

	return result, nil 
}
// Gets values of the number filter.
// Returns:
//   []Date  
func (instance *PivotFilter) GetDateTimeValues()  ([]time.Time,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZX(C.CString("PivotFilter_GetDateTimeValues"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result:= make([]time.Time, CGoReturnPtr.column_length)
	for i := 0; i < int(CGoReturnPtr.column_length); i++ {
	   offset := uintptr(C.size_t(i)) * uintptr(CGoReturnPtr.size)
	   goObjectPtr := unsafe.Pointer(uintptr( unsafe.Pointer(CGoReturnPtr.return_value)) + offset)
	result[i] = time.Date(int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_year"), goObjectPtr).return_value ),time.Month(int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_month"), goObjectPtr).return_value )),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_day"), goObjectPtr).return_value ),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_hour"), goObjectPtr).return_value ),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_minute"), goObjectPtr).return_value ),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_second"), goObjectPtr).return_value ), 0, time.UTC)}
	 

	return result, nil 
}
// Gets the category of this filter.
// Returns:
//   int32  
func (instance *PivotFilter) GetFilterCategory()  (FilterCategory,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotFilter_GetFilterCategory"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToFilterCategory(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Gets the string value1 of the label pivot filter.
// Returns:
//   string  
func (instance *PivotFilter) GetValue1()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotFilter_GetValue1"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the string value1 of the label pivot filter.
// Parameters:
//   value - string 
// Returns:
//   void  
func (instance *PivotFilter) SetValue1(value string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotFilter_SetValue1"), instance.ptr, C.CString(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the string value2 of the label pivot filter.
// Returns:
//   string  
func (instance *PivotFilter) GetValue2()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotFilter_GetValue2"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the string value2 of the label pivot filter.
// Parameters:
//   value - string 
// Returns:
//   void  
func (instance *PivotFilter) SetValue2(value string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotFilter_SetValue2"), instance.ptr, C.CString(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the index of value field in the value region.
// Returns:
//   int32  
func (instance *PivotFilter) GetValueFieldIndex()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotFilter_GetValueFieldIndex"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the index of value field in the value region.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotFilter) SetValueFieldIndex(value int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZD(C.CString("PivotFilter_SetValueFieldIndex"), instance.ptr, C.int(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Specifies the index of the measure cube field.
// this property is used only by filters in OLAP pivots and specifies on which measure a value filter should apply.
// Returns:
//   int32  
func (instance *PivotFilter) GetMeasureCubeFieldIndex()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotFilter_GetMeasureCubeFieldIndex"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the member property field index of the pivot filter.
// Returns:
//   int32  
func (instance *PivotFilter) GetMemberPropertyFieldIndex()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotFilter_GetMemberPropertyFieldIndex"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the member property field index of the pivot filter.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotFilter) SetMemberPropertyFieldIndex(value int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZD(C.CString("PivotFilter_SetMemberPropertyFieldIndex"), instance.ptr, C.int(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the name of the pivot filter.
// Returns:
//   string  
func (instance *PivotFilter) GetName()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotFilter_GetName"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the name of the pivot filter.
// Parameters:
//   value - string 
// Returns:
//   void  
func (instance *PivotFilter) SetName(value string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotFilter_SetName"), instance.ptr, C.CString(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the Evaluation Order of the pivot filter.
// Returns:
//   int32  
func (instance *PivotFilter) GetEvaluationOrder()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotFilter_GetEvaluationOrder"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the Evaluation Order of the pivot filter.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotFilter) SetEvaluationOrder(value int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZD(C.CString("PivotFilter_SetEvaluationOrder"), instance.ptr, C.int(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}



func DeletePivotFilter(pivotfilter *PivotFilter){
	println("Delete pivotfilter")
	if pivotfilter == nil || pivotfilter.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotfilter, nil)
	C.Delete_CObject(C.CString("Delete_PivotFilter"),pivotfilter.ptr)
	pivotfilter.ptr = nil
}

// Class PivotFilterCollection 

// Represents a collection of all the PivotFilters.
type PivotFilterCollection struct {
	ptr unsafe.Pointer
}


// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotFilterCollection) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotFilterCollection_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the pivotfilter object at the specific index.
// Parameters:
//   index - int32 
// Returns:
//   PivotFilter  
func (instance *PivotFilterCollection) Get(index int32)  (*PivotFilter,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAG(C.CString("PivotFilterCollection_Get"), instance.ptr, C.int(index))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotFilter{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotFilter) 

	return result, nil 
}
// Filters by values of data pivot field.
// Parameters:
//   baseFieldIndex - int32 
//   valueFieldIndex - int32 
//   type - int32 
//   isTop - bool 
//   itemCount - int32 
// Returns:
//   PivotFilter  
func (instance *PivotFilterCollection) AddTop10Filter(basefieldindex int32, valuefieldindex int32, type_ PivotFilterType, istop bool, itemcount int32)  (*PivotFilter,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZOB(C.CString("PivotFilterCollection_AddTop10Filter"), instance.ptr, C.int(basefieldindex), C.int(valuefieldindex), C.int( int32(type_)), C.bool(istop), C.int(itemcount))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotFilter{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotFilter) 

	return result, nil 
}
// Filters by values of data pivot field.
// Parameters:
//   baseFieldIndex - int32 
//   valueFieldIndex - int32 
//   type - int32 
//   value1 - float64 
//   value2 - float64 
// Returns:
//   PivotFilter  
func (instance *PivotFilterCollection) AddValueFilter(basefieldindex int32, valuefieldindex int32, type_ PivotFilterType, value1 float64, value2 float64)  (*PivotFilter,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZOC(C.CString("PivotFilterCollection_AddValueFilter"), instance.ptr, C.int(basefieldindex), C.int(valuefieldindex), C.int( int32(type_)), C.double(value1), C.double(value2))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotFilter{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotFilter) 

	return result, nil 
}
// Filters by captions of row or column pivot field.
// Parameters:
//   baseFieldIndex - int32 
//   type - int32 
//   label1 - string 
//   label2 - string 
// Returns:
//   PivotFilter  
func (instance *PivotFilterCollection) AddLabelFilter(basefieldindex int32, type_ PivotFilterType, label1 string, label2 string)  (*PivotFilter,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZOD(C.CString("PivotFilterCollection_AddLabelFilter"), instance.ptr, C.int(basefieldindex), C.int( int32(type_)), C.CString(label1), C.CString(label2))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotFilter{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotFilter) 

	return result, nil 
}
// Filters by date setting of row or column pivot field.
// Parameters:
//   baseFieldIndex - int32 
//   type - int32 
//   dateTime1 - Date 
//   dateTime2 - Date 
// Returns:
//   PivotFilter  
func (instance *PivotFilterCollection) AddDateFilter(basefieldindex int32, type_ PivotFilterType, datetime1 time.Time, datetime2 time.Time)  (*PivotFilter,  error)  {
	
	time_datetime1 := C.Get_Date( C.int(datetime1.Year()), C.int(datetime1.Month()) , C.int(datetime1.Day()) , C.int(datetime1.Hour()) , C.int(datetime1.Minute()) , C.int(datetime1.Second())  )
	time_datetime2 := C.Get_Date( C.int(datetime2.Year()), C.int(datetime2.Month()) , C.int(datetime2.Day()) , C.int(datetime2.Hour()) , C.int(datetime2.Minute()) , C.int(datetime2.Second())  )

	CGoReturnPtr := C.CellsGoFunctoinZZOE(C.CString("PivotFilterCollection_AddDateFilter"), instance.ptr, C.int(basefieldindex), C.int( int32(type_)), time_datetime1, time_datetime2)
	C.Delete_GetDate( time_datetime1)
	C.Delete_GetDate( time_datetime2)

	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotFilter{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotFilter) 

	return result, nil 
}
// Clear PivotFilter from the specific PivotField
// Parameters:
//   fieldIndex - int32 
// Returns:
//   void  
func (instance *PivotFilterCollection) ClearFilter(fieldindex int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZD(C.CString("PivotFilterCollection_ClearFilter"), instance.ptr, C.int(fieldindex))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the number of elements contained in the instance.
// Returns:
//   int32  
func (instance *PivotFilterCollection) GetCount()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotFilterCollection_GetCount"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}



func DeletePivotFilterCollection(pivotfiltercollection *PivotFilterCollection){
	println("Delete pivotfiltercollection")
	if pivotfiltercollection == nil || pivotfiltercollection.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotfiltercollection, nil)
	C.Delete_CObject(C.CString("Delete_PivotFilterCollection"),pivotfiltercollection.ptr)
	pivotfiltercollection.ptr = nil
}

// Class PivotFormatCondition 

// Represents a PivotTable Format Condition in PivotFormatCondition Collection.
type PivotFormatCondition struct {
	ptr unsafe.Pointer
}


// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotFormatCondition) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotFormatCondition_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Adds PivotTable conditional format limit in the data fields.
// Parameters:
//   fieldName - string 
// Returns:
//   void  
func (instance *PivotFormatCondition) AddDataAreaCondition_String(fieldname string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotFormatCondition_AddDataAreaCondition_String"), instance.ptr, C.CString(fieldname))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Adds PivotTable conditional format limit in the data fields.
// Parameters:
//   dataField - PivotField 
// Returns:
//   void  
func (instance *PivotFormatCondition) AddDataAreaCondition_PivotField(datafield *PivotField)  error {
	
	var datafield_ptr unsafe.Pointer = nil
	if datafield != nil {
	  datafield_ptr =datafield.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZZH(C.CString("PivotFormatCondition_AddDataAreaCondition_PivotField"), instance.ptr, datafield_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Adds PivotTable conditional format limit in the row fields.
// Parameters:
//   fieldName - string 
// Returns:
//   void  
func (instance *PivotFormatCondition) AddRowAreaCondition_String(fieldname string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotFormatCondition_AddRowAreaCondition_String"), instance.ptr, C.CString(fieldname))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Adds PivotTable conditional format limit in the row fields.
// Parameters:
//   rowField - PivotField 
// Returns:
//   void  
func (instance *PivotFormatCondition) AddRowAreaCondition_PivotField(rowfield *PivotField)  error {
	
	var rowfield_ptr unsafe.Pointer = nil
	if rowfield != nil {
	  rowfield_ptr =rowfield.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZZH(C.CString("PivotFormatCondition_AddRowAreaCondition_PivotField"), instance.ptr, rowfield_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Adds PivotTable conditional format limit in the column fields.
// Parameters:
//   fieldName - string 
// Returns:
//   void  
func (instance *PivotFormatCondition) AddColumnAreaCondition_String(fieldname string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotFormatCondition_AddColumnAreaCondition_String"), instance.ptr, C.CString(fieldname))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Adds PivotTable conditional format limit in the column fields.
// Parameters:
//   columnField - PivotField 
// Returns:
//   void  
func (instance *PivotFormatCondition) AddColumnAreaCondition_PivotField(columnfield *PivotField)  error {
	
	var columnfield_ptr unsafe.Pointer = nil
	if columnfield != nil {
	  columnfield_ptr =columnfield.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZZH(C.CString("PivotFormatCondition_AddColumnAreaCondition_PivotField"), instance.ptr, columnfield_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Sets conditional areas of PivotFormatCondition object.
// Returns:
//   void  
func (instance *PivotFormatCondition) SetConditionalAreas()  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZE(C.CString("PivotFormatCondition_SetConditionalAreas"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Get and set scope type for the pivot table conditional format .
// Returns:
//   int32  
func (instance *PivotFormatCondition) GetScopeType()  (PivotConditionFormatScopeType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotFormatCondition_GetScopeType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotConditionFormatScopeType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Get and set scope type for the pivot table conditional format .
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotFormatCondition) SetScopeType(value PivotConditionFormatScopeType)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZK(C.CString("PivotFormatCondition_SetScopeType"), instance.ptr, C.int( int32(value)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Get and set rule type for the pivot table condition format .
// Returns:
//   int32  
func (instance *PivotFormatCondition) GetRuleType()  (PivotConditionFormatRuleType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotFormatCondition_GetRuleType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotConditionFormatRuleType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Get and set rule type for the pivot table condition format .
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotFormatCondition) SetRuleType(value PivotConditionFormatRuleType)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZK(C.CString("PivotFormatCondition_SetRuleType"), instance.ptr, C.int( int32(value)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Get conditions for the pivot table conditional format .
// Returns:
//   FormatConditionCollection  
func (instance *PivotFormatCondition) GetFormatConditions()  (*FormatConditionCollection,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotFormatCondition_GetFormatConditions"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &FormatConditionCollection{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeleteFormatConditionCollection) 

	return result, nil 
}



func DeletePivotFormatCondition(pivotformatcondition *PivotFormatCondition){
	println("Delete pivotformatcondition")
	if pivotformatcondition == nil || pivotformatcondition.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotformatcondition, nil)
	C.Delete_CObject(C.CString("Delete_PivotFormatCondition"),pivotformatcondition.ptr)
	pivotformatcondition.ptr = nil
}

// Class PivotFormatConditionCollection 

// Represents PivotTable Format Conditions.
type PivotFormatConditionCollection struct {
	ptr unsafe.Pointer
}


// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotFormatConditionCollection) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotFormatConditionCollection_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Adds a pivot FormatCondition to the collection.
// Returns:
//   int32  
func (instance *PivotFormatConditionCollection) Add()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotFormatConditionCollection_Add"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the count of conditional formats.
// Returns:
//   int32  
func (instance *PivotFormatConditionCollection) GetCount()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotFormatConditionCollection_GetCount"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Remove a conditional formats.
// Parameters:
//   index - int32 
// Returns:
//   void  
func (instance *PivotFormatConditionCollection) RemoveAt(index int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZD(C.CString("PivotFormatConditionCollection_RemoveAt"), instance.ptr, C.int(index))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the pivot FormatCondition object at the specific index.
// Parameters:
//   index - int32 
// Returns:
//   PivotFormatCondition  
func (instance *PivotFormatConditionCollection) Get(index int32)  (*PivotFormatCondition,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAG(C.CString("PivotFormatConditionCollection_Get"), instance.ptr, C.int(index))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotFormatCondition{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotFormatCondition) 

	return result, nil 
}



func DeletePivotFormatConditionCollection(pivotformatconditioncollection *PivotFormatConditionCollection){
	println("Delete pivotformatconditioncollection")
	if pivotformatconditioncollection == nil || pivotformatconditioncollection.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotformatconditioncollection, nil)
	C.Delete_CObject(C.CString("Delete_PivotFormatConditionCollection"),pivotformatconditioncollection.ptr)
	pivotformatconditioncollection.ptr = nil
}

// Class PivotItem 

// Represents a item in a PivotField report.
type PivotItem struct {
	ptr unsafe.Pointer
}


// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotItem) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotItem_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets and Sets whether the pivot item is hidden.
// Returns:
//   bool  
func (instance *PivotItem) IsHidden()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotItem_IsHidden"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets and Sets whether the pivot item is hidden.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotItem) SetIsHidden(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotItem_SetIsHidden"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Specifying the index of this item in all the PivotItems of the field.
// Returns:
//   int32  
func (instance *PivotItem) GetPosition()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotItem_GetPosition"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Specifying the index of this item in all the PivotItems of the field.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotItem) SetPosition(value int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZD(C.CString("PivotItem_SetPosition"), instance.ptr, C.int(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Moves the item up or down in the pivot field
// Parameters:
//   offset - int32 
// Returns:
//   void  
func (instance *PivotItem) Move(offset int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZD(C.CString("PivotItem_Move"), instance.ptr, C.int(offset))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets and sets whether the detail of this pivot item is hidden.
// Returns:
//   bool  
func (instance *PivotItem) IsDetailHidden()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotItem_IsDetailHidden"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets and sets whether the detail of this pivot item is hidden.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotItem) SetIsDetailHidden(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotItem_SetIsDetailHidden"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether this pivot item is a calculated formula item.
// Returns:
//   bool  
func (instance *PivotItem) IsCalculatedItem()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotItem_IsCalculatedItem"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the formula of this calculated item.
// Only works when this item is a calculated item.
// Returns:
//   string  
func (instance *PivotItem) GetFormula()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotItem_GetFormula"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether the item was removed from the data source.
// Returns:
//   bool  
func (instance *PivotItem) IsMissing()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotItem_IsMissing"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the string value of the pivot item
// If the value is null, it will return ""
// Returns:
//   string  
func (instance *PivotItem) GetStringValue()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotItem_GetStringValue"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the double value of the pivot item
// If the value is null or not number ,it will return 0
// Returns:
//   float64  
func (instance *PivotItem) GetDoubleValue()  (float64,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAB(C.CString("PivotItem_GetDoubleValue"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := float64(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the date time value of the pivot item
// If the value is null ,it will return DateTime.MinValue
// Returns:
//   Date  
func (instance *PivotItem) GetDateTimeValue()  (time.Time,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAD(C.CString("PivotItem_GetDateTimeValue"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  time.Unix(0, 0), err
	}
	result := time.Date(int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_year"), CGoReturnPtr.return_value).return_value ),time.Month(int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_month"), CGoReturnPtr.return_value).return_value )),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_day"), CGoReturnPtr.return_value).return_value ),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_hour"), CGoReturnPtr.return_value).return_value ),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_minute"), CGoReturnPtr.return_value).return_value ),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_second"), CGoReturnPtr.return_value).return_value ), 0, time.UTC) 

	return result, nil 
}
// Gets the value of the pivot item
// Returns:
//   Object  
func (instance *PivotItem) GetValue()  (*Object,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotItem_GetValue"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &Object{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeleteObject) 

	return result, nil 
}
// Gets the name of the pivot item.
// Returns:
//   string  
func (instance *PivotItem) GetName()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotItem_GetName"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the name of the pivot item.
// Parameters:
//   value - string 
// Returns:
//   void  
func (instance *PivotItem) SetName(value string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotItem_SetName"), instance.ptr, C.CString(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}



func DeletePivotItem(pivotitem *PivotItem){
	println("Delete pivotitem")
	if pivotitem == nil || pivotitem.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotitem, nil)
	C.Delete_CObject(C.CString("Delete_PivotItem"),pivotitem.ptr)
	pivotitem.ptr = nil
}

// Class PivotItemCollection 

// Represents all the <see cref="PivotItem"/> objects in the PivotField.
type PivotItemCollection struct {
	ptr unsafe.Pointer
}


// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotItemCollection) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotItemCollection_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the PivotItem Object at the specific index.
// Parameters:
//   index - int32 
// Returns:
//   PivotItem  
func (instance *PivotItemCollection) Get_Int(index int32)  (*PivotItem,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAG(C.CString("PivotItemCollection_Get_Integer"), instance.ptr, C.int(index))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotItem{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotItem) 

	return result, nil 
}
// Gets the <see cref="PivotItem"/> by the specific name.
// Parameters:
//   itemValue - string 
// Returns:
//   PivotItem  
func (instance *PivotItemCollection) Get_String(itemvalue string)  (*PivotItem,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZBU(C.CString("PivotItemCollection_Get_String"), instance.ptr, C.CString(itemvalue))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotItem{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotItem) 

	return result, nil 
}
// Directly swap two items.
// Parameters:
//   index1 - int32 
//   index2 - int32 
// Returns:
//   void  
func (instance *PivotItemCollection) SwapItem(index1 int32, index2 int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZCH(C.CString("PivotItemCollection_SwapItem"), instance.ptr, C.int(index1), C.int(index2))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the number of elements contained in the instance.
// Returns:
//   int32  
func (instance *PivotItemCollection) GetCount()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotItemCollection_GetCount"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}



func DeletePivotItemCollection(pivotitemcollection *PivotItemCollection){
	println("Delete pivotitemcollection")
	if pivotitemcollection == nil || pivotitemcollection.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotitemcollection, nil)
	C.Delete_CObject(C.CString("Delete_PivotItemCollection"),pivotitemcollection.ptr)
	pivotitemcollection.ptr = nil
}

// Class PivotNumbericRangeGroupSettings 

// Represents the numeric range group of the pivot field.
type PivotNumbericRangeGroupSettings struct {
	ptr unsafe.Pointer
}

// Constructs from a parent object.
// Parameters:
//   src - PivotNumericRangeGroupSettings 
func NewPivotNumbericRangeGroupSettings(src *PivotNumericRangeGroupSettings) ( *PivotNumbericRangeGroupSettings, error) {
	pivotnumbericrangegroupsettings := &PivotNumbericRangeGroupSettings{}
	var src_ptr unsafe.Pointer = nil
	if src != nil {
	  src_ptr =src.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("New_PivotNumbericRangeGroupSettings"),src_ptr)
	if CGoReturnPtr.error_no == 0 {
		pivotnumbericrangegroupsettings.ptr = CGoReturnPtr.return_value
		runtime.SetFinalizer(pivotnumbericrangegroupsettings, DeletePivotNumbericRangeGroupSettings)
		return pivotnumbericrangegroupsettings, nil
	} else {
		pivotnumbericrangegroupsettings.ptr = nil
		err := errors.New(C.GoString(CGoReturnPtr.error_message))
		return pivotnumbericrangegroupsettings, err
	}	
}

// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotNumbericRangeGroupSettings) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotNumbericRangeGroupSettings_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the group type.
// Returns:
//   int32  
func (instance *PivotNumbericRangeGroupSettings) GetType()  (PivotFieldGroupType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotNumbericRangeGroupSettings_GetType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotFieldGroupType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Gets the start number of the group.
// Returns:
//   float64  
func (instance *PivotNumbericRangeGroupSettings) GetStart()  (float64,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAB(C.CString("PivotNumbericRangeGroupSettings_GetStart"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := float64(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the end number of the group.
// Returns:
//   float64  
func (instance *PivotNumbericRangeGroupSettings) GetEnd()  (float64,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAB(C.CString("PivotNumbericRangeGroupSettings_GetEnd"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := float64(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the interval of the group.
// Returns:
//   float64  
func (instance *PivotNumbericRangeGroupSettings) GetInterval()  (float64,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAB(C.CString("PivotNumbericRangeGroupSettings_GetInterval"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := float64(CGoReturnPtr.return_value) 

	return result, nil 
}


func (instance *PivotNumbericRangeGroupSettings) ToPivotNumericRangeGroupSettings() *PivotNumericRangeGroupSettings {
	parentClass := &PivotNumericRangeGroupSettings{}
	parentClass.ptr = instance.ptr
	return parentClass
}
func (instance *PivotNumbericRangeGroupSettings) ToPivotFieldGroupSettings() *PivotFieldGroupSettings {
	parentClass := &PivotFieldGroupSettings{}
	parentClass.ptr = instance.ptr
	return parentClass
}

func DeletePivotNumbericRangeGroupSettings(pivotnumbericrangegroupsettings *PivotNumbericRangeGroupSettings){
	println("Delete pivotnumbericrangegroupsettings")
	if pivotnumbericrangegroupsettings == nil || pivotnumbericrangegroupsettings.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotnumbericrangegroupsettings, nil)
	C.Delete_CObject(C.CString("Delete_PivotNumbericRangeGroupSettings"),pivotnumbericrangegroupsettings.ptr)
	pivotnumbericrangegroupsettings.ptr = nil
}

// Class PivotNumericRangeGroupSettings 

// Represents the numeric range group of the pivot field.
type PivotNumericRangeGroupSettings struct {
	ptr unsafe.Pointer
}

// Constructs from a parent object.
// Parameters:
//   src - PivotFieldGroupSettings 
func NewPivotNumericRangeGroupSettings(src *PivotFieldGroupSettings) ( *PivotNumericRangeGroupSettings, error) {
	pivotnumericrangegroupsettings := &PivotNumericRangeGroupSettings{}
	var src_ptr unsafe.Pointer = nil
	if src != nil {
	  src_ptr =src.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("New_PivotNumericRangeGroupSettings"),src_ptr)
	if CGoReturnPtr.error_no == 0 {
		pivotnumericrangegroupsettings.ptr = CGoReturnPtr.return_value
		runtime.SetFinalizer(pivotnumericrangegroupsettings, DeletePivotNumericRangeGroupSettings)
		return pivotnumericrangegroupsettings, nil
	} else {
		pivotnumericrangegroupsettings.ptr = nil
		err := errors.New(C.GoString(CGoReturnPtr.error_message))
		return pivotnumericrangegroupsettings, err
	}	
}

// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotNumericRangeGroupSettings) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotNumericRangeGroupSettings_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the group type.
// Returns:
//   int32  
func (instance *PivotNumericRangeGroupSettings) GetType()  (PivotFieldGroupType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotNumericRangeGroupSettings_GetType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotFieldGroupType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Gets the start number of the group.
// Returns:
//   float64  
func (instance *PivotNumericRangeGroupSettings) GetStart()  (float64,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAB(C.CString("PivotNumericRangeGroupSettings_GetStart"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := float64(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the end number of the group.
// Returns:
//   float64  
func (instance *PivotNumericRangeGroupSettings) GetEnd()  (float64,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAB(C.CString("PivotNumericRangeGroupSettings_GetEnd"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := float64(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the interval of the group.
// Returns:
//   float64  
func (instance *PivotNumericRangeGroupSettings) GetInterval()  (float64,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAB(C.CString("PivotNumericRangeGroupSettings_GetInterval"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := float64(CGoReturnPtr.return_value) 

	return result, nil 
}


func (instance *PivotNumericRangeGroupSettings) ToPivotFieldGroupSettings() *PivotFieldGroupSettings {
	parentClass := &PivotFieldGroupSettings{}
	parentClass.ptr = instance.ptr
	return parentClass
}

func DeletePivotNumericRangeGroupSettings(pivotnumericrangegroupsettings *PivotNumericRangeGroupSettings){
	println("Delete pivotnumericrangegroupsettings")
	if pivotnumericrangegroupsettings == nil || pivotnumericrangegroupsettings.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotnumericrangegroupsettings, nil)
	C.Delete_CObject(C.CString("Delete_PivotNumericRangeGroupSettings"),pivotnumericrangegroupsettings.ptr)
	pivotnumericrangegroupsettings.ptr = nil
}

// Class PivotPageFields 

// Represents the pivot page items
// if the pivot table data source is consolidation ranges.
// It only can contain up to 4 items.
type PivotPageFields struct {
	ptr unsafe.Pointer
}

// Represents the pivot page field items.
func NewPivotPageFields() ( *PivotPageFields, error) {
	pivotpagefields := &PivotPageFields{}
	CGoReturnPtr := C.CellsGoFunctoinZZAA(C.CString("New_PivotPageFields"),)
	if CGoReturnPtr.error_no == 0 {
		pivotpagefields.ptr = CGoReturnPtr.return_value
		runtime.SetFinalizer(pivotpagefields, DeletePivotPageFields)
		return pivotpagefields, nil
	} else {
		pivotpagefields.ptr = nil
		err := errors.New(C.GoString(CGoReturnPtr.error_message))
		return pivotpagefields, err
	}	
}

// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotPageFields) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotPageFields_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Adds a page field.
// Parameters:
//   pageItems - []string 
// Returns:
//   void  
func (instance *PivotPageFields) AddPageField(pageitems []string)  error {
	
	vector_pageitems := make([]*C.char, len(pageitems))
	for i, str := range pageitems {
	cStr := C.CString(str)
	defer C.free(unsafe.Pointer(cStr))
	vector_pageitems[i] = cStr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZAJ(C.CString("PivotPageFields_AddPageField"), instance.ptr, unsafe.Pointer(&vector_pageitems[0]), C.int( len(pageitems)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the number of page fields.
// Returns:
//   int32  
func (instance *PivotPageFields) GetPageFieldCount()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotPageFields_GetPageFieldCount"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Sets which item label in each page field to use to identify the data range.
// The pageItemIndex.Length must be equal to PageFieldCount, so please add the page field first.
// Parameters:
//   rangeIndex - int32 
//   pageItemIndex - []int32_t 
// Returns:
//   void  
func (instance *PivotPageFields) AddIdentify(rangeindex int32, pageitemindex []int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZOF(C.CString("PivotPageFields_AddIdentify"), instance.ptr, C.int(rangeindex), unsafe.Pointer(&pageitemindex[0]), C.int( len(pageitemindex)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}



func DeletePivotPageFields(pivotpagefields *PivotPageFields){
	println("Delete pivotpagefields")
	if pivotpagefields == nil || pivotpagefields.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotpagefields, nil)
	C.Delete_CObject(C.CString("Delete_PivotPageFields"),pivotpagefields.ptr)
	pivotpagefields.ptr = nil
}

// Class PivotShowValuesSetting 

// Represents the settings about showing values as when the ShowDataAs calculation is in use.
type PivotShowValuesSetting struct {
	ptr unsafe.Pointer
}


// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotShowValuesSetting) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotShowValuesSetting_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets and sets how to show values of a data field in the pivot report.
// Returns:
//   int32  
func (instance *PivotShowValuesSetting) GetShowValuesAs()  (PivotShowValuesAsType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotShowValuesSetting_GetShowValuesAs"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotShowValuesAsType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Gets and sets how to show values of a data field in the pivot report.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotShowValuesSetting) SetShowValuesAs(value PivotShowValuesAsType)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZK(C.CString("PivotShowValuesSetting_SetShowValuesAs"), instance.ptr, C.int( int32(value)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Represents the base field for a ShowDataAs calculation when the ShowDataAs calculation is in use.
// Returns:
//   int32  
func (instance *PivotShowValuesSetting) GetBaseFieldIndex()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotShowValuesSetting_GetBaseFieldIndex"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Represents the base field for a ShowDataAs calculation when the ShowDataAs calculation is in use.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotShowValuesSetting) SetBaseFieldIndex(value int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZD(C.CString("PivotShowValuesSetting_SetBaseFieldIndex"), instance.ptr, C.int(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets caption of the pivot base field.
// Returns:
//   string  
func (instance *PivotShowValuesSetting) GetBaseFieldName()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotShowValuesSetting_GetBaseFieldName"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets caption of the pivot item in the base field.
// Returns:
//   string  
func (instance *PivotShowValuesSetting) GetBaseItemCaption()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotShowValuesSetting_GetBaseItemCaption"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Represents the custom index of the pivot item in the base field when the ShowDataAs calculation is in use.
// Returns:
//   int32  
func (instance *PivotShowValuesSetting) GetBaseItemIndex()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotShowValuesSetting_GetBaseItemIndex"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Represents the custom index of the pivot item in the base field when the ShowDataAs calculation is in use.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotShowValuesSetting) SetBaseItemIndex(value int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZD(C.CString("PivotShowValuesSetting_SetBaseItemIndex"), instance.ptr, C.int(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}



func DeletePivotShowValuesSetting(pivotshowvaluessetting *PivotShowValuesSetting){
	println("Delete pivotshowvaluessetting")
	if pivotshowvaluessetting == nil || pivotshowvaluessetting.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotshowvaluessetting, nil)
	C.Delete_CObject(C.CString("Delete_PivotShowValuesSetting"),pivotshowvaluessetting.ptr)
	pivotshowvaluessetting.ptr = nil
}

// Class PivotTable 

// Summary description for PivotTable.
type PivotTable struct {
	ptr unsafe.Pointer
}


// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotTable) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Performs application-defined tasks associated with freeing, releasing, or
// resetting unmanaged resources.
// Returns:
//   void  
func (instance *PivotTable) Dispose()  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZE(C.CString("PivotTable_Dispose"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the data source.
// Returns:
//   PivotCache  
func (instance *PivotTable) GetPivotCache()  (*PivotCache,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotTable_GetPivotCache"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotCache{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotCache) 

	return result, nil 
}
// Specifies whether the PivotTable is compatible for Excel2003 when refreshing PivotTable,
// if true, a string must be less than or equal to 255 characters, so if the string is greater than 255 characters,
// it will be truncated. if false, a string will not have the aforementioned restriction.
// The default value is true.
// Returns:
//   bool  
func (instance *PivotTable) IsExcel2003Compatible()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_IsExcel2003Compatible"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Specifies whether the PivotTable is compatible for Excel2003 when refreshing PivotTable,
// if true, a string must be less than or equal to 255 characters, so if the string is greater than 255 characters,
// it will be truncated. if false, a string will not have the aforementioned restriction.
// The default value is true.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetIsExcel2003Compatible(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetIsExcel2003Compatible"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the name of the last user who refreshed this PivotTable
// Returns:
//   string  
func (instance *PivotTable) GetRefreshedByWho()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotTable_GetRefreshedByWho"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the last date time when the PivotTable was refreshed.
// Returns:
//   Date  
func (instance *PivotTable) GetRefreshDate()  (time.Time,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAD(C.CString("PivotTable_GetRefreshDate"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  time.Unix(0, 0), err
	}
	result := time.Date(int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_year"), CGoReturnPtr.return_value).return_value ),time.Month(int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_month"), CGoReturnPtr.return_value).return_value )),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_day"), CGoReturnPtr.return_value).return_value ),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_hour"), CGoReturnPtr.return_value).return_value ),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_minute"), CGoReturnPtr.return_value).return_value ),int( C.CellsGoFunctoinZZBO(C.CString("Date_Get_second"), CGoReturnPtr.return_value).return_value ), 0, time.UTC) 

	return result, nil 
}
// Gets <see cref="TableStyle"/> settings of this pivot table.
// Returns:
//   TableStyle  
func (instance *PivotTable) GetPivotTableStyle()  (*TableStyle,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotTable_GetPivotTableStyle"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &TableStyle{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeleteTableStyle) 

	return result, nil 
}
// Gets <see cref="TableStyle"/> settings of this pivot table.
// Parameters:
//   value - TableStyle 
// Returns:
//   void  
func (instance *PivotTable) SetPivotTableStyle(value *TableStyle)  error {
	
	var value_ptr unsafe.Pointer = nil
	if value != nil {
	  value_ptr =value.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZZH(C.CString("PivotTable_SetPivotTableStyle"), instance.ptr, value_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets or sets style name of the pivot table.
// Returns:
//   string  
func (instance *PivotTable) GetPivotTableStyleName()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotTable_GetPivotTableStyleName"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets or sets style name of the pivot table.
// Parameters:
//   value - string 
// Returns:
//   void  
func (instance *PivotTable) SetPivotTableStyleName(value string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotTable_SetPivotTableStyleName"), instance.ptr, C.CString(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets and sets the built-in pivot table style.
// Returns:
//   int32  
func (instance *PivotTable) GetPivotTableStyleType()  (PivotTableStyleType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotTable_GetPivotTableStyleType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotTableStyleType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Gets and sets the built-in pivot table style.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotTable) SetPivotTableStyleType(value PivotTableStyleType)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZK(C.CString("PivotTable_SetPivotTableStyleType"), instance.ptr, C.int( int32(value)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Copies named style from another pivot table.
// Parameters:
//   pivotTable - PivotTable 
// Returns:
//   void  
func (instance *PivotTable) CopyStyle(pivottable *PivotTable)  error {
	
	var pivottable_ptr unsafe.Pointer = nil
	if pivottable != nil {
	  pivottable_ptr =pivottable.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZZH(C.CString("PivotTable_CopyStyle"), instance.ptr, pivottable_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Show all the report filter pages according to PivotField, the PivotField must be located in the PageFields.
// Parameters:
//   pageField - PivotField 
// Returns:
//   void  
func (instance *PivotTable) ShowReportFilterPage(pagefield *PivotField)  error {
	
	var pagefield_ptr unsafe.Pointer = nil
	if pagefield != nil {
	  pagefield_ptr =pagefield.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZZH(C.CString("PivotTable_ShowReportFilterPage"), instance.ptr, pagefield_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Show all the report filter pages according to PivotField's name, the PivotField must be located in the PageFields.
// Parameters:
//   fieldName - string 
// Returns:
//   void  
func (instance *PivotTable) ShowReportFilterPageByName(fieldname string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotTable_ShowReportFilterPageByName"), instance.ptr, C.CString(fieldname))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Show all the report filter pages according to the position index in the PageFields
// Parameters:
//   posIndex - int32 
// Returns:
//   void  
func (instance *PivotTable) ShowReportFilterPageByIndex(posindex int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZD(C.CString("PivotTable_ShowReportFilterPageByIndex"), instance.ptr, C.int(posindex))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Removes a field from specific field area
// Parameters:
//   fieldType - int32 
//   fieldName - string 
// Returns:
//   void  
func (instance *PivotTable) RemoveField_PivotFieldType_String(fieldtype PivotFieldType, fieldname string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZIS(C.CString("PivotTable_RemoveField_PivotFieldType_String"), instance.ptr, C.int( int32(fieldtype)), C.CString(fieldname))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Removes a field from specific pivot region.
// Parameters:
//   fieldType - int32 
//   baseFieldIndex - int32 
// Returns:
//   void  
func (instance *PivotTable) RemoveField_PivotFieldType_Int(fieldtype PivotFieldType, basefieldindex int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZJS(C.CString("PivotTable_RemoveField_PivotFieldType_Integer"), instance.ptr, C.int( int32(fieldtype)), C.int(basefieldindex))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Remove field from specific field area
// Parameters:
//   fieldType - int32 
//   pivotField - PivotField 
// Returns:
//   void  
func (instance *PivotTable) RemoveField_PivotFieldType_PivotField(fieldtype PivotFieldType, pivotfield *PivotField)  error {
	
	var pivotfield_ptr unsafe.Pointer = nil
	if pivotfield != nil {
	  pivotfield_ptr =pivotfield.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZEX(C.CString("PivotTable_RemoveField_PivotFieldType_PivotField"), instance.ptr, C.int( int32(fieldtype)), pivotfield_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Adds the field to the specific area.
// Parameters:
//   fieldType - int32 
//   fieldName - string 
// Returns:
//   int32  
func (instance *PivotTable) AddFieldToArea_PivotFieldType_String(fieldtype PivotFieldType, fieldname string)  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZEW(C.CString("PivotTable_AddFieldToArea_PivotFieldType_String"), instance.ptr, C.int( int32(fieldtype)), C.CString(fieldname))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Adds the field to the specific area.
// Parameters:
//   fieldType - int32 
//   baseFieldIndex - int32 
// Returns:
//   int32  
func (instance *PivotTable) AddFieldToArea_PivotFieldType_Int(fieldtype PivotFieldType, basefieldindex int32)  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZEV(C.CString("PivotTable_AddFieldToArea_PivotFieldType_Integer"), instance.ptr, C.int( int32(fieldtype)), C.int(basefieldindex))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Adds the field to the specific area.
// Parameters:
//   fieldType - int32 
//   pivotField - PivotField 
// Returns:
//   int32  
func (instance *PivotTable) AddFieldToArea_PivotFieldType_PivotField(fieldtype PivotFieldType, pivotfield *PivotField)  (int32,  error)  {
	
	var pivotfield_ptr unsafe.Pointer = nil
	if pivotfield != nil {
	  pivotfield_ptr =pivotfield.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZOG(C.CString("PivotTable_AddFieldToArea_PivotFieldType_PivotField"), instance.ptr, C.int( int32(fieldtype)), pivotfield_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Adds a calculated field to pivot field.
// Parameters:
//   name - string 
//   formula - string 
//   dragToDataArea - bool 
// Returns:
//   void  
func (instance *PivotTable) AddCalculatedField_String_String_Bool(name string, formula string, dragtodataarea bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZIU(C.CString("PivotTable_AddCalculatedField_String_String_Boolean"), instance.ptr, C.CString(name), C.CString(formula), C.bool(dragtodataarea))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Adds a calculated field to pivot field and drag it to data area.
// Parameters:
//   name - string 
//   formula - string 
// Returns:
//   void  
func (instance *PivotTable) AddCalculatedField_String_String(name string, formula string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZFO(C.CString("PivotTable_AddCalculatedField_String_String"), instance.ptr, C.CString(name), C.CString(formula))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the specific pivot field list by the region.
// Parameters:
//   fieldType - int32 
// Returns:
//   PivotFieldCollection  
func (instance *PivotTable) GetFields(fieldtype PivotFieldType)  (*PivotFieldCollection,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAF(C.CString("PivotTable_GetFields"), instance.ptr, C.int( int32(fieldtype)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotFieldCollection{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotFieldCollection) 

	return result, nil 
}
// Returns a PivotFields object that are currently shown as column fields.
// Returns:
//   PivotFieldCollection  
func (instance *PivotTable) GetColumnFields()  (*PivotFieldCollection,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotTable_GetColumnFields"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotFieldCollection{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotFieldCollection) 

	return result, nil 
}
// Returns a <see cref="PivotFieldCollection"/> that are currently shown as row fields.
// Returns:
//   PivotFieldCollection  
func (instance *PivotTable) GetRowFields()  (*PivotFieldCollection,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotTable_GetRowFields"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotFieldCollection{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotFieldCollection) 

	return result, nil 
}
// Returns a <see cref="PivotFieldCollection"/> that are currently shown as page fields.
// Returns:
//   PivotFieldCollection  
func (instance *PivotTable) GetPageFields()  (*PivotFieldCollection,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotTable_GetPageFields"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotFieldCollection{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotFieldCollection) 

	return result, nil 
}
// Gets a <see cref="PivotFieldCollection"/> that represents all the data fields in a PivotTable.
// Returns:
//   PivotFieldCollection  
func (instance *PivotTable) GetDataFields()  (*PivotFieldCollection,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotTable_GetDataFields"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotFieldCollection{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotFieldCollection) 

	return result, nil 
}
// Gets a <see cref="PivotField"/> object that represents all the data fields in a PivotTable.
// Read-only.
// It would only be created when there are two or more data fields in the Data region.
// Defaultly it is in row region. You can drag it to the row/column region with PivotTable.AddFieldToArea() method .
// Returns:
//   PivotField  
func (instance *PivotTable) GetValuesField()  (*PivotField,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotTable_GetValuesField"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotField{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotField) 

	return result, nil 
}
// Returns all base pivot fields in the PivotTable.
// Returns:
//   PivotFieldCollection  
func (instance *PivotTable) GetBaseFields()  (*PivotFieldCollection,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotTable_GetBaseFields"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotFieldCollection{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotFieldCollection) 

	return result, nil 
}
// Returns all filters in the pivot table.
// Returns:
//   PivotFilterCollection  
func (instance *PivotTable) GetPivotFilters()  (*PivotFilterCollection,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotTable_GetPivotFilters"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotFilterCollection{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotFilterCollection) 

	return result, nil 
}
// Gets the area contains field button.
// Parameters:
//   axisType - int32 
// Returns:
//   CellArea  
func (instance *PivotTable) GetButtonArea(axistype PivotFieldType)  (*CellArea,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAF(C.CString("PivotTable_GetButtonArea"), instance.ptr, C.int( int32(axistype)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &CellArea{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeleteCellArea) 

	return result, nil 
}
// Represents the blank area at the top-right of the PivotTable (top-left for RTL sheets).
// Returns:
//   CellArea  
func (instance *PivotTable) GetTopRightArea()  (*CellArea,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotTable_GetTopRightArea"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &CellArea{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeleteCellArea) 

	return result, nil 
}
// Gets the area of filter region.
// Returns:
//   CellArea  
func (instance *PivotTable) GetFilterArea()  (*CellArea,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotTable_GetFilterArea"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &CellArea{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeleteCellArea) 

	return result, nil 
}
// Returns a CellArea object that represents the range
// that contains the column area in the PivotTable report. Read-only.
// Returns:
//   CellArea  
func (instance *PivotTable) GetColumnRange()  (*CellArea,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotTable_GetColumnRange"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &CellArea{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeleteCellArea) 

	return result, nil 
}
// Returns a CellArea object that represents the range
// that contains the row area in the PivotTable report. Read-only.
// Returns:
//   CellArea  
func (instance *PivotTable) GetRowRange()  (*CellArea,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotTable_GetRowRange"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &CellArea{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeleteCellArea) 

	return result, nil 
}
// Returns a <see cref="CellArea"/> object that represents the range that contains the data area
// in the list between the header row and the insert row. Read-only.
// Returns:
//   CellArea  
func (instance *PivotTable) GetDataBodyRange()  (*CellArea,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotTable_GetDataBodyRange"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &CellArea{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeleteCellArea) 

	return result, nil 
}
// Returns a CellArea object that represents the range containing the entire PivotTable report,
// but doesn't include page fields. Read-only.
// Returns:
//   CellArea  
func (instance *PivotTable) GetTableRange1()  (*CellArea,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotTable_GetTableRange1"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &CellArea{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeleteCellArea) 

	return result, nil 
}
// Returns a CellArea object that represents the range containing the entire PivotTable report,
// includes page fields. Read-only.
// Returns:
//   CellArea  
func (instance *PivotTable) GetTableRange2()  (*CellArea,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotTable_GetTableRange2"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &CellArea{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeleteCellArea) 

	return result, nil 
}
// Moves the PivotTable to a different location in the worksheet.
// Parameters:
//   row - int32 
//   column - int32 
// Returns:
//   void  
func (instance *PivotTable) MoveTo_Int_Int(row int32, column int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZCH(C.CString("PivotTable_MoveTo_Integer_Integer"), instance.ptr, C.int(row), C.int(column))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Moves the PivotTable to a different location in the worksheet.
// Parameters:
//   sheetIndex - int32 
//   row - int32 
//   column - int32 
// Returns:
//   void  
func (instance *PivotTable) MoveTo_Int_Int_Int(sheetindex int32, row int32, column int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZG(C.CString("PivotTable_MoveTo_Integer_Integer_Integer"), instance.ptr, C.int(sheetindex), C.int(row), C.int(column))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Moves the PivotTable to a different location in the worksheet.
// Parameters:
//   destCellName - string 
// Returns:
//   void  
func (instance *PivotTable) MoveTo_String(destcellname string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotTable_MoveTo_String"), instance.ptr, C.CString(destcellname))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether the PivotTable report displays classic pivottable layout.
// (enables dragging fields in the grid)
// Returns:
//   bool  
func (instance *PivotTable) IsGridDropZones()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_IsGridDropZones"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether the PivotTable report displays classic pivottable layout.
// (enables dragging fields in the grid)
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetIsGridDropZones(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetIsGridDropZones"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether to show grand totals for columns of this pivot table.
// Returns:
//   bool  
func (instance *PivotTable) GetShowColumnGrandTotals()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetShowColumnGrandTotals"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether to show grand totals for columns of this pivot table.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetShowColumnGrandTotals(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetShowColumnGrandTotals"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether to show grand totals for rows of the pivot table.
// Returns:
//   bool  
func (instance *PivotTable) GetShowRowGrandTotals()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetShowRowGrandTotals"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether to show grand totals for rows of the pivot table.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetShowRowGrandTotals(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetShowRowGrandTotals"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether the PivotTable report displays a custom string if the value is null.
// Returns:
//   bool  
func (instance *PivotTable) GetDisplayNullString()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetDisplayNullString"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether the PivotTable report displays a custom string if the value is null.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetDisplayNullString(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetDisplayNullString"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the string displayed in cells that contain null values
// when the DisplayNullString property is true.The default value is an empty string.
// Returns:
//   string  
func (instance *PivotTable) GetNullString()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotTable_GetNullString"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the string displayed in cells that contain null values
// when the DisplayNullString property is true.The default value is an empty string.
// Parameters:
//   value - string 
// Returns:
//   void  
func (instance *PivotTable) SetNullString(value string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotTable_SetNullString"), instance.ptr, C.CString(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether the PivotTable report displays a custom string in cells that contain errors.
// Returns:
//   bool  
func (instance *PivotTable) GetDisplayErrorString()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetDisplayErrorString"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether the PivotTable report displays a custom string in cells that contain errors.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetDisplayErrorString(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetDisplayErrorString"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets and sets the name of the value area field header in the PivotTable.
// Returns:
//   string  
func (instance *PivotTable) GetDataFieldHeaderName()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotTable_GetDataFieldHeaderName"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets and sets the name of the value area field header in the PivotTable.
// Parameters:
//   value - string 
// Returns:
//   void  
func (instance *PivotTable) SetDataFieldHeaderName(value string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotTable_SetDataFieldHeaderName"), instance.ptr, C.CString(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the string displayed in cells that contain errors
// when the DisplayErrorString property is true.The default value is an empty string.
// Returns:
//   string  
func (instance *PivotTable) GetErrorString()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotTable_GetErrorString"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the string displayed in cells that contain errors
// when the DisplayErrorString property is true.The default value is an empty string.
// Parameters:
//   value - string 
// Returns:
//   void  
func (instance *PivotTable) SetErrorString(value string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotTable_SetErrorString"), instance.ptr, C.CString(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether the PivotTable report is automatically formatted.
// Checkbox "autoformat table " which is in pivottable option for Excel 2003
// Returns:
//   bool  
func (instance *PivotTable) IsAutoFormat()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_IsAutoFormat"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether the PivotTable report is automatically formatted.
// Checkbox "autoformat table " which is in pivottable option for Excel 2003
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetIsAutoFormat(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetIsAutoFormat"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether to autofit column width on update
// Returns:
//   bool  
func (instance *PivotTable) GetAutofitColumnWidthOnUpdate()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetAutofitColumnWidthOnUpdate"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether to autofit column width on update
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetAutofitColumnWidthOnUpdate(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetAutofitColumnWidthOnUpdate"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets and sets the auto format type of PivotTable.
// Returns:
//   int32  
func (instance *PivotTable) GetAutoFormatType()  (PivotTableAutoFormatType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotTable_GetAutoFormatType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotTableAutoFormatType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Gets and sets the auto format type of PivotTable.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotTable) SetAutoFormatType(value PivotTableAutoFormatType)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZK(C.CString("PivotTable_SetAutoFormatType"), instance.ptr, C.int( int32(value)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets or sets whether to merge row/column field labels that span multiple cells.
// Returns:
//   bool  
func (instance *PivotTable) GetMergeLabels()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetMergeLabels"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets or sets whether to merge row/column field labels that span multiple cells.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetMergeLabels(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetMergeLabels"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether to preserve cell formatting (<see cref="PivotTableFormat"/>) when the pivot table is refreshed or recalculated.
// Returns:
//   bool  
func (instance *PivotTable) GetPreserveCellFormattingOnUpdate()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetPreserveCellFormattingOnUpdate"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether to preserve cell formatting (<see cref="PivotTableFormat"/>) when the pivot table is refreshed or recalculated.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetPreserveCellFormattingOnUpdate(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetPreserveCellFormattingOnUpdate"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets and sets whether showing expand/collapse buttons.
// Returns:
//   bool  
func (instance *PivotTable) GetShowDrill()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetShowDrill"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets and sets whether showing expand/collapse buttons.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetShowDrill(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetShowDrill"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether drilldown is enabled.
// Returns:
//   bool  
func (instance *PivotTable) GetEnableDrilldown()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetEnableDrilldown"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether drilldown is enabled.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetEnableDrilldown(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetEnableDrilldown"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether the PivotTable Field dialog box is available
// when the user double-clicks the PivotTable field.
// Returns:
//   bool  
func (instance *PivotTable) GetEnableFieldDialog()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetEnableFieldDialog"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether the PivotTable Field dialog box is available
// when the user double-clicks the PivotTable field.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetEnableFieldDialog(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetEnableFieldDialog"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether the field list for the PivotTable is available on the view of Excel.
// Returns:
//   bool  
func (instance *PivotTable) GetEnableFieldList()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetEnableFieldList"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether the field list for the PivotTable is available on the view of Excel.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetEnableFieldList(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetEnableFieldList"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether the PivotTable Wizard is available.
// Returns:
//   bool  
func (instance *PivotTable) GetEnableWizard()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetEnableWizard"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether the PivotTable Wizard is available.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetEnableWizard(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetEnableWizard"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether hidden page field items in the PivotTable report
// are included in row and column subtotals, block totals, and grand totals.
// The default value is False.
// Returns:
//   bool  
func (instance *PivotTable) GetSubtotalHiddenPageItems()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetSubtotalHiddenPageItems"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether hidden page field items in the PivotTable report
// are included in row and column subtotals, block totals, and grand totals.
// The default value is False.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetSubtotalHiddenPageItems(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetSubtotalHiddenPageItems"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Returns the label that is displayed in the grand total column or row heading.
// The default value is the string "Grand Total".
// Returns:
//   string  
func (instance *PivotTable) GetGrandTotalName()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotTable_GetGrandTotalName"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Returns the label that is displayed in the grand total column or row heading.
// The default value is the string "Grand Total".
// Parameters:
//   value - string 
// Returns:
//   void  
func (instance *PivotTable) SetGrandTotalName(value string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotTable_SetGrandTotalName"), instance.ptr, C.CString(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether the PivotTable report is recalculated only at the user's request.
// Returns:
//   bool  
func (instance *PivotTable) GetManualUpdate()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetManualUpdate"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether the PivotTable report is recalculated only at the user's request.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetManualUpdate(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetManualUpdate"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Specifies a boolean value that indicates whether the fields of a PivotTable can have multiple filters set on them.
// Returns:
//   bool  
func (instance *PivotTable) GetAllowMultipleFiltersPerField()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetAllowMultipleFiltersPerField"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Specifies a boolean value that indicates whether the fields of a PivotTable can have multiple filters set on them.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetAllowMultipleFiltersPerField(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetAllowMultipleFiltersPerField"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Specifies a boolean value that indicates whether the user is allowed to edit the cells in the data area of the pivottable.
// The default value is false.
// Returns:
//   bool  
func (instance *PivotTable) GetEnableDataValueEditing()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetEnableDataValueEditing"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Specifies a boolean value that indicates whether the user is allowed to edit the cells in the data area of the pivottable.
// The default value is false.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetEnableDataValueEditing(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetEnableDataValueEditing"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether tooltips should be displayed for PivotTable data cells.
// Returns:
//   bool  
func (instance *PivotTable) GetShowDataTips()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetShowDataTips"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether tooltips should be displayed for PivotTable data cells.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetShowDataTips(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetShowDataTips"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Specifies a boolean value that indicates whether member property information should be omitted from PivotTable tooltips.
// Returns:
//   bool  
func (instance *PivotTable) GetShowMemberPropertyTips()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetShowMemberPropertyTips"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Specifies a boolean value that indicates whether member property information should be omitted from PivotTable tooltips.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetShowMemberPropertyTips(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetShowMemberPropertyTips"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether showing values row.
// Returns:
//   bool  
func (instance *PivotTable) GetShowValuesRow()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetShowValuesRow"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether showing values row.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetShowValuesRow(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetShowValuesRow"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether to include empty columns in the table
// Returns:
//   bool  
func (instance *PivotTable) GetShowEmptyCol()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetShowEmptyCol"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether to include empty columns in the table
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetShowEmptyCol(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetShowEmptyCol"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether to include empty rows in the table.
// Returns:
//   bool  
func (instance *PivotTable) GetShowEmptyRow()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetShowEmptyRow"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether to include empty rows in the table.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetShowEmptyRow(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetShowEmptyRow"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether fields in the PivotTable are sorted in non-default order in the field list.
// Returns:
//   bool  
func (instance *PivotTable) GetFieldListSortAscending()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetFieldListSortAscending"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether fields in the PivotTable are sorted in non-default order in the field list.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetFieldListSortAscending(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetFieldListSortAscending"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Specifies a boolean value that indicates whether drill indicators should be printed.
// Print expand/collapse buttons when displayed on pivottable.
// Returns:
//   bool  
func (instance *PivotTable) GetPrintDrill()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetPrintDrill"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Specifies a boolean value that indicates whether drill indicators should be printed.
// Print expand/collapse buttons when displayed on pivottable.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetPrintDrill(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetPrintDrill"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets and sets the title of the alter text.
// Returns:
//   string  
func (instance *PivotTable) GetAltTextTitle()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotTable_GetAltTextTitle"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets and sets the title of the alter text.
// Parameters:
//   value - string 
// Returns:
//   void  
func (instance *PivotTable) SetAltTextTitle(value string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotTable_SetAltTextTitle"), instance.ptr, C.CString(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the description of the alt text.
// Returns:
//   string  
func (instance *PivotTable) GetAltTextDescription()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotTable_GetAltTextDescription"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the description of the alt text.
// Parameters:
//   value - string 
// Returns:
//   void  
func (instance *PivotTable) SetAltTextDescription(value string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotTable_SetAltTextDescription"), instance.ptr, C.CString(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the name of the PivotTable
// Returns:
//   string  
func (instance *PivotTable) GetName()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotTable_GetName"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the name of the PivotTable
// Parameters:
//   value - string 
// Returns:
//   void  
func (instance *PivotTable) SetName(value string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotTable_SetName"), instance.ptr, C.CString(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets and sets the custom Caption of the Column Header of the PivotTable.
// Returns:
//   string  
func (instance *PivotTable) GetColumnHeaderCaption()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotTable_GetColumnHeaderCaption"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets and sets the custom Caption of the Column Header of the PivotTable.
// Parameters:
//   value - string 
// Returns:
//   void  
func (instance *PivotTable) SetColumnHeaderCaption(value string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotTable_SetColumnHeaderCaption"), instance.ptr, C.CString(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Specifies the indentation increment for compact axis and can be used to set the Report Layout to Compact Form.
// Returns:
//   int32  
func (instance *PivotTable) GetIndent()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotTable_GetIndent"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Specifies the indentation increment for compact axis and can be used to set the Report Layout to Compact Form.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotTable) SetIndent(value int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZD(C.CString("PivotTable_SetIndent"), instance.ptr, C.int(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets and sets custom caption of the Row Header in this PivotTable.
// Returns:
//   string  
func (instance *PivotTable) GetRowHeaderCaption()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotTable_GetRowHeaderCaption"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets and sets custom caption of the Row Header in this PivotTable.
// Parameters:
//   value - string 
// Returns:
//   void  
func (instance *PivotTable) SetRowHeaderCaption(value string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotTable_SetRowHeaderCaption"), instance.ptr, C.CString(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Whether to show data field captions and pivot field captions on the row axis and the column axis in the PivotTable view.
// Returns:
//   bool  
func (instance *PivotTable) GetShowHeaders()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetShowHeaders"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Whether to show data field captions and pivot field captions on the row axis and the column axis in the PivotTable view.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetShowHeaders(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetShowHeaders"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether consider built-in custom list when sort data
// Returns:
//   bool  
func (instance *PivotTable) GetCustomListSort()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetCustomListSort"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether consider built-in custom list when sort data
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetCustomListSort(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetCustomListSort"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the conditional formats of the pivot table.
// Returns:
//   PivotConditionalFormatCollection  
func (instance *PivotTable) GetConditionalFormats()  (*PivotConditionalFormatCollection,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotTable_GetConditionalFormats"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotConditionalFormatCollection{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotConditionalFormatCollection) 

	return result, nil 
}
// Gets and sets the order in which page fields are added to the PivotTable report's layout.
// Returns:
//   int32  
func (instance *PivotTable) GetPageFieldOrder()  (PrintOrderType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotTable_GetPageFieldOrder"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPrintOrderType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Gets and sets the order in which page fields are added to the PivotTable report's layout.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotTable) SetPageFieldOrder(value PrintOrderType)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZK(C.CString("PivotTable_SetPageFieldOrder"), instance.ptr, C.int( int32(value)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the number of page fields in each column or row in the PivotTable report.
// Returns:
//   int32  
func (instance *PivotTable) GetPageFieldWrapCount()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotTable_GetPageFieldWrapCount"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the number of page fields in each column or row in the PivotTable report.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotTable) SetPageFieldWrapCount(value int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZD(C.CString("PivotTable_SetPageFieldWrapCount"), instance.ptr, C.int(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets and sets a user-defined string that is associated with this PivotTable view.
// Returns:
//   string  
func (instance *PivotTable) GetTag()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotTable_GetTag"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets and sets a user-defined string that is associated with this PivotTable view.
// Parameters:
//   value - string 
// Returns:
//   void  
func (instance *PivotTable) SetTag(value string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotTable_SetTag"), instance.ptr, C.CString(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether data for the PivotTable report is saved with the workbook.
// Returns:
//   bool  
func (instance *PivotTable) GetSaveData()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetSaveData"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether data for the PivotTable report is saved with the workbook.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetSaveData(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetSaveData"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether Refresh Data when Opening File.
// Returns:
//   bool  
func (instance *PivotTable) GetRefreshDataOnOpeningFile()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetRefreshDataOnOpeningFile"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether Refresh Data when Opening File.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetRefreshDataOnOpeningFile(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetRefreshDataOnOpeningFile"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the data source type of the pivot table.
// Returns:
//   int32  
func (instance *PivotTable) GetSourceType()  (PivotTableSourceType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotTable_GetSourceType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotTableSourceType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Gets the external connection data sources.
// Returns:
//   []ExternalConnection  
func (instance *PivotTable) GetSourceDataConnections()  ([]ExternalConnection,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZX(C.CString("PivotTable_GetSourceDataConnections"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result:= make([]ExternalConnection, CGoReturnPtr.column_length)
	for i := 0; i < int(CGoReturnPtr.column_length); i++ {
	   offset := uintptr(C.size_t(i)) * uintptr(CGoReturnPtr.size)
	   goObject := &ExternalConnection{}
	   goObject.ptr =unsafe.Pointer(uintptr( unsafe.Pointer(CGoReturnPtr.return_value)) + offset)
	   result[i] = *goObject
	}
	 

	return result, nil 
}
// Gets the names of external source data connections.
// Returns:
//   []string  
func (instance *PivotTable) GetNamesOfSourceDataConnections()  ([]string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZX(C.CString("PivotTable_GetNamesOfSourceDataConnections"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result:= make([]string, CGoReturnPtr.column_length)
	for i := 0; i < int(CGoReturnPtr.column_length); i++ {
	   offset := uintptr(C.size_t(i)) * uintptr(CGoReturnPtr.size)
	   cObject := *(*C.char)(unsafe.Pointer( uintptr( unsafe.Pointer(CGoReturnPtr.return_value)) + offset))
	   goObject :=string(cObject)
	   result[i] = goObject
	}
	 

	return result, nil 
}
// Gets and sets the data source of the pivot table.
// Returns:
//   []string  
func (instance *PivotTable) GetDataSource()  ([]string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZX(C.CString("PivotTable_GetDataSource"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result:= make([]string, CGoReturnPtr.column_length)
	for i := 0; i < int(CGoReturnPtr.column_length); i++ {
	   offset := uintptr(C.size_t(i)) * uintptr(CGoReturnPtr.size)
	   cObject := *(*C.char)(unsafe.Pointer( uintptr( unsafe.Pointer(CGoReturnPtr.return_value)) + offset))
	   goObject :=string(cObject)
	   result[i] = goObject
	}
	 

	return result, nil 
}
// Gets and sets the data source of the pivot table.
// Parameters:
//   value - []string 
// Returns:
//   void  
func (instance *PivotTable) SetDataSource(value []string)  error {
	
	vector_value := make([]*C.char, len(value))
	for i, str := range value {
	cStr := C.CString(str)
	defer C.free(unsafe.Pointer(cStr))
	vector_value[i] = cStr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZAJ(C.CString("PivotTable_SetDataSource"), instance.ptr, unsafe.Pointer(&vector_value[0]), C.int( len(value)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Change data source of the pivot table.
// Parameters:
//   source - []string 
// Returns:
//   void  
func (instance *PivotTable) ChangeDataSource(source []string)  error {
	
	vector_source := make([]*C.char, len(source))
	for i, str := range source {
	cStr := C.CString(str)
	defer C.free(unsafe.Pointer(cStr))
	vector_source[i] = cStr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZAJ(C.CString("PivotTable_ChangeDataSource"), instance.ptr, unsafe.Pointer(&vector_source[0]), C.int( len(source)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Get the data source of this pivot table.
// Returns:
//   []string  
func (instance *PivotTable) GetSource()  ([]string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZX(C.CString("PivotTable_GetSource"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result:= make([]string, CGoReturnPtr.column_length)
	for i := 0; i < int(CGoReturnPtr.column_length); i++ {
	   offset := uintptr(C.size_t(i)) * uintptr(CGoReturnPtr.size)
	   cObject := *(*C.char)(unsafe.Pointer( uintptr( unsafe.Pointer(CGoReturnPtr.return_value)) + offset))
	   goObject :=string(cObject)
	   result[i] = goObject
	}
	 

	return result, nil 
}
// Get the data source of this pivot table.
// Parameters:
//   isOriginal - bool 
// Returns:
//   []string  
func (instance *PivotTable) GetSource_Bool(isoriginal bool)  ([]string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZY(C.CString("PivotTable_GetSource_Boolean"), instance.ptr, C.bool(isoriginal))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result:= make([]string, CGoReturnPtr.column_length)
	for i := 0; i < int(CGoReturnPtr.column_length); i++ {
	   offset := uintptr(C.size_t(i)) * uintptr(CGoReturnPtr.size)
	   cObject := *(*C.char)(unsafe.Pointer( uintptr( unsafe.Pointer(CGoReturnPtr.return_value)) + offset))
	   goObject :=string(cObject)
	   result[i] = goObject
	}
	 

	return result, nil 
}
// Refresh <see cref="PivotCache"/> from data source and calculate data and style for pivot view.
// Parameters:
//   option - PivotTableRefreshOption 
// Returns:
//   int32  
func (instance *PivotTable) Refresh_PivotTableRefreshOption(option *PivotTableRefreshOption)  (PivotRefreshState,  error)  {
	
	var option_ptr unsafe.Pointer = nil
	if option != nil {
	  option_ptr =option.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZNS(C.CString("PivotTable_Refresh_PivotTableRefreshOption"), instance.ptr, option_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotRefreshState(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Refresh <see cref="PivotCache"/> from data source and calculate data and style for pivot view.
// Returns:
//   int32  
func (instance *PivotTable) Refresh()  (PivotRefreshState,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotTable_Refresh"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToPivotRefreshState(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Calculates data of pivottable to cells.
// Returns:
//   void  
func (instance *PivotTable) CalculateData()  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZE(C.CString("PivotTable_CalculateData"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Calculates pivot table with options.
// Parameters:
//   option - PivotTableCalculateOption 
// Returns:
//   []PivotTable  
func (instance *PivotTable) CalculateData_PivotTableCalculateOption(option *PivotTableCalculateOption)  ([]PivotTable,  error)  {
	
	var option_ptr unsafe.Pointer = nil
	if option != nil {
	  option_ptr =option.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZKE(C.CString("PivotTable_CalculateData_PivotTableCalculateOption"), instance.ptr, option_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result:= make([]PivotTable, CGoReturnPtr.column_length)
	for i := 0; i < int(CGoReturnPtr.column_length); i++ {
	   offset := uintptr(C.size_t(i)) * uintptr(CGoReturnPtr.size)
	   goObject := &PivotTable{}
	   goObject.ptr =unsafe.Pointer(uintptr( unsafe.Pointer(CGoReturnPtr.return_value)) + offset)
	   result[i] = *goObject
	}
	 

	return result, nil 
}
// Gets all pivot tables with same pivot cache.
// Returns:
//   []PivotTable  
func (instance *PivotTable) GetPivotTablesWithSamePivotCache()  ([]PivotTable,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZX(C.CString("PivotTable_GetPivotTablesWithSamePivotCache"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result:= make([]PivotTable, CGoReturnPtr.column_length)
	for i := 0; i < int(CGoReturnPtr.column_length); i++ {
	   offset := uintptr(C.size_t(i)) * uintptr(CGoReturnPtr.size)
	   goObject := &PivotTable{}
	   goObject.ptr =unsafe.Pointer(uintptr( unsafe.Pointer(CGoReturnPtr.return_value)) + offset)
	   result[i] = *goObject
	}
	 

	return result, nil 
}
// Clear data and formatting of PivotTable view.
// Returns:
//   void  
func (instance *PivotTable) ClearData()  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZE(C.CString("PivotTable_ClearData"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Clears all filters of this pivot table.
// Returns:
//   void  
func (instance *PivotTable) ClearFilters()  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZE(C.CString("PivotTable_ClearFilters"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Remove all fields from regions.
// Returns:
//   void  
func (instance *PivotTable) ClearAll()  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZE(C.CString("PivotTable_ClearAll"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Calculates pivottable's range.
// Returns:
//   void  
func (instance *PivotTable) CalculateRange()  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZE(C.CString("PivotTable_CalculateRange"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Format all the cell in the pivottable area
// Parameters:
//   style - Style 
// Returns:
//   void  
func (instance *PivotTable) FormatAll(style *Style)  error {
	
	var style_ptr unsafe.Pointer = nil
	if style != nil {
	  style_ptr =style.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZZH(C.CString("PivotTable_FormatAll"), instance.ptr, style_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Format the row data in the pivottable area
// Parameters:
//   row - int32 
//   style - Style 
// Returns:
//   void  
func (instance *PivotTable) FormatRow(row int32, style *Style)  error {
	
	var style_ptr unsafe.Pointer = nil
	if style != nil {
	  style_ptr =style.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZZS(C.CString("PivotTable_FormatRow"), instance.ptr, C.int(row), style_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Formats selected area of the PivotTable.
// Parameters:
//   pivotArea - PivotArea 
//   style - Style 
// Returns:
//   void  
func (instance *PivotTable) Format_PivotArea_Style(pivotarea *PivotArea, style *Style)  error {
	
	var pivotarea_ptr unsafe.Pointer = nil
	if pivotarea != nil {
	  pivotarea_ptr =pivotarea.ptr
	}
	var style_ptr unsafe.Pointer = nil
	if style != nil {
	  style_ptr =style.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZAQ(C.CString("PivotTable_Format_PivotArea_Style"), instance.ptr, pivotarea_ptr, style_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Formats selected area of the PivotTable.
// Parameters:
//   ca - CellArea 
//   style - Style 
// Returns:
//   void  
func (instance *PivotTable) Format_CellArea_Style(ca *CellArea, style *Style)  error {
	
	var ca_ptr unsafe.Pointer = nil
	if ca != nil {
	  ca_ptr =ca.ptr
	}
	var style_ptr unsafe.Pointer = nil
	if style != nil {
	  style_ptr =style.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZAQ(C.CString("PivotTable_Format_CellArea_Style"), instance.ptr, ca_ptr, style_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Formats the cell in the pivottable area
// Parameters:
//   row - int32 
//   column - int32 
//   style - Style 
// Returns:
//   void  
func (instance *PivotTable) Format_Int_Int_Style(row int32, column int32, style *Style)  error {
	
	var style_ptr unsafe.Pointer = nil
	if style != nil {
	  style_ptr =style.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZCV(C.CString("PivotTable_Format_Integer_Integer_Style"), instance.ptr, C.int(row), C.int(column), style_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Select an area of pivot table view.
// Parameters:
//   ca - CellArea 
// Returns:
//   PivotAreaCollection  
func (instance *PivotTable) SelectArea(ca *CellArea)  (*PivotAreaCollection,  error)  {
	
	var ca_ptr unsafe.Pointer = nil
	if ca != nil {
	  ca_ptr =ca.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZDK(C.CString("PivotTable_SelectArea"), instance.ptr, ca_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotAreaCollection{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotAreaCollection) 

	return result, nil 
}
// Show the detail of one item in the data region to a new Table.
// Parameters:
//   rowOffset - int32 
//   columnOffset - int32 
//   newSheet - bool 
//   destRow - int32 
//   destColumn - int32 
// Returns:
//   void  
func (instance *PivotTable) ShowDetail(rowoffset int32, columnoffset int32, newsheet bool, destrow int32, destcolumn int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZOH(C.CString("PivotTable_ShowDetail"), instance.ptr, C.int(rowoffset), C.int(columnoffset), C.bool(newsheet), C.int(destrow), C.int(destcolumn))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets all cell formats applied to this pivot table.
// Returns:
//   PivotTableFormatCollection  
func (instance *PivotTable) GetPivotFormats()  (*PivotTableFormatCollection,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotTable_GetPivotFormats"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotTableFormatCollection{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotTableFormatCollection) 

	return result, nil 
}
// Indicates whether captions of pivot item  on the row area are repeated on each printed page for pivot fields in tabular form.
// Returns:
//   bool  
func (instance *PivotTable) GetRepeatItemsOnEachPrintedPage()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetRepeatItemsOnEachPrintedPage"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether captions of pivot item  on the row area are repeated on each printed page for pivot fields in tabular form.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetRepeatItemsOnEachPrintedPage(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetRepeatItemsOnEachPrintedPage"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether the print titles for the worksheet are set based
// on the PivotTable report. The default value is false.
// Returns:
//   bool  
func (instance *PivotTable) GetPrintTitles()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetPrintTitles"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether the print titles for the worksheet are set based
// on the PivotTable report. The default value is false.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetPrintTitles(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetPrintTitles"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether items in the row and column areas are visible
// when the data area of the PivotTable is empty. The default value is true.
// Returns:
//   bool  
func (instance *PivotTable) GetDisplayImmediateItems()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetDisplayImmediateItems"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether items in the row and column areas are visible
// when the data area of the PivotTable is empty. The default value is true.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetDisplayImmediateItems(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetDisplayImmediateItems"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether this PivotTable is selected.
// Returns:
//   bool  
func (instance *PivotTable) IsSelected()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_IsSelected"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether this PivotTable is selected.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetIsSelected(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetIsSelected"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether the row header in the pivot table should have the style applied.
// Returns:
//   bool  
func (instance *PivotTable) GetShowPivotStyleRowHeader()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetShowPivotStyleRowHeader"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether the row header in the pivot table should have the style applied.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetShowPivotStyleRowHeader(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetShowPivotStyleRowHeader"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether the column header in the pivot table should have the style applied.
// Returns:
//   bool  
func (instance *PivotTable) GetShowPivotStyleColumnHeader()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetShowPivotStyleColumnHeader"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether the column header in the pivot table should have the style applied.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetShowPivotStyleColumnHeader(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetShowPivotStyleColumnHeader"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether row stripe formatting is applied.
// Returns:
//   bool  
func (instance *PivotTable) GetShowPivotStyleRowStripes()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetShowPivotStyleRowStripes"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether row stripe formatting is applied.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetShowPivotStyleRowStripes(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetShowPivotStyleRowStripes"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether stripe formatting is applied for column.
// Returns:
//   bool  
func (instance *PivotTable) GetShowPivotStyleColumnStripes()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetShowPivotStyleColumnStripes"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether stripe formatting is applied for column.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetShowPivotStyleColumnStripes(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetShowPivotStyleColumnStripes"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether the column formatting is applied.
// Returns:
//   bool  
func (instance *PivotTable) GetShowPivotStyleLastColumn()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTable_GetShowPivotStyleLastColumn"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether the column formatting is applied.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTable) SetShowPivotStyleLastColumn(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTable_SetShowPivotStyleLastColumn"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets horizontal page breaks of this pivot table.
// Returns:
//   []int32_t  
func (instance *PivotTable) GetHorizontalPageBreaks()  ([]int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZX(C.CString("PivotTable_GetHorizontalPageBreaks"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result:= make([]int32, CGoReturnPtr.column_length)
	for i := 0; i < int(CGoReturnPtr.column_length); i++ {
	   offset := uintptr(C.size_t(i)) * uintptr(CGoReturnPtr.size)
	   cObject := *(*C.int)(unsafe.Pointer( uintptr( unsafe.Pointer(CGoReturnPtr.return_value)) + offset))
	   goObject :=int32(cObject)
	   result[i] = goObject
	}
	 

	return result, nil 
}
// Layouts the PivotTable view in compact form.
// Returns:
//   void  
func (instance *PivotTable) ShowInCompactForm()  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZE(C.CString("PivotTable_ShowInCompactForm"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Layouts the PivotTable in outline form.
// Returns:
//   void  
func (instance *PivotTable) ShowInOutlineForm()  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZE(C.CString("PivotTable_ShowInOutlineForm"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Layouts the PivotTable in tabular form.
// Returns:
//   void  
func (instance *PivotTable) ShowInTabularForm()  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZE(C.CString("PivotTable_ShowInTabularForm"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the <see cref="Cell"/> object by the display name of PivotField.
// Parameters:
//   displayName - string 
// Returns:
//   Cell  
func (instance *PivotTable) GetCellByDisplayName(displayname string)  (*Cell,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZBU(C.CString("PivotTable_GetCellByDisplayName"), instance.ptr, C.CString(displayname))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &Cell{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeleteCell) 

	return result, nil 
}
// Gets all <see cref="PivotTable"/>s that use this PivotTable as their data source.
// Returns:
//   []PivotTable  
func (instance *PivotTable) GetDependentPivotTables()  ([]PivotTable,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZX(C.CString("PivotTable_GetDependentPivotTables"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result:= make([]PivotTable, CGoReturnPtr.column_length)
	for i := 0; i < int(CGoReturnPtr.column_length); i++ {
	   offset := uintptr(C.size_t(i)) * uintptr(CGoReturnPtr.size)
	   goObject := &PivotTable{}
	   goObject.ptr =unsafe.Pointer(uintptr( unsafe.Pointer(CGoReturnPtr.return_value)) + offset)
	   result[i] = *goObject
	}
	 

	return result, nil 
}
// Exports pivot view as JSON.
// Parameters:
//   options - PivotViewToJsonOptions 
// Returns:
//   string  
func (instance *PivotTable) ExportViewToJson(options *PivotViewToJsonOptions)  (string,  error)  {
	
	var options_ptr unsafe.Pointer = nil
	if options != nil {
	  options_ptr =options.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZIP(C.CString("PivotTable_ExportViewToJson"), instance.ptr, options_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Move one item up or down.
// Parameters:
//   region - int32 
//   nodes - []string 
//   absolute - bool 
//   offset - int32 
// Returns:
//   void  
func (instance *PivotTable) MoveItem(region PivotFieldType, nodes []string, absolute bool, offset int32)  error {
	
	vector_nodes := make([]*C.char, len(nodes))
	for i, str := range nodes {
	cStr := C.CString(str)
	defer C.free(unsafe.Pointer(cStr))
	vector_nodes[i] = cStr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZOI(C.CString("PivotTable_MoveItem"), instance.ptr, C.int( int32(region)), unsafe.Pointer(&vector_nodes[0]), C.int( len(nodes)), C.bool(absolute), C.int(offset))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}



func DeletePivotTable(pivottable *PivotTable){
	println("Delete pivottable")
	if pivottable == nil || pivottable.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivottable, nil)
	C.Delete_CObject(C.CString("Delete_PivotTable"),pivottable.ptr)
	pivottable.ptr = nil
}

// Class PivotTableCalculateOption 

// Rerepsents the options of calculating data of the pivot table.
type PivotTableCalculateOption struct {
	ptr unsafe.Pointer
}

// Default constructor.
func NewPivotTableCalculateOption() ( *PivotTableCalculateOption, error) {
	pivottablecalculateoption := &PivotTableCalculateOption{}
	CGoReturnPtr := C.CellsGoFunctoinZZAA(C.CString("New_PivotTableCalculateOption"),)
	if CGoReturnPtr.error_no == 0 {
		pivottablecalculateoption.ptr = CGoReturnPtr.return_value
		runtime.SetFinalizer(pivottablecalculateoption, DeletePivotTableCalculateOption)
		return pivottablecalculateoption, nil
	} else {
		pivottablecalculateoption.ptr = nil
		err := errors.New(C.GoString(CGoReturnPtr.error_message))
		return pivottablecalculateoption, err
	}	
}

// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotTableCalculateOption) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTableCalculateOption_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether refreshing data source of the pivottable.
// Returns:
//   bool  
func (instance *PivotTableCalculateOption) GetRefreshData()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTableCalculateOption_GetRefreshData"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether refreshing data source of the pivottable.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTableCalculateOption) SetRefreshData(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTableCalculateOption_SetRefreshData"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether refreshing charts are based on this pivot table.
// Returns:
//   bool  
func (instance *PivotTableCalculateOption) GetRefreshCharts()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTableCalculateOption_GetRefreshCharts"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether refreshing charts are based on this pivot table.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTableCalculateOption) SetRefreshCharts(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTableCalculateOption_SetRefreshCharts"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Represents how to reserve missing pivot items.
// Returns:
//   int32  
func (instance *PivotTableCalculateOption) GetReserveMissingPivotItemType()  (ReserveMissingPivotItemType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotTableCalculateOption_GetReserveMissingPivotItemType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToReserveMissingPivotItemType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Represents how to reserve missing pivot items.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotTableCalculateOption) SetReserveMissingPivotItemType(value ReserveMissingPivotItemType)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZK(C.CString("PivotTableCalculateOption_SetReserveMissingPivotItemType"), instance.ptr, C.int( int32(value)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets and set options for refreshing data source to pivot cache.
// Returns:
//   PivotTableRefreshOption  
func (instance *PivotTableCalculateOption) GetRefreshOption()  (*PivotTableRefreshOption,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotTableCalculateOption_GetRefreshOption"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotTableRefreshOption{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotTableRefreshOption) 

	return result, nil 
}
// Gets and set options for refreshing data source to pivot cache.
// Parameters:
//   value - PivotTableRefreshOption 
// Returns:
//   void  
func (instance *PivotTableCalculateOption) SetRefreshOption(value *PivotTableRefreshOption)  error {
	
	var value_ptr unsafe.Pointer = nil
	if value != nil {
	  value_ptr =value.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZZH(C.CString("PivotTableCalculateOption_SetRefreshOption"), instance.ptr, value_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}



func DeletePivotTableCalculateOption(pivottablecalculateoption *PivotTableCalculateOption){
	println("Delete pivottablecalculateoption")
	if pivottablecalculateoption == nil || pivottablecalculateoption.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivottablecalculateoption, nil)
	C.Delete_CObject(C.CString("Delete_PivotTableCalculateOption"),pivottablecalculateoption.ptr)
	pivottablecalculateoption.ptr = nil
}

// Class PivotTableCollection 

// Represents the collection of all the PivotTable objects on the specified worksheet.
type PivotTableCollection struct {
	ptr unsafe.Pointer
}


// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotTableCollection) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTableCollection_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Performs application-defined tasks associated with freeing, releasing, or
// resetting unmanaged resources.
// Returns:
//   void  
func (instance *PivotTableCollection) Dispose()  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZE(C.CString("PivotTableCollection_Dispose"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Adds a new modern PivotTable (since Excel 2007) at the specified worksheet row and column position with default options.
// Parameters:
//   sourceData - string 
//   cellName - string 
// Returns:
//   PivotTable  
func (instance *PivotTableCollection) Add_String_String(sourcedata string, cellname string)  (*PivotTable,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZBS(C.CString("PivotTableCollection_Add_String_String"), instance.ptr, C.CString(sourcedata), C.CString(cellname))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotTable{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotTable) 

	return result, nil 
}
// Adds a new modern PivotTable (since Excel 2007) at the specified worksheet row and column position with default options.
// Parameters:
//   sourceData - string 
//   cellName - string 
//   options - PivotTableCreateOptions 
// Returns:
//   PivotTable  
func (instance *PivotTableCollection) Add_String_String_PivotTableCreateOptions(sourcedata string, cellname string, options *PivotTableCreateOptions)  (*PivotTable,  error)  {
	
	var options_ptr unsafe.Pointer = nil
	if options != nil {
	  options_ptr =options.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZOJ(C.CString("PivotTableCollection_Add_String_String_PivotTableCreateOptions"), instance.ptr, C.CString(sourcedata), C.CString(cellname), options_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotTable{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotTable) 

	return result, nil 
}
// Adds a new modern PivotTable (since Excel 2007) at the specified worksheet row and column position with default options.
// Parameters:
//   sourceData - string 
//   row - int32 
//   column - int32 
// Returns:
//   PivotTable  
func (instance *PivotTableCollection) Add_String_Int_Int(sourcedata string, row int32, column int32)  (*PivotTable,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZOK(C.CString("PivotTableCollection_Add_String_Integer_Integer"), instance.ptr, C.CString(sourcedata), C.int(row), C.int(column))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotTable{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotTable) 

	return result, nil 
}
// Adds a new PivotTable at the specified worksheet row and column position.
// Parameters:
//   sourceData - string 
//   row - int32 
//   column - int32 
//   options - PivotTableCreateOptions 
// Returns:
//   PivotTable  
func (instance *PivotTableCollection) Add_String_Int_Int_PivotTableCreateOptions(sourcedata string, row int32, column int32, options *PivotTableCreateOptions)  (*PivotTable,  error)  {
	
	var options_ptr unsafe.Pointer = nil
	if options != nil {
	  options_ptr =options.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZOL(C.CString("PivotTableCollection_Add_String_Integer_Integer_PivotTableCreateOptions"), instance.ptr, C.CString(sourcedata), C.int(row), C.int(column), options_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotTable{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotTable) 

	return result, nil 
}
// Adds a new PivotTable based on another PivotTable.
// Parameters:
//   pivotTable - PivotTable 
//   destCellName - string 
//   tableName - string 
// Returns:
//   int32  
func (instance *PivotTableCollection) Add_PivotTable_String_String(pivottable *PivotTable, destcellname string, tablename string)  (int32,  error)  {
	
	var pivottable_ptr unsafe.Pointer = nil
	if pivottable != nil {
	  pivottable_ptr =pivottable.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZOM(C.CString("PivotTableCollection_Add_PivotTable_String_String"), instance.ptr, pivottable_ptr, C.CString(destcellname), C.CString(tablename))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Adds a new PivotTable based on another PivotTable.
// Parameters:
//   pivotTable - PivotTable 
//   row - int32 
//   column - int32 
//   tableName - string 
// Returns:
//   int32  
func (instance *PivotTableCollection) Add_PivotTable_Int_Int_String(pivottable *PivotTable, row int32, column int32, tablename string)  (int32,  error)  {
	
	var pivottable_ptr unsafe.Pointer = nil
	if pivottable != nil {
	  pivottable_ptr =pivottable.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZON(C.CString("PivotTableCollection_Add_PivotTable_Integer_Integer_String"), instance.ptr, pivottable_ptr, C.int(row), C.int(column), C.CString(tablename))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Adds a new PivotTable Object to the collection with multiple consolidation ranges as data source.
// Parameters:
//   sourceData - []string 
//   isAutoPage - bool 
//   pageFields - PivotPageFields 
//   destCellName - string 
//   tableName - string 
// Returns:
//   int32  
func (instance *PivotTableCollection) Add_stringArray_Bool_PivotPageFields_String_String(sourcedata []string, isautopage bool, pagefields *PivotPageFields, destcellname string, tablename string)  (int32,  error)  {
	
	vector_sourcedata := make([]*C.char, len(sourcedata))
	for i, str := range sourcedata {
	cStr := C.CString(str)
	defer C.free(unsafe.Pointer(cStr))
	vector_sourcedata[i] = cStr
	}
	var pagefields_ptr unsafe.Pointer = nil
	if pagefields != nil {
	  pagefields_ptr =pagefields.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZOO(C.CString("PivotTableCollection_Add_U16StringArray_Boolean_PivotPageFields_String_String"), instance.ptr, unsafe.Pointer(&vector_sourcedata[0]), C.int( len(sourcedata)), C.bool(isautopage), pagefields_ptr, C.CString(destcellname), C.CString(tablename))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Adds a new PivotTable Object to the collection with multiple consolidation ranges as data source.
// Parameters:
//   sourceData - []string 
//   isAutoPage - bool 
//   pageFields - PivotPageFields 
//   row - int32 
//   column - int32 
//   tableName - string 
// Returns:
//   int32  
func (instance *PivotTableCollection) Add_stringArray_Bool_PivotPageFields_Int_Int_String(sourcedata []string, isautopage bool, pagefields *PivotPageFields, row int32, column int32, tablename string)  (int32,  error)  {
	
	vector_sourcedata := make([]*C.char, len(sourcedata))
	for i, str := range sourcedata {
	cStr := C.CString(str)
	defer C.free(unsafe.Pointer(cStr))
	vector_sourcedata[i] = cStr
	}
	var pagefields_ptr unsafe.Pointer = nil
	if pagefields != nil {
	  pagefields_ptr =pagefields.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZOP(C.CString("PivotTableCollection_Add_U16StringArray_Boolean_PivotPageFields_Integer_Integer_String"), instance.ptr, unsafe.Pointer(&vector_sourcedata[0]), C.int( len(sourcedata)), C.bool(isautopage), pagefields_ptr, C.int(row), C.int(column), C.CString(tablename))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the PivotTable report by index.
// Parameters:
//   index - int32 
// Returns:
//   PivotTable  
func (instance *PivotTableCollection) Get_Int(index int32)  (*PivotTable,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAG(C.CString("PivotTableCollection_Get_Integer"), instance.ptr, C.int(index))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotTable{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotTable) 

	return result, nil 
}
// Gets the PivotTable report by pivottable's name.
// Parameters:
//   name - string 
// Returns:
//   PivotTable  
func (instance *PivotTableCollection) Get_String(name string)  (*PivotTable,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZBU(C.CString("PivotTableCollection_Get_String"), instance.ptr, C.CString(name))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotTable{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotTable) 

	return result, nil 
}
// Gets the <see cref="PivotTable"/> locates in the cell.
// Parameters:
//   row - int32 
//   column - int32 
// Returns:
//   PivotTable  
func (instance *PivotTableCollection) Get_Int_Int(row int32, column int32)  (*PivotTable,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZBH(C.CString("PivotTableCollection_Get_Integer_Integer"), instance.ptr, C.int(row), C.int(column))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotTable{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotTable) 

	return result, nil 
}
// Clears all pivot tables.
// Returns:
//   void  
func (instance *PivotTableCollection) Clear()  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZE(C.CString("PivotTableCollection_Clear"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Deletes the specified PivotTable and delete the PivotTable data
// Parameters:
//   pivotTable - PivotTable 
// Returns:
//   void  
func (instance *PivotTableCollection) Remove_PivotTable(pivottable *PivotTable)  error {
	
	var pivottable_ptr unsafe.Pointer = nil
	if pivottable != nil {
	  pivottable_ptr =pivottable.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZZH(C.CString("PivotTableCollection_Remove_PivotTable"), instance.ptr, pivottable_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Deletes the specified PivotTable
// Parameters:
//   pivotTable - PivotTable 
//   keepData - bool 
// Returns:
//   void  
func (instance *PivotTableCollection) Remove_PivotTable_Bool(pivottable *PivotTable, keepdata bool)  error {
	
	var pivottable_ptr unsafe.Pointer = nil
	if pivottable != nil {
	  pivottable_ptr =pivottable.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZAP(C.CString("PivotTableCollection_Remove_PivotTable_Boolean"), instance.ptr, pivottable_ptr, C.bool(keepdata))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Deletes the PivotTable at the specified index and delete the PivotTable data
// Parameters:
//   index - int32 
// Returns:
//   void  
func (instance *PivotTableCollection) RemoveAt_Int(index int32)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZD(C.CString("PivotTableCollection_RemoveAt_Integer"), instance.ptr, C.int(index))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Deletes the PivotTable at the specified index
// Parameters:
//   index - int32 
//   keepData - bool 
// Returns:
//   void  
func (instance *PivotTableCollection) RemoveAt_Int_Bool(index int32, keepdata bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZCU(C.CString("PivotTableCollection_RemoveAt_Integer_Boolean"), instance.ptr, C.int(index), C.bool(keepdata))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the number of elements contained in the instance.
// Returns:
//   int32  
func (instance *PivotTableCollection) GetCount()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotTableCollection_GetCount"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}



func DeletePivotTableCollection(pivottablecollection *PivotTableCollection){
	println("Delete pivottablecollection")
	if pivottablecollection == nil || pivottablecollection.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivottablecollection, nil)
	C.Delete_CObject(C.CString("Delete_PivotTableCollection"),pivottablecollection.ptr)
	pivottablecollection.ptr = nil
}

// Class PivotTableCreateOptions 

// Options for creating a new PivotTable.
type PivotTableCreateOptions struct {
	ptr unsafe.Pointer
}

// Default constructor.
func NewPivotTableCreateOptions() ( *PivotTableCreateOptions, error) {
	pivottablecreateoptions := &PivotTableCreateOptions{}
	CGoReturnPtr := C.CellsGoFunctoinZZAA(C.CString("New_PivotTableCreateOptions"),)
	if CGoReturnPtr.error_no == 0 {
		pivottablecreateoptions.ptr = CGoReturnPtr.return_value
		runtime.SetFinalizer(pivottablecreateoptions, DeletePivotTableCreateOptions)
		return pivottablecreateoptions, nil
	} else {
		pivottablecreateoptions.ptr = nil
		err := errors.New(C.GoString(CGoReturnPtr.error_message))
		return pivottablecreateoptions, err
	}	
}

// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotTableCreateOptions) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTableCreateOptions_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets or sets the name of the new PivotTable report.
// Returns:
//   string  
func (instance *PivotTableCreateOptions) GetTableName()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotTableCreateOptions_GetTableName"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets or sets the name of the new PivotTable report.
// Parameters:
//   value - string 
// Returns:
//   void  
func (instance *PivotTableCreateOptions) SetTableName(value string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotTableCreateOptions_SetTableName"), instance.ptr, C.CString(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets or sets a value indicating whether to share the same data source with existing pivot tables.
// Default value is true.
// Returns:
//   bool  
func (instance *PivotTableCreateOptions) GetUseSameSource()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTableCreateOptions_GetUseSameSource"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets or sets a value indicating whether to share the same data source with existing pivot tables.
// Default value is true.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTableCreateOptions) SetUseSameSource(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTableCreateOptions_SetUseSameSource"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets or sets a value indicating whether to create classic Excel 97-2003 style PivotTable.
// Returns:
//   bool  
func (instance *PivotTableCreateOptions) IsXlsClassic()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTableCreateOptions_IsXlsClassic"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets or sets a value indicating whether to create classic Excel 97-2003 style PivotTable.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTableCreateOptions) SetIsXlsClassic(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTableCreateOptions_SetIsXlsClassic"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}



func DeletePivotTableCreateOptions(pivottablecreateoptions *PivotTableCreateOptions){
	println("Delete pivottablecreateoptions")
	if pivottablecreateoptions == nil || pivottablecreateoptions.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivottablecreateoptions, nil)
	C.Delete_CObject(C.CString("Delete_PivotTableCreateOptions"),pivottablecreateoptions.ptr)
	pivottablecreateoptions.ptr = nil
}

// Class PivotTableFormat 

// Represents the format defined in the PivotTable.
type PivotTableFormat struct {
	ptr unsafe.Pointer
}


// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotTableFormat) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTableFormat_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the pivot area.
// Returns:
//   PivotArea  
func (instance *PivotTableFormat) GetPivotArea()  (*PivotArea,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotTableFormat_GetPivotArea"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotArea{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotArea) 

	return result, nil 
}
// Gets the formatted style.
// Returns:
//   Style  
func (instance *PivotTableFormat) GetStyle()  (*Style,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZI(C.CString("PivotTableFormat_GetStyle"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &Style{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeleteStyle) 

	return result, nil 
}
// Sets the style of the pivot area.
// Parameters:
//   style - Style 
// Returns:
//   void  
func (instance *PivotTableFormat) SetStyle(style *Style)  error {
	
	var style_ptr unsafe.Pointer = nil
	if style != nil {
	  style_ptr =style.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZZH(C.CString("PivotTableFormat_SetStyle"), instance.ptr, style_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}



func DeletePivotTableFormat(pivottableformat *PivotTableFormat){
	println("Delete pivottableformat")
	if pivottableformat == nil || pivottableformat.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivottableformat, nil)
	C.Delete_CObject(C.CString("Delete_PivotTableFormat"),pivottableformat.ptr)
	pivottableformat.ptr = nil
}

// Class PivotTableFormatCollection 

// Represents the collection of formats applied to PivotTable.
type PivotTableFormatCollection struct {
	ptr unsafe.Pointer
}


// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotTableFormatCollection) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTableFormatCollection_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets the format by the index.
// Parameters:
//   index - int32 
// Returns:
//   PivotTableFormat  
func (instance *PivotTableFormatCollection) Get(index int32)  (*PivotTableFormat,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZAG(C.CString("PivotTableFormatCollection_Get"), instance.ptr, C.int(index))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotTableFormat{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotTableFormat) 

	return result, nil 
}
// Add a <see cref="PivotTableFormat"/>.
// Returns:
//   int32  
func (instance *PivotTableFormatCollection) Add()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotTableFormatCollection_Add"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}
// Formats the cell in the pivottable area
// Parameters:
//   row - int32 
//   column - int32 
//   style - Style 
// Returns:
//   void  
func (instance *PivotTableFormatCollection) Format_Int_Int_Style(row int32, column int32, style *Style)  error {
	
	var style_ptr unsafe.Pointer = nil
	if style != nil {
	  style_ptr =style.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZCV(C.CString("PivotTableFormatCollection_Format_Integer_Integer_Style"), instance.ptr, C.int(row), C.int(column), style_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Formats selected area.
// Parameters:
//   axisType - int32 
//   fieldPosition - int32 
//   subtotalType - int32 
//   selectionType - int32 
//   isGrandRow - bool 
//   isGrandColumn - bool 
//   style - Style 
// Returns:
//   PivotTableFormat  
func (instance *PivotTableFormatCollection) FormatArea(axistype PivotFieldType, fieldposition int32, subtotaltype PivotFieldSubtotalType, selectiontype PivotTableSelectionType, isgrandrow bool, isgrandcolumn bool, style *Style)  (*PivotTableFormat,  error)  {
	
	var style_ptr unsafe.Pointer = nil
	if style != nil {
	  style_ptr =style.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZOQ(C.CString("PivotTableFormatCollection_FormatArea"), instance.ptr, C.int( int32(axistype)), C.int(fieldposition), C.int( int32(subtotaltype)), C.int( int32(selectiontype)), C.bool(isgrandrow), C.bool(isgrandcolumn), style_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  nil, err
	}
	result := &PivotTableFormat{}
	result.ptr = CGoReturnPtr.return_value 
	 runtime.SetFinalizer(result, DeletePivotTableFormat) 

	return result, nil 
}
// Formats selected area of the PivotTable.
// Parameters:
//   pivotArea - PivotArea 
//   style - Style 
// Returns:
//   void  
func (instance *PivotTableFormatCollection) Format_PivotArea_Style(pivotarea *PivotArea, style *Style)  error {
	
	var pivotarea_ptr unsafe.Pointer = nil
	if pivotarea != nil {
	  pivotarea_ptr =pivotarea.ptr
	}
	var style_ptr unsafe.Pointer = nil
	if style != nil {
	  style_ptr =style.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZAQ(C.CString("PivotTableFormatCollection_Format_PivotArea_Style"), instance.ptr, pivotarea_ptr, style_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Formats selected area of the PivotTable.
// Parameters:
//   ca - CellArea 
//   style - Style 
// Returns:
//   void  
func (instance *PivotTableFormatCollection) Format_CellArea_Style(ca *CellArea, style *Style)  error {
	
	var ca_ptr unsafe.Pointer = nil
	if ca != nil {
	  ca_ptr =ca.ptr
	}
	var style_ptr unsafe.Pointer = nil
	if style != nil {
	  style_ptr =style.ptr
	}

	CGoReturnPtr := C.CellsGoFunctoinZZAQ(C.CString("PivotTableFormatCollection_Format_CellArea_Style"), instance.ptr, ca_ptr, style_ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets the number of elements contained in the instance.
// Returns:
//   int32  
func (instance *PivotTableFormatCollection) GetCount()  (int32,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZC(C.CString("PivotTableFormatCollection_GetCount"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result := int32(CGoReturnPtr.return_value) 

	return result, nil 
}



func DeletePivotTableFormatCollection(pivottableformatcollection *PivotTableFormatCollection){
	println("Delete pivottableformatcollection")
	if pivottableformatcollection == nil || pivottableformatcollection.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivottableformatcollection, nil)
	C.Delete_CObject(C.CString("Delete_PivotTableFormatCollection"),pivottableformatcollection.ptr)
	pivottableformatcollection.ptr = nil
}

// Class PivotTableRefreshOption 

// Represents the options of refreshing data source of the pivot table.
type PivotTableRefreshOption struct {
	ptr unsafe.Pointer
}

// Represents the options of refreshing data source of the pivot table.
func NewPivotTableRefreshOption() ( *PivotTableRefreshOption, error) {
	pivottablerefreshoption := &PivotTableRefreshOption{}
	CGoReturnPtr := C.CellsGoFunctoinZZAA(C.CString("New_PivotTableRefreshOption"),)
	if CGoReturnPtr.error_no == 0 {
		pivottablerefreshoption.ptr = CGoReturnPtr.return_value
		runtime.SetFinalizer(pivottablerefreshoption, DeletePivotTableRefreshOption)
		return pivottablerefreshoption, nil
	} else {
		pivottablerefreshoption.ptr = nil
		err := errors.New(C.GoString(CGoReturnPtr.error_message))
		return pivottablerefreshoption, err
	}	
}

// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotTableRefreshOption) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTableRefreshOption_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Represents how to reserve missing pivot items.
// Returns:
//   int32  
func (instance *PivotTableRefreshOption) GetReserveMissingPivotItemType()  (ReserveMissingPivotItemType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotTableRefreshOption_GetReserveMissingPivotItemType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToReserveMissingPivotItemType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Represents how to reserve missing pivot items.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotTableRefreshOption) SetReserveMissingPivotItemType(value ReserveMissingPivotItemType)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZK(C.CString("PivotTableRefreshOption_SetReserveMissingPivotItemType"), instance.ptr, C.int( int32(value)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether to keep pivot items' original order as old data source.
// Returns:
//   bool  
func (instance *PivotTableRefreshOption) IsKeepOriginalOrder()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTableRefreshOption_IsKeepOriginalOrder"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether to keep pivot items' original order as old data source.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTableRefreshOption) SetIsKeepOriginalOrder(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTableRefreshOption_SetIsKeepOriginalOrder"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates whether to keep cached local group data if the maximum and minimum values remain unchanged.
// The default value is false which means refreshing group with local setting.
// Returns:
//   bool  
func (instance *PivotTableRefreshOption) GetKeepCachedLocalGroupData()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotTableRefreshOption_GetKeepCachedLocalGroupData"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates whether to keep cached local group data if the maximum and minimum values remain unchanged.
// The default value is false which means refreshing group with local setting.
// Parameters:
//   value - bool 
// Returns:
//   void  
func (instance *PivotTableRefreshOption) SetKeepCachedLocalGroupData(value bool)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZB(C.CString("PivotTableRefreshOption_SetKeepCachedLocalGroupData"), instance.ptr, C.bool(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Gets and sets the type of significant digits for outputting numeric
// values in this workbook. Default value is <see cref="CellsHelper.SignificantDigitsType"/>.
// Returns:
//   int32  
func (instance *PivotTableRefreshOption) GetSignificantDigitsType()  (SignificantDigitsType,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZJ(C.CString("PivotTableRefreshOption_GetSignificantDigitsType"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  0, err
	}
	result , err := Int32ToSignificantDigitsType(int32(CGoReturnPtr.return_value)) 
	if err != nil {
		return 0, err
	}

	return result, nil 
}
// Gets and sets the type of significant digits for outputting numeric
// values in this workbook. Default value is <see cref="CellsHelper.SignificantDigitsType"/>.
// Parameters:
//   value - int32 
// Returns:
//   void  
func (instance *PivotTableRefreshOption) SetSignificantDigitsType(value SignificantDigitsType)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZK(C.CString("PivotTableRefreshOption_SetSignificantDigitsType"), instance.ptr, C.int( int32(value)))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}



func DeletePivotTableRefreshOption(pivottablerefreshoption *PivotTableRefreshOption){
	println("Delete pivottablerefreshoption")
	if pivottablerefreshoption == nil || pivottablerefreshoption.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivottablerefreshoption, nil)
	C.Delete_CObject(C.CString("Delete_PivotTableRefreshOption"),pivottablerefreshoption.ptr)
	pivottablerefreshoption.ptr = nil
}

// Class PivotViewToJsonOptions 

// The options of exporting pivot view as json.
type PivotViewToJsonOptions struct {
	ptr unsafe.Pointer
}

// The options for exporting pivot view to JSON.
func NewPivotViewToJsonOptions() ( *PivotViewToJsonOptions, error) {
	pivotviewtojsonoptions := &PivotViewToJsonOptions{}
	CGoReturnPtr := C.CellsGoFunctoinZZAA(C.CString("New_PivotViewToJsonOptions"),)
	if CGoReturnPtr.error_no == 0 {
		pivotviewtojsonoptions.ptr = CGoReturnPtr.return_value
		runtime.SetFinalizer(pivotviewtojsonoptions, DeletePivotViewToJsonOptions)
		return pivotviewtojsonoptions, nil
	} else {
		pivotviewtojsonoptions.ptr = nil
		err := errors.New(C.GoString(CGoReturnPtr.error_message))
		return pivotviewtojsonoptions, err
	}	
}

// Checks whether the implementation object is nullptr.
// Returns:
//   bool  
func (instance *PivotViewToJsonOptions) IsNull()  (bool,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZA(C.CString("PivotViewToJsonOptions_IsNull"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  true, err
	}
	result := bool(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets and sets the file which stores exported JSON.
// Returns:
//   string  
func (instance *PivotViewToJsonOptions) GetFileName()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotViewToJsonOptions_GetFileName"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Gets and sets the file which stores exported JSON.
// Parameters:
//   value - string 
// Returns:
//   void  
func (instance *PivotViewToJsonOptions) SetFileName(value string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotViewToJsonOptions_SetFileName"), instance.ptr, C.CString(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}
// Indicates the indent.
// Returns:
//   string  
func (instance *PivotViewToJsonOptions) GetIndent()  (string,  error)  {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZL(C.CString("PivotViewToJsonOptions_GetIndent"), instance.ptr)
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  "", err
	}
	result := C.GoString(CGoReturnPtr.return_value) 

	return result, nil 
}
// Indicates the indent.
// Parameters:
//   value - string 
// Returns:
//   void  
func (instance *PivotViewToJsonOptions) SetIndent(value string)  error {
	
	CGoReturnPtr := C.CellsGoFunctoinZZZM(C.CString("PivotViewToJsonOptions_SetIndent"), instance.ptr, C.CString(value))
	if CGoReturnPtr.error_no != 0 {
		err := errors.New(C.GoString(CGoReturnPtr.error_message))	
		return  err
	}

	return nil 
}



func DeletePivotViewToJsonOptions(pivotviewtojsonoptions *PivotViewToJsonOptions){
	println("Delete pivotviewtojsonoptions")
	if pivotviewtojsonoptions == nil || pivotviewtojsonoptions.ptr == nil {
		return
	}
	runtime.SetFinalizer(pivotviewtojsonoptions, nil)
	C.Delete_CObject(C.CString("Delete_PivotViewToJsonOptions"),pivotviewtojsonoptions.ptr)
	pivotviewtojsonoptions.ptr = nil
}
