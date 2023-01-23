/** *****************************************************************
 ** @file    reportparams.h
 ** @author  ProgressGeo
 ** @version 0.2
 ** @date    first commit: 02.11.2018
 ** @date    last update : 25.02.2022
 ** @brief   LigaProc
 ** @details types definition for report's parameters data structure
 ********************************************************************
 ** @attention
 **
 ** <h2><center>&copy; COPYRIGHT 2017-2021 ProgressGeo</center></h2>
 ** All rights reserved
 **
 *******************************************************************/

#ifndef REPORTPARAMS_H
#define REPORTPARAMS_H

#include <QtCore>
#include <QPixmap>
#include <QDir>

struct TReportParams;

/*------------------------------------------------------------------*/
typedef struct TReportGruntParam
{
    QString Name;
    QString Value;
    bool    ValueUse;
}
TReportGruntParam;

typedef struct TReportPodpis
{
    bool    Enabled  ;
    QString LeftPart ;
    QString RightPart;
}
TReportPodpis;

typedef struct TReportExperimentData_Prs3
{
    QColor Color;
    bool   UsedInFiC;
    bool   UsedInE50;

    double Sigma3;
    double Deviator;
    double Ppore;

    double Sigma1  ;
    double Epsylon1;
    double EpsylonV;
    double DeltaH  ;
    double DeltaV  ;
}
TReportExperimentData_Prs3;

typedef struct TReportExperimentData_Shear
{
    double Sigma;
    double Tau;
    QColor Color;
    bool   UsedInFiC;
}
TReportExperimentData_Shear;

typedef struct TReportValueFormat
{
    QString UnitName ; // пока решено хранить имя единицы измерения вместо номера - более наглядно, особенно в xml хранилище
    int     Precision; // число точек после запятой
}
TReportValueFormat;

typedef enum TReportPlotAxisDirection
{
    reppltaxisdirUp    = 1,
    reppltaxisdirDown  = 2,
    reppltaxisdirLeft  = 3,
    reppltaxisdirRight = 4,

    reppltaxisdirStub = 0
}
TReportPlotAxisDirection;

typedef enum TReportPlotLegendPosition
{
    reppltlegendposUpLeft    = 1,
    reppltlegendposUpRight   = 2,
    reppltlegendposDownLeft  = 3,
    reppltlegendposDownRight = 4,

    reppltlegendposStub = 0
}
TReportPlotLegendPosition;


/** @struct Структура различных данных, используемых в отчётах, формируемых plugin-ом
    !!!ATT!!! - эта структура используется старым вариантом формирования отчёта
                (необъектная версия), который сейчас применяется только для эксперим-
                ментов трёхосного сжатия
 */
typedef struct TReportParams_OLD
{
//  QString DefaultReportDir;
    QDir ReportsDir;

    QString LogoImagePath;
    QString ProtocolNo;
    QString LaborNo;
    QString Zakazchik;
    QString ObjectName;

    QString SkvazhinaName;
    QString GruntName;
    QString GruntState;
    QString EquipmentName;

    QString IGE;
    QString ExperimentSchema;
    QString ExperimentMode  ;

    double ObrazecDiameter ;
    double ObrazecHeight   ;

//  double ConsPressMpa;
    double ConsPressMpa_FiC;
    double ConsPressMpa_E50;
    double DeepMpa;
    double Deep;

    TReportGruntParam GruntParam [10];
    TReportPodpis     Podpis     [4 ];

    QPixmap PlotFiC;
    QPixmap PlotE50;
    QPixmap PlotDeviatorEpsylon;
    QPixmap PlotEtangent;
    QPixmap PlotEur;
    QPixmap PlotCu;
    QPixmap PlotPuasson;
    QPixmap PlotDilatan_EpsylonV;
    QPixmap PlotDilatan_Deviator;

    double  Fi ;
    double  C  ;
//  double  Old_E_E50;
    double  E50;
    double  Etangent;
    double  Eur;
    double  Cu ;
    double  Puasson ;
    double  Dilatan ;

    QList <TReportExperimentData_Prs3> ExperimentData;
    bool ShowPporeFlag;

    bool MakePageFiC;    // старый способ указания используемых страниц pdf-отчёта
    bool MakePageE50;    // старый способ указания используемых страниц pdf-отчёта
    bool ShowCu_on_FiC;  // старый способ указания используемых страниц pdf-отчёта
    bool PagesByUserChoice;    // новый способ

    // флаги для нового способа указания используемых страниц
    bool UserChoiceUsePage_FiC     ;
    bool UserChoiceUsePage_E50     ;
    bool UserChoiceUsePage_Etangent;
    bool UserChoiceUsePage_Cu      ;
    bool UserChoiceUsePage_Eur     ;
    bool UserChoiceUsePage_Puasson ;
    bool UserChoiceUsePage_Dilatan ;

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

    TReportValueFormat Format_SHEAR_Fi ;
    TReportValueFormat Format_SHEAR_C  ;
    TReportValueFormat Format_SHEAR_ExperimentData_Pressure;

    QString FileFormat_Name;
    QString FileFormat_MSWordTemplateFile ;
    QString FileFormat_MSExcelTemplateFile;


    TReportGruntParam GruntParam_Ro ;
    TReportGruntParam GruntParam_RoS;
    TReportGruntParam GruntParam_RoD;

    TReportGruntParam GruntParam_Kpor;
    TReportGruntParam GruntParam_Porist_N;
    TReportGruntParam GruntParam_Porist_E;

    TReportGruntParam GruntParam_Sr;
    TReportGruntParam GruntParam_Wlazhn_W;
    TReportGruntParam GruntParam_Wlazhn_Wl;
    TReportGruntParam GruntParam_Wlazhn_Wp;

    TReportGruntParam GruntParam_Plast_Ip;
    TReportGruntParam GruntParam_Plast_IL;

    TReportGruntParam GruntParam_Gran_P10     ;
    TReportGruntParam GruntParam_Gran_10_5    ;
    TReportGruntParam GruntParam_Gran_5_2     ;
    TReportGruntParam GruntParam_Gran_2_1     ;
    TReportGruntParam GruntParam_Gran_1_05    ;
    TReportGruntParam GruntParam_Gran_05_025  ;
    TReportGruntParam GruntParam_Gran_025_01  ;
    TReportGruntParam GruntParam_Gran_01_005  ;
    TReportGruntParam GruntParam_Gran_005_001 ;
    TReportGruntParam GruntParam_Gran_001_0005;
    TReportGruntParam GruntParam_Gran_m0005   ;

    TReportGruntParam GruntParam_SKALN_SIGMA_SZH ; ///< предел прочности скального грунта, сжатие
    TReportGruntParam GruntParam_SKALN_SIGMA_RAST; ///< предел прочности скального грунта, растяжение

    QWidget *ParentWidget;
}
TReportParams_OLD;

void ClearReportParams_OLD (TReportParams_OLD *pParams);


/*------------------------------------------------------------------*/
class TReportParamsExperimentCommon
{
  public:

    TReportParamsExperimentCommon () {ClearData ();}

    QString Schema;               ///< Сжема эксперимента (НН, КН и т.д.)
    QString Mode  ;

    double  ObrazecDiameter;
    double  ObrazecHeight  ;
    double  ObrazecArea () {return (3.14159265354 * ObrazecDiameter * ObrazecDiameter / 4.0);}

    QString EquipmentName  ;

    QDateTime DATE           ; ///< дата проведения эксперимента над данным образцом

    QString SoilState;    ///< состояние грунта

    void ClearData ();

//  TReportExperimentData_Prs3 ExperimentData;
//  QPixmap PlotFiC;
//  double  ConsPressMpa_FiC;
//  bool UserChoiceUsePage_FiC;

};
/*------------------------------------------------------------------*/
/** @struct Структура общих данных, используемых в отчётах,
 *          формируемых plugin-ом
 *
 */
/*------------------------------------------------------------------*/
//typedef struct TReportParamsCommon
class TReportParamsCommon
{
public:
    TReportParamsCommon () {ClearData ();}

//  QString DefaultReportDir;
//  QDir ReportsDir;

    QString LogoImagePath;
    QString ProtocolNo;
    QString LaborNo   ;    ///< Лабораторный номер
    QString Zakazchik ;
    QString ObjectName;

    QString SkvazhinaName;
    QString GruntName    ;    ///< Наименование грунта
    QString GruntState   ;    ///< Структура грунта
//  QString EquipmentName;    ///< Испытание произведено на приборах

    QString IGE;                 ///< ИГЭ №
//  QString ExperimentSchema;
    QString ExperimentMode  ;

    QDateTime ExperimentStartTime ;    ///< Начало испытания
    QDateTime ExperimentFinishTime;    ///< Окончание испытания
/*
    double ObrazecDiameter ;
    double ObrazecHeight   ;
*/
    QString ObrazecState   ;    ///< Состояние образца

    double DeepMpa;
    double Deep;

    TReportGruntParam GruntParam [10];
    TReportPodpis     Podpis     [4 ];

    // гранулометрический состав фракций, %
    QString    GRAN_P10     ; ///< Гранулометрический состав (в %): > 10 мм
    QString    GRAN_10_5    ; ///< Гранулометрический состав (в %): 10 - 5 мм
    QString    GRAN_5_2     ; ///< Гранулометрический состав (в %): 5 - 2 мм
    QString    GRAN_2_1     ; ///< Гранулометрический состав (в %): 2 - 1 мм
    QString    GRAN_1_05    ; ///< Гранулометрический состав (в %): 1 - 0,5 мм
    QString    GRAN_05_025  ; ///< Гранулометрический состав (в %): 0,5 - 0,25 мм
    QString    GRAN_025_01  ; ///< Гранулометрический состав (в %): 0,25 - 0,10 мм
    QString    GRAN_01_005  ; ///< Гранулометрический состав (в %): 0,10 - 0,05 мм
    QString    GRAN_005_001 ; ///< Гранулометрический состав (в %): 0,05 - 0,01 мм
    QString    GRAN_001_0005; ///< Гранулометрический состав (в %): 0,01-0,005 мм
    QString    GRAN_m0005   ; ///< Гранулометрический состав (в %): < 0,005 мм

    // Физические свойства грунта
    QString    RO  ; ///< Плотность грунта, г/см3
    QString    RO_D; ///< Плотность сухого грунта, г/см3
    QString    RO_S; ///< Плотность частиц грунта, г/см3

    QString    PORIST_N; ///< Пористость (%)
    QString    PORIST_E; ///< Коэф. пористости

//  QString    WLAZHN_W; ///< Влажность, %
//  QString    WLAZHN_G; ///< Степень влажности

    QString    WLAZHN_NATUR ; ///< Влажность (%) природная
    QString    WLAZHN_TEKUCH; ///< Влажность (%) на границе текучести
    QString    WLAZHN_RASKAT; ///< Влажность (%) на границе раскатывания

    QString    PLAST_IP    ; ///< число пластичности Ip
    QString    PLAST_IL    ; ///< показатель текучести IL

    QString    AfterExperiment_W_NATUR ;    ///< после эксперимента: влажность природная
    QString    AfterExperiment_W_WATER ;    ///< после эксперимента: влажность водонасыщ.
    QString    AfterExperiment_RO_NATUR;    ///< после эксперимента: влажность природная
    QString    AfterExperiment_RO_WATER;    ///< после эксперимента: влажность водонасыщ.


    QString    SKALN_SIGMA_SZH ;    ///< предел прочности скального грунта, сжатие
    QString    SKALN_SIGMA_RAST;    ///< предел прочности скального грунта, растяжение

    void ClearData ();

#ifdef __DELETED_FRAGMENT__
    void SetDefault ()
    {
        // Ro_s
        GruntParam[0].Name     = "<p><b>&rho;</b><sub>S</sub>, г/см<sup>3</sup></p>";
        GruntParam[0].Value    = 0.0;
        GruntParam[0].ValueUse = true;
        // Ro
        GruntParam[1].Name     = "<b>&rho;</b><FONT size=\"+1\"></FONT>, г/см<sup>3</sup>";
        GruntParam[1].Value    = 0.0;
        GruntParam[1].ValueUse = true;
        // Ro_d
        GruntParam[2].Name     = "<p><b>&rho;</b><sub>d</sub>, г/см<sup>3</sup></p>";
        GruntParam[2].Value    = 0.0;
        GruntParam[2].ValueUse = true;
        // n
        GruntParam[3].Name     = "<FONT size=\"+1\"><b><pre> n,%</pre></b></FONT>";
        GruntParam[3].Value    = 0.0;
        GruntParam[3].ValueUse = true;
        // e
        GruntParam[4].Name     = "<FONT size=\"+1\"><b><pre> e</pre></b></FONT>";
        GruntParam[4].Value    = 0.0;
        GruntParam[4].ValueUse = true;
        // W
        GruntParam[5].Name     = "<FONT size=\"+1\"><b><pre> W, %</pre></b></FONT>";
        GruntParam[5].Value    = 0.0;
        GruntParam[5].ValueUse = true;
        // S_r
        GruntParam[6].Name     = "<b>S<sub> r</sub></b>, д.е.";
        GruntParam[6].Value    = 0.0;
        GruntParam[6].ValueUse = true;
        // I_r
        GruntParam[7].Name     = "<b>I<sub> r</sub>, % </b>";
        GruntParam[7].Value    = 0.0;
        GruntParam[7].ValueUse = true;
        // I_L
        GruntParam[8].Name     = "<b>I<sub> L</sub></b>";
        GruntParam[8].Value    = 0.0;
        GruntParam[8].ValueUse = true;
        // I_om
        GruntParam[9].Name     = "<b>I<sub> om</sub></b>, %";
        GruntParam[9].Value    = 0.0;
        GruntParam[9].ValueUse = true;
    }
#endif /*__DELETED_FRAGMENT__*/

}
//TReportParamsCommon;
;
//void ClearReportParamsCommon (TReportParamsCommon *pParams);

/*------------------------------------------------------------------*/
/** @struct Структура данных, используемых в отчётах,
 *          формируемых plugin-ом
 *          по экспериментам трёхосного сжатия
 */
/*------------------------------------------------------------------*/
//typedef struct TReportParamsPrs3
class TReportParamsPrs3
{
public:

    TReportParamsPrs3 () {ClearData ();}

    void ClearData ();

//  double ConsPressMpa_FiC;
//  double ConsPressMpa_E50;

    QPixmap PlotFiC;
    QPixmap PlotE50;
    QPixmap PlotFiCDeviatorEpsylon;
    QPixmap PlotEtangent;
    QPixmap PlotEur;
    QPixmap PlotCu;
    QPixmap PlotPuasson;
    QPixmap PlotDilatan_EpsylonV;
    QPixmap PlotDilatan_Deviator;
    QPixmap PlotCuDeviatorEpsylon;

    double  Fi ;
    double  C  ;
    double  E50;
    double  Etangent;
    double  Eur;
    double  Cu ;
    double  Puasson ;
    double  Dilatan ;

    // GeneralData

    TReportParamsExperimentCommon ExperimentCommonParams_FiC;
    TReportParamsExperimentCommon ExperimentCommonParams_E50;
    TReportParamsExperimentCommon ExperimentCommonParams_ENU;
    TReportParamsExperimentCommon ExperimentCommonParams_CU ;
    TReportParamsExperimentCommon ExperimentCommonParams_EUR;
    TReportParamsExperimentCommon ExperimentCommonParams_DILATAN;

//  QList <TReportExperimentData_Prs3> ExperimentData;
    QList <TReportExperimentData_Prs3> ExperimentData_FiC;
    TReportExperimentData_Prs3         ExperimentData_E50;
    TReportExperimentData_Prs3         ExperimentData_ENU;
    TReportExperimentData_Prs3         ExperimentData_CU ;
    TReportExperimentData_Prs3         ExperimentData_EUR;
    TReportExperimentData_Prs3         ExperimentData_DILATAN;

    double  ConsPressMpa_FiC;
    double  ConsPressMpa_E50;
    double  ConsPressMpa_ENU;
    double  ConsPressMpa_CU ;
    double  ConsPressMpa_EUR;
    double  ConsPressMpa_DILATAN;

    bool MakePageFiC;    // старый способ указания используемых страниц pdf-отчёта
    bool MakePageE50;    // старый способ указания используемых страниц pdf-отчёта
    bool ShowCu_on_FiC;  // старый способ указания используемых страниц pdf-отчёта
    bool PagesByUserChoice;    // новый способ

    // флаги для нового способа указания используемых страниц
    bool UserChoiceUsePage_FiC;
    bool UserChoiceUsePage_E50;
    bool UserChoiceUsePage_Etangent;
    bool UserChoiceUsePage_Cu;
    bool UserChoiceUsePage_Eur;
    bool UserChoiceUsePage_Puasson;
    bool UserChoiceUsePage_Dilatan;

    TReportValueFormat Format_Fi ;
    TReportValueFormat Format_C  ;
    TReportValueFormat Format_E50;
    TReportValueFormat Format_Cu ;
    TReportValueFormat Format_PUASSON;
    TReportValueFormat Format_DILATAN;

    TReportValueFormat Format_ConsPressMpa_FiC;
    TReportValueFormat Format_ConsPressMpa_E50;

    TReportValueFormat Format_ExperimentData_Pressure;

    TReportValueFormat Format_Plot_Pressure;
    TReportPlotAxisDirection AxisDir_Plot_Epsylon;

    QString    FileFormat_Name               ;    ///< название формата выходного файла ("Pdf", "MSWord", "MSExcel" и т.д.)
    QString    FileFormat_MSWordTemplateFile ;    ///< имя файла-шаблона для вывода в формате MSWord
    QString    FileFormat_MSExcelTemplateFile;    ///< имя файла-шаблона для вывода в формате MSExcel

    bool    UseSchemaFullName;    ///< Писать в отчёт полное название схемы (неконсолидированноe недренированноe) или сокращённоe (НН)

    bool                      Legend_Plot   ;    ///< Показывать ли легенду на графиках в отчёте
    TReportPlotLegendPosition LegendPos_Plot;    ///< Положение егенды на графиках в отчёте
}
//TReportParamsPrs3;
;

//void ClearReportParamsPrs3  (TReportParamsPrs3 *pParams);

/*------------------------------------------------------------------*/
/** @struct Структура данных, используемых в отчётах,
 *          формируемых plugin-ом
 *          по экспериментам компрессионного сжатия
 */
/*------------------------------------------------------------------*/
//typedef struct TReportParamsCmprs
class TReportParamsCmprs
{
public:
    TReportParamsCmprs () {ClearData ();}

    void ClearData ();

    QPixmap PlotEpsylonEoed;
    QPixmap PlotKPoristSigma;
    QPixmap PlottdeltaHSigma;
    QPixmap PlotExperimentSourceData;
    QPixmap PlotEoedK;

    QVector <double> Src_Pressure;
    QVector <double> Src_Epsylon ;
    QVector <double> Src_DeltaH  ;    // абсолютная деформация в мм

    QVector <double> Pressure;
    QVector <double> Epsylon ;
    QVector <double> Eoed    ;
    QVector <double> DeltaH  ;    // абсолютная деформация в мм
    QVector <double> e_porist;    // коэффициент пористости ei
    QVector <double> m0      ;    // коэффициент сжимаемости m0
    QVector <double> Ek      ;    // модуль деформации по данным компрессионных испытаний

    double e_porist_0;    // начальный коэффициент пористости грунта после подъема образца на поверхность
    double Beta      ;    // коэффициент, учитывающий отсутствие поперечного расширения грунта в компрессионном приборе и вычисляемый по формуле

    double Pressure_i_1;
    double Pressure_i  ;
    double Epsylon_i_1 ;
    double Epsylon_i   ;
    double DeltaH_i_1  ;    // абсолютная деформация в мм
    double DeltaH_i    ;    // абсолютная деформация в мм
    double e_porist_i_1;
    double e_porist_i  ;

    double Eoed_i      ;
    double m0_i        ;
    double Ek_i        ;

    double Pref        ;
    double Eoed_ref    ;
    double m           ;

    double SigmaZG     ;    // бытовое давление (используемое в расчёте EoedK) в кПа
    double EpsylonZG   ;    // отн. деформация при бытовом давлении
    double EpsylonA    ;    // отн. деформация в точке пересечения касательной осью Epsylon
    double EoedK       ;    // EoedK

    TReportValueFormat Format_P       ;
    TReportValueFormat Format_Epsylon ;
    TReportValueFormat Format_Eoed    ;
//  TReportValueFormat Format_E_k     ;    !!!ATT!!! для E_k используется тот же формат, что и для Eoed
    TReportValueFormat Format_m0      ;
    TReportValueFormat Format_m       ;
    TReportValueFormat Format_DeltaH  ;
    TReportValueFormat Format_e_porist;

    TReportValueFormat Format_Plot_Pressure;
    TReportPlotAxisDirection AxisDir_Plot_Epsylon;
    TReportPlotAxisDirection AxisDir_Plot_e_porist;

    QString    FileFormat_Name               ;    ///< название формата выходного файла ("Pdf", "MSWord", "MSExcel" и т.д.)
    QString    FileFormat_MSWordTemplateFile ;    ///< имя файла-шаблона для вывода в формате MSWord
    QString    FileFormat_MSExcelTemplateFile;    ///< имя файла-шаблона для вывода в формате MSExcel

    // GeneralData

    TReportParamsExperimentCommon ExperimentCommonParams;

    double  ConsPressMpa;

//  TReportExperimentData_Cmprs ExperimentData;

    bool    GraphPLogarithm;    ///< Логарифмическая шкала напряжения на графиках
    bool                      Legend_Plot   ;    ///< Показывать ли легенду на графиках в отчёте
    TReportPlotLegendPosition LegendPos_Plot;    ///< Положение егенды на графиках в отчёте
}
//TReportParamsCmprs;
;

//void ClearReportParamsCmprs (TReportParamsCmprs *pParams);

/*------------------------------------------------------------------*/
/** @struct Структура данных, используемых в отчётах,
 *          формируемых plugin-ом
 *          по экспериментам одноплоскостного среза
 */
/*------------------------------------------------------------------*/
//typedef struct TReportParamsShear
class TReportParamsShear
{
public:
    TReportParamsShear () {ClearData ();}

    void ClearData ();

//  double ConsPressMpa;
    double ConsPressMpa_FiC;
    double ConsPressMpa_E50;

    QPixmap PlotFiC;
    QPixmap PlotSigmaEpsylon;

    double  Fi ;
    double  C  ;

    QList <TReportExperimentData_Shear> ExperimentData;

    bool MakePageFiC;

    TReportValueFormat Format_Fi ;
    TReportValueFormat Format_C  ;

    TReportValueFormat Format_ExperimentData_Pressure;

    TReportValueFormat Format_Plot_Pressure;
    TReportPlotAxisDirection AxisDir_Plot_Epsylon;

    QString    FileFormat_Name               ;    ///< название формата выходного файла ("Pdf", "MSWord", "MSExcel" и т.д.)
    QString    FileFormat_MSWordTemplateFile ;    ///< имя файла-шаблона для вывода в формате MSWord
    QString    FileFormat_MSExcelTemplateFile;    ///< имя файла-шаблона для вывода в формате MSExcel

    // GeneralData

    TReportParamsExperimentCommon ExperimentCommonParams;

    double  ConsPressMpa;

    bool                      Legend_Plot   ;    ///< Показывать ли легенду на графиках в отчёте
    TReportPlotLegendPosition LegendPos_Plot;    ///< Положение егенды на графиках в отчёте
}
//TReportParamsShear;
;
//void ClearReportParamsShear  (TReportParamsShear *pParams);

/*------------------------------------------------------------------*/
/** @struct Структура данных, используемых в отчётах,
 *          формируемых plugin-ом
 *          по экспериментам компрессионного сжатия мерзл. грунтов
 */
/*------------------------------------------------------------------*/
//typedef struct TReportParamsFrozenCmprs
class TReportParamsFrozenCmprs
{
public:
    TReportParamsFrozenCmprs () {ClearData ();}

    void ClearData ();

    QPixmap PlotEpsylonMfP;
    QPixmap PlotEpsylonThP;
    QPixmap PlotKPoristSigma;

    bool    IsThawed;
    QString Temperature;

    QVector <double>  Pressure  ;
    QVector <double>  Epsylon_f ;
    QVector <double>  DeltaH    ;    // абсолютная деформация в мм
    QVector <double>  e_porist  ;    // коэффициент пористости ei
    QVector <double>  Ef        ;
    QVector <double>  mf        ;
    QVector <double>  Epsylon_th;
    QVector <double>  H         ;    // абсолютная высота образца в мм

    QVector <QString> FrozenThawedState;    // Текст описания состояния грунта "мерзлый/талый"

    // значения для выбранного интервала
    double Pressure_i  ;
    double Pressure_i_1;
    double Epsylon_i   ;
    double Epsylon_i_1 ;
    double DeltaH_i    ;    // абсолютная деформация в мм
    double DeltaH_i_1  ;    // абсолютная деформация в мм
    double e_porist_i  ;
    double Ef_i        ;
    double mf_i        ;

    double Ath         ;
    double mth         ;
    double DeltaHg     ;
    double H1          ;

    double e_porist_0;    // начальный коэффициент пористости грунта после подъема образца на поверхность
    double Beta      ;    // коэффициент, учитывающий отсутствие поперечного расширения грунта в компрессионном приборе и вычисляемый по формуле

    TReportValueFormat Format_P       ;
    TReportValueFormat Format_Epsylon ;
    TReportValueFormat Format_DeltaH  ;
    TReportValueFormat Format_Ef      ;
    TReportValueFormat Format_mf      ;
    TReportValueFormat Format_Ath     ;
    TReportValueFormat Format_mth     ;
    TReportValueFormat Format_H       ;
    TReportValueFormat Format_e_porist;

    TReportValueFormat Format_Plot_Pressure;
    TReportPlotAxisDirection AxisDir_Plot_Epsylon;

    QString    FileFormat_Name               ;    ///< название формата выходного файла ("Pdf", "MSWord", "MSExcel" и т.д.)
    QString    FileFormat_MSWordTemplateFile ;    ///< имя файла-шаблона для вывода в формате MSWord
    QString    FileFormat_MSExcelTemplateFile;    ///< имя файла-шаблона для вывода в формате MSExcel

    // GeneralData

    TReportParamsExperimentCommon ExperimentCommonParams;

    double  ConsPressMpa;

//  TReportExperimentData_FrozenCmprs ExperimentData;

    bool                      Legend_Plot   ;    ///< Показывать ли легенду на графиках в отчёте
    TReportPlotLegendPosition LegendPos_Plot;    ///< Положение егенды на графиках в отчёте
}
//TReportParamsFrozenCmprs;
;

//void ClearReportParamsFrozenCmprs (TReportParamsFrozenCmprs *pParams);


#include "experiment_type_data_SLUMP.h"

/*------------------------------------------------------------------*/
/** @struct Структура данных, используемых в отчётах,
 *          формируемых plugin-ом
 *          по экспериментам компрессионного сжатия мерзл. грунтов
 */
/*------------------------------------------------------------------*/
class TReportParamsSlump
{
public:
    TReportParamsSlump () {ClearData ();}

    void ClearData ();

    spcExpType_SLUMP :: TProcessData_Slump ProcessData;

    QPixmap PlotEpsylonSigma_OneCurve;
    QPixmap PlotEpsylonSigma_TwoCurve;
    QPixmap PlotEpsylonSigma_Combined;
    QPixmap PlotEpsylonSigma_FourFiveCurve;

    QVector <double> Src_Pressure;
    QVector <double> Src_Epsylon ;
    QVector <double> Src_DeltaH  ;    // абсолютная деформация в мм

    QVector <double> Pressure;
    QVector <double> Epsylon ;
    QVector <double> Eoed    ;
    QVector <double> DeltaH  ;    // абсолютная деформация в мм
    QVector <double> e_porist;    // коэффициент пористости ei
    QVector <double> m0      ;    // коэффициент сжимаемости m0
    QVector <double> Ek      ;    // модуль деформации по данным компрессионных испытаний

    TReportValueFormat Format_P       ;
    TReportValueFormat Format_Epsylon ;
    TReportValueFormat Format_Eoed    ;
//  TReportValueFormat Format_E_k     ;    !!!ATT!!! для E_k используется тот же формат, что и для Eoed
    TReportValueFormat Format_m0      ;
    TReportValueFormat Format_m       ;
    TReportValueFormat Format_DeltaH  ;
    TReportValueFormat Format_e_porist;

    TReportValueFormat Format_Plot_Pressure;
    TReportPlotAxisDirection AxisDir_Plot_Epsylon;

    QString    FileFormat_Name               ;    ///< название формата выходного файла ("Pdf", "MSWord", "MSExcel" и т.д.)
    QString    FileFormat_MSWordTemplateFile ;    ///< имя файла-шаблона для вывода в формате MSWord
    QString    FileFormat_MSExcelTemplateFile;    ///< имя файла-шаблона для вывода в формате MSExcel

    // GeneralData

    TReportParamsExperimentCommon ExperimentCommonParams;

    double  ConsPressMpa;

    bool                      Legend_Plot   ;    ///< Показывать ли легенду на графиках в отчёте
    TReportPlotLegendPosition LegendPos_Plot;    ///< Положение егенды на графиках в отчёте

    int       ObrazecID_SoakAtEnd  ;
    int       ObrazecID_SoakAtBegin;
};

/*------------------------------------------------------------------*/

/* ----- Общие сведения ----- */

#define REP_TEMPLATE_TAG_NO_VYRABOTKI "071@NSKV"          // Номер выработки
#define REP_TEMPLATE_TAG_DEEP         "072@DEEP"          // Глубина отбора
#define REP_TEMPLATE_TAG_DEEP_FROM    "073@GLUB_OT"       // Интервал отбора, м ОТ
#define REP_TEMPLATE_TAG_DEEP_TO      "074@GLUB_DO"       // Интервал отбора, м ДО
#define REP_TEMPLATE_TAG_LAB_NO       "075@LABNO"         // Лабораторный номер
#define REP_TEMPLATE_TAG_IGE          "076@IGE"           // ИГЭ №
#define REP_TEMPLATE_TAG_GRUNT        "077@GRUNT"         // Наименование грунта

#define REP_TEMPLATE_TAG_DATE         "079@DATE"          // Дата формирования отчёта (текущая дата)

// оборудование для испытания (старый вариант, не разделённый на типы экспериментов)
#define REP_TEMPLATE_TAG_PRIBOR       "078@CM3PRIBOR"     // Испытание произведено на приборах

// общие сведения, относящиеся к эксперименту (старый вариант, не разделённый на типы экспериментов)
#define REP_TEMPLATE_TAG_GRUNT_STATE  "080@GRUNT_STATE"   // Состояние грунта

// размеры образца (старый вариант, не разделённый на типы экспериментов)
#define REP_TEMPLATE_TAG_SIZE_H       "081@H"             // Высота образца, мм
#define REP_TEMPLATE_TAG_SIZE_D       "082@D"             // Диаметр образца, мм
#define REP_TEMPLATE_TAG_SIZE_S       "083@S"             // Площадь образца, мм2

// описание типа испытания (старый вариант, не разделённый на типы экспериментов)
#define REP_TEMPLATE_TAG_CAPTION      "$$CAPTION"         // испытание (описание типа эксперимента)

#define REP_TEMPLATE_TAG_STOCK        "084@STOCK"         // площадь штока, мм2

#define REP_TEMPLATE_TAG_LAB_OPERATOR "$$LABOPER"         // Подпись: Составил
#define REP_TEMPLATE_TAG_LAB_CONTROL  "$$LABCONT"         // Подпись: Проверил
#define REP_TEMPLATE_TAG_LOBJECT      "$$LOBJECT1"        // Описание объекта (для вписывания в штамп)
#define REP_TEMPLATE_TAG_PAGE_BREAK   "$$PgBreak"         // Перевод страницы

/* ----- Гран. состав ----- */

#define REP_TEMPLATE_TAG_GRAN_P10      "051@GGR10"      // Грансостав
#define REP_TEMPLATE_TAG_GRAN_10_5     "051@G10_5"      // Грансостав
#define REP_TEMPLATE_TAG_GRAN_5_2      "052@G5_2"       // Грансостав
#define REP_TEMPLATE_TAG_GRAN_2_1      "053@G2_1"       // Грансостав
#define REP_TEMPLATE_TAG_GRAN_1_05     "054@G1_05"      // Грансостав
#define REP_TEMPLATE_TAG_GRAN_05_025   "055@G05_025"    // Грансостав
#define REP_TEMPLATE_TAG_GRAN_025_01   "056@G025_01"    // Грансостав
#define REP_TEMPLATE_TAG_GRAN_01_005   "057@G01_005"    // Грансостав
#define REP_TEMPLATE_TAG_GRAN_005_001  "058@G005_001"   // Грансостав
#define REP_TEMPLATE_TAG_GRAN_001_0005 "059@G001_0005"  // Грансостав
#define REP_TEMPLATE_TAG_GRAN_m0005    "05A@G0002"      // Грансостав

/* ----- Физ. свойства грунта ----- */

#define REP_TEMPLATE_TAG_RO            "021@Ro"       // Плотность грунта, г/см3
#define REP_TEMPLATE_TAG_RO_D          "022@RoD"      // Плотность сухого грунта, г/см3
#define REP_TEMPLATE_TAG_RO_S          "023@RoS"      // Плотность частиц, г/см3

#define REP_TEMPLATE_TAG_KPOR          "024@Kpor"     // Коэф. пористости
#define REP_TEMPLATE_TAG_PORIST_N      "025@PoristN"  // Коэф. пористости
#define REP_TEMPLATE_TAG_PORIST_E      "026@PoristE"  // Коэф. пористости

#define REP_TEMPLATE_TAG_WLAZHN_SR     "027@Sr"       // Коэф. водонасыщения д.е.
#define REP_TEMPLATE_TAG_WLAZHN_W      "028@W"        // Влажность, % природная
#define REP_TEMPLATE_TAG_WLAZHN_WL     "029@Wl"       // Влажность, % на границе текучести
#define REP_TEMPLATE_TAG_WLAZHN_WP     "02A@Wp"       // Влажность, % на границе раскат.

#define REP_TEMPLATE_TAG_PLAST_IP      "02B@Ip"       // Число пластич-ности, %
#define REP_TEMPLATE_TAG_PLAST_IL      "02C@IL"       // Показатель текучести

#define REP_TEMPLATE_TAG_SKALN_SIGMA_SZH     "02D@SKALN_SIGMA_SZH"        // предел прочности скального грунта, сжатие
#define REP_TEMPLATE_TAG_SKALN_SIGMA_RAST    "02E@SKALN_SIGMA_RAST"       // предел прочности скального грунта, растяжение

/* ----- Графики ----- */

#define REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR "CM3@GRAPH1" // График отн. деформация / девиатор
#define REP_TEMPLATE_TAG_GRAPH_COLOUMB_MOHR     "CM3@GRAPH2" // Диаграмма Кулона-Мора
//#define REP_TEMPLATE_TAG_GRAPH_E_E50            "CM3@GRAPH3" // График расчёта E (E50)
#define REP_TEMPLATE_TAG_GRAPH_E50              "CM3@GRAPH3" // График расчёта E50
#define REP_TEMPLATE_TAG_GRAPH_E                "CM3@GRAPH4" // График расчёта E
#define REP_TEMPLATE_TAG_GRAPH_PUASSON          "CM3@GRAPH5" // График расчёта PUASSON
#define REP_TEMPLATE_TAG_GRAPH_CU               "CM3@GRAPH6" // График расчёта CU
#define REP_TEMPLATE_TAG_GRAPH_EUR              "CM3@GRAPH7" // График расчёта EUR
#define REP_TEMPLATE_TAG_GRAPH_DILATAN_EPSV     "CM3@GRAPH8" // График расчёта DILATAN (EpsylonV от Epsylon1)
#define REP_TEMPLATE_TAG_GRAPH_DILATAN_DEV      "CM3@GRAPH9" // График расчёта DILATAN (Deviator от Epsylon1)
#define REP_TEMPLATE_TAG_GRAPH_CMPRS1           "CM4@GRAPH1" // График 1 для компрессионного сжатия
#define REP_TEMPLATE_TAG_GRAPH_CMPRS2           "CM4@GRAPH2" // График 2 для компрессионного сжатия
#define REP_TEMPLATE_TAG_GRAPH_CMPRS3           "CM4@GRAPH3" // График 3 для компрессионного сжатия (абс. деформация от напряжения)
#define REP_TEMPLATE_TAG_GRAPH_CMPRS4           "CM4@GRAPH4" // График 4 для компрессионного сжатия (отн. деформация от напряжения, исходные данные эксперимента)
#define REP_TEMPLATE_TAG_GRAPH_CMPRS5           "CM4@GRAPH5" // График 5 для компрессионного сжатия (расчёт касательного одометрического модуля EoedK)
#define REP_TEMPLATE_TAG_GRAPH_SHEAR1           "CM5@GRAPH1" // График 1 для одноплоскостного среза
#define REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS1     "CM6@GRAPH1" // График 1 для компрессионного сжатия мерзл. грунтов
#define REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS2     "CM6@GRAPH2" // График 2 для компрессионного сжатия мерзл. грунтов
#define REP_TEMPLATE_TAG_GRAPH_SLUMP1           "CM7@GRAPH1" // График 1 для экспериментов определения свойств просадочности
#define REP_TEMPLATE_TAG_GRAPH_SLUMP2           "CM7@GRAPH2" // График 2 для экспериментов определения свойств просадочности

/* ----- Нижние правые углы графиков (только MSExcel) ----- */

#define REP_TEMPLATE_TAG_ENDGRAPH_EPSYLON_DEVIATOR "CM3@ENDGRAPH1" // Ограничение графика отн. деформация / девиатор
#define REP_TEMPLATE_TAG_ENDGRAPH_COLOUMB_MOHR     "CM3@ENDGRAPH2" // Диаграмма Кулона-Мора
//#define REP_TEMPLATE_TAG_ENDGRAPH_E_E50            "CM3@ENDGRAPH3" // График расчёта E (E50)
#define REP_TEMPLATE_TAG_ENDGRAPH_E50              "CM3@ENDGRAPH3" // График расчёта E50
#define REP_TEMPLATE_TAG_ENDGRAPH_E                "CM3@ENDGRAPH4" // График расчёта E
#define REP_TEMPLATE_TAG_ENDGRAPH_PUASSON          "CM3@ENDGRAPH5" // График расчёта PUASSON
#define REP_TEMPLATE_TAG_ENDGRAPH_CU               "CM3@УТВGRAPH6" // График расчёта CU
#define REP_TEMPLATE_TAG_ENDGRAPH_EUR              "CM3@ENDGRAPH7" // График расчёта Eur
#define REP_TEMPLATE_TAG_ENDGRAPH_DILATAN_EPSV     "CM3@ENDGRAPH8" // График расчёта DILATAN (EpsylonV от Epsylon1)
#define REP_TEMPLATE_TAG_ENDGRAPH_DILATAN_DEV      "CM3@ENDGRAPH9" // График расчёта DILATAN (Deviator от Epsylon1)
#define REP_TEMPLATE_TAG_ENDGRAPH_CMPRS1           "CM4@ENDGRAPH1" // График 1 для компрессионного сжатия
#define REP_TEMPLATE_TAG_ENDGRAPH_CMPRS2           "CM4@ENDGRAPH2" // График 2 для компрессионного сжатия
#define REP_TEMPLATE_TAG_ENDGRAPH_CMPRS3           "CM4@ENDGRAPH3" // График 3 для компрессионного сжатия (абс. деформация от напряжения)
#define REP_TEMPLATE_TAG_ENDGRAPH_CMPRS4           "CM4@ENDGRAPH4" // График 4 для компрессионного сжатия (отн. деформация от напряжения, исходные данные эксперимента)
#define REP_TEMPLATE_TAG_ENDGRAPH_CMPRS5           "CM4@ENDGRAPH5" // График 5 для компрессионного сжатия (расчёт касательного одометрического модуля EoedK)
#define REP_TEMPLATE_TAG_ENDGRAPH_SHEAR1           "CM5@ENDGRAPH1" // График 1 для одноплоскостного среза
#define REP_TEMPLATE_TAG_ENDGRAPH_FROZENCMPRS1     "CM6@ENDGRAPH1" // График 1 для компрессионного сжатия мерзл. грунтов
#define REP_TEMPLATE_TAG_ENDGRAPH_FROZENCMPRS2     "CM6@ENDGRAPH2" // График 2 для компрессионного сжатия мерзл. грунтов
#define REP_TEMPLATE_TAG_ENDGRAPH_SLUMP1           "CM7@ENDGRAPH1" // График 1 для экспериментов определения свойств просадочности
#define REP_TEMPLATE_TAG_ENDGRAPH_SLUMP2           "CM7@ENDGRAPH2" // График 2 для экспериментов определения свойств просадочности


/* ----- Трёхосное сжатие. Обобщённые параметры ----- */

#define REP_TEMPLATE_TAG_PRS3_FIC_SIZE_H       "151@H"             // Расчёт Fi, C: Высота образца, мм
#define REP_TEMPLATE_TAG_PRS3_FIC_SIZE_D       "151@D"             // Расчёт Fi, C: Диаметр образца, мм
#define REP_TEMPLATE_TAG_PRS3_FIC_SIZE_S       "151@S"             // Расчёт Fi, C: Площадь образца, мм2

#define REP_TEMPLATE_TAG_PRS3_E50_SIZE_H       "152@H"             // Расчёт E50: Высота образца, мм
#define REP_TEMPLATE_TAG_PRS3_E50_SIZE_D       "152@D"             // Расчёт E50: Диаметр образца, мм
#define REP_TEMPLATE_TAG_PRS3_E50_SIZE_S       "152@S"             // Расчёт E50: Площадь образца, мм2

#define REP_TEMPLATE_TAG_PRS3_ENU_SIZE_H       "153@H"             // Расчёт E, Nu: Высота образца, мм
#define REP_TEMPLATE_TAG_PRS3_ENU_SIZE_D       "153@D"             // Расчёт E, Nu: Диаметр образца, мм
#define REP_TEMPLATE_TAG_PRS3_ENU_SIZE_S       "153@S"             // Расчёт E, Nu: Площадь образца, мм2

#define REP_TEMPLATE_TAG_PRS3_CU_SIZE_H        "154@H"             // Расчёт Cu: Высота образца, мм
#define REP_TEMPLATE_TAG_PRS3_CU_SIZE_D        "154@D"             // Расчёт Cu: Диаметр образца, мм
#define REP_TEMPLATE_TAG_PRS3_CU_SIZE_S        "154@S"             // Расчёт Cu: Площадь образца, мм2

#define REP_TEMPLATE_TAG_PRS3_EUR_SIZE_H       "155@H"             // Расчёт Eur: Высота образца, мм
#define REP_TEMPLATE_TAG_PRS3_EUR_SIZE_D       "155@D"             // Расчёт Eur: Диаметр образца, мм
#define REP_TEMPLATE_TAG_PRS3_EUR_SIZE_S       "155@S"             // Расчёт Eur: Площадь образца, мм2

#define REP_TEMPLATE_TAG_PRS3_DILATAN_SIZE_H   "156@H"             // Расчёт Dilatan: Высота образца, мм
#define REP_TEMPLATE_TAG_PRS3_DILATAN_SIZE_D   "156@D"             // Расчёт Dilatan: Диаметр образца, мм
#define REP_TEMPLATE_TAG_PRS3_DILATAN_SIZE_S   "156@S"             // Расчёт Dilatan: Площадь образца, мм2

#define REP_TEMPLATE_TAG_PRS3_FIC_EXPTYPE      "161@EXPTYPE"       // Расчёт Fi, C:   испытание (описание типа эксперимента)
#define REP_TEMPLATE_TAG_PRS3_E50_EXPTYPE      "162@EXPTYPE"       // Расчёт E50:     испытание (описание типа эксперимента)
#define REP_TEMPLATE_TAG_PRS3_ENU_EXPTYPE      "163@EXPTYPE"       // Расчёт E, Nu:   испытание (описание типа эксперимента)
#define REP_TEMPLATE_TAG_PRS3_CU_EXPTYPE       "164@EXPTYPE"       // Расчёт Cu:      испытание (описание типа эксперимента)
#define REP_TEMPLATE_TAG_PRS3_EUR_EXPTYPE      "165@EXPTYPE"       // Расчёт Eur:     испытание (описание типа эксперимента)
#define REP_TEMPLATE_TAG_PRS3_DILATAN_EXPTYPE  "166@EXPTYPE"       // Расчёт Dilatan: испытание (описание типа эксперимента)

#define REP_TEMPLATE_TAG_PRS3_FIC_PRIBOR      "171@EXPTYPE"        // Расчёт Fi, C:   Испытание произведено на приборах
#define REP_TEMPLATE_TAG_PRS3_E50_PRIBOR      "172@EXPTYPE"        // Расчёт E50:     Испытание произведено на приборах
#define REP_TEMPLATE_TAG_PRS3_ENU_PRIBOR      "173@EXPTYPE"        // Расчёт E, Nu:   Испытание произведено на приборах
#define REP_TEMPLATE_TAG_PRS3_CU_PRIBOR       "174@EXPTYPE"        // Расчёт Cu:      Испытание произведено на приборах
#define REP_TEMPLATE_TAG_PRS3_EUR_PRIBOR      "175@EXPTYPE"        // Расчёт Eur:     Испытание произведено на приборах
#define REP_TEMPLATE_TAG_PRS3_DILATAN_PRIBOR  "176@EXPTYPE"        // Расчёт Dilatan: Испытание произведено на приборах

#define REP_TEMPLATE_TAG_PRS3_FIC_DATE        "181@DATE"           // Расчёт Fi, C:   Дата проведения опыта
#define REP_TEMPLATE_TAG_PRS3_E50_DATE        "182@DATE"           // Расчёт E50:     Дата проведения опыта
#define REP_TEMPLATE_TAG_PRS3_ENU_DATE        "183@DATE"           // Расчёт E, Nu:   Дата проведения опыта
#define REP_TEMPLATE_TAG_PRS3_CU_DATE         "184@DATE"           // Расчёт Cu:      Дата проведения опыта
#define REP_TEMPLATE_TAG_PRS3_EUR_DATE        "185@DATE"           // Расчёт Eur:     Дата проведения опыта
#define REP_TEMPLATE_TAG_PRS3_DILATAN_DATE    "186@DATE"           // Расчёт Dilatan: Дата проведения опыта

#define REP_TEMPLATE_TAG_PRS3_FIC_GRUNT_STATE "191@GRUNT_STATE"    // Расчёт Fi, C:   Состояние грунта
#define REP_TEMPLATE_TAG_PRS3_E50_GRUNT_STATE "192@GRUNT_STATE"    // Расчёт E50:     Состояние грунта
#define REP_TEMPLATE_TAG_PRS3_ENU_GRUNT_STATE "193@GRUNT_STATE"    // Расчёт E, Nu:   Состояние грунта
#define REP_TEMPLATE_TAG_PRS3_CU_GRUNT_STATE  "194@GRUNT_STATE"    // Расчёт Cu:      Состояние грунта
#define REP_TEMPLATE_TAG_PRS3_EUR_GRUNT_STATE "195@GRUNT_STATE"    // Расчёт Eur:     Состояние грунта
#define REP_TEMPLATE_TAG_PRS3_DILATAN_GRUNT_STATE "196@GRUNT_STATE"// Расчёт Dilatan: Состояние грунта


/* ----- Трёхосное сжатие. Результаты ----- */

#define REP_TEMPLATE_TAG_PRS3_STRESS       "100@STRESS"        // Напряжение
#define REP_TEMPLATE_TAG_PRS3_FI           "101@FI"            // Угол внутр. трения, град.
#define REP_TEMPLATE_TAG_PRS3_C            "102@C"             // Удельн. сцепление
#define REP_TEMPLATE_TAG_PRS3_E            "103@E"             // Модуль деформации E, МПа
#define REP_TEMPLATE_TAG_PRS3_E50          "104@E50"           // Модуль деформации E50, МПа
#define REP_TEMPLATE_TAG_PRS3_CU           "105@CU"            // Cu
#define REP_TEMPLATE_TAG_PRS3_SIGMA3A      "106@SIGMA3A"       // Sigma3 в заголовке 1-ой страницы отчёта
#define REP_TEMPLATE_TAG_PRS3_SIGMA3B      "107@SIGMA3B"       // Sigma3 в заголовке 2-ой страницы отчёта
#define REP_TEMPLATE_TAG_PRS3_PUASSON      "108@PUASSON"       // Коэффициент Пуассона
#define REP_TEMPLATE_TAG_PRS3_EUR          "109@EUR"           // Модуль деформации Eur, МПа
#define REP_TEMPLATE_TAG_PRS3_DILATAN      "110@DILATAN"       // Угол дилатансии

/* ----- Трёхосное сжатие. Ед. изм. ----- */

#define REP_TEMPLATE_TAG_PRS3_UNIT_ADH     "120@ADH_UNIT"      // ADH_UNIT - единицы измерения C
#define REP_TEMPLATE_TAG_PRS3_UNIT_IFR     "121@IFR_UNIT"      // IFR_UNIT - единицы измерения Fi
#define REP_TEMPLATE_TAG_PRS3_UNIT_E_E50   "122@EE50_UNIT"     // EE50_UNIT - единицы измерения E, E50
#define REP_TEMPLATE_TAG_PRS3_UNIT_CU      "123@CU_UNIT"       // CU_UNIT - единицы измерения Cu
#define REP_TEMPLATE_TAG_PRS3_UNIT_SIGMA3A "124@SIGMA3A_UNIT"  // SIGMA3A_UNIT - единицы измерения Sigma3 в заголовке 1-ой страницы отчёта
#define REP_TEMPLATE_TAG_PRS3_UNIT_SIGMA3B "125@SIGMA3B_UNIT"  // SIGMA3B_UNIT - единицы измерения Sigma3 в заголовке 2-ой страницы отчёта
#define REP_TEMPLATE_TAG_PRS3_UNIT_PRESS   "126@PRS_UNIT"      // PRS_UNIT - единицы измерения Sigma1, девиатора, U в таблице результатов отчёта
#define REP_TEMPLATE_TAG_PRS3_UNIT_PUASSON "128@PUASSON_UNIT"  // PUASSON_UNIT - единицы измерения коэффициента Пуассона
#define REP_TEMPLATE_TAG_PRS3_UNIT_DILATAN "130@DILATAN_UNIT"  // DILATAN_UNIT - единицы измерения угла дилатансии

/* ----- Трёхосное сжатие. Табл. данных эксперимента ----- */

#define REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN         "@ET"
#define REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_FIC     "00A@FIC"
#define REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_ENU     "00B@ENU"
#define REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_E50     "00C@E50"
#define REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_EUR     "00D@EUR"
#define REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_CU      "00E@CU"
#define REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_DILATAN "00F@DILATAN"
#define REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_SIGMA3   "001@SIGMA3"    // Давление 3, МПа
#define REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_SIGMA1   "002@SIGMA1"    // Давление 1, МПа
#define REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_DEVIATOR "003@DEVIATOR"  // Девиатор 1-3, МПа
#define REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_DELTA_L  "004@DEF"       // Деформация, мм
#define REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_EPSYLON1 "005@DEFR"      // Отн. деформация, д.е.
#define REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_E        "006@E"         // Модуль деформации.,МПа
#define REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_V        "007@V"         // Коэффициент поперечной деформации
#define REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_PPORE    "008@PPORE"     // Поровое давление

/* ----- Компрессионное сжатие. Обобщённые параметры ----- */

#define REP_TEMPLATE_TAG_CMPRS_SIZE_H       "251@H"             // Высота образца, мм
#define REP_TEMPLATE_TAG_CMPRS_SIZE_D       "251@D"             // Диаметр образца, мм
#define REP_TEMPLATE_TAG_CMPRS_SIZE_S       "251@S"             // Площадь образца, мм2

#define REP_TEMPLATE_TAG_CMPRS_EXPTYPE      "261@EXPTYPE"       // испытание (описание типа эксперимента)

#define REP_TEMPLATE_TAG_CMPRS_PRIBOR       "271@EXPTYPE"       // произведено на приборах
#define REP_TEMPLATE_TAG_CMPRS_DATE         "281@DATE"          // Дата проведения опыта
#define REP_TEMPLATE_TAG_CMPRS_GRUNT_STATE  "291@GRUNT_STATE"   // Состояние грунта

/* ----- Компрессионное сжатие. Результаты ----- */

#define REP_TEMPLATE_TAG_CMPRS_INTERVAL_P               "220@INT_P_P"        // Выбранный интервал давления
#define REP_TEMPLATE_TAG_CMPRS_INTERVAL_EPSYLON         "225@INT_EPSYLON"    // Выбранный интервал отн. деформации
#define REP_TEMPLATE_TAG_CMPRS_INTERVAL_DELTA_H         "225@INT_DELTA_H"    // Выбранный интервал деформации mm
#define REP_TEMPLATE_TAG_CMPRS_INTERVAL_E_PORIST        "220@INT_E_PORIST"   // границы e (коэф. порист.) на выбранном интервалe

#define REP_TEMPLATE_TAG_CMPRS_INTERVAL_EOED            "221@INT_EOED"       // Eoed на выбранном интервале
#define REP_TEMPLATE_TAG_CMPRS_INTERVAL_E_K             "221@INT_E_K"        // Ek на выбранном интервале
#define REP_TEMPLATE_TAG_CMPRS_INTERVAL_M0              "221@INT_M0"         // m0 на выбранном интервале
#define REP_TEMPLATE_TAG_CMPRS_PREF                     "222@PREF"           // Pref
#define REP_TEMPLATE_TAG_CMPRS_EOEDREF                  "223@EOEDREF"        // Eoed для Pref
#define REP_TEMPLATE_TAG_CMPRS_M                        "224@M"              // m    для Pref

#define REP_TEMPLATE_TAG_CMPRS_SIGMA_ZG                  "225@SIGMA_ZG"      // Бытовое давление
#define REP_TEMPLATE_TAG_CMPRS_EPSYLON_ZG                "226@EPSYLON_ZG"    // Отн. деформация при бытовом давлении
#define REP_TEMPLATE_TAG_CMPRS_EPSYLON_A                 "227@EPSYLON_A"     // Отн. деформация в точке A (пересеч. касат. с осью деформ.)
#define REP_TEMPLATE_TAG_CMPRS_EOEDK                     "228@EOEDK"         // Касательный модуль EoedK

/* ----- Компрессионное сжатие. Ед. изм. ----- */

#define REP_TEMPLATE_TAG_CMPRS_UNIT_P       "230@P_UNIT"        // единицы измерения P
#define REP_TEMPLATE_TAG_CMPRS_UNIT_EPSYLON "231@EPSYLON_UNIT"  // единицы измерения Epsylon
#define REP_TEMPLATE_TAG_CMPRS_UNIT_EOED    "232@EOED_UNIT"     // единицы измерения Eoed
#define REP_TEMPLATE_TAG_CMPRS_UNIT_DELTA_H "233@DELTA_H_UNIT"  // единицы измерения DeltaH
#define REP_TEMPLATE_TAG_CMPRS_UNIT_PORIST  "239@PORIST_UNIT"   // единицы измерения Kporist (e_porist)
#define REP_TEMPLATE_TAG_CMPRS_UNIT_M0      "239@M0_UNIT"       // единицы измерения m0

/* ----- Компрессионное сжатие. Табл. данных эксперимента ----- */

#define REP_TEMPLATE_CMPRS_TABLE_1_SIGN     "@ETCMPRS1"        // Таблица ступеней давления

#define REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_P                   "201@P"             // Конечное  давление P на интервале, МПа
#define REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_P_PREV              "201@P_PREV"        // Начальное давление P на интервале, МПа
#define REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_P_INTERVAL          "202@P_P"           // Интервал давления P, МПа
#define REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_EPSYLON             "203@EPS"           // Конечная  Отн. деформация на интервале
#define REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_EPSYLON_PREV        "203@EPS_PREV"      // Начальная Отн. деформация на интервале
#define REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_EPSYLON_INTERVAL    "203@EPS_EPS"       // Границы Отн. деформации на интервале
#define REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_DELTA_H             "205@DELTA_H"       // Конечная  абс. деформация на интервале, мм
#define REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_DELTA_H_PREV        "205@DELTA_H_PREV"  // Начальная абс. деформация на интервале, мм
#define REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_DELTA_H_INTERVAL    "206@D_H_D_H"       // Абс. деформация на интервале, мм
#define REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_E_PORIST            "207@E_PORIST"      // Конечный  Коэффициент пористости на интервале
#define REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_E_PORIST_PREV       "207@E_PORIST_PREV" // Начальный Коэффициент пористости на интервале
#define REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_E_PORIST_INTERVAL   "202@EPOR_EPOR"     // Границы кэффициента пористости e на интервале

#define REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_E_OED        "204@EOED"      // Eoed на интервале, МПа
#define REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_E_K          "204@E_K"       // Ek на интервале, МПа
#define REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_M0           "204@M0"        // m0 на интервале

/* ----- Одноплоскостной срез. Обобщённые параметры ----- */

#define REP_TEMPLATE_TAG_SHEAR_SIZE_H       "351@H"             // Высота образца, мм
#define REP_TEMPLATE_TAG_SHEAR_SIZE_D       "351@D"             // Диаметр образца, мм
#define REP_TEMPLATE_TAG_SHEAR_SIZE_S       "351@S"             // Площадь образца, мм2

#define REP_TEMPLATE_TAG_SHEAR_EXPTYPE      "361@EXPTYPE"       // испытание (описание типа эксперимента)

#define REP_TEMPLATE_TAG_SHEAR_PRIBOR       "371@EXPTYPE"       // произведено на приборах
#define REP_TEMPLATE_TAG_SHEAR_DATE         "381@DATE"          // Дата проведения опыта
#define REP_TEMPLATE_TAG_SHEAR_GRUNT_STATE  "391@GRUNT_STATE"   // Состояние грунта

/* ----- Одноплоскостной срез. Результаты ----- */

#define REP_TEMPLATE_TAG_SHEAR_STRESS       "300@STRESS"        // Напряжение
#define REP_TEMPLATE_TAG_SHEAR_FI           "301@FI"            // Угол внутр. трения, град.
#define REP_TEMPLATE_TAG_SHEAR_C            "302@C"             // Удельн. сцепление
#define REP_TEMPLATE_TAG_SHEAR_E            "303@E"             // Модуль деформации E, МПа
#define REP_TEMPLATE_TAG_SHEAR_E50          "304@E50"           // Модуль деформации E50, МПа
#define REP_TEMPLATE_TAG_SHEAR_CU           "305@CU"            // Cu
#define REP_TEMPLATE_TAG_SHEAR_SIGMA_A      "306@SIGMA_A"       // Sigma в заголовке 1-ой страницы отчёта
#define REP_TEMPLATE_TAG_SHEAR_SIGMA_B      "307@SIGMA_B"       // Sigma в заголовке 2-ой страницы отчёта

/* ----- Одноплоскостной срез. Ед. изм. ----- */

#define REP_TEMPLATE_TAG_SHEAR_UNIT_ADH     "320@ADH_UNIT"      // ADH_UNIT - единицы измерения C
#define REP_TEMPLATE_TAG_SHEAR_UNIT_IFR     "321@IFR_UNIT"      // IFR_UNIT - единицы измерения Fi
#define REP_TEMPLATE_TAG_SHEAR_UNIT_E_E50   "322@EE50_UNIT"     // EE50_UNIT - единицы измерения E, E50
#define REP_TEMPLATE_TAG_SHEAR_UNIT_CU      "323@CU_UNIT"       // CU_UNIT - единицы измерения Cu
#define REP_TEMPLATE_TAG_SHEAR_UNIT_SIGMA3A "324@SIGMA3A_UNIT"  // SIGMA3A_UNIT - единицы измерения Sigma3 в заголовке 1-ой страницы отчёта
#define REP_TEMPLATE_TAG_SHEAR_UNIT_SIGMA3B "325@SIGMA3B_UNIT"  // SIGMA3B_UNIT - единицы измерения Sigma3 в заголовке 2-ой страницы отчёта
#define REP_TEMPLATE_TAG_SHEAR_UNIT_PRESS   "326@PRS_UNIT"      // PRS_UNIT - единицы измерения Sigma1, девиатора, U в таблице результатов отчёта

/* ----- Одноплоскостной срез. Табл. данных эксперимента ----- */

#define REP_TEMPLATE_SHEAR_EXPERIMENT_TABLE_SIGN "@ETSHEAR1"
#define REP_TEMPLATE_TAG_SHEAR_EXPERIMENT_TABLE_SIGMA    "301@SIGMA"     // Давление , МПа
#define REP_TEMPLATE_TAG_SHEAR_EXPERIMENT_TABLE_TAU      "302@TAU"       // Давление tau, МПа

/* ----- Компрессионное сжатие мерзл. грунтов. Обобщённые параметры ----- */

#define REP_TEMPLATE_TAG_FROZENCMPRS_SIZE_H       "451@H"             // Высота образца, мм
#define REP_TEMPLATE_TAG_FROZENCMPRS_SIZE_D       "451@D"             // Диаметр образца, мм
#define REP_TEMPLATE_TAG_FROZENCMPRS_SIZE_S       "451@S"             // Площадь образца, мм2

//#define REP_TEMPLATE_TAG_FROZENCMPRS_EXPTYPE      "461@EXPTYPE"       // испытание (описание типа эксперимента)
#define REP_TEMPLATE_TAG_FROZENCMPRS_TEMPERATURE  "462@TEMPERATURE"   // Температура при проведении эксперимента
#define REP_TEMPLATE_TAG_FROZENCMPRS_IS_THAWED    "463@IS_THAWED"     // Тип эксперимента (с оттаиванием/без)

#define REP_TEMPLATE_TAG_FROZENCMPRS_PRIBOR       "471@EXPTYPE"       // произведено на приборах
#define REP_TEMPLATE_TAG_FROZENCMPRS_DATE         "481@DATE"          // Дата проведения опыта
#define REP_TEMPLATE_TAG_FROZENCMPRS_GRUNT_STATE  "491@GRUNT_STATE"   // Состояние грунта

/* ----- Компрессионное сжатие мерзл. грунтов. Результаты ----- */

#define REP_TEMPLATE_TAG_FROZENCMPRS_INTERVAL_P               "420@INT_P_P"        // Выбранный интервал давления
#define REP_TEMPLATE_TAG_FROZENCMPRS_INTERVAL_M_F             "421@INT_MF"         // m_f на выбранном интервале
#define REP_TEMPLATE_TAG_FROZENCMPRS_INTERVAL_E_F             "422@INT_EF"         // E_f на выбранном интервале

#define REP_TEMPLATE_TAG_FROZENCMPRS_A_TH                     "426@A_TH"           // A_th
#define REP_TEMPLATE_TAG_FROZENCMPRS_M_TH                     "427@M_TH"           // m_th

/* ----- Компрессионное сжатие мерзл. грунтов. Ед. изм. ----- */

#define REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_P       "430@P_UNIT"        // единицы измерения P
#define REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_EPSYLON "431@EPSYLON_UNIT"  // единицы измерения Epsylon
//#define REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_EOED    "432@EOED_UNIT"     // единицы измерения Eoed
#define REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_DELTA_H "433@DELTA_H_UNIT"  // единицы измерения DeltaH
#define REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_E_F     "434@E_F_UNIT"      // единицы измерения Ef
#define REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_M_F     "435@M_F_UNIT"      // единицы измерения mf
#define REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_A_TH    "436@A_TH_UNIT"     // единицы измерения Ath
#define REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_M_TH    "437@M_TH_UNIT"     // единицы измерения mth
#define REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_H       "438@H_UNIT"        // единицы измерения H
#define REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_PORIST  "439@PORIST_UNIT"   // единицы измерения Kporist (e_porist)

/* ----- Компрессионное сжатие мерзл. грунтов. Табл. данных эксперимента ----- */

#define REP_TEMPLATE_FROZENCMPRS_TABLE_1_SIGN     "@ETFROZENCMPRS1"        // Таблица ступеней давления (для экспериментов без оттаивания)
#define REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_P                 "401@P"               // Начальное давление P на интервале, МПа
#define REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_P_INTERVAL        "402@P_P"             // Интервал давления P, МПа
#define REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_DELTA_H           "403@DELTA_H"         // Начальная абс. деформация на интервале, мм
#define REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_DELTA_H_INTERVAL  "404@D_H_D_H"         // Абс. деформация на интервале, мм
#define REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_H                 "415@_H"              // Начальная абс. деформация на интервале, мм
#define REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_H_INTERVAL        "416@H_H"             // Абс. деформация на интервале, мм
#define REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_EPSYLON_F         "407@EPS_F"           // Отн. деформация на интервале
#define REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_E_F               "408@EF"              // Ef на интервале, МПа
#define REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_M_F               "409@MF"              // mf на интервале, МПа -1
#define REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_PORIST            "410@PORIST"          // Kporist (e_porist) на интервале, МПа

#define REP_TEMPLATE_FROZENCMPRS_TABLE_2_SIGN     "@ETFROZENCMPRS2"        // Таблица для экспериментов с оттаиванием
#define REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_P                 "411@P"               // Давление P
#define REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_DELTA_H           "412@DELTA_H"         // Абс. деформация
#define REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_H                 "413@_H"              // Высота образца
#define REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_EPSYLON_TH        "414@EPS_TH"          // Отн. стаб. деформация
#define REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_PORIST            "415@PORIST"          // Коэффициент пористости Kporist (e_porist)
#define REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_FROZEN_THAWED     "416@FROZENTHAWED"    // Kporist (e_porist) на интервале, МПа

typedef struct TReportTemplateFileTag
{
    QString Description;
    QString Code;
}
TReportTemplateFileTag;

void ReportTemplateFileTags_Fill (QVector <TReportTemplateFileTag> &Tags);

void ReportTemplateFileTags_Clear           (QVector <TReportTemplateFileTag> &Tags);
void ReportTemplateFileTags_Add_Common      (QVector <TReportTemplateFileTag> &Tags);
void ReportTemplateFileTags_Add_Graphs      (QVector <TReportTemplateFileTag> &Tags);
void ReportTemplateFileTags_Add_Prs3        (QVector <TReportTemplateFileTag> &Tags);
void ReportTemplateFileTags_Add_Cmprs       (QVector <TReportTemplateFileTag> &Tags);
void ReportTemplateFileTags_Add_Shear       (QVector <TReportTemplateFileTag> &Tags);
void ReportTemplateFileTags_Add_FrozenCmprs (QVector <TReportTemplateFileTag> &Tags);
void ReportTemplateFileTags_Add_Slump       (QVector <TReportTemplateFileTag> &Tags);

/*------------------------------------------------------------------*/

#endif // REPORTPARAMS_H
