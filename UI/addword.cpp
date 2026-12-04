#include "addword.h"
#include "ui_addword.h"

AddWord::AddWord(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AddWord)
{
    ui->setupUi(this);
    setWindowTitle("Add a new word");
}

AddWord::~AddWord()
{
    delete ui;
}
