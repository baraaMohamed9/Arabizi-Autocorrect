#ifndef PREFERREDSPILLINGWINDOW_H
#define PREFERREDSPILLINGWINDOW_H

#include <QDialog>

namespace Ui {
class PreferredSpillingWindow;
}

class PreferredSpillingWindow : public QDialog
{
    Q_OBJECT

public:
    explicit PreferredSpillingWindow(QWidget *parent = nullptr);
    ~PreferredSpillingWindow();

private:
    Ui::PreferredSpillingWindow *ui;
};

#endif // PREFERREDSPILLINGWINDOW_H
