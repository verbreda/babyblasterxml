#include "table.h"
#include <array>

TableDef::TableDef(uint32_t rows, uint32_t cols)
{
    m_rowCount = rows;
    m_columnCount = cols;
    m_data.resize(m_rowCount * m_columnCount);
    m_columns.resize(cols);
    m_hdrCount = 1;
}

void TableDef::ClearRow(uint32_t row)
{
    for(uint32_t colIdx = 0; colIdx < ColumnCount(); colIdx++)
    {
        SetCellColor(row, colIdx, COLOR_BRIGHT_WHITE, COLOR_BLUE);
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
}

void TableDef::SetCellColor(uint32_t row, uint32_t col, int fg, int bg)
{
    m_data[row*m_columnCount+col].fg = fg;
    m_data[row*m_columnCount+col].bg = bg;
}

int TableDef::GetCellColor(uint32_t row, uint32_t col)
{
    return m_data[row*m_columnCount+col].fg;
}
int TableDef::GetCellBackground(uint32_t row, uint32_t col)
{
    return m_data[row*m_columnCount+col].bg;
}


std::string TableDef::GetData(uint32_t row, uint32_t col)
{
    return m_data[row*m_columnCount + col].data;
}

uint32_t TableDef::ColumnWidth(uint32_t idx)
{
    if(idx < m_columns.size())
    {
        return m_columns[idx].width;
    }
    return 0;
}

uint32_t TableDef::ColumnAlignment(uint32_t idx)
{
    if(idx < m_columns.size())
    {
        return m_columns[idx].align;
    }
    return 0;
}

uint32_t TableDef::ColumnStartPos(uint32_t idx)
{
    if(idx < m_columns.size())
    {
        return m_columns[idx].startPos;
    }
    return 0;
}

std::string TableDef::ColumnHdr1(uint32_t idx)
{
    if(idx < m_columns.size())
    {
        return m_columns[idx].hdr1;
    }
    return "";
}

std::string TableDef::ColumnHdr2(uint32_t idx)
{
    if(idx < m_columns.size())
    {
        return m_columns[idx].hdr2;
    }
    return "";
}

void TableDef::SetColumn(uint32_t idx, std::string hdr1, uint32_t width, Align align)
{
    m_columns[idx]=ColumnDef(hdr1, m_tableWidth, width, align);
    m_tableWidth += (width + COL_GAP);
}

void TableDef::SetColumn(uint32_t idx, std::string hdr1, std::string hdr2, uint32_t width, Align align)
{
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
    int row = HEADER_ROW_START;
    wmove(pWin, row, COL_S);
    wclrtobot(pWin);
    setcolor(pWin, COLOR_WHITE, COLOR_BLUE);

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
    wmove(pWin, m_hdrCount + 2, COL_S);
    wclrtobot(pWin);

    if(COLS <  (int)m_tableWidth)
    {
        mvwprintw(pWin, 2, 0, "Terminal too small to show table");
        return;
    }

    uint32_t rowIdx = 0;
    for(uint32_t row = m_hdrCount + 2; row < RowCount(); row++)
    {
        for(uint32_t colIdx = 0; colIdx < ColumnCount(); colIdx++)
        {
            setcolor(pWin, GetCellColor(rowIdx, colIdx), GetCellBackground(rowIdx, colIdx));

            if(ColumnAlignment(colIdx) == AlignLeft)
            {
                mvwprintw(pWin, row, ColumnStartPos(colIdx), "%-s", GetData(rowIdx, colIdx).c_str());
            }
            else
            {
                mvwprintw(pWin, row, ColumnStartPos(colIdx), "%*s", ColumnWidth(colIdx), GetData(rowIdx, colIdx).c_str());
            }
        }
        rowIdx++;
    }
}