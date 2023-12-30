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

#include "table.h"
#include <array>

TableDef::TableDef(ConfigData &config, uint32_t rows, uint32_t cols) : m_config(config)
{
    m_selectedRow = 0;
    if((int)rows > LINES-5)
    {
        throw std::invalid_argument("TableDef: rows must be <= LINES");
    }
    if((int)cols > COLS)
    {
        throw std::invalid_argument("TableDef: cols must be <= COLS");
    }

    m_hdrCount = 1;

    m_rowCount = rows;
    m_columnCount = cols;
    m_data.resize(m_rowCount * m_columnCount);
    m_columns.resize(cols);

    m_rowSelect =  true;
    m_columnSelect = 1;
}
void TableDef::SetRowSelect(bool rowSelect)
{
    m_rowSelect = rowSelect;
}

void TableDef::SetSelectedColumn(uint32_t colIdx)
{
    m_columnSelect = colIdx;
}

void TableDef::ClearRow(uint32_t row)
{
    if(row >= m_rowCount)
    {
        throw std::invalid_argument("ClearRow: invalid row index");
    }

    for(uint32_t colIdx = 0; colIdx < ColumnCount(); colIdx++)
    {
        SetCellColor(row, colIdx, THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
        SetData(row, colIdx, "");
    }
}

void TableDef::ClearData(void)
{
    for(uint32_t row = 0; row < RowCount(); row++)
    {
        ClearRow(row);
    }
}

void TableDef::SetData(uint32_t row, uint32_t col, std::string val)
{
    if((row < RowCount()) && (col < ColumnCount()))
    {
        m_data[row*m_columnCount+col].data = val;
    }
    else
    {
        throw std::invalid_argument("SetData: invalid row/col index");
    }
}

void TableDef::SetRowColor(uint32_t row, ThemeColor fg, ThemeColor bg)
{
    for(uint32_t colIdx = 0; colIdx < ColumnCount(); colIdx++)
    {
        SetCellColor(row, colIdx, fg, bg);
    }
}

void TableDef::SetSelectedRow(uint32_t row)
{
    m_selectedRow = row;
}

void TableDef::SetRowForeColor(uint32_t row, ThemeColor fg)
{
    for(uint32_t colIdx = 0; colIdx < ColumnCount(); colIdx++)
    {
        SetCellForeColor(row, colIdx, fg);
    }
}

void TableDef::SetCellColor(uint32_t row, uint32_t col, ThemeColor fg, ThemeColor bg)
{
    if((row < RowCount()) && (col < ColumnCount()))
    {
        m_data[row*m_columnCount+col].fg = fg;
        m_data[row*m_columnCount+col].bg = bg;
    }
    else
    {
        throw std::invalid_argument("SetCellColor: invalid row/col index");
    }
}

void TableDef::SetCellForeColor(uint32_t row, uint32_t col, ThemeColor fg)
{
    if((row < RowCount()) && (col < ColumnCount()))
    {
        m_data[row*m_columnCount+col].fg = fg;
    }
    else
    {
        throw std::invalid_argument("SetCellColor: invalid row/col index");
    }
}

void TableDef::SetCellBackColor(uint32_t row, uint32_t col, ThemeColor bg)
{
    if((row < RowCount()) && (col < ColumnCount()))
    {
        m_data[row*m_columnCount+col].bg = bg;
    }
    else
    {
        throw std::invalid_argument("SetCellColor: invalid row/col index");
    }
}

ThemeColor TableDef::GetCellColor(uint32_t row, uint32_t col)
{
    if((row >= RowCount()) || (col >= ColumnCount()))
    {
        throw std::invalid_argument("GetCellColor: invalid row/col index");
    }

    return m_data[row*m_columnCount+col].fg;
}
ThemeColor TableDef::GetCellBackground(uint32_t row, uint32_t col)
{
    if((row >= RowCount()) || (col >= ColumnCount()))
    {
        throw std::invalid_argument("GetCellBackground: invalid row/col index");
    }

    return m_data[row*m_columnCount+col].bg;
}


std::string TableDef::GetData(uint32_t row, uint32_t col)
{
    if((row >= RowCount()) || (col >= ColumnCount()))
    {
        throw std::invalid_argument("GetData: invalid row/col index");
    }

    return m_data[row*m_columnCount + col].data;
}

uint32_t TableDef::ColumnWidth(uint32_t idx)
{
    if(idx < m_columns.size())
    {
        return m_columns[idx].width;
    }

    throw std::invalid_argument("ColumnWidth: invalid col index");
    return 0;
}

uint32_t TableDef::ColumnAlignment(uint32_t idx)
{
    if(idx < m_columns.size())
    {
        return m_columns[idx].align;
    }
    throw std::invalid_argument("ColumnAlignment: invalid col index");
    return 0;
}

uint32_t TableDef::ColumnStartPos(uint32_t idx)
{
    if(idx < m_columns.size())
    {
        return m_columns[idx].startPos;
    }
    throw std::invalid_argument("ColumnStartPos: invalid col index");
    return 0;
}

std::string TableDef::ColumnHdr1(uint32_t idx)
{
    if(idx < m_columns.size())
    {
        return m_columns[idx].hdr1;
    }

    throw std::invalid_argument("ColumnHdr1: invalid col index");
    return "";
}

std::string TableDef::ColumnHdr2(uint32_t idx)
{
    if(idx < m_columns.size())
    {
        return m_columns[idx].hdr2;
    }

    throw std::invalid_argument("ColumnHdr2: invalid col index");
    return "";
}

void TableDef::SetColumnLabel(uint32_t idx, std::string hdr1, std::string hdr2)
{
    if(idx >= m_columns.size())
    {
        throw std::invalid_argument("SetColumnLabel: invalid col index");
    }

    m_columns[idx].hdr1 = hdr1;
    m_columns[idx].hdr2 = hdr2;
}

void TableDef::SetColumnLabel(uint32_t idx, std::string hdr1)
{
    if(idx >= m_columns.size())
    {
        throw std::invalid_argument("SetColumnLabel: invalid col index");
    }

    m_columns[idx].hdr1 = hdr1;
}

void TableDef::SetColumn(uint32_t idx, std::string hdr1, uint32_t width, Align align)
{
    if(idx >= m_columns.size())
    {
        throw std::invalid_argument("SetColumn: invalid col index");
    }

    m_columns[idx]=ColumnDef(hdr1, m_tableWidth, width, align);
    m_tableWidth += (width + COL_GAP);
}

void TableDef::SetColumn(uint32_t idx, std::string hdr1, std::string hdr2, uint32_t width, Align align)
{
    if(idx >= m_columns.size())
    {
        throw std::invalid_argument("SetColumn: invalid col index");
    }

    m_columns[idx]=ColumnDef(hdr1, hdr2, m_tableWidth, width, align);
    m_tableWidth += (width + COL_GAP);
    m_hdrCount = 2;
}

uint32_t TableDef::ColumnCount(void)
{
    return m_columnCount;
}

uint32_t TableDef::RowCount(void)
{
    return m_rowCount;
}

uint32_t TableDef::TableWidth(void)
{
    return m_tableWidth;
}

void TableDef::DrawHeaders(WINDOW *pWin)
{
    uint32_t row = HEADER_ROW_START;
    wmove(pWin, row, COL_S);
    wclrtobot(pWin);

    setcolor(pWin, 
        m_config.GetSelectedTheme().colors[THEME_COLOR_HEADER_FG], 
        m_config.GetSelectedTheme().colors[THEME_COLOR_PRIMARY_BG]); 
    
    if(COLS <  (int)m_tableWidth)
    {
        mvwprintw(pWin, 2, 0, "Terminal too small to show table");
        return;
    }

    for(uint32_t colIdx = 0; colIdx < ColumnCount(); colIdx++)
    {
        uint32_t indent = (ColumnWidth(colIdx) - ColumnHdr1(colIdx).length())/2;

        mvwprintw(pWin, row, 
            ColumnStartPos(colIdx)+indent, 
            "%s", 
            ColumnHdr1(colIdx).c_str());
        
        if(m_hdrCount == 2)
        {
            uint32_t indent = (ColumnWidth(colIdx) - ColumnHdr2(colIdx).length())/2;

            mvwprintw(pWin, row+1, 
            ColumnStartPos(colIdx)+indent, 
            "%s", 
            ColumnHdr2(colIdx).c_str());
            
            mvwhline(pWin, row+2, 
                ColumnStartPos(colIdx), 0, 
                ColumnWidth(colIdx));
        }
        else
        {
            mvwhline(pWin, row+1, 
                ColumnStartPos(colIdx), 0, 
                ColumnWidth(colIdx));
        }
    }
}


void TableDef::DrawData(WINDOW *pWin)
{
    uint32_t row = m_hdrCount + 2;

    wmove(pWin, row, COL_S);
    wclrtobot(pWin);

    if(COLS <  (int)m_tableWidth)
    {
        mvwprintw(pWin, 2, 0, "Terminal too small to show table");
        return;
    }

    for(uint32_t rowIdx = 0; rowIdx < RowCount(); rowIdx++)
    {
        if(rowIdx == m_selectedRow)
        {
            if(m_rowSelect)
            {
                setcolor(pWin, 
                    m_config.GetSelectedTheme().colors[THEME_COLOR_SELECTED_FG], 
                    m_config.GetSelectedTheme().colors[THEME_COLOR_SELECTED_BG]); 
                mvwprintw(pWin, row, 0, "%*s", COLS, " ");
            }
            // // 

            // setbackground(pWin, 
            //      m_config.GetSelectedTheme().colors[THEME_COLOR_SELECTED_FG], 
            //      m_config.GetSelectedTheme().colors[THEME_COLOR_SELECTED_BG]);
        }
        else
        {
            // setbackground(pWin, 
            //      m_config.GetSelectedTheme().colors[THEME_COLOR_NORMAL_FG], 
            //      m_config.GetSelectedTheme().colors[THEME_COLOR_PRIMARY_BG]);
        }

        for(uint32_t colIdx = 0; colIdx < ColumnCount(); colIdx++)
        {
            if((rowIdx == m_selectedRow) && ((m_rowSelect) || (m_columnSelect==colIdx)))
            {
                setcolor(pWin, 
                    m_config.GetSelectedTheme().colors[THEME_COLOR_SELECTED_FG], 
                    m_config.GetSelectedTheme().colors[THEME_COLOR_SELECTED_BG]); 
            }
            else
            {
                setcolor(pWin, 
                    m_config.GetSelectedTheme().colors[GetCellColor(rowIdx, colIdx)], 
                    m_config.GetSelectedTheme().colors[GetCellBackground(rowIdx, colIdx)]); 
            }


            if(ColumnAlignment(colIdx) == AlignLeft)
            {
                mvwprintw(pWin, row, ColumnStartPos(colIdx), "%-s", GetData(rowIdx, colIdx).c_str());
            }
            else
            {
                mvwprintw(pWin, row, ColumnStartPos(colIdx), "%*s", ColumnWidth(colIdx), GetData(rowIdx, colIdx).c_str());
            }
        }
        row++;
    }
}