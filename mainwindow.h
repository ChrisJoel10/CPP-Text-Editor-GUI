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
    void newDocument();
    void open();
    void save();
    void saveAs();
    void updateStatusBar();
    void showFindDialog();
    void findNext(const QString &str, Qt::CaseSensitivity cs);
    void selectFont();
    void setWordWrap(bool state);
    void about();

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    void createActions();
    bool maybeSave();
    void saveFile(const QString &fileName);

    class QTextEdit *textEdit;
    class QLabel *statusLabel;
    class FindDialog *findDialog;
    QString currentFile;
};
#endif // MAINWINDOW_H
