#include "stdafx.h"
#include "TicTacToe.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    TicTacToe window;
    window.show();
    return app.exec();
}
