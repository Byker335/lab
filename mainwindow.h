#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QLineEdit>
#include <QPushButton>
#include "smart_ptr.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onOpenSource();
    void onOpenDest();
    void onCopy();

private:
    void loadSourceFiles();
    void loadDestFiles();

    SmartPtr<QListWidget> sourceList;
    SmartPtr<QListWidget> destList;
    SmartPtr<QLineEdit> sourcePathEdit;
    SmartPtr<QLineEdit> destPathEdit;
    SmartPtr<QPushButton> openSourceBtn;
    SmartPtr<QPushButton> openDestBtn;
    SmartPtr<QPushButton> copyBtn;

    QString sourceDir;
    QString destDir;
};

#endif