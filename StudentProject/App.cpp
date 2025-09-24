#include "App.h"

wxIMPLEMENT_APP(MyApp);

bool MyApp::OnInit() {
    MainWindow* mainWindow = new MainWindow();
    mainWindow->Show();
    return true;
}
