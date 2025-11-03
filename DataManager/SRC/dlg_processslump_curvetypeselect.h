/**
  ******************************************************************
  * @file    dlg_processslump_curvetypeselect.h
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

#ifndef DLG_PROCESSSLUMP_CURVETYPESELECT_H
#define DLG_PROCESSSLUMP_CURVETYPESELECT_H

#include <QDialog>
#include "experiment_type_data_SLUMP.h"

namespace Ui {
class DialogProcessSlump_CurveTypeSelect;
}

class DialogProcessSlump_CurveTypeSelect : public QDialog
{
    Q_OBJECT

public:
    explicit DialogProcessSlump_CurveTypeSelect(QWidget *parent = 0);
    ~DialogProcessSlump_CurveTypeSelect();

    void SetVariantEnabled_AtEnd    (bool inEnabled);
    void SetVariantEnabled_AtBegin  (bool inEnabled);
    void SetVariantEnabled_Combined (bool inEnabled);
    void SetVariantEnabled_Partial  (bool inEnabled);

    spcExpType_SLUMP::TExperimentDataUsedInProcess :: TRoleApplied GetRole ();

private:
    Ui::DialogProcessSlump_CurveTypeSelect *ui;

private slots:
    void SlotAdjustSize () {this->adjustSize ();}

};

#endif // DLG_PROCESSSLUMP_CURVETYPESELECT_H
