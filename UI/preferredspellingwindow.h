#ifndef PREFERREDSPELLINGWINDOW_H
#define PREFERREDSPELLINGWINDOW_H

#include <QDialog>

namespace Ui {
class PreferredSpellingWindow;
}

class PreferredSpellingWindow : public QDialog
{
    Q_OBJECT

public:
    explicit PreferredSpellingWindow(QWidget *parent = nullptr);
    ~PreferredSpellingWindow();

private:
    Ui::PreferredSpellingWindow *ui;
};

#endif // PREFERREDSPELLINGWINDOW_H
