#include <QtWidgets/QApplication>
#include "PMTools.h"

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);
    PMToolsWindow window;
    window.show();
    return a.exec();
}