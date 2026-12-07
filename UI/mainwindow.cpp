#include "mainwindow.h"
#include "SpellChecker.h"
#include "ui_mainwindow.h"
#include <algorithm>
#include <cstddef>
#include <istream>
#include <iterator>
#include <QCoreApplication>
#include <QFileDialog>
#include <QMessageBox>
#include <QDir>
#include <qabstractbutton.h>
#include <qlineedit.h>
#include <qobject.h>
#include <sstream>
#include <string>
#include <vector>

#include "addword.h"
#include "deletewordwindow.h"
#include "preferredspellingwindow.h"

MainWindow::MainWindow(SpellChecker *&checker, QWidget *parent)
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

  // Set up shared slot for buttons
  QAbstractButton *suggestionButtons[] = {
      ui->word1Btn, ui->word2Btn, ui->word3Btn, ui->word4Btn, ui->word5Btn};

  for (QAbstractButton *button : suggestionButtons) {
    connect(button, &QAbstractButton::clicked, this,
            [this, button]() { applySuggestion(button->text()); });
  }
}

MainWindow::~MainWindow() { delete ui; }

void MainWindow::on_autocompleteRB_toggled(bool checked) {
  // Ensure uncessary widgets are hidden
  ui->checkerLabel->setHidden(true);
  ui->currentWrdcheck->setHidden(true);
  ui->nextBtn->setHidden(true);
  ui->prvBtn->setHidden(true);
  ui->chkBtn->setHidden(true);

  // Show necessary widgets
  ui->suggestionGBox->setVisible(true);
  ui->statusLabel->clear();
  ui->statusLabel->setVisible(true);
}

void MainWindow::on_checkspellRB_toggled(bool checked) {
  // Ensure unecssary widgets aren't visible
  ui->suggestionGBox->setHidden(true);

  // Show needed widgets
  ui->checkerLabel->setVisible(true);
  ui->statusLabel->setVisible(true);
  ui->currentWrdcheck->setVisible(true);
  ui->chkBtn->setVisible(true);
}

void MainWindow::handleIncomplete(const QString &text) {
  if(!ui->autocompleteRB->isChecked()){
    return;
  }
  if(text.isEmpty() or text.endsWith(' ')){
    ui->statusLabel->setText("Nothing to check yet"); 
    showSuggestions({});
    return;
  }

  std::string currentWord = text.section(' ', -1).toStdString();
  showSuggestions(checker_->getSuggestions(currentWord));
}

void MainWindow::on_actionAdd_new_Word_triggered() {
  AddWord *AW = new AddWord(checker_, this);
  AW->show();
}

void MainWindow::on_actionDelete_Word_triggered() {
  DeleteWordWindow *DW = new DeleteWordWindow(checker_, this);
  DW->show();
}

void MainWindow::on_actionChange_Spelling_triggered() {
  PreferredSpellingWindow *PS = new PreferredSpellingWindow(checker_, this);
  PS->show();
}

void MainWindow::on_chkBtn_clicked() {
  // Load results & Filter out input
  std::string userInput = ui->usrInputLE->text().toStdString();
  if (!userInput.empty()) {
    // Filterate input word by word
    std::istringstream input(userInput);
    std::istream_iterator<std::string> first(input), last;
    userWords.assign(first, last);

    // Process results
    checkResult = checker_->checkSentence(userInput);
    resultIndex = 0;

    // Display them
    displayCheckResults();

    // Update dictionary
  }
  else{
    ui->statusLabel->setText("There's nothing to check");
    showSuggestions({});
  }
}

void MainWindow::on_prvBtn_clicked() {
  if (resultIndex > 0) {
    resultIndex--;
  }
  displayCheckResults();
}

void MainWindow::on_nextBtn_clicked() {
  // Word limit gaurd
  if (resultIndex + 1 < static_cast<int>(checkResult.words.size())) {
    resultIndex++;
    displayCheckResults();
  }
}

void MainWindow::displayCheckResults() {
  // Hide suggestion buttons
  showSuggestions({});

  // Check if input is valid
  int count =
      static_cast<int>(std::min(userWords.size(), checkResult.words.size()));
  bool valid = resultIndex >= 0 and resultIndex < count;

  // Allow user to traverse results while not breaking logic
  ui->prvBtn->setVisible(valid and resultIndex > 0);
  ui->nextBtn->setVisible(valid and resultIndex + 1 < count);

  // Display status only if a result is valid to check
  if (!valid){
    ui->currentWrdcheck->clear();
    ui->statusLabel->setText("Can't check");
    return;
  }

  // Display current word
  ui->currentWrdcheck->setText(QString::fromStdString(userWords.at(resultIndex)));
  WordResult crrntResult = checkResult.words.at(resultIndex);

  if (crrntResult.status == WordStatus::Correct) {
    ui->statusLabel->setText("The word is: correct");
  } else if (crrntResult.status == WordStatus::Variant) {
    ui->statusLabel->setText("The word is: a variant of " +
                             QString::fromStdString(crrntResult.preferred));
  } else if (crrntResult.status == WordStatus::Unknown) {
    ui->statusLabel->setText("The word is: unknown");
    ui->suggestionGBox->setVisible(true);
    showSuggestions(crrntResult.suggestions);
  }
}

void MainWindow::showSuggestions(const std::vector<Suggestion> & suggestions){
  // Set up suggestion buttons
  QAbstractButton *buttons[] = {ui->word1Btn, ui->word2Btn, ui->word3Btn,
                                ui->word4Btn, ui->word5Btn};
  for (std::size_t i = 0; i < std::size(buttons); ++i){
    bool hasSuggestion = i < suggestions.size();
    buttons[i]->setVisible(hasSuggestion);
    if(hasSuggestion)
      buttons[i]->setText(QString::fromStdString(suggestions[i].word));
  }     
}

void MainWindow::applySuggestion(const QString &word){
  if(ui->autocompleteRB->isChecked()){
    // Replace the unfinished word with chosen suggestion
    QString text = ui->usrInputLE->text();
    int lastSpace = text.lastIndexOf(' ');
    ui->usrInputLE->setText(text.left(lastSpace + 1)+ word + " ");
    return;
  }
}
void MainWindow::on_actionTable_Stats_triggered()
{
  const TableStats stats = checker_->getTableStats();
  const QString message =
      QStringLiteral("wordCount: %1\n"
                     "tableSize: %2\n"
                     "loadFactor: %3\n"
                     "totalCollisions: %4\n"
                     "maxProbes: %5\n"
                     "avgProbes: %6")
          .arg(QString::number(stats.wordCount))
          .arg(QString::number(stats.tableSize))
          .arg(QString::number(stats.loadFactor, 'g', 15))
          .arg(QString::number(stats.totalCollisions))
          .arg(QString::number(stats.maxProbes))
          .arg(QString::number(stats.avgProbes, 'g', 15));

  QMessageBox::information(this, tr("Table Stats"), message);
}


void MainWindow::on_actionCheck_in_file_triggered()
{
  askFile();
}

void MainWindow::askFile()
{
  const QString filePath =
      QFileDialog::getOpenFileName(this, tr("Check a file"), QString(),
                                   tr("Text files (*.txt);;All files (*)"));
  if (filePath.isEmpty()) {
    return;
  }

  const FileCheckResult fileResult =
      checker_->checkFile(filePath.toStdString());
  if (!fileResult.opened) {
    QMessageBox::critical(this, tr("File Error"),
                           QString::fromStdString(fileResult.error));
    return;
  }

  checkResult = {};
  userWords.clear();
  for (const SentenceResult &sentence : fileResult.sentences) {
    for (const WordResult &word : sentence.words) {
      userWords.push_back(word.token);
      checkResult.words.push_back(word);
    }
  }

  ui->suggestionGBox->setHidden(true);
  ui->checkerLabel->setVisible(true);
  ui->currentWrdcheck->setVisible(true);
  ui->statusLabel->setVisible(true);

  if (checkResult.words.empty()) {
    resultIndex = 0;
    ui->currentWrdcheck->clear();
    ui->prvBtn->setHidden(true);
    ui->nextBtn->setHidden(true);
    ui->statusLabel->setText(tr("No words to check in this file."));
    return;
  }

  resultIndex = 0;
  displayCheckResults();
}


void MainWindow::on_actionSave_new_Dictionary_triggered()
{
  const QString dictionaryPath =
      QDir(QCoreApplication::applicationDirPath())
          .filePath("data/dictionary.txt");
  const OpStatus result =
      checker_->saveDictionary(dictionaryPath.toStdString());

  if (!result.ok) {
    QMessageBox::critical(this, tr("Save Error"),
                          QString::fromStdString(result.message));
  }
}

