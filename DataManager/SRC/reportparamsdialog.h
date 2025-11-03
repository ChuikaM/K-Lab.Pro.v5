/** *****************************************************************
 ** @file    reportparamsdialog.h
 ** @author  Kamenika-Lab
 ** @version 0.2
 ** @date    first commit: 02.11.2018
 ** @date    last update : 15.03.2021
 ** @brief   K-Lab.Pro: header-file for dialog to choice report
 **          parameters
 ** @details Данный диалог работает с превоервоначальным (устаревшим)
 **          вариантом формирования отчёта. Пока
 **          ещё используется в некоторых видах отчётов по трёхосному
 **          сжатию.
 **          В будущем вместо него везде должен использоваться диалог
 **          из файлов reportparamsdialog_v3.h / cpp
 ** @todo D будущем нужно везде заменить использование диалога
 **          ReportParamsDialog_OLD на диалог ReportParamsDialog_v3
 ********************************************************************
 ** @attention
 **
 ** <h2><center>&copy; COPYRIGHT 2017-2021 ProgressGeo</center></h2>
 ** All rights reserved
 **
 *******************************************************************/

#ifndef REPORTPARAMSDIALOG_H
#define REPORTPARAMSDIALOG_H

#include <QDialog>
//#include "ConsProcPluginInterface.h"
//#include "PluginData.h"
#ifndef HAVE_QT5
#include <QtGui>
#else
#include <QtWidgets>
#endif
#include "datamanager.h"
#include <QAbstractButton>

namespace Ui {
class ReportParamsDialog_OLD;
}

class ReportParamsDialog_OLD : public QDialog
{
    Q_OBJECT

public:
    explicit ReportParamsDialog_OLD(QWidget *parent = 0);
    ~ReportParamsDialog_OLD();

    void SetData (TReportParams_OLD &argParams);
    void GetData (TReportParams_OLD &argParams);
//  void    SetDefaultReportDir (QString Dir) {DefaultReportDir = Dir ;}
//  QString GetDefaultReportDir (           ) {return DefaultReportDir;}
//  QString GetReportFileName () {return ReportFileName;}
    QString GetReportFileName ();

public slots:
private slots:
//  void SlotMakeReport     ();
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

    void SlotAdjustSize () {this->adjustSize ();}

    void on_btnFileFormat_clicked();

private:
    Ui::ReportParamsDialog_OLD *ui;

//  QString ReportsDirName;
    TReportParams_OLD Params;
    void SaveData ();

    bool MakeReport ();

//  QString DefaultReportDir;
    QString ReportFileName;
    QString MakeNewReportFileName ();
    QString ReportFullFileName ();

    TReportValueFormat Format_PRS3_Fi ;
    TReportValueFormat Format_PRS3_C  ;
    TReportValueFormat Format_PRS3_E50;
    TReportValueFormat Format_PRS3_Cu ;
    TReportValueFormat Format_PRS3_PUASSON;
    TReportValueFormat Format_PRS3_DILATAN;

    TReportValueFormat Format_PRS3_ConsPressMpa_FiC;
    TReportValueFormat Format_PRS3_ConsPressMpa_E50;

    TReportValueFormat Format_PRS3_ExperimentData_Pressure;

    TReportValueFormat Format_CMPRS_P      ;
    TReportValueFormat Format_CMPRS_Epsylon;
    TReportValueFormat Format_CMPRS_Eoed   ;

    QString FileFormat_Name;
    QString FileFormat_MSWordTemplateFile ;
    QString FileFormat_MSExcelTemplateFile;

    QString ReportFileExtension;
//  QString GetExtensionFromFileFormat (QString FormatName, QString TemplateFileName);
    QString GetExtensionFromFileFormat ();
    void ShowReportFileName ();
};

#endif // REPORTPARAMSDIALOG_H
