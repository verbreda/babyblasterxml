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
    uint32_t startPos;
    uint32_t width;

    Align align;
    
    ColumnDef()
    {
        hdr1 = "";
        hdr2 = "";
        startPos = 0;
        width = 0;
        align = AlignLeft;
    }

    ColumnDef(std::string _hdr1, uint32_t _startPos, uint32_t _width, Align _align) : 
        hdr1(_hdr1), startPos(_startPos), width(_width), align(_align)
    {
        hdr2 = "";
    }
    ColumnDef(std::string _hdr1, std::string _hdr2, uint32_t _startPos, uint32_t _width, Align _align) : 
        hdr1(_hdr1), hdr2(_hdr2), startPos(_startPos), width(_width), align(_align)
    {
        
    }
};

struct CellDef
{
    std::string data;
    ThemeColor fg;
    ThemeColor bg;

    CellDef()
    {
        data = "";
        fg = THEME_COLOR_NORMAL_FG;
        bg = THEME_COLOR_PRIMARY_BG;
    }
};



class TableDef
{
    protected:
    
    ConfigData &m_config;

    std::vector<ColumnDef> m_columns;
    uint32_t m_rowCount;
    uint32_t m_columnCount;
    uint32_t m_tableWidth = 0;
    uint32_t m_hdrCount;

    uint32_t m_selectedRow;

    bool m_rowSelect =  true;
    uint32_t m_columnSelect = 1;

    std::vector<CellDef> m_data;
    
    public:

    TableDef(ConfigData &config, uint32_t rows, uint32_t cols);

    void ClearData(void);
    void ClearRow(uint32_t row);

    void SetCellColor(uint32_t row, uint32_t col, ThemeColor fg, ThemeColor bg);
    void SetCellForeColor(uint32_t row, uint32_t col, ThemeColor fg);
    void SetCellBackColor(uint32_t row, uint32_t col, ThemeColor bg);

    void SetSelectedRow(uint32_t row);
    void SetRowSelect(bool rowSelect);
    void SetSelectedColumn(uint32_t colIdx);

    void SetRowColor(uint32_t row, ThemeColor fg, ThemeColor bg);
    void SetRowForeColor(uint32_t row, ThemeColor fg);

    ThemeColor GetCellColor(uint32_t row, uint32_t col);
    ThemeColor GetCellBackground(uint32_t row, uint32_t col);

    void SetData(uint32_t row, uint32_t col, std::string val);
    std::string GetData(uint32_t row, uint32_t col);

    uint32_t ColumnWidth(uint32_t idx);
    uint32_t ColumnAlignment(uint32_t idx);
    uint32_t ColumnStartPos(uint32_t idx);
    std::string ColumnHdr1(uint32_t idx);
    std::string ColumnHdr2(uint32_t idx);

    void SetColumn(uint32_t idx, std::string hdr1, uint32_t width, Align align);
    void SetColumn(uint32_t idx, std::string hdr1, std::string hdr2, uint32_t width, Align align);

    void SetColumnLabel(uint32_t idx, std::string hdr1);
    void SetColumnLabel(uint32_t idx, std::string hdr1, std::string hdr2);

    uint32_t ColumnCount(void);
    uint32_t RowCount(void);
    uint32_t TableWidth(void);
    uint32_t HeaderCount(void) { return m_hdrCount; }

    void DrawHeaders(WINDOW *pWin);
    void DrawData(WINDOW *pWin);
};



#endif