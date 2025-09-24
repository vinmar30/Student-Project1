#pragma once
#include "wx/wx.h"
#include "Tile.h"
#include <vector>

class MainWindow; // forward declaration

class DrawingPanel : public wxPanel {
public:
    DrawingPanel(wxWindow* parent, std::vector<std::vector<Tile>>& board, MainWindow* mainWindow);
    ~DrawingPanel();

    void OnPaint(wxPaintEvent& event);
    void OnMouseClick(wxMouseEvent& event);

private:
    std::vector<std::vector<Tile>>& gameBoard;
    MainWindow* mainWindowPtr;
    int gridSize;

    void RevealTile(int row, int col); // recursive flood fill
    void RevealAllMines();
    bool CheckWin();

    wxDECLARE_EVENT_TABLE();
};
