/**
  ******************************************************************
  * @file    experiment_datatype_SLUMP.cpp
  * @author  Kamenika-Lab
  * @version 0.2
  * @date    first commit: 27.01.2022
  * @date    last update : 18.02.2022
  * @brief   K-Lab.Pro
  * @details source-file for internal types definition of the
  *          slump experiment
  ******************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2017-2021 ProgressGeo</center></h2>
  * All rights reserved
  *
  ******************************************************************
  */

#include "experiment_type_data_SLUMP.h"
#include "experiment_data.h"
#include "experiment_type_names.h"

//using namespace spcExpType_SLUMP;

bool spcExpType_SLUMP::operator== (const spcExpType_SLUMP::TExperimentOnePointData arg1, const spcExpType_SLUMP::TExperimentOnePointData arg2)
{
    if (arg1.StepNo != arg2.StepNo) return false;

    if (arg1.Time_min     != arg2.Time_min    ) return false;
    if (arg1.dH_mm        != arg2.dH_mm       ) return false;
    if (arg1.epsylon_d_ed != arg2.epsylon_d_ed) return false;
    if (arg1.r_mm         != arg2.r_mm        ) return false;
    if (arg1.P_kPa        != arg2.P_kPa       ) return false;
    if (arg1.e_d_ed       != arg2.e_d_ed      ) return false;

    return true;
}
bool spcExpType_SLUMP::operator!= (const spcExpType_SLUMP::TExperimentOnePointData arg1, const spcExpType_SLUMP::TExperimentOnePointData arg2)
{
    return !(arg1 == arg2);
}


bool spcExpType_SLUMP::operator== (const spcExpType_SLUMP::TOneIntervalData arg1, const spcExpType_SLUMP::TOneIntervalData arg2)
{
    if (arg1.Begin  != arg2.Begin ) return false;
    if (arg1.End    != arg2.End   ) return false;
    if (arg1.StepNo != arg2.StepNo) return false;

    if (arg1.StateText != arg2.StateText) return false;

    if (arg1.Eoed_kPa != arg2.Eoed_kPa) return false;
    if (arg1.Ek_kPa   != arg2.Ek_kPa  ) return false;
    if (arg1.m0_d_ed  != arg2.m0_d_ed ) return false;

    return true;
}
bool spcExpType_SLUMP::operator!= (const spcExpType_SLUMP::TOneIntervalData arg1, const spcExpType_SLUMP::TOneIntervalData arg2)
{
    return !(arg1 == arg2);
}

bool spcExpType_SLUMP::operator== (const spcExpType_SLUMP::TExperimentDataUsedInProcess arg1, const spcExpType_SLUMP::TExperimentDataUsedInProcess arg2)
{
    if (arg1.Obrazec.ID  != arg2.Obrazec.ID ) return false;
    if (arg1.DataForProc != arg2.DataForProc) return false;
    if (arg1.TrendColor  != arg2.TrendColor ) return false;
    if (arg1.RoleApplied != arg2.RoleApplied) return false;

    return true;
}
bool spcExpType_SLUMP::operator!= (const spcExpType_SLUMP::TExperimentDataUsedInProcess arg1, const spcExpType_SLUMP::TExperimentDataUsedInProcess arg2)
{
    return !(arg1 == arg2);
}

bool spcExpType_SLUMP::operator== (const spcExpType_SLUMP::TProcessData_Slump arg1, const spcExpType_SLUMP::TProcessData_Slump arg2)
{
    if (arg1.ID != arg2.ID) return false;

    if (arg1.Scheme != arg2.Scheme) return false;

    if (!TVoidValueWork::IsEqual (arg1.EpsylonSl_d_ed       , arg2.EpsylonSl_d_ed       )) return false;
    if (!TVoidValueWork::IsEqual (arg1.Psl_kPa              , arg2.Psl_kPa              )) return false;
    if (!TVoidValueWork::IsEqual (arg1.EpsylonSW_d_ed       , arg2.EpsylonSW_d_ed       )) return false;
    if (!TVoidValueWork::IsEqual (arg1.Wsl_d_ed             , arg2.Wsl_d_ed             )) return false;
    if (!TVoidValueWork::IsEqual (arg1.SoakAtEnd_H0_mm      , arg2.SoakAtEnd_H0_mm      )) return false;
    if (!TVoidValueWork::IsEqual (arg1.SoakAtEnd_deltaHsl_mm, arg2.SoakAtEnd_deltaHsl_mm)) return false;
    if (!TVoidValueWork::IsEqual (arg1.Pset_kPa             , arg2.Pset_kPa             )) return false;

    if (arg1.UsedExperiments != arg2.UsedExperiments) return false;

    return true;
}
bool spcExpType_SLUMP::operator!= (const spcExpType_SLUMP::TProcessData_Slump arg1, const spcExpType_SLUMP::TProcessData_Slump arg2)
{
    return !(arg1 == arg2);
}

/// \brief Сохранение данных по образцу в структуру, используемую
///        при работе с базой данных TDBTableRecordObrazec
void spcExpType_SLUMP::TObrazecAndExperimentData::SaveObrazecDataToDBStruct (TDBTableRecordObrazec *outPObr)
{
    outPObr->ID           = ID            ; // ID - внутренний уникальный идентификатор образца =
                                            // ID-образца
    outPObr->BEGIN_SIZE_H = hN_mm / 1000.0; // размер образца (высота ) в метрах до проведения эксперимента =
                                            // начальная высота образца (в мм) / 1000
    outPObr->DESCRIPTION  = ObrazecName   ; // пояснение =
                                            // Обозначение образца

    outPObr->RO_S = RoS_g_cm3; // Плотность частиц грунта, г/см3 =
                               // Плотность (в г/см3)
    outPObr->RO   = Ro_g_cm3 ; // Плотность грунта, г/см3 =
                               // Плотность (в г/см3)
    outPObr->RO_D = RoD_g_cm3; // Плотность сухого грунта, г/см3 =
                               // Плотность (в г/см3)

    outPObr->PORIST_E = e0_d_ed; // Коэф. пористости =
                                 // Коэффициент пористости начальный (в долях единицы)

    outPObr->PLAST_IP = Ip_perc; // число пластичности Ip =
                                 // Число пластичности (в процентах)
    outPObr->PLAST_IL = IL_d_ed; // показатель текучести IL =
                                 // Показатель текучести (в долях единицы)

/*
   !!!ATT!!! здесь собраны параметры обеих структур,
             для которых пока не подобраны соответствия.
             Однако, пока (27.12.2021) это не имеет
             значения, так как эти данные не участвуют в
             в расчётах, а для показа в отчётах используются
             аналогичные параметры монолита

    !!!ATT!!! В целом пока не вполне проработан набор
              полей в обеих структурах.

    -- тут неясно, какая влажность куда относится
    outPObr->WLAZHN_W; ///< Влажность, %
    outPObr->WLAZHN_G; ///< Степень влажности
    double We_perc;    ///< Влажность (в процентах)
    double Wp_perc;    ///< Влажность (в процентах)
    double WL_perc;    ///< Влажность (в процентах)

    -- тут пока невыяснен смысл параметра Пористость (%)
    outPObr->PORIST_N; // Пористость (%)

    -- тут тоже пока неясно, куда это записывать
        double Sr_d_ed;    ///< Степень влажности (в долях единицы)

    -- с этими параметрами тоже пока нет ясности
    outPObr->PLAST_GR_TEK; // пределы пластичности (%): граница текучести
    outPObr->PLAST_GR_RAS; // пределы пластичности (%): граница раскатывания
    double    NATURAL_PRESSURE; ///< Давление от собственного веса грунта (бытовое давление) (кПа)

        double h0_mm;      ///< высота образца с природной влажностью (в мм)
        double dHe_mm;     ///< сжатие образца с природной влажностью при природном давлении (в мм)
        double Pset_kPa;   ///< заданное давление рЗ (kPa)
        double dHsl_mm;    ///< дополнительное сжатие (просадка) грунта в результате замачивания (в мм)
        double Hapos_mm;   ///< высота образца грунта с природной влажностью при заданном давлении (в мм)
        double HsatP_mm;   ///< высота образца грунта после дополнительного сжатия (просадки) в результате замачивания (в мм)
        double beta;       ///< величина коэффициента Beta, учитывающего отсутствие поперечного расширения грунта в компрессионном приборе
*/

    return;
}

/// \brief Считывание данных по образцу из структуры, используемой
///        при работе с базой данных TDBTableRecordObrazec
void spcExpType_SLUMP::TObrazecAndExperimentData::ReadObrazecDataFromDBStruct (TDBTableRecordObrazec *inPObr)
{
    // первоначальная очистка джанных структуры образца с экспериментом по просадочности
    Init ();

    // перенос совпадающих по смыслу данных из входной структуры
    // в структуру образца с экспериментом по просадочности

    ID             = inPObr->ID          ; // ID - внутренний уникальный идентификатор образца ->
                                            // ID-образца
    hN_mm = inPObr->BEGIN_SIZE_H * 1000.0; // размер образца (высота ) в метрах до проведения эксперимента * 1000 ->
                                            // начальная высота образца (в мм) / 1000
    ObrazecName    = inPObr->DESCRIPTION ; // пояснение ->
                                            // Обозначение образца

    RoS_g_cm3 = inPObr->RO_S; // Плотность частиц грунта, г/см3 ->
                               // Плотность (в г/см3)
    Ro_g_cm3  = inPObr->RO  ; // Плотность грунта, г/см3 ->
                               // Плотность (в г/см3)
    RoD_g_cm3 = inPObr->RO_D; // Плотность сухого грунта, г/см3 ->
                               // Плотность (в г/см3)

    e0_d_ed = inPObr->PORIST_E; // Коэф. пористости ->
                                 // Коэффициент пористости начальный (в долях единицы)

    Ip_perc = inPObr->PLAST_IP; // число пластичности Ip ->
                                 // Число пластичности (в процентах)
    IL_d_ed = inPObr->PLAST_IL; // показатель текучести IL ->
                                 // Показатель текучести (в долях единицы)

/*
   !!!ATT!!! здесь собраны параметры обеих структур,
             для которых пока не подобраны соответствия.
             Однако, пока (27.12.2021) это не имеет
             значения, так как эти данные не участвуют в
             в расчётах, а для показа в отчётах используются
             аналогичные параметры монолита

    !!!ATT!!! В целом пока не вполне проработан набор
              полей в обеих структурах.

    -- тут неясно, какая влажность куда относится
    outPObr->WLAZHN_W; ///< Влажность, %
    outPObr->WLAZHN_G; ///< Степень влажности
    double We_perc;    ///< Влажность (в процентах)
    double Wp_perc;    ///< Влажность (в процентах)
    double WL_perc;    ///< Влажность (в процентах)

    -- тут пока невыяснен смысл параметра Пористость (%)
    outPObr->PORIST_N; // Пористость (%)

    -- тут тоже пока неясно, куда это записывать
        double Sr_d_ed;    ///< Степень влажности (в долях единицы)

    -- с этими параметрами тоже пока нет ясности
    outPObr->PLAST_GR_TEK; // пределы пластичности (%): граница текучести
    outPObr->PLAST_GR_RAS; // пределы пластичности (%): граница раскатывания
    double    NATURAL_PRESSURE; ///< Давление от собственного веса грунта (бытовое давление) (кПа)

        double h0_mm;      ///< высота образца с природной влажностью (в мм)
        double dHe_mm;     ///< сжатие образца с природной влажностью при природном давлении (в мм)
        double Pset_kPa;   ///< заданное давление рЗ (kPa)
        double dHsl_mm;    ///< дополнительное сжатие (просадка) грунта в результате замачивания (в мм)
        double Hapos_mm;   ///< высота образца грунта с природной влажностью при заданном давлении (в мм)
        double HsatP_mm;   ///< высота образца грунта после дополнительного сжатия (просадки) в результате замачивания (в мм)
        double beta;       ///< величина коэффициента Beta, учитывающего отсутствие поперечного расширения грунта в компрессионном приборе
*/
    return;
}

/// \brief Сохранение данных эксперимента определения просадочности образца
///        в структуру, используемую при работе с базой данных TDBTableExperimentMetaData_Universal
void spcExpType_SLUMP::TObrazecAndExperimentData::SaveExperimentDataToDBStruct (TDBTableExperimentMetaData_Universal *outPExpMetaData)
{
    // запись обобщённых параметров

    // ID должен уже присутствовать в выходной структуре,
    // многие другие обобщённые параметры тоже не хрангятся
    // в структуре spcExpType_SLUMP::TObrazecAndExperimentData,
    // считается, что они должны уже быть в выхзодной структуре.
    // При вызове данной функции их значение не изменится
/*
    int       ID             ; ///< ID - внутренний уникальный идентификатор описателя эксперимента

    TDBTableRecordObrazec OBRAZEC_DATA; ///< Данные образца, над которым произведён эксперимент

    QDateTime DATE           ; ///< дата проведения данного эксперимента
    QString   GRUNT_STATE    ; ///< состояние грунта
    QString   EQUIPMENT      ; ///< оборудование, на котором проводился эксперимент
    QString   DESCRIPTION    ; ///< пояснение

    int       DATASOURCE_TYPE; ///< тип источника данных (код типа)

    QString   DATASOURCE_SETTINGS01;
    QString   DATASOURCE_SETTINGS02;
    QString   DATASOURCE_SETTINGS03;
    QString   DATASOURCE_SETTINGS04;
    QString   DATASOURCE_SETTINGS05;
*/
    // запись значений типа double

    outPExpMetaData->PropertiesDouble.SetVal (EXPERIMENT_PARAM_SLUMP_h0_mm   , h0_mm   );    // высота образца с природной влажностью (в мм)
    outPExpMetaData->PropertiesDouble.SetVal (EXPERIMENT_PARAM_SLUMP_hN_mm   , hN_mm   );    // начальная высота образца (в мм)
    outPExpMetaData->PropertiesDouble.SetVal (EXPERIMENT_PARAM_SLUMP_dHe_mm  , dHe_mm  );    // сжатие образца с природной влажностью при природном давлении (в мм)
    outPExpMetaData->PropertiesDouble.SetVal (EXPERIMENT_PARAM_SLUMP_Pset_kPa, Pset_kPa);    // заданное давление рЗ (kPa)
    outPExpMetaData->PropertiesDouble.SetVal (EXPERIMENT_PARAM_SLUMP_dHsl_mm , dHsl_mm );    // дополнительное сжатие (просадка) грунта в результате замачивания (в мм)
    outPExpMetaData->PropertiesDouble.SetVal (EXPERIMENT_PARAM_SLUMP_Hapos_mm, Hapos_mm);    // высота образца грунта с природной влажностью при заданном давлении (в мм)
    outPExpMetaData->PropertiesDouble.SetVal (EXPERIMENT_PARAM_SLUMP_HsatP_mm, HsatP_mm);    // высота образца грунта после дополнительного сжатия (просадки) в результате замачивания (в мм)
    outPExpMetaData->PropertiesDouble.SetVal (EXPERIMENT_PARAM_SLUMP_beta    , beta    );    // величина коэффициента Beta, учитывающего отсутствие поперечного расширения грунта в компрессионном приборе

}

/// \brief Считывание данных эксперимента определения просадочности образца
///        из структуры, используемой при работе с базой данных TDBTableExperimentMetaData_Universal
bool spcExpType_SLUMP::TObrazecAndExperimentData::ReadExperimentDataFromDBStruct (TDBTableExperimentMetaData_Universal *inPExpMetaData, QString inFileArchieveDirPath)
{
    // запись обобщённых параметров
/*
    int       ID             ; ///< ID - внутренний уникальный идентификатор описателя эксперимента

    TDBTableRecordObrazec OBRAZEC_DATA; ///< Данные образца, над которым произведён эксперимент

    QDateTime DATE           ; ///< дата проведения данного эксперимента
    QString   GRUNT_STATE    ; ///< состояние грунта
    QString   EQUIPMENT      ; ///< оборудование, на котором проводился эксперимент
    QString   DESCRIPTION    ; ///< пояснение

    int       DATASOURCE_TYPE; ///< тип источника данных (код типа)

    QString   DATASOURCE_SETTINGS01;
    QString   DATASOURCE_SETTINGS02;
    QString   DATASOURCE_SETTINGS03;
    QString   DATASOURCE_SETTINGS04;
    QString   DATASOURCE_SETTINGS05;
*/
    // запись значений типа double

    h0_mm    = inPExpMetaData->PropertiesDouble.GetVal (EXPERIMENT_PARAM_SLUMP_h0_mm   );    // высота образца с природной влажностью (в мм)
//  hN_mm    = inPExpMetaData->PropertiesDouble.GetVal (EXPERIMENT_PARAM_SLUMP_hN_mm   );    // начальная высота образца (в мм)
    dHe_mm   = inPExpMetaData->PropertiesDouble.GetVal (EXPERIMENT_PARAM_SLUMP_dHe_mm  );    // сжатие образца с природной влажностью при природном давлении (в мм)
    Pset_kPa = inPExpMetaData->PropertiesDouble.GetVal (EXPERIMENT_PARAM_SLUMP_Pset_kPa);    // заданное давление рЗ (kPa)
    dHsl_mm  = inPExpMetaData->PropertiesDouble.GetVal (EXPERIMENT_PARAM_SLUMP_dHsl_mm );    // дополнительное сжатие (просадка) грунта в результате замачивания (в мм)
    Hapos_mm = inPExpMetaData->PropertiesDouble.GetVal (EXPERIMENT_PARAM_SLUMP_Hapos_mm);    // высота образца грунта с природной влажностью при заданном давлении (в мм)
    HsatP_mm = inPExpMetaData->PropertiesDouble.GetVal (EXPERIMENT_PARAM_SLUMP_HsatP_mm);    // высота образца грунта после дополнительного сжатия (просадки) в результате замачивания (в мм)
    beta     = inPExpMetaData->PropertiesDouble.GetVal (EXPERIMENT_PARAM_SLUMP_beta    );    // величина коэффициента Beta, учитывающего отсутствие поперечного расширения грунта в компрессионном приборе

    // параметр "начальная высота образца" может быть уже задан через общие параметры образца (CDATA)
    bool hN_mm_already_exist = TVoidValueWork::HasValue (hN_mm) && (hN_mm >= 0.1); // высота уже задана и она ненулевая
    if (!hN_mm_already_exist) hN_mm = inPExpMetaData->PropertiesDouble.GetVal ("hN_mm"   );    // начальная высота образца (в мм)

    // считывание точек данных эксперимента

    ExperimentData.clear ();

    QString filename_in_db = inPExpMetaData->CDATA.DATASOURCE_SETTINGS01;
    TExperimentData_Universal exp_data;
    exp_data.SetFileArchieveDirName (inFileArchieveDirPath);
    exp_data.ReadFromArchiveFile (filename_in_db); // чтение из файлового архива
    if (exp_data.IsError())
    {
//      QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", p_exp_data->GetErrorString());
        return false;
    }
    QVector <DataPoint_Universal> *p_data = exp_data.GetData ();

    // проход по всем точкам эксперимента и внесение в данные для обработки
    for (int i=0; i<p_data->count(); i++)
    {
        TExperimentOnePointData data_point;

        data_point.StepNo       = p_data->at(i).StepNo;
        data_point.Time_min     = p_data->at(i).TimeSec / 60.0;
        data_point.dH_mm        = p_data->at(i).VerticalDeformation_mm;
        data_point.epsylon_d_ed = p_data->at(i).Epsylon1;
        data_point.r_mm         = p_data->at(i).TarDeformation_mm;
        data_point.P_kPa        = p_data->at(i).VerticalPress_kPa;
//      data_point.e_d_ed       = p_data->at(i).VerticalPress_kPa;

        ExperimentData.append (data_point);
    }

    return true;
}

/// \brief Сохранение данных по расчёту (обработке) в структуру, используемую
///        при работе с базой данных TDBTableProcess_Universal
void spcExpType_SLUMP::TProcessData_Slump::SaveToDBStruct (TDBTableProcess_Universal *outPProcData)
{
//  outPProcData->ClearData ();    !!!ATT!!! пока решено не очищать данные перед записью,
//                                           чтобы можно было передать в функцию частично
//                                           заполненную TDBTableProcess_Universal структуру
//                                           и в результате получить изменённые значения лишь
//                                           тех полей, которые есть структуре TProcessData_Slump

    // запись ID - идентификатора для базы данных
    // не производится, он уже должен быть в универсальной структуре
    // и не должен меняться функциями, работающими со структурой TProcessData_Slump

    // запись числовых данных
    outPProcData->PropertiesDouble.SetValWithVoidCheck (PROCESS_VALUES_SLUMP_EpsylonSl_d_ed, this->EpsylonSl_d_ed       );
    outPProcData->PropertiesDouble.SetValWithVoidCheck (PROCESS_VALUES_SLUMP_Psl_kPa       , this->Psl_kPa              );
    outPProcData->PropertiesDouble.SetValWithVoidCheck (PROCESS_VALUES_SLUMP_EpsylonSW_d_ed, this->EpsylonSW_d_ed       );
    outPProcData->PropertiesDouble.SetValWithVoidCheck (PROCESS_VALUES_SLUMP_Wsl_d_ed      , this->Wsl_d_ed             );
    outPProcData->PropertiesDouble.SetValWithVoidCheck (PROCESS_VALUES_SLUMP_H0_mm         , this->SoakAtEnd_H0_mm      );
    outPProcData->PropertiesDouble.SetValWithVoidCheck (PROCESS_VALUES_SLUMP_deltaHsl_mm   , this->SoakAtEnd_deltaHsl_mm);
    outPProcData->PropertiesDouble.SetValWithVoidCheck (PROCESS_VALUES_SLUMP_Pset_kPa      , this->Pset_kPa             );

    outPProcData->PropertiesInt.SetVal (PROCESS_VALUES_SLUMP_Scheme, (int)this->Scheme);

// !!!ATT!!! пока (29.12.2021, утро) не решено, следует ли хранить в БД
//           какие-то массивы данных, даже если это результат расчёта
//           а уж тем более, если это график исходных данных, используемых
//           в расчёте
//  EpsylonSl_P ???
//  На 18.02.2022 временно решено не сохранять эти данные в БД, а рассчитывать
//  заново каждый раз когда открывается обработка

    // запись списка используемых образцов
    // первоначально список используемых образцов в результирующей структуре очищается
    outPProcData->USED_EXP.clear ();
    // далее производится проход по всем используемым образцам в структуре TProcessData_Slump
    // занесение их данных в результирующую структуру
    for (int i=0; i<this->UsedExperiments.count(); i++)
    {
        TExperimentInProcessUsingDescription used_exp_universal;

        used_exp_universal.ExpID      = UsedExperiments.at(i).Obrazec.ID;
        used_exp_universal.TrendColor = UsedExperiments.at(i).TrendColor;

        QString role_string = "";
        role_string = UsedExperiments.at(i).RoleAppliedToString ();
        used_exp_universal.PartName = role_string;

        outPProcData->USED_EXP.append (used_exp_universal);
    }

}
/// \brief Считывание данных по расчёту (обработке) из структуры, используемой
///        при работе с базой данных TDBTableProcess_Universal
void spcExpType_SLUMP::TProcessData_Slump::ReadFromDBStruct (TDBTableProcess_Universal *inPProcData)
{
    // считывание идентификатора
    this->ID = inPProcData->PropertiesInt.GetVal ("ID");

    // считывание числовых данных
    this->EpsylonSl_d_ed        = inPProcData->PropertiesDouble.GetVal (PROCESS_VALUES_SLUMP_EpsylonSl_d_ed);
    this->Psl_kPa               = inPProcData->PropertiesDouble.GetVal (PROCESS_VALUES_SLUMP_Psl_kPa       );
    this->EpsylonSW_d_ed        = inPProcData->PropertiesDouble.GetVal (PROCESS_VALUES_SLUMP_EpsylonSW_d_ed);
    this->Wsl_d_ed              = inPProcData->PropertiesDouble.GetVal (PROCESS_VALUES_SLUMP_Wsl_d_ed      );
    this->SoakAtEnd_H0_mm       = inPProcData->PropertiesDouble.GetVal (PROCESS_VALUES_SLUMP_H0_mm         );
    this->SoakAtEnd_deltaHsl_mm = inPProcData->PropertiesDouble.GetVal (PROCESS_VALUES_SLUMP_deltaHsl_mm   );
    this->Pset_kPa              = inPProcData->PropertiesDouble.GetVal (PROCESS_VALUES_SLUMP_Pset_kPa      );

    this->Scheme = (spcExpType_SLUMP::TScheme)inPProcData->PropertiesInt.GetVal (PROCESS_VALUES_SLUMP_Scheme);

// !!!ATT!!! пока (29.12.2021, утро) не решено, следует ли хранить в БД
//           какие-то массивы данных, даже если это результат расчёта
//           а уж тем более, если это график исходных данных, используемых
//           в расчёте
//  EpsylonSl_P ???
//  На 18.02.2022 временно решено не сохранять эти данные в БД, а рассчитывать
//  заново каждый раз когда открывается обработка

    // считывание списка используемых образцов
    // первоначально список используемых образцов в результирующей структуре очищается
    UsedExperiments.clear ();
    // далее производится проход по всем используемым образцам в структуре TProcessData_Slump
    // занесение их данных в результирующую структуру
    for (int i=0; i<inPProcData->USED_EXP.count(); i++)
    {
        TExperimentInProcessUsingDescription used_exp_universal = inPProcData->USED_EXP.at(i);
        TExperimentDataUsedInProcess used_exp;

        used_exp.Obrazec.ID = used_exp_universal.ExpID     ;
        used_exp.TrendColor = used_exp_universal.TrendColor;

        QString role_string = used_exp_universal.PartName;
        used_exp.RoleAppliedFromString (role_string);

        UsedExperiments.append (used_exp);
    }

}

/// \brief Проверка, данная обработка может считаться выполненной
bool spcExpType_SLUMP::TProcessData_Slump::IsProcessed ()
{
    // если схема обработки эксперимента не выбрана, то считаем, что обработки нет
    if ((Scheme == scheme_UNKNOWN) || (Scheme == scheme_NONE) || (Scheme == scheme_Stub)) return false;

    // если число использованных в обработке экспериментов нулевое - обработки нет
    if (UsedExperiments.count() <= 0) return false;

    // если не рассчитаны значения ни EpsylonSL, ни Psl, ни Wsl, то считаем, что обработки нет
    if ((!TVoidValueWork::HasValue (EpsylonSl_d_ed)) && (!TVoidValueWork::HasValue (Psl_kPa)) && (!TVoidValueWork::HasValue (Wsl_d_ed)))
    {
        return false;
    }

    return true ;
}

