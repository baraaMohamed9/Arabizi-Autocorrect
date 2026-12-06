#include "addword.h"
#include "SpellChecker.h"
#include "ui_addword.h"

AddWord::AddWord(SpellChecker* &checker, QWidget *parent)
    : QDialog(parent), checker_(checker)
    , ui(new Ui::AddWord)
{
    ui->setupUi(this);
    setWindowTitle("Add a new word");
    ui->msgLabel->clear();
}

AddWord::~AddWord()
{
    delete ui;
}

void AddWord::on_pushButton_clicked()
{
    std::string word = ui->inputLE->text().toStdString();

    // Check input is not empty
    if(word.empty()){
        ui->msgLabel->setText("You have to write word first");
        return;
    }

    // Process input
    auto result = checker_->addWord(word);

    ui->msgLabel->setText(QString::fromStdString(result.message));

}

