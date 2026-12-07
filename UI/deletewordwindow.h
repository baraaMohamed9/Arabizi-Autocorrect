#ifndef DELETEWORDWINDOW_H
#define DELETEWORDWINDOW_H

#include <QDialog>
#include "SpellChecker.h"

namespace Ui {
class DeleteWordWindow;
}

class DeleteWordWindow : public QDialog
{
    Q_OBJECT

public:
    explicit DeleteWordWindow(SpellChecker* &checker, QWidget *parent = nullptr);
    ~DeleteWordWindow();

private slots:
    void on_deleteBtn_clicked();

  private:
    Ui::DeleteWordWindow *ui;
    SpellChecker * checker_;
};

#endif // DELETEWORDWINDOW_H
