#include "deletewordwindow.h"
#include "ui_deletewordwindow.h"

DeleteWordWindow::DeleteWordWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DeleteWordWindow)
{
    ui->setupUi(this);
    setWindowTitle("Delete a word");
}

DeleteWordWindow::~DeleteWordWindow()
{
    delete ui;
}
