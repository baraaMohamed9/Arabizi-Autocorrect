#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "SpellChecker.h"
#include <QMainWindow>
#include <qstatusbar.h>
#include <sstream>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  explicit MainWindow(SpellChecker* &checker, QWidget *parent = nullptr);
  ~MainWindow() override;

private slots:

  void on_autocompleteRB_toggled(bool checked);

  void on_checkspellRB_toggled(bool checked);

  void handleIncomplete(const QString& text);

  void on_actionAdd_new_Word_triggered();

  void on_actionDelete_Word_triggered();

  void on_actionChange_Spelling_triggered();

  void on_actionTable_Stats_triggered();

  void on_actionCheck_in_file_triggered();

  void on_actionSave_new_Dictionary_triggered();

  void on_chkBtn_clicked();

  void on_prvBtn_clicked();

  void on_nextBtn_clicked();

  void applySuggestion(const QString& word);

private:
  void askFile();

  Ui::MainWindow *ui;
  SpellChecker * checker_;
  SentenceResult checkResult;
  std::vector<std::string> userWords;
  int resultIndex= 0;

  void displayCheckResults();
  void showSuggestions(const std::vector<Suggestion> &suggestions);
};
#endif // MAINWINDOW_H