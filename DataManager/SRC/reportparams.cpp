/** *****************************************************************
 ** @file    reportparams.cpp
 ** @author  ProgressGeo
 ** @version 0.2
 ** @date    first commit: 07.02.2019
 ** @date    last update : 25.02.2022
 ** @brief   LigaProc
 ** @details functions for manipulate report's parameters data
 **     structure
 ********************************************************************
 ** @attention
 **
 ** <h2><center>&copy; COPYRIGHT 2017-2021 ProgressGeo</center></h2>
 ** All rights reserved
 **
 *******************************************************************/

#include "reportparams.h"
#include "datatablestruct.h"

void ClearReportParams_OLD (TReportParams_OLD *pParams)
{
//  QDir ReportsDir;

    pParams->LogoImagePath = "";
    pParams->ProtocolNo    = "";
    pParams->LaborNo       = "";
    pParams->Zakazchik     = "";
    pParams->ObjectName    = "";

    pParams->SkvazhinaName = "";
    pParams->GruntName     = "";
    pParams->GruntState    = "";
    pParams->EquipmentName = "";

    pParams->IGE              = "";
    pParams->ExperimentSchema = "";
    pParams->ExperimentMode   = "";

    pParams->ObrazecDiameter  = TVoidValueWork::GetValue ();
    pParams->ObrazecHeight    = TVoidValueWork::GetValue ();

//  pParams->ConsPressMpa     = TVoidValueWork::GetValue ();
    pParams->ConsPressMpa_FiC = TVoidValueWork::GetValue ();
    pParams->ConsPressMpa_E50 = TVoidValueWork::GetValue ();
    pParams->DeepMpa          = TVoidValueWork::GetValue ();
    pParams->Deep             = TVoidValueWork::GetValue ();

    for (int i=0; i<10; i++) {pParams->GruntParam[i].Name     = ""; pParams->GruntParam[i].Value     = ""; pParams->GruntParam[i].ValueUse = false;}
    for (int i=0; i< 4; i++) {pParams->Podpis    [i].LeftPart = ""; pParams->Podpis    [i].RightPart = ""; pParams->Podpis    [i].Enabled  = false;}

    pParams->PlotFiC              = QPixmap ();
    pParams->PlotE50              = QPixmap ();
    pParams->PlotDeviatorEpsylon  = QPixmap ();
    pParams->PlotEtangent         = QPixmap ();
    pParams->PlotPuasson          = QPixmap ();
    pParams->PlotCu               = QPixmap ();
    pParams->PlotEur              = QPixmap ();
    pParams->PlotDilatan_EpsylonV = QPixmap ();
    pParams->PlotDilatan_Deviator = QPixmap ();

    pParams->Fi        = TVoidValueWork::GetValue ();
    pParams->C         = TVoidValueWork::GetValue ();
//  pParams->Old_E_E50 = TVoidValueWork::GetValue ();
    pParams->E50       = TVoidValueWork::GetValue ();
    pParams->Etangent  = TVoidValueWork::GetValue ();
    pParams->Eur       = TVoidValueWork::GetValue ();
    pParams->Cu        = TVoidValueWork::GetValue ();
    pParams->Puasson   = TVoidValueWork::GetValue ();
    pParams->Dilatan   = TVoidValueWork::GetValue ();

    // флаги для нового способа указания используемых страниц
    pParams->UserChoiceUsePage_FiC      = false;
    pParams->UserChoiceUsePage_E50      = false;
    pParams->UserChoiceUsePage_Etangent = false;
    pParams->UserChoiceUsePage_Cu       = false;
    pParams->UserChoiceUsePage_Eur      = false;
    pParams->UserChoiceUsePage_Puasson  = false;
    pParams->UserChoiceUsePage_Dilatan  = false;

    pParams->FileFormat_Name                = "";
    pParams->FileFormat_MSWordTemplateFile  = "";
    pParams->FileFormat_MSExcelTemplateFile = "";

    pParams->ParentWidget = 0;
}


void TReportParamsExperimentCommon :: ClearData ()
{
    Mode   = "";
    Schema = "";

    TVoidValueWork::SetNoValue (ObrazecDiameter);
    TVoidValueWork::SetNoValue (ObrazecHeight  );

    EquipmentName = "";

    DATE = QDateTime :: currentDateTime ();

    SoilState = "";
}

void TReportParamsCommon :: ClearData ()
{
    LogoImagePath = "";
    ProtocolNo = "";
    LaborNo    = "";    ///< Лабораторный номер
    Zakazchik  = "";
    ObjectName = "";

    SkvazhinaName = "";
    GruntName     = "";    ///< Наименование грунта
    GruntState    = "";    ///< Структура грунта
//  EquipmentName = "";    ///< Испытание произведено на приборах

    IGE = "";                 ///< ИГЭ №
//  ExperimentSchema = "";
    ExperimentMode   = "";

    ExperimentStartTime  = QDateTime::currentDateTime();    ///< Начало испытания
    ExperimentFinishTime = QDateTime::currentDateTime();    ///< Окончание испытания

//  TVoidValueWork::SetNoValue (ObrazecDiameter );
//  TVoidValueWork::SetNoValue (ObrazecHeight   );

    ObrazecState = "";    ///< Состояние образца

    TVoidValueWork::SetNoValue (DeepMpa);
    TVoidValueWork::SetNoValue (Deep   );

//  for (int i=0; i<10; i++) {pParams->GruntParam[i].Name     = ""; pParams->GruntParam[i].Value     = ""; pParams->GruntParam[i].ValueUse = false;}
//  for (int i=0; i< 4; i++) {pParams->Podpis    [i].LeftPart = ""; pParams->Podpis    [i].RightPart = ""; pParams->Podpis    [i].Enabled  = false;}

    for (int i=0; i< 4; i++) {Podpis[i].LeftPart = "";    Podpis[i].RightPart = "";    Podpis[i].Enabled = false;}

    // гранулометрический состав фракций, %
    GRAN_P10      = ""; ///< Гранулометрический состав (в %): > 10 мм
    GRAN_10_5     = ""; ///< Гранулометрический состав (в %): 10 - 5 мм
    GRAN_5_2      = ""; ///< Гранулометрический состав (в %): 5 - 2 мм
    GRAN_2_1      = ""; ///< Гранулометрический состав (в %): 2 - 1 мм
    GRAN_1_05     = ""; ///< Гранулометрический состав (в %): 1 - 0,5 мм
    GRAN_05_025   = ""; ///< Гранулометрический состав (в %): 0,5 - 0,25 мм
    GRAN_025_01   = ""; ///< Гранулометрический состав (в %): 0,25 - 0,10 мм
    GRAN_01_005   = ""; ///< Гранулометрический состав (в %): 0,10 - 0,05 мм
    GRAN_005_001  = ""; ///< Гранулометрический состав (в %): 0,05 - 0,01 мм
    GRAN_001_0005 = ""; ///< Гранулометрический состав (в %): 0,01-0,005 мм
    GRAN_m0005    = ""; ///< Гранулометрический состав (в %): < 0,005 мм

    // Физические свойства грунта
    RO   = ""; ///< Плотность грунта, г/см3
    RO_D = ""; ///< Плотность сухого грунта, г/см3
    RO_S = ""; ///< Плотность частиц грунта, г/см3

    PORIST_N = ""; ///< Пористость (%)
    PORIST_E = ""; ///< Коэф. пористости

//  QString    WLAZHN_W; ///< Влажность, %
//  QString    WLAZHN_G; ///< Степень влажности

    WLAZHN_NATUR  = ""; ///< Влажность (%) природная
    WLAZHN_TEKUCH = ""; ///< Влажность (%) на границе текучести
    WLAZHN_RASKAT = ""; ///< Влажность (%) на границе раскатывания

    PLAST_IP     = ""; ///< число пластичности Ip
    PLAST_IL     = ""; ///< показатель текучести IL

    SKALN_SIGMA_SZH  = ""; ///< предел прочности скального грунта, сжатие
    SKALN_SIGMA_RAST = ""; ///< предел прочности скального грунта, растяжение

    AfterExperiment_W_NATUR  = "";    ///< после эксперимента: влажность природная
    AfterExperiment_W_WATER  = "";    ///< после эксперимента: влажность водонасыщ.
    AfterExperiment_RO_NATUR = "";    ///< после эксперимента: влажность природная
    AfterExperiment_RO_WATER = "";    ///< после эксперимента: влажность водонасыщ.

    // Ro_s
    GruntParam[0].Name     = "<p><b>&rho;</b><sub>S</sub>, г/см<sup>3</sup></p>";
    GruntParam[0].Value    = "";
    GruntParam[0].ValueUse = true;
    // Ro
    GruntParam[1].Name     = "<b>&rho;</b><FONT size=\"+1\"></FONT>, г/см<sup>3</sup>";
    GruntParam[1].Value    = "";
    GruntParam[1].ValueUse = true;
    // Ro_d
    GruntParam[2].Name     = "<p><b>&rho;</b><sub>d</sub>, г/см<sup>3</sup></p>";
    GruntParam[2].Value    = "";
    GruntParam[2].ValueUse = true;
    // n
    GruntParam[3].Name     = "<FONT size=\"+1\"><b><pre> n,%</pre></b></FONT>";
    GruntParam[3].Value    = "";
    GruntParam[3].ValueUse = true;
    // e
    GruntParam[4].Name     = "<FONT size=\"+1\"><b><pre> e</pre></b></FONT>";
    GruntParam[4].Value    = "";
    GruntParam[4].ValueUse = true;
    // W
    GruntParam[5].Name     = "<FONT size=\"+1\"><b><pre> W, %</pre></b></FONT>";
    GruntParam[5].Value    = "";
    GruntParam[5].ValueUse = true;
    // S_r
    GruntParam[6].Name     = "<b>S<sub> r</sub></b>, д.е.";
    GruntParam[6].Value    = "";
    GruntParam[6].ValueUse = true;
    // I_r
    GruntParam[7].Name     = "<b>I<sub> r</sub>, % </b>";
    GruntParam[7].Value    = "";
    GruntParam[7].ValueUse = true;
    // I_L
    GruntParam[8].Name     = "<b>I<sub> L</sub></b>";
    GruntParam[8].Value    = "";
    GruntParam[8].ValueUse = true;
    // I_om
    GruntParam[9].Name     = "<b>I<sub> om</sub></b>, %";
    GruntParam[9].Value    = "";
    GruntParam[9].ValueUse = true;
}

//void ClearReportParamsPrs3   (TReportParamsPrs3   *pParams)
void TReportParamsPrs3 :: ClearData ()
{
    PlotFiC                = QPixmap ();
    PlotE50                = QPixmap ();
    PlotFiCDeviatorEpsylon = QPixmap ();
    PlotEtangent           = QPixmap ();
    PlotPuasson            = QPixmap ();
    PlotCu                 = QPixmap ();
    PlotEur                = QPixmap ();
    PlotDilatan_EpsylonV   = QPixmap ();
    PlotDilatan_Deviator   = QPixmap ();
    PlotCuDeviatorEpsylon  = QPixmap ();

    TVoidValueWork::SetNoValue (Fi       );
    TVoidValueWork::SetNoValue (C        );
//  TVoidValueWork::SetNoValue (Old_E_E50);
    TVoidValueWork::SetNoValue (E50      );
    TVoidValueWork::SetNoValue (Etangent );
    TVoidValueWork::SetNoValue (Eur      );
    TVoidValueWork::SetNoValue (Cu       );
    TVoidValueWork::SetNoValue (Puasson  );
    TVoidValueWork::SetNoValue (Dilatan  );

//  ExperimentData.clear ();
    ExperimentData_FiC.clear ();

    MakePageFiC   = false;    // старый способ указания используемых страниц pdf-отчёта
    MakePageE50   = false;    // старый способ указания используемых страниц pdf-отчёта
    ShowCu_on_FiC = false;    // старый способ указания используемых страниц pdf-отчёта
    PagesByUserChoice = false;    // новый способ

    // флаги для нового способа указания используемых страниц
    UserChoiceUsePage_FiC      = false;
    UserChoiceUsePage_E50      = false;
    UserChoiceUsePage_Etangent = false;
    UserChoiceUsePage_Cu       = false;
    UserChoiceUsePage_Eur      = false;
    UserChoiceUsePage_Puasson  = false;
    UserChoiceUsePage_Dilatan  = false;



    Format_Fi .Precision = 0;
    Format_C  .Precision = 0;
    Format_E50.Precision = 0;
    Format_Cu .Precision = 0;
    Format_PUASSON.Precision = 0;
    Format_DILATAN.Precision = 0;

    Format_Fi .UnitName = "degree";
    Format_C  .UnitName = "kPa";
    Format_E50.UnitName = "kPa";
    Format_Cu .UnitName = "kPa";
    Format_PUASSON.UnitName = "д.е.";
    Format_DILATAN.UnitName = "degree";
/*
    TReportValueFormat Format_ConsPressMpa_FiC;
    TReportValueFormat Format_ConsPressMpa_E50;

    TReportValueFormat Format_ExperimentData_Pressure;

    QString    FileFormat_Name               ;    ///< название формата выходного файла ("Pdf", "MSWord", "MSExcel" и т.д.)
    QString    FileFormat_MSWordTemplateFile ;    ///< имя файла-шаблона для вывода в формате MSWord
    QString    FileFormat_MSExcelTemplateFile;    ///< имя файла-шаблона для вывода в формате MSExcel
*/
    // GeneralData

    ExperimentData_FiC.clear ();
//  ExperimentData_E50.ClearData ();
//  ExperimentData_ENU.ClearData ();
//  ExperimentData_CU .ClearData ();

    ExperimentCommonParams_FiC    .ClearData ();
    ExperimentCommonParams_E50    .ClearData ();
    ExperimentCommonParams_ENU    .ClearData ();
    ExperimentCommonParams_CU     .ClearData ();
    ExperimentCommonParams_EUR    .ClearData ();
    ExperimentCommonParams_DILATAN.ClearData ();

    TVoidValueWork::SetNoValue (ConsPressMpa_FiC);
    TVoidValueWork::SetNoValue (ConsPressMpa_E50);
    TVoidValueWork::SetNoValue (ConsPressMpa_ENU);
    TVoidValueWork::SetNoValue (ConsPressMpa_CU );
    TVoidValueWork::SetNoValue (ConsPressMpa_EUR);
    TVoidValueWork::SetNoValue (ConsPressMpa_DILATAN);

    Format_Plot_Pressure.UnitName  = "kPa";
    Format_Plot_Pressure.Precision = 0;

    AxisDir_Plot_Epsylon = reppltaxisdirRight;

    UseSchemaFullName = false;    ///< Писать в отчёт полное название схемы (неконсолидированноe недренированноe) или сокращённоe (НН)
    Legend_Plot    = false;                    ///< Показывать ли легенду на графиках в отчёте
    LegendPos_Plot = reppltlegendposUpLeft;    ///< Положение егенды на графиках в отчёте
}

void TReportParamsCmprs :: ClearData ()
{

//  QPixmap PlotEpsylonEoed;

    Src_Pressure.clear ();
    Src_Epsylon .clear ();
    Src_DeltaH  .clear ();    // абсолютная деформация в мм

    Pressure.clear ();
    Epsylon .clear ();
    Eoed    .clear ();
    DeltaH  .clear ();    // абсолютная деформация в мм
    e_porist.clear ();    // коэффициент пористости ei
    m0      .clear ();    // коэффициент сжимаемости m0
    Ek      .clear ();    // модуль деформации по данным компрессионных испытаний

    TVoidValueWork::SetNoValue (Eoed_i      );
    TVoidValueWork::SetNoValue (Pressure_i  );
    TVoidValueWork::SetNoValue (Pressure_i_1);
    TVoidValueWork::SetNoValue (Eoed_ref    );
    TVoidValueWork::SetNoValue (Pref        );
    TVoidValueWork::SetNoValue (m           );
    TVoidValueWork::SetNoValue (Epsylon_i   );
    TVoidValueWork::SetNoValue (DeltaH_i    );
    TVoidValueWork::SetNoValue (Epsylon_i_1 );
    TVoidValueWork::SetNoValue (DeltaH_i_1  );
    TVoidValueWork::SetNoValue (e_porist_i  );
    TVoidValueWork::SetNoValue (m0_i        );
    TVoidValueWork::SetNoValue (Ek_i        );

    TVoidValueWork::SetNoValue (e_porist_0  );    // начальный коэффициент пористости грунта после подъема образца на поверхность
    TVoidValueWork::SetNoValue (Beta        );    // коэффициент, учитывающий отсутствие поперечного расширения грунта в компрессионном приборе и вычисляемый по формуле

    TVoidValueWork::SetNoValue (SigmaZG     );    // бытовое давление (используемое в расчёте EoedK) в кПа
    TVoidValueWork::SetNoValue (EpsylonZG   );    // отн. деформация при бытовом давлении
    TVoidValueWork::SetNoValue (EpsylonA    );    // отн. деформация в точке пересечения касательной осью Epsylon
    TVoidValueWork::SetNoValue (EoedK       );    // EoedK

    // GeneralData
    ExperimentCommonParams.ClearData ();

    TVoidValueWork::SetNoValue (ConsPressMpa   );

//  ExperimentData.clear ();

    // Format Data
    Format_P       .Precision = 0;
    Format_Epsylon .Precision = 0;
    Format_Eoed    .Precision = 0;
    Format_m0      .Precision = 2;
    Format_m       .Precision = 2;
    Format_DeltaH  .Precision = 0;
    Format_e_porist.Precision = 2;

    Format_P       .UnitName = "kPa";
    Format_Epsylon .UnitName = "д.е.";
    Format_Eoed    .UnitName = "kPa";
    Format_m0      .UnitName = "kPa-1";
    Format_m       .UnitName = "";
    Format_DeltaH  .UnitName = "mm";
    Format_e_porist.UnitName = ""     ;

    Format_Plot_Pressure.UnitName  = "kPa";
    Format_Plot_Pressure.Precision = 0;

    AxisDir_Plot_Epsylon = reppltaxisdirRight;
    AxisDir_Plot_e_porist = reppltaxisdirRight;

    GraphPLogarithm = false;    ///< Логарифмическая шкала напряжения на графиках
    Legend_Plot    = false;                    ///< Показывать ли легенду на графиках в отчёте
    LegendPos_Plot = reppltlegendposUpLeft;    ///< Положение егенды на графиках в отчёте
}

void TReportParamsShear :: ClearData ()
{
    TVoidValueWork::SetNoValue (ConsPressMpa_FiC);

    TVoidValueWork::SetNoValue (Fi );
    TVoidValueWork::SetNoValue (C  );

    ExperimentData.clear ();

    MakePageFiC   = false;

    // GeneralData
    ExperimentCommonParams.ClearData ();

    TVoidValueWork::SetNoValue (ConsPressMpa   );

    // Format Data
    Format_Fi .Precision = 0;
    Format_C  .Precision = 0;
    Format_ExperimentData_Pressure.Precision = 0;

    Format_Fi .UnitName = "degree";
    Format_C  .UnitName = "kPa";
    Format_ExperimentData_Pressure.UnitName = "kPa";

    Format_Plot_Pressure.UnitName  = "kPa";
    Format_Plot_Pressure.Precision = 0;

    AxisDir_Plot_Epsylon = reppltaxisdirRight;

    Legend_Plot    = false;                    ///< Показывать ли легенду на графиках в отчёте
    LegendPos_Plot = reppltlegendposUpLeft;    ///< Положение егенды на графиках в отчёте
}

void TReportParamsFrozenCmprs :: ClearData ()
{

//  QPixmap PlotEpsylonEoed;

    IsThawed = false;

    Pressure  .clear ();
    Epsylon_f .clear ();
    DeltaH    .clear ();    // абсолютная деформация в мм
    e_porist  .clear ();    // коэффициент пористости ei
    Ef        .clear ();
    mf        .clear ();
    Epsylon_th.clear ();
    H         .clear ();    // абсолютная высота образца в мм

    // значения для выбранного интервала
    TVoidValueWork::SetNoValue (Pressure_i  );
    TVoidValueWork::SetNoValue (Pressure_i_1);
    TVoidValueWork::SetNoValue (Epsylon_i   );
    TVoidValueWork::SetNoValue (Epsylon_i_1 );
    TVoidValueWork::SetNoValue (DeltaH_i    );    // абсолютная деформация в мм
    TVoidValueWork::SetNoValue (DeltaH_i_1  );    // абсолютная деформация в мм
    TVoidValueWork::SetNoValue (e_porist_i  );
    TVoidValueWork::SetNoValue (Ef_i        );
    TVoidValueWork::SetNoValue (mf_i        );

    TVoidValueWork::SetNoValue (Ath         );
    TVoidValueWork::SetNoValue (mth         );
    TVoidValueWork::SetNoValue (DeltaHg     );
    TVoidValueWork::SetNoValue (H1          );

    TVoidValueWork::SetNoValue (e_porist_0  );    // начальный коэффициент пористости грунта после подъема образца на поверхность
    TVoidValueWork::SetNoValue (Beta        );    // коэффициент, учитывающий отсутствие поперечного расширения грунта в компрессионном приборе и вычисляемый по формуле

    // GeneralData
    ExperimentCommonParams.ClearData ();

    TVoidValueWork::SetNoValue (ConsPressMpa   );

//  ExperimentData.clear ();

    // Format Data
    Format_P       .Precision = 0;
    Format_Epsylon .Precision = 2;
    Format_DeltaH  .Precision = 0;
    Format_Ef      .Precision = 0;
    Format_mf      .Precision = 2;
    Format_Ath     .Precision = 0;
    Format_mth     .Precision = 2;
    Format_H       .Precision = 0;
    Format_e_porist.Precision = 2;

    Format_P       .UnitName = "kPa"  ;
    Format_Epsylon .UnitName = "д.е." ;
    Format_DeltaH  .UnitName = "mm"   ;
    Format_Ef      .UnitName = "kPa"  ;
    Format_mf      .UnitName = "kPa-1";
    Format_Ath     .UnitName = ""     ;
    Format_mth     .UnitName = "kPa-1";
    Format_H       .UnitName = "mm"   ;
    Format_e_porist.UnitName = ""     ;

    Format_Plot_Pressure.UnitName  = "kPa";
    Format_Plot_Pressure.Precision = 0;

    AxisDir_Plot_Epsylon = reppltaxisdirRight;

    Legend_Plot    = false;                    ///< Показывать ли легенду на графиках в отчёте
    LegendPos_Plot = reppltlegendposUpLeft;    ///< Положение егенды на графиках в отчёте
}

void TReportParamsSlump :: ClearData ()
{
    ProcessData.Clear ();

    Pressure.clear ();
    Epsylon .clear ();
    Eoed    .clear ();
    DeltaH  .clear ();    // абсолютная деформация в мм
    e_porist.clear ();    // коэффициент пористости ei
    m0      .clear ();    // коэффициент сжимаемости m0
    Ek      .clear ();    // модуль деформации по данным компрессионных испытаний

    // GeneralData
    ExperimentCommonParams.ClearData ();

    TVoidValueWork::SetNoValue (ConsPressMpa   );

    // Format Data
    Format_P       .Precision = 0;
    Format_Epsylon .Precision = 0;
    Format_Eoed    .Precision = 0;
    Format_m0      .Precision = 2;
    Format_m       .Precision = 2;
    Format_DeltaH  .Precision = 0;
    Format_e_porist.Precision = 2;

    Format_P       .UnitName = "kPa";
    Format_Epsylon .UnitName = "д.е.";
    Format_Eoed    .UnitName = "kPa";
    Format_m0      .UnitName = "kPa-1";
    Format_m       .UnitName = "";
    Format_DeltaH  .UnitName = "mm";
    Format_e_porist.UnitName = ""     ;

    Format_Plot_Pressure.UnitName  = "kPa";
    Format_Plot_Pressure.Precision = 0;

    AxisDir_Plot_Epsylon = reppltaxisdirRight;

    Legend_Plot    = false;                    ///< Показывать ли легенду на графиках в отчёте
    LegendPos_Plot = reppltlegendposUpLeft;    ///< Положение легенды на графиках в отчёте

    ObrazecID_SoakAtEnd   = -1;
    ObrazecID_SoakAtBegin = -1;
}

void ReportTemplateFileTags_Fill (QVector <TReportTemplateFileTag> &Tags)
{
    ReportTemplateFileTags_Clear           (Tags);
    ReportTemplateFileTags_Add_Common      (Tags);
    ReportTemplateFileTags_Add_Graphs      (Tags);
    ReportTemplateFileTags_Add_Prs3        (Tags);
    ReportTemplateFileTags_Add_Cmprs       (Tags);
    ReportTemplateFileTags_Add_Shear       (Tags);
    ReportTemplateFileTags_Add_FrozenCmprs (Tags);
}

void ReportTemplateFileTags_Clear (QVector <TReportTemplateFileTag> &Tags)
{
    Tags.clear ();
}
void ReportTemplateFileTags_Add_Common (QVector <TReportTemplateFileTag> &Tags)
{
    TReportTemplateFileTag tag;

    tag.Code = "";    tag.Description = "----- Общие сведения -----";    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_NO_VYRABOTKI ;    tag.Description = "Номер выработки";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_DEEP         ;    tag.Description = "Глубина отбора";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_DEEP_FROM    ;    tag.Description = "Интервал отбора, м ОТ";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_DEEP_TO      ;    tag.Description = "Интервал отбора, м ДО";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_LAB_NO       ;    tag.Description = "Лабораторный номер";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_IGE          ;    tag.Description = "ИГЭ №";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRUNT        ;    tag.Description = "Наименование грунта";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_DATE         ;    tag.Description = "Дата формирования отчёта (текущая дата)";
    Tags.append (tag);

#ifdef __DELETED_FRAGMENT__
// !!!ATT!!! в будущем это можно будет удалить, так как оно уже заменено на отдельный тег для каждого вида испытаний
    tag.Code = REP_TEMPLATE_TAG_PRIBOR       ;    tag.Description = "Испытание произведено на приборах";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_SIZE_H       ;    tag.Description = "Высота образца, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_SIZE_D       ;    tag.Description = "Диаметр образца, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_SIZE_S       ;    tag.Description = "Площадь образца, мм2";
    Tags.append (tag);
//  tag.Code = REP_TEMPLATE_TAG_STOCK        ;    tag.Description = "площадь штока, мм2";
//  Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CAPTION      ;    tag.Description = "испытание (описание типа эксперимента)";
    Tags.append (tag);
//  tag.Code = REP_TEMPLATE_TAG_DATE         ;    tag.Description = "Дата проведения опыта";
//  Tags.append (tag);
//  tag.Code = REP_TEMPLATE_TAG_GRUNT_STATE  ;    tag.Description = "Состояние грунта";
//  Tags.append (tag);
// удалить досюда
#endif /*__DELETED_FRAGMENT__*/

    tag.Code = REP_TEMPLATE_TAG_LAB_OPERATOR ;    tag.Description = "Подпись: Составил";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_LAB_CONTROL  ;    tag.Description = "Подпись: Проверил";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_LOBJECT      ;    tag.Description = "Описание объекта (для вписывания в штамп)";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PAGE_BREAK   ;    tag.Description = "Перевод страницы";
    Tags.append (tag);

    tag.Code = "";    tag.Description = "----- Гран. состав -----";    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_GRAN_P10      ;    tag.Description = "Грансостав > 10";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAN_10_5     ;    tag.Description = "Грансостав 10 - 5";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAN_5_2      ;    tag.Description = "Грансостав 5 - 2";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAN_2_1      ;    tag.Description = "Грансостав 2 - 1";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAN_1_05     ;    tag.Description = "Грансостав 1 - 0.5";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAN_05_025   ;    tag.Description = "Грансостав 0.5 - 0.25";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAN_025_01   ;    tag.Description = "Грансостав 0.25 - 0.1";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAN_01_005   ;    tag.Description = "Грансостав 0.1 - 0.05";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAN_005_001  ;    tag.Description = "Грансостав 0.05 - 0.01";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAN_001_0005 ;    tag.Description = "Грансостав 0.01 - 0.002";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAN_m0005    ;    tag.Description = "Грансостав < 0.002";
    Tags.append (tag);

    tag.Code = "";    tag.Description = "----- Физ. свойства грунта -----";    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_RO            ;    tag.Description = "ρ - Плотность грунта, г/см3";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_RO_D          ;    tag.Description = "ρd - Плотность сухого грунта, г/см3";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_RO_S          ;    tag.Description = "ρs - Плотность частиц, г/см3";
    Tags.append (tag);

//  tag.Code = REP_TEMPLATE_TAG_KPOR          ;    tag.Description = "Коэф. пористости";
//  Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PORIST_N      ;    tag.Description = "n - Пористость (%)";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PORIST_E      ;    tag.Description = "e - Коэф. пористости";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_WLAZHN_SR     ;    tag.Description = "Sr - Коэф. водонасыщения д.е.";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_WLAZHN_W      ;    tag.Description = "W - Влажность, % природная";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_WLAZHN_WL     ;    tag.Description = "Wl - Влажность, % на границе текучести";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_WLAZHN_WP     ;    tag.Description = "Wp - Влажность, % на границе раскат.";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_PLAST_IP      ;    tag.Description = "IP - Число пластич-ности, %";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PLAST_IL      ;    tag.Description = "IL - Показатель текучести";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_SKALN_SIGMA_SZH  ;    tag.Description = "Ϭсж - Скальн. предел прочн. сж.";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_SKALN_SIGMA_RAST ;    tag.Description = "Ϭр - Скальн. предел прочн. раст.";
    Tags.append (tag);

}

void ReportTemplateFileTags_Add_Graphs (QVector <TReportTemplateFileTag> &Tags)
{
    TReportTemplateFileTag tag;

    tag.Code = "";    tag.Description = "----- Графики -----";    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR;    tag.Description = "Трёхосное сжатие. График отн. деформация / девиатор";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAPH_COLOUMB_MOHR    ;    tag.Description = "Трёхосное сжатие. Диаграмма Кулона-Мора";
    Tags.append (tag);
#ifdef __DELETED_FRAGMENT__
    tag.Code = REP_TEMPLATE_TAG_GRAPH_E_E50           ;    tag.Description = "Трёхосное сжатие. График расчёта E (E50)";
    Tags.append (tag);
#endif /*__DELETED_FRAGMENT__*/
    tag.Code = REP_TEMPLATE_TAG_GRAPH_E50             ;    tag.Description = "Трёхосное сжатие. График расчёта E50";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAPH_E               ;    tag.Description = "Трёхосное сжатие. График расчёта E";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAPH_PUASSON         ;    tag.Description = "Трёхосное сжатие. График расчёта коэф. Пуассона";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAPH_CU              ;    tag.Description = "Трёхосное сжатие. График расчёта Cu";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAPH_EUR             ;    tag.Description = "Трёхосное сжатие. График расчёта Eur";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAPH_DILATAN_EPSV    ;    tag.Description = "Трёхосное сжатие. График εv/ε1 для расчёта угла дилатансии";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAPH_DILATAN_DEV     ;    tag.Description = "Трёхосное сжатие. График (σ1-σ3)/ε1 для расчёта угла дилатансии";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAPH_CMPRS1          ;    tag.Description = "Компрессионное сжатие. График ε от P";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAPH_CMPRS2          ;    tag.Description = "Компрессионное сжатие. График e от P"/* логарифм.*/;
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAPH_CMPRS3          ;    tag.Description = "Компрессионное сжатие. График H от P";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAPH_CMPRS4          ;    tag.Description = "Компрессионное сжатие. Полные данные эксперимента, ε от P";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAPH_CMPRS5          ;    tag.Description = "Компрессионное сжатие. Расчёт касательного модуля EoedK";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAPH_SHEAR1          ;    tag.Description = "Одноплоскостной срез. График τ от σ";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS1    ;    tag.Description = "Компр. сжатие мерзлых грунтов. График ε от P";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS2    ;    tag.Description = "Компр. сжатие мерзлых грунтов. График e от P" /*" логарифм."*/;
    Tags.append (tag);

    tag.Code = "";    tag.Description = "----- Нижние правые углы графиков (только MSExcel) -----";    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_ENDGRAPH_EPSYLON_DEVIATOR;    tag.Description = "Трёхосное сжатие. Конец граф. "/*"Ограничение графика "*/"отн. деформация / девиатор";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_ENDGRAPH_COLOUMB_MOHR    ;    tag.Description = "Трёхосное сжатие. Конец диагр. "/*Диаграмма*/ "Кулона-Мора";
    Tags.append (tag);
#ifdef __DELETED_FRAGMENT__
    tag.Code = REP_TEMPLATE_TAG_ENDGRAPH_E_E50           ;    tag.Description = "Трёхосное сжатие. График расчёта E (E50)";
    Tags.append (tag);
#endif /*__DELETED_FRAGMENT__*/
    tag.Code = REP_TEMPLATE_TAG_ENDGRAPH_E50             ;    tag.Description = "Трёхосное сжатие. Конец граф. расчёта E50";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_ENDGRAPH_E               ;    tag.Description = "Трёхосное сжатие. Конец граф. расчёта E";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_ENDGRAPH_PUASSON         ;    tag.Description = "Трёхосное сжатие. Конец граф. расчёта коэф. Пуассона";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_ENDGRAPH_CU              ;    tag.Description = "Трёхосное сжатие. Конец граф. расчёта Cu";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_ENDGRAPH_EUR             ;    tag.Description = "Трёхосное сжатие. Конец граф. расчёта Eur";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_ENDGRAPH_DILATAN_EPSV    ;    tag.Description = "Трёхосное сжатие. Конец граф. εv/ε1 для расчёта угла дилатансии";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_ENDGRAPH_DILATAN_DEV     ;    tag.Description = "Трёхосное сжатие. Конец граф. (σ1-σ3)/ε1 для расчёта угла дилатансии";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_ENDGRAPH_CMPRS1          ;    tag.Description = "Компрессионное сжатие. Конец граф. ε от P";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_ENDGRAPH_CMPRS2          ;    tag.Description = "Компрессионное сжатие. Конец граф. e от P"/* логарифм.*/;
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_ENDGRAPH_CMPRS3          ;    tag.Description = "Компрессионное сжатие. Конец граф. H от P";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_ENDGRAPH_CMPRS4          ;    tag.Description = "Компрессионное сжатие. Полные данные эксперимента, ε от P";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_ENDGRAPH_CMPRS5          ;    tag.Description = "Компрессионное сжатие. Расчёт касательного модуля EoedK";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_ENDGRAPH_SHEAR1          ;    tag.Description = "Одноплоскостной срез. Конец граф. τ от σ";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_ENDGRAPH_FROZENCMPRS1    ;    tag.Description = "Компр. сжатие мерзлых грунтов. Конец граф. ε от P";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_ENDGRAPH_FROZENCMPRS2    ;    tag.Description = "Компр. сжатие мерзлых грунтов. Конец граф. e от P" /*" логарифм."*/;
    Tags.append (tag);

}

void ReportTemplateFileTags_Add_Prs3   (QVector <TReportTemplateFileTag> &Tags)
{
    TReportTemplateFileTag tag;

    tag.Code = "";    tag.Description = "----- Трёхосное сжатие. Общие данные эксперимента -----";    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_PRS3_FIC_SIZE_H   ;    tag.Description = "Расчёт Fi, C: Высота образца, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_FIC_SIZE_D   ;    tag.Description = "Расчёт Fi, C: Диаметр образца, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_FIC_SIZE_S   ;    tag.Description = "Расчёт Fi, C: Площадь образца, мм2";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_PRS3_E50_SIZE_H   ;    tag.Description = "Расчёт E50: Высота образца, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_E50_SIZE_D   ;    tag.Description = "Расчёт E50: Диаметр образца, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_E50_SIZE_S   ;    tag.Description = "Расчёт E50: Площадь образца, мм2";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_PRS3_ENU_SIZE_H   ;    tag.Description = "Расчёт E, ν: Высота образца, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_ENU_SIZE_D   ;    tag.Description = "Расчёт E, ν: Диаметр образца, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_ENU_SIZE_S   ;    tag.Description = "Расчёт E, ν: Площадь образца, мм2";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_PRS3_CU_SIZE_H    ;    tag.Description = "Расчёт Cu: Высота образца, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_CU_SIZE_D    ;    tag.Description = "Расчёт Cu: Диаметр образца, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_CU_SIZE_S    ;    tag.Description = "Расчёт Cu: Площадь образца, мм2";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_PRS3_EUR_SIZE_H   ;    tag.Description = "Расчёт Eur: Высота образца, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_EUR_SIZE_D   ;    tag.Description = "Расчёт Eur: Диаметр образца, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_EUR_SIZE_S   ;    tag.Description = "Расчёт Eur: Площадь образца, мм2";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_PRS3_DILATAN_SIZE_H    ;    tag.Description = "Расчёт ψ: Высота образца, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_DILATAN_SIZE_D    ;    tag.Description = "Расчёт ψ: Диаметр образца, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_DILATAN_SIZE_S    ;    tag.Description = "Расчёт ψ: Площадь образца, мм2";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_PRS3_FIC_EXPTYPE  ;    tag.Description = "Расчёт Fi, C: испытание (описание типа эксперимента)";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_E50_EXPTYPE  ;    tag.Description = "Расчёт E50:   испытание (описание типа эксперимента)";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_ENU_EXPTYPE  ;    tag.Description = "Расчёт E, Nu: испытание (описание типа эксперимента)";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_CU_EXPTYPE   ;    tag.Description = "Расчёт Cu:    испытание (описание типа эксперимента)";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_EUR_EXPTYPE  ;    tag.Description = "Расчёт Eur:   испытание (описание типа эксперимента)";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_DILATAN_EXPTYPE    ;    tag.Description = "Расчёт ψ: испытание (описание типа эксперимента)";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_PRS3_FIC_PRIBOR   ;    tag.Description = "Расчёт Fi, C: Испытание произведено на приборe";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_E50_PRIBOR   ;    tag.Description = "Расчёт E50:   Испытание произведено на приборe";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_ENU_PRIBOR   ;    tag.Description = "Расчёт E, Nu: Испытание произведено на приборe";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_CU_PRIBOR    ;    tag.Description = "Расчёт Cu:    Испытание произведено на приборe";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_EUR_PRIBOR   ;    tag.Description = "Расчёт Eur:   Испытание произведено на приборe";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_DILATAN_PRIBOR    ;    tag.Description = "Расчёт ψ: Испытание произведено на приборe";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_PRS3_FIC_DATE   ;    tag.Description = "Расчёт Fi, C: Дата проведения опыта";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_E50_DATE   ;    tag.Description = "Расчёт E50:   Дата проведения опыта";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_ENU_DATE   ;    tag.Description = "Расчёт E, Nu: Дата проведения опыта";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_CU_DATE    ;    tag.Description = "Расчёт Cu:    Дата проведения опыта";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_EUR_DATE   ;    tag.Description = "Расчёт Eur:   Дата проведения опыта";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_DILATAN_DATE;    tag.Description = "Расчёт ψ:    Дата проведения опыта";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_PRS3_FIC_GRUNT_STATE    ;    tag.Description = "Расчёт Fi, C: Состояние грунта";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_E50_GRUNT_STATE    ;    tag.Description = "Расчёт E50:   Состояние грунта";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_ENU_GRUNT_STATE    ;    tag.Description = "Расчёт E, Nu: Состояние грунта";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_CU_GRUNT_STATE     ;    tag.Description = "Расчёт Cu:    Состояние грунта";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_EUR_GRUNT_STATE    ;    tag.Description = "Расчёт Eur:   Состояние грунта";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_DILATAN_GRUNT_STATE;    tag.Description = "Расчёт ψ:    Состояние грунта";
    Tags.append (tag);

    tag.Code = "";    tag.Description = "----- Трёхосное сжатие. Результаты -----";    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_PRS3_FI           ;    tag.Description = "φ - Угол внутр. трения";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_C            ;    tag.Description = "C - Удельн. сцепление";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_E            ;    tag.Description = "Модуль деформации E";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_E50          ;    tag.Description = "Модуль деформации E50";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_CU           ;    tag.Description = "Cu";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_SIGMA3A      ;    tag.Description = "Ϭ3 в заголовке 1-ой страницы отчёта";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_SIGMA3B      ;    tag.Description = "Ϭ3 в заголовке 2-ой страницы отчёта";
    Tags.append (tag);
//  tag.Code = REP_TEMPLATE_TAG_PRS3_STRESS       ;    tag.Description = "Напряжение";
//  Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_PUASSON      ;    tag.Description = "ν - Коэффициент Пуассона";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_EUR          ;    tag.Description = "Модуль деформации Eur";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_DILATAN      ;    tag.Description = "ψ - Угол дилатансии";
    Tags.append (tag);


    tag.Code = "";    tag.Description = "----- Трёхосное сжатие. Ед. изм. -----";    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_PRS3_UNIT_ADH     ;    tag.Description = "единицы измерения C"     ; // "ADH_UNIT - единицы измерения C";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_UNIT_IFR     ;    tag.Description = "единицы измерения φ"     ; // ""IFR_UNIT - единицы измерения Fi";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_UNIT_E_E50   ;    tag.Description = "единицы измерения E/E50/Eur"; // ""EE50_UNIT - единицы измерения E, E50";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_UNIT_CU      ;    tag.Description = "единицы измерения Cu"    ; // ""CU_UNIT - единицы измерения Cu";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_UNIT_SIGMA3A ;    tag.Description = "единицы измерения Ϭ3 в заголовке 1-ой страницы отчёта"; // "SIGMA3A_UNIT - единицы измерения Sigma3 в заголовке 1-ой страницы отчёта";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_UNIT_SIGMA3B ;    tag.Description = "единицы измерения Ϭ3 в заголовке 2-ой страницы отчёта"; // "SIGMA3B_UNIT - единицы измерения Sigma3 в заголовке 2-ой страницы отчёта";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_UNIT_PRESS   ;    tag.Description = "единицы измерения Ϭ1, девиатора, U в таблице результатов отчёта"; // "PRS_UNIT - единицы измерения Sigma1, девиатора, U в таблице результатов отчёта";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_UNIT_PUASSON ;    tag.Description = "единицы измерения коэффициента Пуассона";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_UNIT_DILATAN ;    tag.Description = "единицы измерения угла дилатансии";
    Tags.append (tag);


    tag.Code = "";    tag.Description = "----- Трёхосное сжатие. Табл. данных эксперимента -----";    Tags.append (tag);

    // теги, относящиеся к таблице данных экспериментов

//  tag.Code = REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN;    tag.Description = "Признак таблицы с данными эксперимента\n"
//                                                         "(устанавливать в 1-ую строку данных таблицы,\n"
//                                                         "в 1-ой ячейке перед тегом данных)";
    tag.Code = REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_FIC;    tag.Description = "Признак таблицы с данными эксперимента расчёта φ, C\n"
                                                               "(устанавливать в 1-ую строку данных таблицы,\n"
                                                               "в 1-ой ячейке перед тегом данных)";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_ENU;    tag.Description = "Признак таблицы с данными эксперимента расчёта E, коэффициента Пуассона\n"
                                                               "(устанавливать в 1-ую строку данных таблицы,\n"
                                                               "в 1-ой ячейке перед тегом данных)";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_E50;    tag.Description = "Признак таблицы с данными эксперимента расчёта E50\n"
                                                               "(устанавливать в 1-ую строку данных таблицы,\n"
                                                               "в 1-ой ячейке перед тегом данных)";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_EUR;    tag.Description = "Признак таблицы с данными эксперимента расчёта Eur\n"
                                                               "(устанавливать в 1-ую строку данных таблицы,\n"
                                                               "в 1-ой ячейке перед тегом данных)";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_CU ;    tag.Description = "Признак таблицы с данными эксперимента расчёта Cu\n"
                                                               "(устанавливать в 1-ую строку данных таблицы,\n"
                                                               "в 1-ой ячейке перед тегом данных)";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_DILATAN;tag.Description = "Признак таблицы с данными эксперимента расчёта дилатансии\n"
                                                               "(устанавливать в 1-ую строку данных таблицы,\n"
                                                               "в 1-ой ячейке перед тегом данных)";
    Tags.append (tag);


//  tag.Code = "";    tag.Description = "---------------------------";    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_SIGMA3  ;    tag.Description = "Давление Ϭ3";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_SIGMA1  ;    tag.Description = "Давление Ϭ1";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_DEVIATOR;    tag.Description = "Девиатор Ϭ1-Ϭ3";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_DELTA_L ;    tag.Description = "Деформация, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_EPSYLON1;    tag.Description = "Отн. деформация ε1";
    Tags.append (tag);
//  tag.Code = REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_E       ;    tag.Description = "Модуль деформации E";
//  Tags.append (tag);
//  tag.Code = REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_V       ;    tag.Description = "Коэффициент поперечной деформации V";
//  Tags.append (tag);

}

void ReportTemplateFileTags_Add_Cmprs  (QVector <TReportTemplateFileTag> &Tags)
{
    TReportTemplateFileTag tag;

    tag.Code = "";    tag.Description = "----- Компрессионное сжатие. Общие данные эксперимента -----";    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_CMPRS_SIZE_H   ;    tag.Description = "Высота образца, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_SIZE_D   ;    tag.Description = "Диаметр образца, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_SIZE_S   ;    tag.Description = "Площадь образца, мм2";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_CMPRS_EXPTYPE  ;    tag.Description = "Испытание (описание типа эксперимента)";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_PRIBOR   ;    tag.Description = "Испытание произведено на приборe";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_DATE     ;    tag.Description = "Дата проведения опыта";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_GRUNT_STATE;  tag.Description = "Состояние грунта";
    Tags.append (tag);


    tag.Code = "";    tag.Description = "----- Компрессионное сжатие. Результаты -----";    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_CMPRS_INTERVAL_P      ;    tag.Description = "Выбранный интервал давления";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_INTERVAL_EPSYLON;    tag.Description = "Выбранный интервал отн. деформации";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_INTERVAL_DELTA_H;    tag.Description = "Выбранный интервал деформации";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_INTERVAL_E_PORIST;   tag.Description = "границы e (коэф. порист.) на выбранном интервале";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_CMPRS_INTERVAL_EOED   ;    tag.Description = "Eoed на выбранном интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_INTERVAL_E_K    ;    tag.Description = "Ek на выбранном интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_INTERVAL_M0     ;    tag.Description = "m0 на выбранном интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_PREF            ;    tag.Description = "Pref";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_EOEDREF         ;    tag.Description = "Eoed для Pref";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_M               ;    tag.Description = "m";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_CMPRS_SIGMA_ZG        ;    tag.Description = "Бытовое давление";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_EPSYLON_ZG      ;    tag.Description = "Отн. деформация при бытовом давлении";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_EPSYLON_A       ;    tag.Description = "Отн. деформация в точке A (пересеч. касат. с осью деформ.)";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_EOEDK           ;    tag.Description = "Касательный модуль EoedK";
    Tags.append (tag);

    tag.Code = "";    tag.Description = "----- Компрессионное сжатие. Ед. изм. -----";    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_CMPRS_UNIT_P          ;    tag.Description = "единицы измерения P"      ;
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_UNIT_EPSYLON    ;    tag.Description = "единицы измерения Epsylon";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_UNIT_EOED       ;    tag.Description = "единицы измерения Eoed"   ;
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_UNIT_DELTA_H    ;    tag.Description = "единицы измерения Delta H";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_UNIT_PORIST     ;    tag.Description = "единицы измерения e (коэф. порист.)";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_UNIT_M0         ;    tag.Description = "единицы измерения m0";
    Tags.append (tag);

    tag.Code = "";    tag.Description = "----- Компрессионное сжатие. Табл. данных эксперимента -----";    Tags.append (tag);

    tag.Code = REP_TEMPLATE_CMPRS_TABLE_1_SIGN;    tag.Description = "Признак таблицы с данными интервалов P\n"
                                                           "(устанавливать в 1-ую строку данных таблицы,\n"
                                                           "в 1-ой ячейке перед тегом данных)";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_P                ;    tag.Description = "Конечное  давление P на интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_P_PREV           ;    tag.Description = "Начальное давление P на интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_P_INTERVAL       ;    tag.Description = "Интервал давления P";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_EPSYLON          ;    tag.Description = "Конечная  Отн. деформация на интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_EPSYLON_PREV     ;    tag.Description = "Начальная Отн. деформация на интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_EPSYLON_INTERVAL ;    tag.Description = "Границы Отн. деформации на интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_DELTA_H          ;    tag.Description = "Конечная  абс. деформация на интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_DELTA_H_PREV     ;    tag.Description = "Начальная абс. деформация на интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_DELTA_H_INTERVAL ;    tag.Description = "Абс. деформация на интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_E_PORIST         ;    tag.Description = "Конечный  Коэффициент пористости на интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_E_PORIST_PREV    ;    tag.Description = "Начальный Коэффициент пористости на интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_E_PORIST_INTERVAL;    tag.Description = "Границы кэффициента пористости e на интервале";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_E_OED     ;    tag.Description = "Eoed на интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_E_K       ;    tag.Description = "Ek на интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_M0        ;    tag.Description = "m0 на интервале";
    Tags.append (tag);
}

void ReportTemplateFileTags_Add_Shear  (QVector <TReportTemplateFileTag> &Tags)
{
    TReportTemplateFileTag tag;

    tag.Code = "";    tag.Description = "----- Одноплоскостной срез. Общие данные эксперимента -----";    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_SHEAR_SIZE_H   ;    tag.Description = "Высота образца, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_SHEAR_SIZE_D   ;    tag.Description = "Диаметр образца, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_SHEAR_SIZE_S   ;    tag.Description = "Площадь образца, мм2";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_SHEAR_EXPTYPE  ;    tag.Description = "Испытание (описание типа эксперимента)";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_SHEAR_PRIBOR   ;    tag.Description = "Испытание произведено на приборe";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_SHEAR_DATE     ;    tag.Description = "Дата проведения опыта";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_SHEAR_GRUNT_STATE;  tag.Description = "Состояние грунта";
    Tags.append (tag);

    tag.Code = "";    tag.Description = "----- Одноплоскостной срез. Результаты -----";    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_SHEAR_FI           ;    tag.Description = "φ - Угол внутр. трения";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_SHEAR_C            ;    tag.Description = "C - Удельн. сцепление";
    Tags.append (tag);
/*
    tag.Code = REP_TEMPLATE_TAG_SHEAR_E            ;    tag.Description = "Модуль деформации E";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_SHEAR_E50          ;    tag.Description = "Модуль деформации E50";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_SHEAR_CU           ;    tag.Description = "Cu";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_SHEAR_SIGMA_A      ;    tag.Description = "Ϭ в заголовке 1-ой страницы отчёта";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_SHEAR_SIGMA_B      ;    tag.Description = "Ϭ в заголовке 2-ой страницы отчёта";
    Tags.append (tag);
//  tag.Code = REP_TEMPLATE_TAG_SHEAR_STRESS       ;    tag.Description = "Напряжение";
//  Tags.append (tag);
*/

    tag.Code = "";    tag.Description = "----- Одноплоскостной срез. Ед. изм. -----";    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_SHEAR_UNIT_ADH     ;    tag.Description = "единицы измерения C"     ; // "ADH_UNIT - единицы измерения C";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_SHEAR_UNIT_IFR     ;    tag.Description = "единицы измерения φ"     ; // ""IFR_UNIT - единицы измерения Fi";
    Tags.append (tag);
/*
    tag.Code = REP_TEMPLATE_TAG_SHEAR_UNIT_E_E50   ;    tag.Description = "единицы измерения E(E50)"; // ""EE50_UNIT - единицы измерения E, E50";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_SHEAR_UNIT_CU      ;    tag.Description = "единицы измерения Cu"    ; // ""CU_UNIT - единицы измерения Cu";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_SHEAR_UNIT_SIGMA_A ;    tag.Description = "единицы измерения Ϭ3 в заголовке 1-ой страницы отчёта"; // "SIGMA3A_UNIT - единицы измерения Sigma3 в заголовке 1-ой страницы отчёта";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_SHEAR_UNIT_SIGMA_B ;    tag.Description = "единицы измерения Ϭ3 в заголовке 2-ой страницы отчёта"; // "SIGMA3B_UNIT - единицы измерения Sigma3 в заголовке 2-ой страницы отчёта";
    Tags.append (tag);
*/
    tag.Code = REP_TEMPLATE_TAG_SHEAR_UNIT_PRESS   ;    tag.Description = "единицы измерения Ϭ и τ в таблице результатов отчёта"; // "PRS_UNIT - единицы измерения Sigma1, девиатора, U в таблице результатов отчёта";
    Tags.append (tag);

    tag.Code = "";    tag.Description = "----- Одноплоскостной срез. Табл. данных эксперимента -----";    Tags.append (tag);

    // теги, относящиеся к таблице данных экспериментов

    tag.Code = REP_TEMPLATE_SHEAR_EXPERIMENT_TABLE_SIGN;    tag.Description = "Признак таблицы с данными эксперимента\n"
                                                           "(устанавливать в 1-ую строку данных таблицы,\n"
                                                           "в 1-ой ячейке перед тегом данных)";

//  tag.Code = "";    tag.Description = "---------------------------";    Tags.append (tag);

    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_SHEAR_EXPERIMENT_TABLE_SIGMA   ;    tag.Description = "Верт. давление Ϭ";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_SHEAR_EXPERIMENT_TABLE_TAU     ;    tag.Description = "Боковое давление τ";
    Tags.append (tag);
/*
    tag.Code = REP_TEMPLATE_TAG_SHEAR_EXPERIMENT_TABLE_DEVIATOR;    tag.Description = "Девиатор Ϭ1-Ϭ3";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_SHEAR_EXPERIMENT_TABLE_DELTA_L ;    tag.Description = "Деформация, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_SHEAR_EXPERIMENT_TABLE_EPSYLON1;    tag.Description = "Отн. деформация ε1";
    Tags.append (tag);
//  tag.Code = REP_TEMPLATE_TAG_SHEAR_EXPERIMENT_TABLE_E       ;    tag.Description = "Модуль деформации E";
//  Tags.append (tag);
//  tag.Code = REP_TEMPLATE_TAG_SHEAR_EXPERIMENT_TABLE_V       ;    tag.Description = "Коэффициент поперечной деформации V";
//  Tags.append (tag);
*/

}

void ReportTemplateFileTags_Add_FrozenCmprs  (QVector <TReportTemplateFileTag> &Tags)
{
    TReportTemplateFileTag tag;

    tag.Code = "";    tag.Description = "----- Компр. сж. мерзл. грунтов. Общие данные эксперимента -----";    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_SIZE_H   ;    tag.Description = "Высота образца, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_SIZE_D   ;    tag.Description = "Диаметр образца, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_SIZE_S   ;    tag.Description = "Площадь образца, мм2";
    Tags.append (tag);

//  tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPTYPE  ;    tag.Description = "Испытание (описание типа эксперимента)";
//  Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_TEMPERATURE;  tag.Description = "Температура при проведении эксперимента";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_IS_THAWED  ;  tag.Description = "Тип эксперимента (с оттаиванием/без)";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_PRIBOR     ;  tag.Description = "Испытание произведено на приборe";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_DATE       ;  tag.Description = "Дата проведения опыта";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_GRUNT_STATE;  tag.Description = "Состояние грунта";
    Tags.append (tag);

    tag.Code = "";    tag.Description = "----- Компр. сж. мерзл. грунтов. Результаты -----";    Tags.append (tag);

    tag.Code = "";    tag.Description = "-----       для эксперимента без оттаивания -----";    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_INTERVAL_P      ;    tag.Description = "Выбранный интервал давления";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_INTERVAL_M_F    ;    tag.Description = "mf на выбранном интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_INTERVAL_E_F    ;    tag.Description = "Ef на выбранном интервале";
    Tags.append (tag);

    tag.Code = "";    tag.Description = "-----       для эксперимента с оттаиванием -----";    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_A_TH            ;    tag.Description = "Ath";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_M_TH            ;    tag.Description = "m (m th)";
    Tags.append (tag);

    tag.Code = "";    tag.Description = "----- Компр. сж. мерзл. грунтов. Ед. изм. -----";    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_P          ;    tag.Description = "единицы измерения P"      ;
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_EPSYLON    ;    tag.Description = "единицы измерения ε";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_DELTA_H    ;    tag.Description = "единицы измерения ΔH";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_E_F        ;    tag.Description = "единицы измерения Ef";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_M_F        ;    tag.Description = "единицы измерения mf";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_A_TH       ;    tag.Description = "единицы измерения Ath";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_M_TH       ;    tag.Description = "единицы измерения mth";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_H          ;    tag.Description = "единицы измерения высоты образца";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_PORIST     ;    tag.Description = "единицы измерения коэф. порист.";
    Tags.append (tag);

    tag.Code = "";    tag.Description = "----- Компр. сж. мерзл. грунтов. Табл. данных эксперимента -----";    Tags.append (tag);

    tag.Code = "";    tag.Description = "-----       для эксперимента без оттаивания -----";    Tags.append (tag);

    tag.Code = REP_TEMPLATE_FROZENCMPRS_TABLE_1_SIGN;    tag.Description = "Признак таблицы с данными интервалов P\n"
                                                           "(устанавливать в 1-ую строку данных таблицы,\n"
                                                           "в 1-ой ячейке перед тегом данных)";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_P               ;    tag.Description = "Начальное давление P на интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_P_INTERVAL      ;    tag.Description = "Интервал давления P";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_DELTA_H         ;    tag.Description = "Начальная абс. деформация на интервалe";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_DELTA_H_INTERVAL;    tag.Description = "Абс. деформация на интервалe";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_H               ;    tag.Description = "Начальная высота образца на интервалe";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_H_INTERVAL      ;    tag.Description = "Высота образца на интервалe";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_EPSYLON_F       ;    tag.Description = "Отн. деформация на интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_M_F             ;    tag.Description = "Коэффициент mf на интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_E_F             ;    tag.Description = "Модуль Ef на интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_PORIST          ;    tag.Description = "Коэффициент пористости";
    Tags.append (tag);

    tag.Code = "";    tag.Description = "-----       для эксперимента с оттаиванием -----";    Tags.append (tag);

    tag.Code = REP_TEMPLATE_FROZENCMPRS_TABLE_2_SIGN;    tag.Description = "Признак таблицы с данными эксперимента\n"
                                                           "(устанавливать в 1-ую строку данных таблицы,\n"
                                                           "в 1-ой ячейке перед тегом данных)";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_P               ;    tag.Description = "Давление P";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_DELTA_H         ;    tag.Description = "Абс. деформация";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_H               ;    tag.Description = "Высота образца";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_EPSYLON_TH      ;    tag.Description = "Отн. стаб. деформация";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_PORIST          ;    tag.Description = "Коэффициент пористости";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_FROZEN_THAWED   ;    tag.Description = "Признак \"мерзлый/талый\"";
    Tags.append (tag);

}


void ReportTemplateFileTags_Add_Slump  (QVector <TReportTemplateFileTag> &Tags)
{
    TReportTemplateFileTag tag;

    tag.Code = "";    tag.Description = "----- Эксперименты опр. св-в просадочности. Общие данные эксперимента -----";    Tags.append (tag);
/*
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_SIZE_H   ;    tag.Description = "Высота образца, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_SIZE_D   ;    tag.Description = "Диаметр образца, мм";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_SIZE_S   ;    tag.Description = "Площадь образца, мм2";
    Tags.append (tag);

//  tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPTYPE  ;    tag.Description = "Испытание (описание типа эксперимента)";
//  Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_TEMPERATURE;  tag.Description = "Температура при проведении эксперимента";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_IS_THAWED  ;  tag.Description = "Тип эксперимента (с оттаиванием/без)";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_PRIBOR     ;  tag.Description = "Испытание произведено на приборe";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_DATE       ;  tag.Description = "Дата проведения опыта";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_GRUNT_STATE;  tag.Description = "Состояние грунта";
    Tags.append (tag);
*/
    tag.Code = "";    tag.Description = "----- Эксперименты опр. св-в просадочности. Результаты -----";    Tags.append (tag);

    tag.Code = "";    tag.Description = "-----       для эксперимента по методу одной кривой -----";    Tags.append (tag);
/*
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_INTERVAL_P      ;    tag.Description = "Выбранный интервал давления";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_INTERVAL_M_F    ;    tag.Description = "mf на выбранном интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_INTERVAL_E_F    ;    tag.Description = "Ef на выбранном интервале";
    Tags.append (tag);
*/
    tag.Code = "";    tag.Description = "-----       для эксперимента по методу двух кривых -----";    Tags.append (tag);
/*
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_A_TH            ;    tag.Description = "Ath";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_M_TH            ;    tag.Description = "m (m th)";
    Tags.append (tag);
*/
    tag.Code = "";    tag.Description = "----- Эксперименты опр. св-в просадочности. Ед. изм. -----";    Tags.append (tag);
/*
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_P          ;    tag.Description = "единицы измерения P"      ;
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_EPSYLON    ;    tag.Description = "единицы измерения ε";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_DELTA_H    ;    tag.Description = "единицы измерения ΔH";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_E_F        ;    tag.Description = "единицы измерения Ef";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_M_F        ;    tag.Description = "единицы измерения mf";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_A_TH       ;    tag.Description = "единицы измерения Ath";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_M_TH       ;    tag.Description = "единицы измерения mth";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_H          ;    tag.Description = "единицы измерения высоты образца";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_PORIST     ;    tag.Description = "единицы измерения коэф. порист.";
    Tags.append (tag);
*/
    tag.Code = "";    tag.Description = "----- Эксперименты опр. св-в просадочности. Табл. данных эксперимента -----";    Tags.append (tag);

    tag.Code = "";    tag.Description = "-----       для эксперимента по методу одной кривой -----";    Tags.append (tag);
/*
    tag.Code = REP_TEMPLATE_FROZENCMPRS_TABLE_1_SIGN;    tag.Description = "Признак таблицы с данными интервалов P\n"
                                                           "(устанавливать в 1-ую строку данных таблицы,\n"
                                                           "в 1-ой ячейке перед тегом данных)";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_P               ;    tag.Description = "Начальное давление P на интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_P_INTERVAL      ;    tag.Description = "Интервал давления P";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_DELTA_H         ;    tag.Description = "Начальная абс. деформация на интервалe";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_DELTA_H_INTERVAL;    tag.Description = "Абс. деформация на интервалe";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_H               ;    tag.Description = "Начальная высота образца на интервалe";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_H_INTERVAL      ;    tag.Description = "Высота образца на интервалe";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_EPSYLON_F       ;    tag.Description = "Отн. деформация на интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_M_F             ;    tag.Description = "Коэффициент mf на интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_E_F             ;    tag.Description = "Модуль Ef на интервале";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_PORIST          ;    tag.Description = "Коэффициент пористости";
    Tags.append (tag);
*/
    tag.Code = "";    tag.Description = "-----       для эксперимента по методу двух кривых -----";    Tags.append (tag);
/*
    tag.Code = REP_TEMPLATE_FROZENCMPRS_TABLE_2_SIGN;    tag.Description = "Признак таблицы с данными эксперимента\n"
                                                           "(устанавливать в 1-ую строку данных таблицы,\n"
                                                           "в 1-ой ячейке перед тегом данных)";
    Tags.append (tag);

    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_P               ;    tag.Description = "Давление P";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_DELTA_H         ;    tag.Description = "Абс. деформация";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_H               ;    tag.Description = "Высота образца";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_EPSYLON_TH      ;    tag.Description = "Отн. стаб. деформация";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_PORIST          ;    tag.Description = "Коэффициент пористости";
    Tags.append (tag);
    tag.Code = REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_FROZEN_THAWED   ;    tag.Description = "Признак \"мерзлый/талый\"";
    Tags.append (tag);
*/
}


