#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <qlineedit.h>

#include "addword.h"
#include "deletewordwindow.h"
#include "preferredspellingwindow.h"

MainWindow::MainWindow(SpellChecker * & checker, QWidget * parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), checker_(checker) {
  ui->setupUi(this);

  // set up ui components
  setWindowTitle("Arabizi");
  ui->suggestionGBox->setHidden(true);
  ui->checkerLabel->setHidden(true);
  ui->statusLabel->setHidden(true);
  ui->nextBtn->setHidden(true);
  ui->prvBtn->setHidden(true);
  ui->chkBtn->setHidden(true);

  // connect signals
  connect(ui->usrInputLE, &QLineEdit::textChanged, this,
          &MainWindow::handleIncomplete);
}

MainWindow::~MainWindow() { delete ui; }

void MainWindow::on_autocorrectRB_toggled(bool checked) {
  // Ensure uncessary widgets are hidden
  ui->checkerLabel->setHidden(true);
  ui->statusLabel->setHidden(true);
  ui->currentWrdcheck->setHidden(true);
  ui->nextBtn->setHidden(true);
  ui->prvBtn->setHidden(true);
  ui->chkBtn->setHidden(true);

  // Show necessary widgets
  ui->suggestionGBox->setVisible(true);
}

void MainWindow::on_checkspellRB_toggled(bool checked) {
  // Ensure unecssary widgets aren't visible
  ui->suggestionGBox->setHidden(true);

  // Show needed widgets
  ui->checkerLabel->setVisible(true);
  ui->statusLabel->setVisible(true);
  ui->currentWrdcheck->setVisible(true);
  ui->nextBtn->setVisible(true);
  ui->prvBtn->setVisible(true);
  ui->chkBtn->setVisible(true);
}

void MainWindow::handleIncomplete(const QString &text){

}

void MainWindow::on_actionAdd_new_Word_triggered()
{
  AddWord *AW = new AddWord(this);
  AW->show();
}


void MainWindow::on_actionDelete_Word_triggered()
{
  DeleteWordWindow *DW = new DeleteWordWindow(this);
  DW->show();
}


void MainWindow::on_actionChange_Spelling_triggered()
{
    PreferredSpellingWindow *PS = new PreferredSpellingWindow(this);
    PS->show();
}


void MainWindow::on_chkBtn_clicked()
{
  // Start checking word for word
  // If word is exact match, print the match
  // If it's close to a certain word, print it in suggestion
  // If it's unknown, just say it
  
}


void MainWindow::on_prvBtn_clicked()
{
    // Go back one step
}


void MainWindow::on_nextBtn_clicked()
{
    // Go forward one step
}

