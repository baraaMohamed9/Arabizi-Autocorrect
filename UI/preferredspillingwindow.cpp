#include "preferredspillingwindow.h"
#include "ui_preferredspillingwindow.h"

PreferredSpillingWindow::PreferredSpillingWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::PreferredSpillingWindow)
{
    ui->setupUi(this);
    setWindowTitle("Change preffered spelling");
}

PreferredSpillingWindow::~PreferredSpillingWindow()
{
    delete ui;
}
