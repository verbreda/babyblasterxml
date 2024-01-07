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


#ifndef TABLE_H
#define TABLE_H

#include "common.h"

#include <vector>
#include <string>

#include "draw_common.h"
#include "config.h"

enum Align
{
    AlignLeft,
    AlignCenter,
    AlignRight
};
struct ColumnDef
{
    std::string hdr1;
    std::string hdr2;
    uint32_t width;
    Align align;
};

class TableDef
{
    uint32_t m_viewRowCount;
    uint32_t m_viewColCount;
    uint32_t m_scrollStartIdx;

    protected:
    
    ConfigData &m_config;
    
    public:

    TableDef(ConfigData &config, uint32_t rows, uint32_t cols);

    uint32_t GetViewRowCount(void) { return m_viewColCount; }

    virtual int32_t GetSelectedIdx(void) = 0;
    virtual bool IsCellSelected(uint32_t rowIdx, uint32_t colIdx) { return false; }

    uint32_t GetColumnStartPos(uint32_t colIdx);
    uint32_t GetTableWidth(void);

    void DrawHeaders(WINDOW *pWin);
    void DrawData(WINDOW *pWin);
    void DrawEntry(WINDOW *pWin, uint32_t entryIdx, uint32_t row);

    virtual uint32_t GetColumnWidth(uint32_t colIdx) = 0;
    virtual Align GetColumnAlignment(uint32_t colIdx) = 0;
    
    virtual std::string GetColumnHeader1(uint32_t colIdx) = 0;
    virtual std::string GetColumnHeader2(uint32_t colIdx) { return ""; }

    virtual uint32_t GetRowCount(void) = 0;
    virtual uint32_t GetColumnCount(void) = 0;
    virtual std::string GetCellStringData(uint32_t entryIdx, uint32_t line, uint32_t colIdx) = 0;
    virtual uint32_t GetHeaderCount(void) { return 1; }
    virtual uint32_t GetRowsPerEntry(void) { return 1; }
    virtual ThemeColor GetCellForeColor(uint32_t entryIdx, uint32_t line, uint32_t colIdx) = 0;
    virtual ThemeColor GetCellBackColor(uint32_t entryIdx, uint32_t line, uint32_t colIdx) { return THEME_COLOR_PRIMARY_BG; }

};



#endif