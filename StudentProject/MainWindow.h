#pragma once
#include "wx/wx.h"
#include "DrawingPanel.h"
#include "Tile.h"
#include <vector>

class MainWindow : public wxFrame {
public:
    MainWindow();
    ~MainWindow();

    void OnSizeChange(wxSizeEvent& event);
    void NewGame(wxCommandEvent& event);
    void UpdateStatusBar();
    void SetGameOver(bool won) { gameOver = true; gameWon = won; UpdateStatusBar(); }
    bool IsGameOver() const { return gameOver; }

private:
    DrawingPanel* drawingPanelPtr;
    wxStatusBar* statusBarPtr;
    wxToolBar* toolBarPtr;

    int gridSize = 10;
    int mineCount = 10;

    std::vector<std::vector<Tile>> gameBoard;
    bool gameOver = false;
    bool gameWon = false;

    void InitializeBoard();

    enum ToolbarIDs { ID_NEW_GAME = 10001 };
    wxDECLARE_EVENT_TABLE();
};
