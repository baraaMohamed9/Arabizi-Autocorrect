#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow() override;

private slots:

  void on_autocorrectRB_toggled(bool checked);

  void on_checkspellRB_toggled(bool checked);

  void handleIncomplete(const QString& text);

  void on_actionAdd_new_Word_triggered();

  void on_actionDelete_Word_triggered();

  void on_actionChange_Spelling_triggered();

  void on_chkBtn_clicked();

  void on_prvBtn_clicked();

  void on_nextBtn_clicked();

  private:
  Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H