
#include "QtWidgetsApplication1.h"
#include <QApplication>

using namespace std;

// PERSON 5: Main application entry point
int main(int argc, char* argv[])
{
    // Initialize the Qt application
    QApplication app(argc, argv);

    // Create the main window
    QtWidgetsApplication1 window;

    // Display the window
    window.show();

    // Start the application event loop
    return app.exec();
}
