#include "preferredspellingwindow.h"
#include "ui_preferredspellingwindow.h"

PreferredSpellingWindow::PreferredSpellingWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::PreferredSpellingWindow)
{
    ui->setupUi(this);
    setWindowTitle("Change preffered spelling");
}

PreferredSpellingWindow::~PreferredSpellingWindow()
{
    delete ui;
}
