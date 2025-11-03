/**
  ******************************************************************
  * @file    dlg_processslump_curvetypeselect.cpp
  * @author  Kamenika-Lab
  * @version 0.2
  * @date    first commit: DD.MM.YYYY
  * @date    last update : 13.12.2021
  * @brief   K-Lab.Pro
  * @details source-file for properties selection dialog of slump
  *          experiment processing
  ******************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2017-2021 ProgressGeo</center></h2>
  * All rights reserved
  *
  ******************************************************************
  */

#include "dlg_processslump_curvetypeselect.h"
#include "ui_dlg_processslump_curvetypeselect.h"

DialogProcessSlump_CurveTypeSelect::DialogProcessSlump_CurveTypeSelect(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogProcessSlump_CurveTypeSelect)
{
    ui->setupUi(this);

    setWindowTitle ("Выбор параметров");

    // сейчас мы пока не используем доп. параметры
    ui->grpAddParams->hide ();

    // вариант с комбинированным замачиванием тоже
    // пока не используется. Он вообще присутствует в
    // этом диалоге на всякий случай, так как при
    // расчёте по комбинированной схеме данный диалог
    // вообще не вызывается.
    ui->rbtSoakCombined->hide ();

    QMetaObject :: invokeMethod (this, "SlotAdjustSize"    , Qt::QueuedConnection);
}

DialogProcessSlump_CurveTypeSelect::~DialogProcessSlump_CurveTypeSelect()
{
    delete ui;
}

void DialogProcessSlump_CurveTypeSelect :: SetVariantEnabled_AtEnd    (bool inEnabled) {ui->rbtSoakAtEnd   ->setVisible (inEnabled);}
void DialogProcessSlump_CurveTypeSelect :: SetVariantEnabled_AtBegin  (bool inEnabled) {ui->rbtSoakAtBegin ->setVisible (inEnabled);}
void DialogProcessSlump_CurveTypeSelect :: SetVariantEnabled_Combined (bool inEnabled) {ui->rbtSoakCombined->setVisible (inEnabled);}
void DialogProcessSlump_CurveTypeSelect :: SetVariantEnabled_Partial  (bool inEnabled) {ui->rbtSoakPartial ->setVisible (inEnabled);}

spcExpType_SLUMP::TExperimentDataUsedInProcess::TRoleApplied DialogProcessSlump_CurveTypeSelect :: GetRole ()
{
    if (0)                                      return spcExpType_SLUMP::TExperimentDataUsedInProcess::roleNotUsed     ;
    else if (ui->rbtSoakAtEnd   ->isChecked ()) return spcExpType_SLUMP::TExperimentDataUsedInProcess::roleSoakAtEnd   ;
    else if (ui->rbtSoakAtBegin ->isChecked ()) return spcExpType_SLUMP::TExperimentDataUsedInProcess::roleSoakAtBegin ;
    else if (ui->rbtSoakCombined->isChecked ()) return spcExpType_SLUMP::TExperimentDataUsedInProcess::roleSoakCombined;
    else if (ui->rbtSoakPartial ->isChecked ()) return spcExpType_SLUMP::TExperimentDataUsedInProcess::roleSoakPartial ;
    else                                        return spcExpType_SLUMP::TExperimentDataUsedInProcess::roleNotUsed     ;
}

