#ifndef PREFERREDSPELLINGWINDOW_H
#define PREFERREDSPELLINGWINDOW_H

#include <QDialog>
#include "SpellChecker.h"

namespace Ui {
class PreferredSpellingWindow;
}

class PreferredSpellingWindow : public QDialog
{
    Q_OBJECT

public:
    explicit PreferredSpellingWindow(SpellChecker* &checker, QWidget *parent = nullptr);
    ~PreferredSpellingWindow();

private slots:
    void on_confirmBtn_clicked();

private:
    Ui::PreferredSpellingWindow *ui;
    SpellChecker * checker_;
};

#endif // PREFERREDSPELLINGWINDOW_H
