/** *****************************************************************
 ** @file    reportparamsdialog_v3.h
 ** @author  Kamenika-Lab
 ** @version 0.2
 ** @date    first commit: 02.11.2018
 ** @date    last update : 15.03.2021
 ** @brief   K-Lab.Pro: implementations for dialog to choice report
 **          parameters
 ** @details Данный диалог работает с новым вариантом выбора
 **          параметров отчёта. Данный диалог предназначен для
 **          замены старых вариантов, которые представлены в файлах
 **          reportparamsdialog.h / cpp и reportparamsdialog_v2.h / cpp,
 **          которые всё ещё используются в некоторых видах отчётов.
 **          В будущем вместо них везде должен использоваться диалог
 **          из данного файла (reportparamsdialog_v3.h / cpp).
 ** @todo D будущем нужно везде заменить использование диалогов
 **          ReportParamsDialog_OLD и ReportParamsDialog_v2 на диалог
 **          ReportParamsDialog_v3
 ********************************************************************
 ** @attention
 **
 ** <h2><center>&copy; COPYRIGHT 2017-2021 ProgressGeo</center></h2>
 ** All rights reserved
 **
 *******************************************************************/

#ifndef REPORTPARAMSDIALOG_V3_H
#define REPORTPARAMSDIALOG_V3_H

#include <QDialog>
#ifndef HAVE_QT5
#include <QtGui>
#else
#include <QtWidgets>
#endif
#include "datamanager.h"
#include <QAbstractButton>

namespace Ui {
class ReportParamsDialog_v3;
}

class ReportParamsDialog_v3 : public QDialog
{
    Q_OBJECT

public:
    explicit ReportParamsDialog_v3 (QWidget *parent = 0);
    ~ReportParamsDialog_v3 ();

    void SetMainObject     (TDataManager       *pMainObject);
    void SetProbaDataModel (QAbstractItemModel *pModel     );
    void ShowDataCommon ();

    QString GetReportFileName ();

    enum TReportType
    {
//      reptypePRS3        = 1,
        reptypeCMPRS       = 2,
        reptypeSHEAR       = 3,
        reptypeFROZENCMPRS = 4,
        reptypeSLUMP       = 5,

        reptypePRS3        = 20,
        reptypePRS3_FCE    = 21,
        reptypePRS3_FC     = 22,
        reptypePRS3_E      = 23,
        reptypePRS3_COMBO  = 25,

        reptypeStub = -1
    };

    void        SetReportType (TReportType argType) {ReportType = argType;}
    TReportType GetReportType (void)                {return ReportType   ;}

    void SetReportDir (QDir argReportDir) {ReportsDir = argReportDir;}

private slots:

    void SlotOkPressed (QAbstractButton*);
    void SlotLogoImagePathSelect ();
 #if 0
    void SlotFileNameSelect ();
#endif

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

    void on_chkPRS3ParamsUsePage_FiC_clicked();

    void on_btnTest_3_clicked();

    void on_btnTestPdf_clicked();

    void on_btnMSExcel_clicked();

    void on_btnMSExcel_EditTags_clicked();

    void on_btnTestExcel_clicked();

    void on_btnMSWord_clicked();

    void on_btnMSWord_EditTags_clicked();

    void on_btnTestWord_clicked();

    void on_btnLogoImagePathSelect_clicked();

    void on_btnStorePdf_clicked();

    void on_btnStoreExcel_clicked();

    void on_btnStoreWord_clicked();

private:
    Ui::ReportParamsDialog_v3 *ui;

    TReportParamsCommon       ParamsCommon     ;
    TReportParamsPrs3         ParamsPrs3       ;
    TReportParamsCmprs        ParamsCmprs      ;
    TReportParamsShear        ParamsShear      ;
    TReportParamsFrozenCmprs  ParamsFrozenCmprs;
    TReportParamsSlump        ParamsSlump      ;
 //17.02.2023
    QString MkReportFileExtension_old;
    QString MkParamsPrs3_FileFormat_Name_old;
    QString MkParamsCmprs_FileFormat_Name_old;
    QString MkParamsShear_FileFormat_Name_old;
    QString MkParamsFrozenCmprs_FileFormat_Name_old;
    QString MkParamsSlump_FileFormat_Name_old;
    void MkSetParamReport(const char* pRE,const char* pFName )
    {
        MkReportFileExtension_old=ReportFileExtension;
        MkParamsPrs3_FileFormat_Name_old=ParamsPrs3.FileFormat_Name;
        MkParamsCmprs_FileFormat_Name_old=ParamsCmprs.FileFormat_Name;
        MkParamsShear_FileFormat_Name_old=ParamsShear.FileFormat_Name;
        MkParamsFrozenCmprs_FileFormat_Name_old=ParamsFrozenCmprs.FileFormat_Name;
        MkParamsSlump_FileFormat_Name_old=ParamsSlump.FileFormat_Name;
        ReportFileExtension=pRE;

        // Pdf MSExcel MSWord
        ParamsPrs3.FileFormat_Name=pFName;
        ParamsCmprs.FileFormat_Name=pFName;
        ParamsShear.FileFormat_Name=pFName;
        ParamsFrozenCmprs.FileFormat_Name=pFName;
        ParamsSlump.FileFormat_Name=pFName;

    }
    void MkRestoreParamReport()
    {
        ReportFileExtension=MkReportFileExtension_old;

        ParamsPrs3.FileFormat_Name=MkParamsPrs3_FileFormat_Name_old;
        ParamsCmprs.FileFormat_Name=MkParamsCmprs_FileFormat_Name_old;
        ParamsShear.FileFormat_Name=MkParamsShear_FileFormat_Name_old;
        ParamsFrozenCmprs.FileFormat_Name=MkParamsFrozenCmprs_FileFormat_Name_old;
        ParamsSlump.FileFormat_Name=MkParamsSlump_FileFormat_Name_old;

    }
    QString MkGetPathToTemplateEditProgramm (QString argFileName);
    bool MkSearchFilePath (QString StartDirAbsolutePath, QString FileNameToFind, QString &Path, bool IsStartSearch);
    void MkMakeTest(int par,bool UseReportsDir=false);


 //*********************************
    void StoreUsersChoice_ParamsCommon ();

    bool MakeReport ();

    QString ReportFileExtension;
    QString GetExtensionFromFileFormat ();
    void ShowReportFileName ();

    QString ReportFileName;   //имя файла записи
    QString MakeNewReportFileName ();
    QString ReportFullFileName ();

    TReportType ReportType;

    QDir ReportsDir;

    TDataManager *pMainObject;
    QAbstractItemModel *pProbaDataModel;

    bool PrepareReportParamsPrs3        ();
    bool PrepareReportParamsCmprs       ();
    bool PrepareReportParamsShear       ();
    bool PrepareReportParamsFrozenCmprs ();
    bool PrepareReportParamsSlump       ();

    bool CheckForPrs3PdfSomePageSelected ();
};

#endif // REPORTPARAMSDIALOG_V3_H
