#ifndef ADDWORD_H
#define ADDWORD_H

#include <QDialog>
#include "SpellChecker.h"

namespace Ui {
class AddWord;
}

class AddWord : public QDialog
{
    Q_OBJECT

public:
    explicit AddWord(SpellChecker* &checker, QWidget *parent = nullptr);
    ~AddWord();

private slots:
    void on_pushButton_clicked();

private:
    Ui::AddWord *ui;
    SpellChecker * checker_;
};

#endif // ADDWORD_H
