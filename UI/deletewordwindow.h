#ifndef DELETEWORDWINDOW_H
#define DELETEWORDWINDOW_H

#include <QDialog>

namespace Ui {
class DeleteWordWindow;
}

class DeleteWordWindow : public QDialog
{
    Q_OBJECT

public:
    explicit DeleteWordWindow(QWidget *parent = nullptr);
    ~DeleteWordWindow();

private:
    Ui::DeleteWordWindow *ui;
};

#endif // DELETEWORDWINDOW_H
