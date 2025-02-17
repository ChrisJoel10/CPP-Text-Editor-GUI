#include "mainwindow.h"

#include <QTextEdit>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QFileDialog>
#include <QMessageBox>
#include <QTextStream>
#include <QCloseEvent>
#include <QStatusBar>
#include <QLabel>
#include <QFontDialog>
#include <QApplication>
#include "finddialog.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Text Editor");
    resize(800, 600);

    textEdit = new QTextEdit;
    setCentralWidget(textEdit);

    QMenu *fileMenu = menuBar()->addMenu(tr("&File"));
    
    QAction *newAct = new QAction(tr("&New"), this);
    newAct->setShortcuts(QKeySequence::New);
    connect(newAct, &QAction::triggered, this, &MainWindow::newDocument);
    fileMenu->addAction(newAct);

    QAction *openAct = new QAction(tr("&Open..."), this);
    openAct->setShortcuts(QKeySequence::Open);
    connect(openAct, &QAction::triggered, this, &MainWindow::open);
    fileMenu->addAction(openAct);

    QAction *saveAct = new QAction(tr("&Save"), this);
    saveAct->setShortcuts(QKeySequence::Save);
    connect(saveAct, &QAction::triggered, this, &MainWindow::save);
    fileMenu->addAction(saveAct);

    QAction *saveAsAct = new QAction(tr("Save &As..."), this);
    saveAsAct->setShortcuts(QKeySequence::SaveAs);
    connect(saveAsAct, &QAction::triggered, this, &MainWindow::saveAs);
    fileMenu->addAction(saveAsAct);

    fileMenu->addSeparator();

    QAction *exitAct = new QAction(tr("E&xit"), this);
    exitAct->setShortcuts(QKeySequence::Quit);
    connect(exitAct, &QAction::triggered, this, &QWidget::close);
    fileMenu->addAction(exitAct);

    QMenu *editMenu = menuBar()->addMenu(tr("&Edit"));

    QAction *undoAct = new QAction(tr("&Undo"), this);
    undoAct->setShortcuts(QKeySequence::Undo);
    connect(undoAct, &QAction::triggered, textEdit, &QTextEdit::undo);
    editMenu->addAction(undoAct);

    QAction *redoAct = new QAction(tr("&Redo"), this);
    redoAct->setShortcuts(QKeySequence::Redo);
    connect(redoAct, &QAction::triggered, textEdit, &QTextEdit::redo);
    editMenu->addAction(redoAct);

    editMenu->addSeparator();

    QAction *cutAct = new QAction(tr("Cu&t"), this);
    cutAct->setShortcuts(QKeySequence::Cut);
    connect(cutAct, &QAction::triggered, textEdit, &QTextEdit::cut);
    editMenu->addAction(cutAct);

    QAction *copyAct = new QAction(tr("&Copy"), this);
    copyAct->setShortcuts(QKeySequence::Copy);
    connect(copyAct, &QAction::triggered, textEdit, &QTextEdit::copy);
    editMenu->addAction(copyAct);

    QAction *pasteAct = new QAction(tr("&Paste"), this);
    pasteAct->setShortcuts(QKeySequence::Paste);
    connect(pasteAct, &QAction::triggered, textEdit, &QTextEdit::paste);
    editMenu->addAction(pasteAct);

    editMenu->addSeparator();

    QAction *findAct = new QAction(tr("&Find..."), this);
    findAct->setShortcuts(QKeySequence::Find);
    connect(findAct, &QAction::triggered, this, &MainWindow::showFindDialog);
    editMenu->addAction(findAct);

    QMenu *formatMenu = menuBar()->addMenu(tr("F&ormat"));

    QAction *fontAct = new QAction(tr("&Font..."), this);
    connect(fontAct, &QAction::triggered, this, &MainWindow::selectFont);
    formatMenu->addAction(fontAct);

    QAction *wordWrapAct = new QAction(tr("&Word Wrap"), this);
    wordWrapAct->setCheckable(true);
    wordWrapAct->setChecked(true);
    connect(wordWrapAct, &QAction::toggled, this, &MainWindow::setWordWrap);
    formatMenu->addAction(wordWrapAct);

    QMenu *viewMenu = menuBar()->addMenu(tr("&View"));
    
    QMenu *helpMenu = menuBar()->addMenu(tr("&Help"));
    QAction *aboutAct = new QAction(tr("&About"), this);
    connect(aboutAct, &QAction::triggered, this, &MainWindow::about);
    helpMenu->addAction(aboutAct);

    QAction *aboutQtAct = new QAction(tr("About &Qt"), this);
    connect(aboutQtAct, &QAction::triggered, qApp, &QApplication::aboutQt);
    helpMenu->addAction(aboutQtAct);

    statusLabel = new QLabel(this);
    statusLabel->setAlignment(Qt::AlignRight);
    statusBar()->addPermanentWidget(statusLabel);
    
    connect(textEdit, &QTextEdit::cursorPositionChanged, this, &MainWindow::updateStatusBar);
    updateStatusBar();

    findDialog = new FindDialog(this);
    connect(findDialog, &FindDialog::findNext, this, &MainWindow::findNext);
}

MainWindow::~MainWindow()
{
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (maybeSave()) {
        event->accept();
    } else {
        event->ignore();
    }
}

void MainWindow::newDocument()
{
    if (maybeSave()) {
        textEdit->clear();
        currentFile.clear();
        setWindowTitle(tr("Untitled - Text Editor"));
    }
}

void MainWindow::open()
{
    if (maybeSave()) {
        QString fileName = QFileDialog::getOpenFileName(this);
        if (!fileName.isEmpty()) {
            QFile file(fileName);
            if (!file.open(QFile::ReadOnly | QFile::Text)) {
                QMessageBox::warning(this, tr("Application"),
                                     tr("Cannot read file %1:\n%2.")
                                     .arg(QDir::toNativeSeparators(fileName), file.errorString()));
                return;
            }

            QTextStream in(&file);
            textEdit->setPlainText(in.readAll());
            currentFile = fileName;
            setWindowTitle(tr("%1 - Text Editor").arg(fileName));
        }
    }
}

void MainWindow::save()
{
    if (currentFile.isEmpty()) {
        saveAs();
    } else {
        saveFile(currentFile);
    }
}

void MainWindow::saveAs()
{
    QString fileName = QFileDialog::getSaveFileName(this);
    if (fileName.isEmpty())
        return;
    saveFile(fileName);
}

void MainWindow::saveFile(const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QFile::WriteOnly | QFile::Text)) {
        QMessageBox::warning(this, tr("Application"),
                             tr("Cannot write file %1:\n%2.")
                             .arg(QDir::toNativeSeparators(fileName), file.errorString()));
        return;
    }

    QTextStream out(&file);
    out << textEdit->toPlainText();
    currentFile = fileName;
    setWindowTitle(tr("%1 - Text Editor").arg(fileName));
    textEdit->document()->setModified(false);
}

void MainWindow::updateStatusBar()
{
    QTextCursor cursor = textEdit->textCursor();
    int line = cursor.blockNumber() + 1;
    int col = cursor.columnNumber() + 1;
    statusLabel->setText(tr("Ln %1, Col %2").arg(line).arg(col));
}

void MainWindow::showFindDialog()
{
    findDialog->show();
    findDialog->activateWindow();
}

void MainWindow::findNext(const QString &str, Qt::CaseSensitivity cs)
{
    bool found = textEdit->find(str, (cs == Qt::CaseSensitive ? QTextDocument::FindCaseSensitively : QTextDocument::FindFlags()));

    if (!found) {
        QMessageBox::information(this, tr("Find"),
                                 tr("Cannot find \"%1\"").arg(str));
    }
}

void MainWindow::selectFont()
{
    bool ok;
    QFont font = QFontDialog::getFont(&ok, textEdit->font(), this);
    if (ok) {
        textEdit->setFont(font);
    }
}

void MainWindow::setWordWrap(bool state)
{
    textEdit->setLineWrapMode(state ? QTextEdit::WidgetWidth : QTextEdit::NoWrap);
}

void MainWindow::about()
{
    QMessageBox::about(this, tr("About Text Editor"),
            tr("The <b>Text Editor</b> example demonstrates how to "
               "code a modern text editor using Qt."));
}

bool MainWindow::maybeSave()
{
    if (!textEdit->document()->isModified())
        return true;

    const QMessageBox::StandardButton ret = QMessageBox::warning(this, tr("Application"),
                               tr("The document has been modified.\n"
                                  "Do you want to save your changes?"),
                               QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
    switch (ret) {
    case QMessageBox::Save:
        save();
        return true;
    case QMessageBox::Cancel:
        return false;
    default:
        break;
    }
    return true;
}
