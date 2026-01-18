/*
The MIT License (MIT)

Copyright (c) 2023 David Verbree

Permission is hereby granted, free of charge, to any person obtaining a copy of 
this software and associated documentation files (the "Software"), to deal in 
the Software without restriction, including without limitation the rights to 
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
the Software, and to permit persons to whom the Software is furnished to do so, 
subject to the following conditions:

The above copyright notice and this permission notice shall be included in all 
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR 
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, 
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE 
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER 
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, 
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE 
SOFTWARE.
*/

#include "table_cfg.h"
#include <array>


#define COL_GAP 2

TableFieldDef * TableConfig::AddField(uint32_t fieldWidth, std::string label, Align labelAlign, 
    std::string dataField, Align dataAlign)
{
    TableFieldDef * pTableFieldDef = NULL;
    if(fieldCnt < TABLE_MAX_FIELDS)
    {
        pTableFieldDef = &fields[fieldCnt];

        pTableFieldDef->fieldWidth = fieldWidth;
        pTableFieldDef->header1.label = label;
        pTableFieldDef->header1.align = labelAlign;
        pTableFieldDef->header2.label = "";
        pTableFieldDef->header2.align = labelAlign;

        pTableFieldDef->recordRow1.dataField = dataField;
        pTableFieldDef->recordRow1.align = dataAlign;
        pTableFieldDef->recordRow2.dataField = "";
        pTableFieldDef->recordRow2.align = dataAlign;

        fieldCnt++;
    }
    
    return pTableFieldDef;
}

TableFieldDef * TableConfig::AddField(uint32_t fieldWidth, 
    std::string label1, Align label1Align, 
    std::string data1Field, Align data1Align,
    std::string label2, Align label2Align, 
    std::string data2Field, Align data2Align)
{
    TableFieldDef * pTableFieldDef = NULL;
    if(fieldCnt < TABLE_MAX_FIELDS)
    {
        rowsPerRecord = 2;
        pTableFieldDef = &fields[fieldCnt];
        pTableFieldDef->fieldWidth = fieldWidth;
        pTableFieldDef->header1.label = label1;
        pTableFieldDef->header1.align = label1Align;
        pTableFieldDef->header1.fgColor = ColorDefault;
        pTableFieldDef->header1.bgColor = ColorDefault;
        pTableFieldDef->header2.label = label2;
        pTableFieldDef->header2.align = label2Align;
        pTableFieldDef->header2.fgColor = ColorDefault;
        pTableFieldDef->header2.bgColor = ColorDefault;

        pTableFieldDef->recordRow1.dataField = data1Field;
        pTableFieldDef->recordRow1.fgColor = ColorDefault;
        pTableFieldDef->recordRow1.bgColor = ColorDefault;
        pTableFieldDef->recordRow1.align = data1Align;
        pTableFieldDef->recordRow2.dataField = data2Field;
        pTableFieldDef->recordRow2.fgColor = ColorDefault;
        pTableFieldDef->recordRow2.bgColor = ColorDefault;
        pTableFieldDef->recordRow2.align = data2Align;

        fieldCnt++;
    }
    
    return pTableFieldDef;
}


uint32_t TableConfig::CalcTableWidth(void)
{
    uint32_t tableWidth = 0;
    for(uint32_t c = 0; c < fieldCnt; c++)
    {
        if(c>0)
        {
            tableWidth += COL_GAP;
        }
        tableWidth += fields[c].fieldWidth;
    }
    return tableWidth;
}

uint32_t TableConfig::CalcFieldStartPos(uint32_t fieldIdx)
{
    uint32_t startPos = 0;

    for(uint32_t c = 0; c < fieldIdx; c++)
    {
        startPos += fields[c].fieldWidth;
        startPos += COL_GAP;
    }
    
    return startPos;
}

Align StrToAlign(std::string str)
{
    if(str == "center")
    {
        return AlignCenter;
    }
    else if(str == "left")
    {
        return AlignLeft;
    }
    else if(str == "right")
    {
        return AlignRight;
    }
    else
    {
        return AlignCenter;
    }
    
}
