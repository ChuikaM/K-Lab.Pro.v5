#ifndef DBONERECDIALOGOBRAZEC_H
#define DBONERECDIALOGOBRAZEC_H

#include <QDialog>

#include "probaselect_interface.h"

namespace Ui {
class DBOneRecDialogObrazec;
}

class DBOneRecDialogObrazec : public QDialog
{
    Q_OBJECT

public:
    explicit DBOneRecDialogObrazec(QWidget *parent = 0);
    ~DBOneRecDialogObrazec();

    void SetMainTitle (QString s);
    void SetData      (TDBTableRecordObrazec *pRec);
    void GetData      (TDBTableRecordObrazec *pRec);

public slots:
    void SetModeView  ();
    void SetModeEdit  ();

private:
    Ui::DBOneRecDialogObrazec *ui;
    void SetEditable (bool editable);
};

#endif // DBONERECDIALOGOBRAZEC_H
