#ifndef DBONERECDIALOGOBJECTS_H
#define DBONERECDIALOGOBJECTS_H

#include <QDialog>

#include "probaselect_interface.h"

namespace Ui {
class DBOneRecDialogObjects;
}

class DBOneRecDialogObjects : public QDialog
{
    Q_OBJECT

public:
    explicit DBOneRecDialogObjects(QWidget *parent = 0);
    ~DBOneRecDialogObjects();

    void SetMainTitle (QString s);
    void SetData      (TDBTableRecordObject &Rec);
    void GetData      (TDBTableRecordObject &Rec);
    void SetViewMode  ();

private:
    Ui::DBOneRecDialogObjects *ui;
};

#endif // DBONERECDIALOGOBJECTS_H
