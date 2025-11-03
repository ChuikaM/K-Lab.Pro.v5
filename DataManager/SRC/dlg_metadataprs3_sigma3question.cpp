#include "dlg_metadataprs3_sigma3question.h"
//#include "ui_dialogmetadataprs3_sigma3question.h"
#include "ui_dlg_metadataprs3_sigma3question.h"

DialogMetaDataPrs3_Sigma3Question :: DialogMetaDataPrs3_Sigma3Question (QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogMetaDataPrs3_Sigma3Question)
{
    ui->setupUi(this);

    SetChoiceRecalcDeviator ();
//  SetChoiceRecalcSigma1   ();
//  SetChoiceCancel         ();

    QMetaObject :: invokeMethod (this, "SlotAdjustSize"    , Qt::QueuedConnection);
}

DialogMetaDataPrs3_Sigma3Question :: ~DialogMetaDataPrs3_Sigma3Question ()
{
    delete ui;
}
void DialogMetaDataPrs3_Sigma3Question :: SetChoiceRecalcDeviator ()
{
    Choice = choiceRECALC_DEVIATOR;
    if (!ui->rbtRecalcDeviator->isChecked()) ui->rbtRecalcDeviator->setChecked (true );
}
void DialogMetaDataPrs3_Sigma3Question :: SetChoiceRecalcSigma1   ()
{
    Choice = choiceRECALC_SIGMA1;
    if (!ui->rbtRecalcSigma1->isChecked()) ui->rbtRecalcSigma1->setChecked (true );
}
void DialogMetaDataPrs3_Sigma3Question :: SetChoiceCancel         ()
{
    Choice = choiceCANCEL;
    if (!ui->rbtCancel->isChecked()) ui->rbtCancel->setChecked (true );
}


void DialogMetaDataPrs3_Sigma3Question :: on_rbtRecalcDeviator_toggled (bool checked)
{
    if (!checked) return;
    SetChoiceRecalcDeviator ();
//  SetChoiceRecalcSigma1   ();
//  SetChoiceCancel         ();
}

void DialogMetaDataPrs3_Sigma3Question :: on_rbtRecalcSigma1_toggled (bool checked)
{
    if (!checked) return;
//  SetChoiceRecalcDeviator ();
    SetChoiceRecalcSigma1   ();
//  SetChoiceCancel         ();
}

void DialogMetaDataPrs3_Sigma3Question::on_rbtCancel_toggled(bool checked)
{
    if (!checked) return;
//  SetChoiceRecalcDeviator ();
//  SetChoiceRecalcSigma1   ();
    SetChoiceCancel         ();
}
