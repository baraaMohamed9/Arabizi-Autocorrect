#include "deletewordwindow.h"
#include "ui_deletewordwindow.h"

DeleteWordWindow::DeleteWordWindow(SpellChecker* &checker, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DeleteWordWindow)
    , checker_(checker)
{
    ui->setupUi(this);
    setWindowTitle("Delete a word");
    ui->msgLabel->clear();
}

DeleteWordWindow::~DeleteWordWindow()
{
    delete ui;
}

void DeleteWordWindow::on_deleteBtn_clicked()
{
  std::string word = ui->inputLE->text().toStdString();

  // Check input is not empty
  if (word.empty()) {
    ui->msgLabel->setText("You have to write word first");
    return;
  }

  // Process input
  auto result = checker_->deleteWord(word);

  ui->msgLabel->setText(QString::fromStdString(result.message));
}

