#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void open();
    void saveAs();

private:
    void createActions();
    void saveFile(const QString &fileName);

    class QTextEdit *textEdit;
    QString currentFile;
};
#endif // MAINWINDOW_H
