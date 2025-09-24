#pragma once

#include "wx/wx.h"

class DrawingPanel : public wxPanel
{
public:
    DrawingPanel(wxWindow* parent);
    ~DrawingPanel();

    void OnPaint(wxPaintEvent& event);

private:
    int m_gridSize = 15;   // 15x15 grid
    int m_cellSize = 10;   // each cell is 10x10 pixels
};
