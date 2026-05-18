#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QFileDialog>
#include <QDir>
#include <QMessageBox>
#include <QApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    sourceList(new QListWidget),
    destList(new QListWidget),
    sourcePathEdit(new QLineEdit),
    destPathEdit(new QLineEdit),
    openSourceBtn(new QPushButton("Обзор...")),
    openDestBtn(new QPushButton("Обзор...")),
    copyBtn(new QPushButton("Копировать >>"))
{
    setWindowTitle("Файловый менеджер (умные указатели)");
    resize(800, 400);

    QWidget *central = new QWidget;
    QHBoxLayout *mainLayout = new QHBoxLayout(central);

    // Левая панель
    QVBoxLayout *leftLayout = new QVBoxLayout;
    leftLayout->addWidget(new QLabel("Исходная директория:"));
    leftLayout->addWidget(sourcePathEdit.get());
    leftLayout->addWidget(openSourceBtn.get());
    leftLayout->addWidget(new QLabel("Файлы:"));
    leftLayout->addWidget(sourceList.get());
    mainLayout->addLayout(leftLayout);

    // Кнопка копирования по центру
    QVBoxLayout *centerLayout = new QVBoxLayout;
    centerLayout->addStretch();
    centerLayout->addWidget(copyBtn.get());
    centerLayout->addStretch();
    mainLayout->addLayout(centerLayout);

    // Правая панель
    QVBoxLayout *rightLayout = new QVBoxLayout;
    rightLayout->addWidget(new QLabel("Директория назначения:"));
    rightLayout->addWidget(destPathEdit.get());
    rightLayout->addWidget(openDestBtn.get());
    rightLayout->addWidget(new QLabel("Содержимое:"));
    rightLayout->addWidget(destList.get());
    mainLayout->addLayout(rightLayout);

    setCentralWidget(central);

    connect(openSourceBtn.get(), &QPushButton::clicked, this, &MainWindow::onOpenSource);
    connect(openDestBtn.get(), &QPushButton::clicked, this, &MainWindow::onOpenDest);
    connect(copyBtn.get(), &QPushButton::clicked, this, &MainWindow::onCopy);

    sourceList->setSelectionMode(QAbstractItemView::MultiSelection);
    destList->setSelectionMode(QAbstractItemView::NoSelection);
    copyBtn->setEnabled(false);

    connect(sourcePathEdit.get(), &QLineEdit::textChanged, this, [this](){
        copyBtn->setEnabled(!sourcePathEdit->text().isEmpty() && !destPathEdit->text().isEmpty());
    });
    connect(destPathEdit.get(), &QLineEdit::textChanged, this, [this](){
        copyBtn->setEnabled(!sourcePathEdit->text().isEmpty() && !destPathEdit->text().isEmpty());
    });
}

MainWindow::~MainWindow() = default;

void MainWindow::onOpenSource()
{
    sourceDir = QFileDialog::getExistingDirectory(this, "Выберите исходную директорию", sourceDir);
    if (!sourceDir.isEmpty()) {
        sourcePathEdit->setText(sourceDir);
        loadSourceFiles();
    }
}

void MainWindow::onOpenDest()
{
    destDir = QFileDialog::getExistingDirectory(this, "Выберите директорию назначения", destDir);
    if (!destDir.isEmpty()) {
        destPathEdit->setText(destDir);
        loadDestFiles();
    }
}

void MainWindow::loadSourceFiles()
{
    sourceList->clear();
    QDir dir(sourceDir);
    QStringList files = dir.entryList(QDir::Files | QDir::NoDotAndDotDot);
    for (const QString &file : files)
        sourceList->addItem(file);
}

void MainWindow::loadDestFiles()
{
    destList->clear();
    QDir dir(destDir);
    QStringList files = dir.entryList(QDir::Files | QDir::NoDotAndDotDot);
    for (const QString &file : files)
        destList->addItem(file);
}

void MainWindow::onCopy()
{
    if (sourceDir.isEmpty() || destDir.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Выберите обе директории!");
        return;
    }
    QList<QListWidgetItem*> selected = sourceList->selectedItems();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Выберите файлы для копирования!");
        return;
    }

    QStringList filesToCopy;
    for (auto *item : selected)
        filesToCopy << item->text();

    bool ok = true;
    for (const QString &file : filesToCopy) {
        QString src = sourceDir + "/" + file;
        QString dst = destDir + "/" + file;
        if (!QFile::copy(src, dst))
            ok = false;
    }

    if (ok)
        QMessageBox::information(this, "Готово", "Копирование завершено!");
    else
        QMessageBox::warning(this, "Ошибка", "Некоторые файлы не скопировались!");

    loadSourceFiles();
    loadDestFiles();
}