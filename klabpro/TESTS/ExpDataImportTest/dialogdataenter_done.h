#ifndef DIALOGDATAENTER_DONE_H
#define DIALOGDATAENTER_DONE_H

#include <QDialog>

namespace Ui {
class DialogDataEnter_Done;
}

class DialogDataEnter_Done : public QDialog
{
    Q_OBJECT

public:
    explicit DialogDataEnter_Done(QWidget *parent = 0);
    ~DialogDataEnter_Done();

private:
    Ui::DialogDataEnter_Done *ui;
};

#endif // DIALOGDATAENTER_DONE_H
