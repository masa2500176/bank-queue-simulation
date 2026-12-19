#include "QtWidgetsApplication1.h"
#include <QApplication>

using namespace std;

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    QtWidgetsApplication1 window;
    window.show();

    return app.exec();
}