#include "DrawingPanel.h"
#include "MainWindow.h"
#include "wx/graphics.h"
#include "wx/dcbuffer.h"

wxBEGIN_EVENT_TABLE(DrawingPanel, wxPanel)
EVT_PAINT(DrawingPanel::OnPaint)
EVT_LEFT_UP(DrawingPanel::OnMouseClick)
EVT_RIGHT_UP(DrawingPanel::OnMouseClick)
wxEND_EVENT_TABLE()

DrawingPanel::DrawingPanel(wxWindow* parent, std::vector<std::vector<Tile>>& board, MainWindow* mainWindow)
    : wxPanel(parent, wxID_ANY), gameBoard(board), mainWindowPtr(mainWindow)
{
    gridSize = static_cast<int>(board.size());
    this->SetBackgroundStyle(wxBG_STYLE_PAINT);
}

DrawingPanel::~DrawingPanel() {}

void DrawingPanel::OnPaint(wxPaintEvent& event) {
    wxAutoBufferedPaintDC dc(this);
    dc.Clear();
    wxGraphicsContext* context = wxGraphicsContext::Create(dc);
    if (!context) return;

    wxSize panelSize = this->GetSize();
    int cellWidth = panelSize.GetWidth() / gridSize;
    int cellHeight = panelSize.GetHeight() / gridSize;

    for (int row = 0; row < gridSize; ++row) {
        for (int col = 0; col < gridSize; ++col) {
            Tile& tile = gameBoard[row][col];

            if (tile.isRevealed) {
                if (tile.isMine) context->SetBrush(*wxRED_BRUSH);
                else context->SetBrush(*wxLIGHT_GREY_BRUSH);
            }
            else {
                context->SetBrush(*wxWHITE_BRUSH);
            }

            if (tile.isFlagged) context->SetBrush(*wxBLUE_BRUSH);

            context->SetPen(*wxBLACK_PEN);
            context->DrawRectangle(col * cellWidth, row * cellHeight, cellWidth, cellHeight);

            if (tile.isRevealed && !tile.isMine && tile.neighborMines > 0) {
                wxString text = wxString::Format("%d", tile.neighborMines);
                dc.DrawText(text, col * cellWidth + cellWidth / 3, row * cellHeight + cellHeight / 5);
            }
        }
    }
}

void DrawingPanel::RevealTile(int row, int col) {
    if (row < 0 || col < 0 || row >= gridSize || col >= gridSize) return;
    Tile& tile = gameBoard[row][col];
    if (tile.isRevealed || tile.isFlagged) return;

    tile.isRevealed = true;

    if (tile.isMine) {
        RevealAllMines();
        mainWindowPtr->SetGameOver(false); // lose
        return;
    }

    if (tile.neighborMines == 0) {
        for (int dr = -1; dr <= 1; ++dr)
            for (int dc = -1; dc <= 1; ++dc)
                if (dr != 0 || dc != 0)
                    RevealTile(row + dr, col + dc);
    }

    if (CheckWin()) mainWindowPtr->SetGameOver(true); // win
}

void DrawingPanel::RevealAllMines() {
    for (auto& row : gameBoard)
        for (auto& tile : row)
            if (tile.isMine) tile.isRevealed = true;
    Refresh();
}

bool DrawingPanel::CheckWin() {
    for (auto& row : gameBoard)
        for (auto& tile : row)
            if (!tile.isMine && !tile.isRevealed) return false;
    return true;
}

void DrawingPanel::OnMouseClick(wxMouseEvent& event) {
    if (mainWindowPtr->IsGameOver()) return; // ignore clicks if game over

    wxSize panelSize = this->GetSize();
    int cellWidth = panelSize.GetWidth() / gridSize;
    int cellHeight = panelSize.GetHeight() / gridSize;

    int col = event.GetX() / cellWidth;
    int row = event.GetY() / cellHeight;

    if (row < 0 || col < 0 || row >= gridSize || col >= gridSize) return;
    Tile& tile = gameBoard[row][col];

    if (event.LeftUp()) RevealTile(row, col);
    else if (event.RightUp() && !tile.isRevealed) tile.isFlagged = !tile.isFlagged;

    mainWindowPtr->UpdateStatusBar();
    Refresh();
}
