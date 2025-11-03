/** *****************************************************************
 ** @file    reportparamsdialog_v2.h
 ** @author  ProgressGeo
 ** @version 0.2
 ** @date    first commit: 02.11.2018
 ** @date    last update : 15.03.2021
 ** @brief   LigaProc: header-file for dialog to choice report
 **          parameters
 ** @details Данный диалог работы с параметрами отчёта является
 **          устаревшим.
 **          В будущем вместо него везде должен использоваться диалог
 **          из файлов reportparamsdialog_v3.h / cpp
 ** @todo D будущем нужно везде заменить использование диалога
 **          ReportParamsDialog_v2 на диалог ReportParamsDialog_v3
 ********************************************************************
 ** @attention
 **
 ** <h2><center>&copy; COPYRIGHT 2017-2021 ProgressGeo</center></h2>
 ** All rights reserved
 **
 *******************************************************************/

#ifndef REPORTPARAMSDIALOG_V2_H
#define REPORTPARAMSDIALOG_V2_H

#include <QDialog>
#ifndef HAVE_QT5
#include <QtGui>
#else
#include <QtWidgets>
#endif
#include "datamanager.h"
#include <QAbstractButton>

namespace Ui {
class ReportParamsDialog_v2;
}

class ReportParamsDialog_v2 : public QDialog
{
    Q_OBJECT

public:
    explicit ReportParamsDialog_v2(QWidget *parent = 0);
    ~ReportParamsDialog_v2();
/*
    void SetDataCommon (TReportParamsCommon &argParams);
    void GetDataCommon (TReportParamsCommon &argParams);
    void SetData_Prs3  (TReportParamsPrs3   &argParams);
    void GetData_Prs3  (TReportParamsPrs3   &argParams);
    void SetData_Cmprs (TReportParamsCmprs  &argParams);
    void GetData_Cmprs (TReportParamsCmprs  &argParams);
    void SetData_Shear (TReportParamsShear  &argParams);
    void GetData_Shear (TReportParamsShear  &argParams);
*/
    void ShowDataCommon ();

    QString GetReportFileName ();

    enum TReportType
    {
//      reptypePRS3  = 1,
        reptypeCMPRS = 2,
        reptypeSHEAR = 3,

        reptypePRS3_FCE  = 21,
        reptypePRS3_FC   = 22,
        reptypePRS3_E    = 23,

        reptypeStub = -1
    };

    void SetMainObject     (TDataManager       *pMainObject);
    void SetProbaDataModel (QAbstractItemModel *pModel     );

    void        SetReportType (TReportType argType) {ReportType = argType;}
    TReportType GetReportType (void)                {return ReportType   ;}

    void SetReportDir (QDir argReportDir) {ReportsDir = argReportDir;}
private slots:

    void SlotOkPressed (QAbstractButton*);
    void SlotLogoImagePathSelect ();
    void SlotFileNameSelect ();

    void on_btnOpen_clicked();

    void on_btnSave_clicked();

    void SlotParamName01Change ();
    void SlotParamName02Change ();
    void SlotParamName03Change ();
    void SlotParamName04Change ();
    void SlotParamName05Change ();
    void SlotParamName06Change ();
    void SlotParamName07Change ();
    void SlotParamName08Change ();
    void SlotParamName09Change ();
    void SlotParamName10Change ();

    void on_btnTest_clicked();

    void on_btnValueFormat_clicked();
    void on_btnFileFormat_clicked();

    void SlotAdjustSize () {this->adjustSize ();}

private:
    Ui::ReportParamsDialog_v2 *ui;

    TReportParamsCommon ParamsCommon;
    TReportParamsPrs3   ParamsPrs3  ;
    TReportParamsCmprs  ParamsCmprs ;
    TReportParamsShear  ParamsShear ;
    void StoreUsersChoice_ParamsCommon ();

    bool MakeReport ();

    QString ReportFileExtension;
    QString GetExtensionFromFileFormat ();
    void ShowReportFileName ();

    QString ReportFileName;
    QString MakeNewReportFileName ();
    QString ReportFullFileName ();

    TReportType ReportType;

    QDir ReportsDir;

    TDataManager *pMainObject;
    QAbstractItemModel *pProbaDataModel;
};

#endif // REPORTPARAMSDIALOG_V2_H
