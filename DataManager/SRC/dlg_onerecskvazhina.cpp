#include "dlg_onerecskvazhina.h"
//#include "ui_dialogonerecskvazhina.h"
#include "ui_dlg_onerecskvazhina.h"

DBOneRecDialogSkvazhini::DBOneRecDialogSkvazhini(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DBOneRecDialogSkvazhini)
{
    ui->setupUi(this);

    ui->edtName       ->setEnabled (true);
    ui->edtDescription->setEnabled (true);

    QMetaObject :: invokeMethod (this, "SlotAdjustSize"    , Qt::QueuedConnection);
}

DBOneRecDialogSkvazhini::~DBOneRecDialogSkvazhini()
{
    delete ui;
}

void DBOneRecDialogSkvazhini :: SetMainTitle (QString s)
{
    ui->lblMainTitle->setText (s);
}

void DBOneRecDialogSkvazhini :: SetData (TDBTableRecordSkvazhina *pRec)
{
    QString id_str;
    QString obj_id_str;

    id_str     = QString::number (pRec->ID);
    obj_id_str = QString::number (pRec->OBJECT_DATA.ID);

    ui->lblID         ->setText (id_str            );
    ui->lblObjectID   ->setText (obj_id_str        );
    ui->lblObjectName ->setText (pRec->OBJECT_DATA.NAME);
    ui->edtName       ->setText (pRec->NAME        );
    ui->edtDescription->setText (pRec->DESCRIPTION );
//  ui->edtDate       ->setDate (pRec->DATE.date ());

    ui->lblObjectDescription->setText (pRec->OBJECT_DATA.DESCRIPTION);
}
void DBOneRecDialogSkvazhini :: GetData (TDBTableRecordSkvazhina *pRec)
{
    int id     = ui->lblID      ->text().toInt ();
    int obj_id = ui->lblObjectID->text().toInt ();
    pRec->ID          = id;
    pRec->NAME        = ui->edtName       ->text ();
    pRec->DESCRIPTION = ui->edtDescription->text ();
//  pRec->DATE        = QDateTime (ui->edtDate->date ());

//  pRec->OBJECT_ID   = obj_id;
//  pRec->OBJECT_NAME = ui->lblObjectName ->text ();
    pRec->OBJECT_DATA.ID   = obj_id;
    pRec->OBJECT_DATA.NAME = ui->lblObjectName ->text ();
}

void DBOneRecDialogSkvazhini :: SetViewMode ()
{
    ui->edtName       ->setDisabled (true);
    ui->edtDescription->setDisabled (true);
}
