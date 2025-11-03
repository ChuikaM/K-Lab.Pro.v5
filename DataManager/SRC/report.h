/** *****************************************************************
 ** @file    report.h
 ** @author  Kamenika-Lab
 ** @version 0.2
 ** @date    first commit: 02.11.2018
 ** @date    last update : 15.03.2021
 ** @brief   K-Lab.Pro
 ** @details header-file of reports make
 ********************************************************************
 ** @attention
 **
 ** <h2><center>&copy; COPYRIGHT 2017-2021 ProgressGeo</center></h2>
 ** All rights reserved
 **
 *******************************************************************/

#ifndef REPORT_H
#define REPORT_H

#include "reportparams.h"
/*------------------------------------------------------------------*/
/**
 * @brief ReportToFile
 *        формирование отчёта для заданного метода в файл с заданным именем
 * @details Первоначальный (устаревший) вариант формирования отчёта. Пока
 *        ещё используется в некоторых видах отчётов по трёхосному сжатию.
 *        Вместо этой функции должен использоваться класс @ref TReportToFile
 * @todo D будущем нужно везде заменить использование функции ReportToFile
 *        на использование класса @ref TReportToFile, после чего удалить
 *        функцию ReportToFile.
 * @param FileName
 *        имя файла (формат pdf), куда будет сформирован отчёт
 * @param Method1
 *        признак, строить ли отчёт по результатам обработки методом 1
 * @param Method2
 *        признак, строить ли отчёт по результатам обработки методом 2
 * @return
 *        true - если отчёт сформирован и ошибок не возникло
 *        false - если при формировании отчёта возникли ошибки
 <!---------------------------------------------------------------->*/
bool ReportToFile (TReportParams_OLD ReportParams, QString FileName, bool Method1, bool Method2);

bool ReportToFile_Cmprs (TReportParamsCommon ReportParams, QString FileName, TReportParamsCmprs CmprsParams);
/*------------------------------------------------------------------*/


/*------------------------------------------------------------------*/
/*                 объект формирующий файл с отчётом                */
/*------------------------------------------------------------------*/
/* Использует для формирования отчёта данные из глобальных структур */
/* TDataManager :: ReportParamsCommon,                              */
/* TDataManager :: ReportParamsPrs3,                                */
/* TDataManager :: ReportParamsCmprs и т.д.                         */
/*------------------------------------------------------------------*/
#ifndef HAVE_QT5
#include <QtGui>
#else
#include <QtWidgets>
#endif
#include <QPrinter>
#include <QPainter>
#include <QPen>
#include <QPixmap>
//#include <QPrintDialog>
#include <QTextDocument>
#include <QString>
#include <QErrorMessage>

#include "datamanager.h"

class TReportToFile
{
  public:

    // конструктор
    TReportToFile ();
    // деструктор
   ~TReportToFile ();

    // установка имени файла отчёта
    void SetFileName (QString Name) {FileName = Name;}
    // задать набор общих параметров отчёта (если не
    // задавать, то будет использован TDataManager :: ReportParamsCommon
    void SetReportParamsCommon (TReportParamsCommon *pArgReportParamsCommon) {pReportParamsCommon = pArgReportParamsCommon;}
    // задать набор параметров отчёта по трёхосному сжатию (если не
    // задавать, то будет использован TDataManager :: ReportParamsPrs3
    void SetReportParamsPrs3   (TReportParamsPrs3   *pArgReportParamsPrs3  ) {pReportParamsPrs3   = pArgReportParamsPrs3  ;}
    // задать набор параметров отчёта по компрессионному сжатию (если не
    // задавать, то будет использован TDataManager :: ReportParamsCmprs
    void SetReportParamsCmprs  (TReportParamsCmprs  *pArgReportParamsCmprs ) {pReportParamsCmprs  = pArgReportParamsCmprs ;}
    // задать набор параметров отчёта по одноплоскостному срезу (если не
    // задавать, то будет использован TDataManager :: ReportParamsPrs3
    void SetReportParamsShear   (TReportParamsShear  *pArgReportParamsShear ) {pReportParamsShear  = pArgReportParamsShear ;}
    // задать набор параметров отчёта по компрессионному сжатию мерзл. грунтов (если не
    // задавать, то будет использован TDataManager :: ReportParamsCmprs
    void SetReportParamsFrozenCmprs  (TReportParamsFrozenCmprs  *pArgReportParamsFrozenCmprs) {pReportParamsFrozenCmprs = pArgReportParamsFrozenCmprs ;}
    // задать набор параметров отчёта по экспериментам определения свойств просадочности (если не
    // задавать, то будет использован TDataManager :: ReportParamsCmprs
    void SetReportParamsSlump  (TReportParamsSlump  *pArgReportParamsSlump) {pReportParamsSlump = pArgReportParamsSlump ;}

    void SetParentWidget (QWidget *argpParentWidget) {pParentWidget = argpParentWidget;}

    // сформировать отчёт по эксперименту трёхосного сжатия,
    // расчёт Fi, C, E
    bool Prs3_FCE () {return false;}
    // сформировать отчёт по эксперименту трёхосного сжатия,
    // расчёт Fi, C
    bool Prs3_FC  () {return false;}
    // сформировать отчёт по эксперименту трёхосного сжатия,
    // расчёт E
    bool Prs3_E   () {return false;}
    // сформировать отчёт по эксперименту трёхосного сжатия,
    // расчёт Cu
    bool Prs3_Cu  () {return false;}

    // сформировать отчёт по эксперименту трёхосного сжатия,
    // расчёт Fi, C, E, E50, Eur, Cu, Puasson, Dilatan
    bool Prs3 ();

    // сформировать отчёт по эксперименту компрессионного сжатия,
    // расчёт Eoed, Eoed_ref, m
    bool Cmprs ();

    // сформировать отчёт по эксперименту одноплоскостного среза,
    // расчёт Fi, C
    bool Shear ();

    // сформировать отчёт по эксперименту компрессионного сжатия мерзл. грунтов,
    // расчёт Eoed, Eoed_ref, m
    bool FrozenCmprs ();

    // сформировать отчёт по эксперименту определения свойств просадочности
    bool Slump ();

  private:

    bool Pdf_InitPrintDevice ();
    bool Pdf_MakeFirstPage ();
    bool Pdf_MakeNextPage  ();
    bool Pdf_PaintGOSTFrame ();
//  bool Pdf_PaintTitleText (QString TitleText);
    bool Pdf_PaintCommonParams ();
    bool Pdf_EndPaint ();
/*
    bool Pdf_PaintGeneralExpParams (QString argExperimentSchema,
                                    QString argExperimentMode  ,
                                    double  argObrazecDiameter ,
                                    double  argObrazecHeight   ,
                                    double  argConsPressMpa    ,
                                    QString argEquipmentName   );
*/
    bool Pdf_PaintGeneralExpParams (TReportParamsExperimentCommon argParams);

    bool Pdf_PaintResultsPrs3_FiC ();
    bool Pdf_PaintResultsPrs3_E50 ();
    bool Pdf_PaintResultsPrs3_Etangent ();
    bool Pdf_PaintResultsPrs3_Cu  ();
    bool Pdf_PaintResultsPrs3_Puasson ();
    bool Pdf_PaintResultsPrs3_Eur ();
    bool Pdf_PaintResultsPrs3_Dilatan ();
    bool Pdf_PaintResultsCmprs ();
    bool Pdf_PaintResultsShear ();
    bool Pdf_PaintResultsFrozenCmprs ();
    bool Pdf_PaintResultsSlump ();

    bool MSWord_ReportPrs3  ();
    bool MSWord_ReportCmprs ();
    bool MSWord_ReportShear ();
    bool MSWord_ReportFrozenCmprs ();
    bool MSWord_ReportSlump ();
    bool MSExcel_ReportPrs3  ();
    bool MSExcel_ReportCmprs ();
    bool MSExcel_ReportShear ();
    bool MSExcel_ReportFrozenCmprs ();
    bool MSExcel_ReportSlump ();

    void ExperimentTableValue_ReportCmprs (QString aLineTemplate, int aIntervalIndex, QString &aStr, double &DataVal);

    QString FileName;
    QPrinter Printer;
    QPainter Painter;
    QPen     Pen ;
    QFont    Font;
    QRect    Rect;
    QPixmap *pPixmap;
    QTextDocument TextDoc;

    QErrorMessage ErrMsg;

    int PageNo   ;
    int PageNoMax;

    double Scale_x;
    double Scale_y;

    QString DocumentTitle;

    TReportParamsCommon      *pReportParamsCommon     ;
    TReportParamsPrs3        *pReportParamsPrs3       ;
    TReportParamsCmprs       *pReportParamsCmprs      ;
    TReportParamsShear       *pReportParamsShear      ;
    TReportParamsFrozenCmprs *pReportParamsFrozenCmprs;
    TReportParamsSlump       *pReportParamsSlump      ;

    QMap <QString, QString> ReplacingMapCommon     ;
    QMap <QString, QString> ReplacingMapPrs3       ;
    QMap <QString, QString> ReplacingMapCmprs      ;
    QMap <QString, QString> ReplacingMapShear      ;
    QMap <QString, QString> ReplacingMapFrozenCmprs;
    QMap <QString, QString> ReplacingMapSlump      ;

    void FillReplacingMapCommon      ();
    void FillReplacingMapPrs3        ();
    void FillReplacingMapCmprs       ();
    void FillReplacingMapShear       ();
    void FillReplacingMapFrozenCmprs ();
    void FillReplacingMapSlump       ();

    double YResultsTop   ;
    double YResultsBottom;

    double XLLeft ;
    double XLRight;
    double XLMid  ;

    double BottomOfGraph;

    QWidget *pParentWidget;

    double Pdf_ExperimentSchema_Xa;
    double Pdf_ExperimentSchema_Xb;
    double Pdf_ExperimentSchema_Ya;
    double Pdf_ExperimentSchema_Yb;
};
/*------------------------------------------------------------------*/

#endif // REPORT_H
