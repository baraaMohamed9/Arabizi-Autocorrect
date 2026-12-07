#include "preferredspellingwindow.h"
#include "ui_preferredspellingwindow.h"

PreferredSpellingWindow::PreferredSpellingWindow(SpellChecker* &checker, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::PreferredSpellingWindow)
    , checker_(checker)
{
    ui->setupUi(this);
    setWindowTitle("Change preffered spelling");
    ui->msgLabel->clear();
}

PreferredSpellingWindow::~PreferredSpellingWindow()
{
    delete ui;
}

void PreferredSpellingWindow::on_confirmBtn_clicked()
{
  std::string oldWord = ui->oldwordLE->text().toStdString();
  std::string newWord = ui->newwordLE->text().toStdString();

  // Check input is not empty
  if (oldWord.empty()) {
    ui->msgLabel->setText("You have to choose word first");
    return;
  }
  if (newWord.empty()) {
    ui->msgLabel->setText("You have to write a new spelling");
    return;
  }

  // Process input
  auto result = checker_->updatePreferredSpelling(oldWord, newWord);

  ui->msgLabel->setText(QString::fromStdString(result.message));
}

