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

#include "draw_common.h"
#include "page_view.h"
#include "streamlist.h"
#include "data.h"
#include <string>

#include "table_cfg.h"
#include <ncurses.h>


PageView::PageView(WINDOW *pWin, uint32_t rows, uint32_t cols, Data &data, std::string viewName) :
    PageBase(pWin, rows, cols, data, viewName)
{
    //, TableDef(data.Config, HEADER_ROW_START, rows-5, cols)

    m_viewColCount = cols;
    m_viewRowCount = rows-5;
}


void PageView::Resize(uint32_t rows, uint32_t cols)
{
    PageBase::Resize(rows, cols);
    m_viewColCount = cols;
    m_viewRowCount = rows-5;
}



void PageView::DrawHeaders()
{
    ConfigData cfg = GetConfig();

    if(cfg.Tables.size()==0) return;
    
    TableConfig *pTableCfg = cfg.Tables[Title()];

    uint32_t row = HEADER_ROW_START;

    wmove(m_pWin, row, COL_S);
    wclrtobot(m_pWin);

    setcolor(m_pWin, 
        cfg.GetSelectedTheme().colors[THEME_COLOR_HEADER_FG], 
        cfg.GetSelectedTheme().colors[THEME_COLOR_PRIMARY_BG]); 
    
    if(COLS <  (int)pTableCfg->CalcTableWidth())
    {
        mvwprintw(m_pWin, 2, 0, "Terminal too small to show table");
        return;
    }

    for(uint32_t colIdx = 0; colIdx < pTableCfg->fieldCnt; colIdx++)
    {
        uint32_t indent = (pTableCfg->fields[colIdx].fieldWidth - 
            pTableCfg->fields[colIdx].header1.label.length())/2;

        mvwprintw(m_pWin, row, 
            pTableCfg->CalcFieldStartPos(colIdx)+indent, 
            "%s", 
            pTableCfg->fields[colIdx].header1.label.c_str());
        
        if(pTableCfg->rowsPerRecord == 2)
        {
            uint32_t indent = (pTableCfg->fields[colIdx].fieldWidth - 
                pTableCfg->fields[colIdx].header2.label.length())/2;

            mvwprintw(m_pWin, row+1, 
            pTableCfg->CalcFieldStartPos(colIdx)+indent, 
            "%s", 
            pTableCfg->fields[colIdx].header2.label.c_str());
            
            mvwhline(m_pWin, row+2, 
                pTableCfg->CalcFieldStartPos(colIdx), 0, 
                pTableCfg->fields[colIdx].fieldWidth);
        }
        else
        {
            mvwhline(m_pWin, row+1, 
                pTableCfg->CalcFieldStartPos(colIdx), 0, 
                pTableCfg->fields[colIdx].fieldWidth);
        }
    }


}


#ifdef DISABLED


ThemeColor PageL2::GetCellForeColor(uint32_t entryIdx, uint32_t line, uint32_t col)
{
    if(col == 0)
    {
        return THEME_COLOR_HEADER_FG;
    }
    else
    {
        struct StreamItem *pItem = GetData().Streams.GetItem(entryIdx);

        if(pItem && pItem->IsInUse())
        {
            // PktParser pkt = pItem->ParsedPkt();

            // bool old = (pItem->AgeMS() > ENTRY_EXPIRE_MS/2);

            // if(old)
            // {
            //     return THEME_COLOR_OLD_FG;
            // }
            // else if((col == COL_IDX_MAC) && (line == 0) && GetData().IsMACMe(pkt.ethHdr.dstMac))
            // {
            //     return THEME_COLOR_HIGHLIGHTED_FG;
            // }
            // else if((col == COL_IDX_MAC) && (line == 1) && GetData().IsMACMe(pkt.ethHdr.srcMac))
            // {
            //     return THEME_COLOR_HIGHLIGHTED_FG;
            // }
            // else
            // {
                return THEME_COLOR_NORMAL_FG;
            // }
        }
        return THEME_COLOR_HEADER_FG;
    }
}
#endif
std::string PageView::GetEntryAsString(uint32_t entryIdx, std::string fieldName)
{
    StreamItem *pStreamItem = GetData().Streams.GetItem(entryIdx);
    if(pStreamItem != NULL)
    {
        if(!pStreamItem->IsInUse())
        {
            return "";
        }

        std::string statsStr = pStreamItem->GetStatsByName(fieldName);
        if(statsStr != "")
        {
            return statsStr;
        }
        else if(fieldName == "index")
        {
            return std::to_string(entryIdx);
        }
        else
        {
            PktData *pData = pStreamItem->LastPktData();
            if(pData)
            {
                return pData->StringAt(fieldName);
            }
            else
            {
                return "";
            }
            
        }
    }
    else
    {
        return "";
    }
}

void PageView::DrawEntry(uint32_t entryIdx, uint32_t row)
{
    ConfigData cfg = GetConfig();

    if(cfg.Tables.size()==0) return;

    TableConfig *pTableCfg = cfg.Tables[Title()];

    
    for(uint32_t line = 0; line < pTableCfg->rowsPerRecord; line++)
    {
        wattroff(m_pWin, A_STANDOUT);

        if(GetSelectedIdx() == (int32_t)entryIdx)
        {
            if(has_colors())
            {
                setcolor(m_pWin, 
                    cfg.GetSelectedTheme().colors[THEME_COLOR_SELECTED_FG], 
                    cfg.GetSelectedTheme().colors[THEME_COLOR_SELECTED_BG]); 
            }
            else
            {
                wattron(m_pWin, A_STANDOUT);
            }
            mvwprintw(m_pWin, row, 0, "%*s", pTableCfg->CalcTableWidth(), " ");
        }

        for(uint32_t colIdx = 0; colIdx < pTableCfg->fieldCnt; colIdx++)
        {
            std::string dataField = "";
            Align align = AlignLeft;

            if(line == 0)
            {
                dataField = pTableCfg->fields[colIdx].recordRow1.dataField;
                align = pTableCfg->fields[colIdx].recordRow1.align;
            }
            else
            {
                dataField = pTableCfg->fields[colIdx].recordRow2.dataField;
                align = pTableCfg->fields[colIdx].recordRow2.align;
            }

            std::string str = GetEntryAsString(entryIdx, dataField);


            wattroff(m_pWin, A_STANDOUT);
            
            if(GetSelectedIdx() == (int32_t)entryIdx)
            {
                if(has_colors())
                {
                    setcolor(m_pWin, 
                        cfg.GetSelectedTheme().colors[THEME_COLOR_SELECTED_FG], 
                        cfg.GetSelectedTheme().colors[THEME_COLOR_SELECTED_BG]); 
                }
                else
                {
                    wattron(m_pWin, A_STANDOUT);
                }
            }
            else
            {
                setcolor(m_pWin, 
                    cfg.GetSelectedTheme().colors[THEME_COLOR_NORMAL_FG], 
                    cfg.GetSelectedTheme().colors[THEME_COLOR_PRIMARY_BG]);
                
                //setcolor(m_pWin, 
                  //  cfg.GetSelectedTheme().colors[GetCellForeColor(entryIdx, line, colIdx)], 
                    //cfg.GetSelectedTheme().colors[GetCellBackColor(entryIdx, line, colIdx)]); 
            }

            if(align == AlignLeft)
            {
                mvwprintw(m_pWin, row, pTableCfg->CalcFieldStartPos(colIdx), "%-*s", 
                    pTableCfg->fields[colIdx].fieldWidth, str.c_str());
            }
            else if(align == AlignRight)
            {
                mvwprintw(m_pWin, row, pTableCfg->CalcFieldStartPos(colIdx), "%*s", 
                    pTableCfg->fields[colIdx].fieldWidth, str.c_str());
            }
            else
            {
                uint32_t leftPad = (pTableCfg->fields[colIdx].fieldWidth - str.size())/2;
                mvwprintw(m_pWin, row, pTableCfg->CalcFieldStartPos(colIdx)+leftPad, "%-s", 
                    str.c_str());
            }
        }
        row++;
    }
}




void PageView::DrawData()
{

    ConfigData cfg = GetConfig();

    if(cfg.Tables.size()==0) return;

    TableConfig *pTableCfg = cfg.Tables[Title()];


    if(COLS <  (int)pTableCfg->CalcTableWidth())
    {
        mvwprintw(m_pWin, 2, 0, "Terminal too small to show table");
        return;
    }


    GetData().Streams.LockList();


    uint32_t row = pTableCfg->rowsPerRecord + 1 + HEADER_ROW_START;

    wmove(m_pWin, row, COL_S);
    wclrtobot(m_pWin);

    int32_t selectedIdx = GetSelectedIdx();

    uint32_t entriesPerView = m_viewRowCount/pTableCfg->rowsPerRecord;

    if(selectedIdx < (int32_t)m_scrollStartIdx)
    {
        m_scrollStartIdx = selectedIdx;
    }
    else if(selectedIdx >= (int32_t)m_scrollStartIdx + (int32_t)entriesPerView)
    {
        m_scrollStartIdx = 1+selectedIdx-entriesPerView;
    }

    for(uint32_t entryIdx = m_scrollStartIdx; entryIdx < m_scrollStartIdx + entriesPerView; entryIdx ++)
    {
        if(entryIdx < m_viewRowCount)
        {
            DrawEntry(entryIdx, row);
            row+= pTableCfg->rowsPerRecord;
        }
        else
        {
            break;
        }
    }

    GetData().Streams.UnlockList();

    SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
    mvwprintw(m_pWin, GetInputRow(), PAGE_INPUT_COL, "[C]lear all; Clear [S]tats; Sort [B]W, dst [M]AC; Toggle [W]ire stats");
}

bool PageView::OnKeyPress(int ch)
{
    struct StreamItem *pItem;

    switch(ch)
    {
        case KEY_HOME:
        GetData().Streams.Home();
        return true;
        break;

        case KEY_END:
        GetData().Streams.End();
        return true;
        break;

        case KEY_PPAGE:
        GetData().Streams.PageUp();
        return true;
        break;

        case KEY_NPAGE:
        GetData().Streams.PageDown();
        return true;
        break;

        case KEY_UP:
        GetData().Streams.LineUp();
        return true;
        break;

        case KEY_DOWN:
        GetData().Streams.LineDown();
        return true;
        break;

        case 'B':
        GetData().Streams.Sort("stats.data-bw-bps", true);
        return true;
        break;

        case 'M':
        GetData().Streams.Sort("eth.dst-mac", false);
        return true;
        break;

        case 'S':
        GetData().Streams.ClearStats();
        return true;
        break;

        case 'C':
        GetData().Streams.Clear();
        return true;
        break;

        case 'F':
        pItem = GetData().Streams.GetSelectedItem();
        pItem->SetLocked(!pItem->IsLocked());
        return true;
        break;

        case 'W':
        if(GetData().IsWireStats())
        {
            GetData().SetDataStats();
        }
        else
        {
            GetData().SetWireStats();
        }
        return true;
        break;

        default:
        break;
    }

    return false;
}

int32_t PageView::GetSelectedIdx(void)
{
    return (int32_t)GetData().Streams.SelectedIdx();
}

bool PageView::OnMouseEvent(MEVENT event)
{
    if(event.bstate == BUTTON1_CLICKED)
    {
        // int32_t idx = GetEntryByRow((uint32_t)event.y);
        // if(idx >= 0)
        // {
        //     GetData().Streams.SetSelectedIdx((uint32_t)idx);
        //     return true;
        // }
    }
    else if(event.bstate == MOUSE_SCROLL_UP)
    {
        GetData().Streams.LineUp();
        return true;
    }
    else if(event.bstate == MOUSE_SCROLL_DOWN)
    {
        GetData().Streams.LineDown();
        return true;
    }
    return false;
}