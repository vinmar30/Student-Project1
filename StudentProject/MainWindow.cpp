#include "MainWindow.h"
#include <cstdlib>
#include <ctime>
#include "wx/artprov.h"

wxBEGIN_EVENT_TABLE(MainWindow, wxFrame)
EVT_SIZE(MainWindow::OnSizeChange)
EVT_MENU(MainWindow::ID_NEW_GAME, MainWindow::NewGame)
wxEND_EVENT_TABLE()

MainWindow::MainWindow()
    : wxFrame(nullptr, wxID_ANY, "Minesweeper", wxPoint(50, 50), wxSize(400, 400))
{
    srand(static_cast<unsigned int>(time(0)));

    InitializeBoard();

    drawingPanelPtr = new DrawingPanel(this, gameBoard, this);
    wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
    sizer->Add(drawingPanelPtr, 1, wxEXPAND | wxALL, 5);
    this->SetSizer(sizer);

    statusBarPtr = this->CreateStatusBar();
    UpdateStatusBar();

    toolBarPtr = this->CreateToolBar();
    wxBitmap newIcon(wxArtProvider::GetBitmap(wxART_NEW, wxART_TOOLBAR, wxSize(16, 16)));
    toolBarPtr->AddTool(ID_NEW_GAME, "New Game", newIcon, "Start a new game");
    toolBarPtr->Realize();

    this->Layout();
}

MainWindow::~MainWindow() {}

void MainWindow::OnSizeChange(wxSizeEvent& event) {
    if (drawingPanelPtr) drawingPanelPtr->SetSize(event.GetSize());
    event.Skip();
}

void MainWindow::InitializeBoard() {
    gameBoard.clear();
    gameBoard.resize(gridSize, std::vector<Tile>(gridSize));

    gameOver = false;
    gameWon = false;

    int placedMines = 0;
    while (placedMines < mineCount) {
        int r = rand() % gridSize;
        int c = rand() % gridSize;
        if (!gameBoard[r][c].isMine) {
            gameBoard[r][c].isMine = true;
            placedMines++;
        }
    }

    for (int r = 0; r < gridSize; ++r)
        for (int c = 0; c < gridSize; ++c) {
            if (gameBoard[r][c].isMine) continue;
            int count = 0;
            for (int dr = -1; dr <= 1; ++dr)
                for (int dc = -1; dc <= 1; ++dc) {
                    int nr = r + dr;
                    int nc = c + dc;
                    if (nr >= 0 && nc >= 0 && nr < gridSize && nc < gridSize && gameBoard[nr][nc].isMine)
                        count++;
                }
            gameBoard[r][c].neighborMines = count;
        }
}

void MainWindow::NewGame(wxCommandEvent& event) {
    InitializeBoard();
    UpdateStatusBar();
    if (drawingPanelPtr) drawingPanelPtr->Refresh();
}

void MainWindow::UpdateStatusBar() {
    int flagsPlaced = 0;
    for (auto& row : gameBoard)
        for (auto& tile : row)
            if (tile.isFlagged) flagsPlaced++;

    wxString status;
    if (gameOver) {
        if (gameWon) status = "You won!";
        else status = "You hit a mine! Game over.";
    }
    else {
        status = wxString::Format("Mines: %d  Flags: %d", mineCount, flagsPlaced);
    }

    statusBarPtr->SetStatusText(status);
}
