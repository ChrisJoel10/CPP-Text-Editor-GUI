#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Text Editor");
    resize(800, 600);
}

MainWindow::~MainWindow()
{
}
