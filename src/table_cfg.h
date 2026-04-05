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

#ifndef TABLE_CFG_H
#define TABLE_CFG_H

#include "common.h"

#include <colors.h>
#include <string>
#include <vector>
#include <cstring>

#define TABLE_MAX_FIELDS 10

struct TableFieldHeader
{
    Color_t fgColor;
    Color_t bgColor;
    std::string label;
    Align align;
};

struct TableRecordRow
{
    Color_t fgColor;
    Color_t bgColor;
    std::string dataField;
    Align align;
};

struct TableFieldDef
{
    TableFieldHeader header1;
    TableFieldHeader header2;

    TableRecordRow recordRow1;
    TableRecordRow recordRow2;

    uint32_t fieldWidth;
};

struct TableRecordData
{
    std::string dataRow1;
    std::string dataRow2;
};



class TableConfig : public std::vector<TableFieldDef>
{
    std::string name;
    uint32_t rowsPerRecord;

    public:

    TableConfig(const std::string &name) : name(name), rowsPerRecord(1)
    {
    }

    const std::string &GetName() const
    {
        return name;
    }

    TableFieldDef *AddField(uint32_t fieldWidth,
        const std::string &label,
        Align labelAlign,
        const std::string &dataField,
        Align dataAlign);

    TableFieldDef *AddField(uint32_t fieldWidth,
        const std::string &label1,
        Align label1Align,
        const std::string &data1Field,
        Align data1Align,
        const std::string &label2,
        Align label2Align,
        const std::string &data2Field,
        Align data2Align);

    uint32_t CalcTableWidth(void);
    uint32_t CalcFieldStartPos(uint32_t fieldIdx);

    uint32_t GetRowsPerRecord() const
    {
        return rowsPerRecord;
    }
};

class TableData
{
    uint32_t recordCnt;

    TableConfig *m_pConfig;
    TableRecordData m_records[TABLE_MAX_FIELDS];

  public:
    TableData()
    {
        m_pConfig = NULL;
        recordCnt = 0;
    }

    void SetConfig(TableConfig *pConfig)
    {
        recordCnt = 0;
        m_pConfig = pConfig;
    }
};


#endif