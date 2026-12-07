#include "preferredspellingwindow.h"
#include "ui_preferredspellingwindow.h"

PreferredSpellingWindow::PreferredSpellingWindow(SpellChecker* &checker, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::PreferredSpellingWindow)
    , checker_(checker)
{
    ui->setupUi(this);
    setWindowTitle("Change preffered spelling");
}

PreferredSpellingWindow::~PreferredSpellingWindow()
{
    delete ui;
}
