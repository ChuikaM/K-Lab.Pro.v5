/**
  ******************************************************************
  * @file    basestruct.h
  * @author  ProgressGeo
  * @version 0.2
  * @date    first commit: 02.02.2022
  * @date    last update : 02.02.2022
  * @brief   LigaProc
  * @details main data types definitions for interface and internal
  *          use
  ******************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2017-2022 ProgressGeo</center></h2>
  * All rights reserved
  *
  ******************************************************************
  */

#ifndef BASESTRUCT_H
#define BASESTRUCT_H

#include <QObject>
#include <QString>
#include <QDateTime>

/*------------------------------------------------------------------*/
/**         @class TBaseRecordObject
 * @brief тип, содержащий базовые данные объекта (заказчика)
<!----------------------------------------------------------------->*/
class TBaseRecordObject
{
  public:

    int       ID;
    QString   NAME;
    QString   DESCRIPTION;


    TBaseRecordObject ()
    {
        ID          = -1;
        NAME        = "";
        DESCRIPTION = "";
    }
    virtual ~TBaseRecordObject () {}

}
//TBaseRecordObject;
;

/*------------------------------------------------------------------*/
/**         @class TBaseRecordSkvazhina
 * @brief тип, содержащий базовые данные скважины (выработки)
<!----------------------------------------------------------------->*/
class TBaseRecordBorehole
{
  public:

    int       ID;
    QString   NAME;
    QString   DESCRIPTION;

    TBaseRecordObject OBJECT_DATA; ///< Данные объекта, к которому относится эта скважина


    TBaseRecordBorehole ()
    {
        ID          = -1;
        NAME        = "";
        DESCRIPTION = "";
    }
    virtual ~TBaseRecordBorehole () {}

}
//TBaseRecordBorehole;
;

/*------------------------------------------------------------------*/
/**         @class TBaseRecordProba
 * @brief тип, содержащий базовые данные монолита (пробы)
<!----------------------------------------------------------------->*/
class TBaseRecordMonolith
{
  public:

    int       ID; ///< ID - внутренний уникальный идентификатор пробы

    QString   PROBA_NAME; ///< Лаб. № пробы
    QString   SHURF_NAME; ///< № скв. (шурфа) !!!ATT!!! должно быть то же, что и SKVAZHINA_NAME
    double    DEEP      ; ///< Глубина отбора образца, м
    QString   GRUNT_NAME; ///< Наименование грунта
    int       GRUNT_TYPE; ///< Номер типа грунта

    double    NATURAL_PRESSURE; ///< Давление от собственного веса грунта (бытовое давление) (кПа)

    double    GRAN_P10     ; ///< Гранулометрический состав (в %): > 10 мм
    double    GRAN_10_5    ; ///< Гранулометрический состав (в %): 10 - 5 мм
    double    GRAN_5_2     ; ///< Гранулометрический состав (в %): 5 - 2 мм
    double    GRAN_2_1     ; ///< Гранулометрический состав (в %): 2 - 1 мм
    double    GRAN_1_05    ; ///< Гранулометрический состав (в %): 1 - 0,5 мм
    double    GRAN_05_025  ; ///< Гранулометрический состав (в %): 0,5 - 0,25 мм
    double    GRAN_025_01  ; ///< Гранулометрический состав (в %): 0,25 - 0,10 мм
    double    GRAN_01_005  ; ///< Гранулометрический состав (в %): 0,10 - 0,05 мм
    double    GRAN_005_001 ; ///< Гранулометрический состав (в %): 0,05 - 0,01 мм
    double    GRAN_001_0005; ///< Гранулометрический состав (в %): 0,01-0,005 мм
    double    GRAN_m0005   ; ///< Гранулометрический состав (в %): < 0,005 мм

    double    RO_S; ///< Плотность частиц грунта, г/см3
    double    RO  ; ///< Плотность грунта, г/см3
    double    RO_D; ///< Плотность сухого грунта, г/см3

    double    PORIST_N; ///< Пористость (%)
    double    PORIST_E; ///< Коэф. пористости
    double    WLAZHN_W; ///< Влажность, %
    double    WLAZHN_G; ///< Степень влажности

    double    PLAST_GR_TEK; ///< пределы пластичности (%): граница текучести
    double    PLAST_GR_RAS; ///< пределы пластичности (%): граница раскатывания
    double    PLAST_IP    ; ///< число пластичности Ip
    double    PLAST_IL    ; ///< показатель текучести IL

    double    ORG_CONT    ; ///< содержание органического вещества
    double    STRAT_IDX   ; ///< стратиграфический индекс
    double    IGE_NO      ; ///< номер ИГЭ
    double    GRWATER_DEEP; ///< глубина грунтовых вод
    double    BUILD_PRESS ; ///< давление от здания
    double    COTL_DEEP   ; ///< глубина котлована

    double    SKALN_SIGMA_SZH ; ///< предел прочности скального грунта, сжатие
    double    SKALN_SIGMA_RAST; ///< предел прочности скального грунта, растяжение

    TBaseRecordBorehole SKVAZHINA_DATA; ///< Данные скважины, из которой взята эта проба

    TBaseRecordMonolith ()
    {
        ID = -1;

        PROBA_NAME =  ""; ///< Лаб. № пробы
        SHURF_NAME =  ""; ///< № скв. (шурфа) !!!ATT!!! должно быть то же, что и SKVAZHINA_NAME
        DEEP       = 0.0; ///< Глубина отбора образца, м
        GRUNT_NAME =  ""; ///< Наименование грунта
        GRUNT_TYPE =   0; ///< Номер типа грунта

        NATURAL_PRESSURE = 0.0; ///< Давление от собственного веса грунта (бытовое давление) (kPa)

        GRAN_P10      = 0.0;
        GRAN_10_5     = 0.0;
        GRAN_5_2      = 0.0;
        GRAN_2_1      = 0.0;
        GRAN_1_05     = 0.0;
        GRAN_05_025   = 0.0;
        GRAN_025_01   = 0.0;
        GRAN_01_005   = 0.0;
        GRAN_005_001  = 0.0;
        GRAN_001_0005 = 0.0;
        GRAN_m0005    = 0.0;

        RO_S          = 0.0;
        RO            = 0.0;
        RO_D          = 0.0;

        PORIST_N      = 0.0;
        PORIST_E      = 0.0;
        WLAZHN_W      = 0.0;
        WLAZHN_G      = 0.0;

        PLAST_GR_TEK  = 0.0;
        PLAST_GR_RAS  = 0.0;
        PLAST_IP      = 0.0;
        PLAST_IL      = 0.0;

        ORG_CONT      = 0.0;
        STRAT_IDX     = 0.0;
        IGE_NO        = 0.0;
        GRWATER_DEEP  = 0.0;
        BUILD_PRESS   = 0.0;
        COTL_DEEP     = 0.0;

        SKALN_SIGMA_SZH  = 0.0;    ///< предел прочности скального грунта, сжатие
        SKALN_SIGMA_RAST = 0.0;    ///< предел прочности скального грунта, растяжение
    }
    virtual ~TBaseRecordMonolith (){}

}
//TBaseRecordMonolith;
;

/*------------------------------------------------------------------*/
/**         @class TBaseRecordSpecimen
 * @brief тип, содержащий базовые данные образца (кольца)
<!----------------------------------------------------------------->*/
class TBaseRecordSpecimen
{
public:

    int       ID             ; ///< ID - внутренний уникальный идентификатор образца
    int       OBRAZEC_NO     ; ///< номер образца
    double    BEGIN_SIZE_H   ; ///< размер образца (высота ) в метрах до проведения эксперимента
    double    BEGIN_SIZE_DIAM; ///< размер образца (диаметр) в метрах до проведения эксперимента
    QString   DESCRIPTION    ; ///< пояснение
    QDateTime DATE           ; ///< дата проведения эксперимента над данным образцом

    double    NATURAL_PRESSURE; ///< Давление от собственного веса грунта (бытовое давление) (кПа)

    TBaseRecordMonolith PROBA_DATA; ///< Данные пробы, к которой относится (из которой вырезан) этот образец

    // !!!ATT!!!
    /// @todo
    /// для каждого образца добавлены поля значений измеряемых
    /// (расчётных) параметров. Это не очень уж красивое решение.
    /// В будущем желательно перепроектировать схему данных

    double    GRAN_P10     ; ///< Гранулометрический состав (в %): > 10 мм
    double    GRAN_10_5    ; ///< Гранулометрический состав (в %): 10 - 5 мм
    double    GRAN_5_2     ; ///< Гранулометрический состав (в %): 5 - 2 мм
    double    GRAN_2_1     ; ///< Гранулометрический состав (в %): 2 - 1 мм
    double    GRAN_1_05    ; ///< Гранулометрический состав (в %): 1 - 0,5 мм
    double    GRAN_05_025  ; ///< Гранулометрический состав (в %): 0,5 - 0,25 мм
    double    GRAN_025_01  ; ///< Гранулометрический состав (в %): 0,25 - 0,10 мм
    double    GRAN_01_005  ; ///< Гранулометрический состав (в %): 0,10 - 0,05 мм
    double    GRAN_005_001 ; ///< Гранулометрический состав (в %): 0,05 - 0,01 мм
    double    GRAN_001_0005; ///< Гранулометрический состав (в %): 0,01-0,005 мм
    double    GRAN_m0005   ; ///< Гранулометрический состав (в %): < 0,005 мм

    double    RO_S; ///< Плотность частиц грунта, г/см3
    double    RO  ; ///< Плотность грунта, г/см3
    double    RO_D; ///< Плотность сухого грунта, г/см3

    double    PORIST_N; ///< Пористость (%)
    double    PORIST_E; ///< Коэф. пористости
    double    WLAZHN_W; ///< Влажность, %
    double    WLAZHN_G; ///< Степень влажности

    double    PLAST_GR_TEK; ///< пределы пластичности (%): граница текучести
    double    PLAST_GR_RAS; ///< пределы пластичности (%): граница раскатывания
    double    PLAST_IP    ; ///< число пластичности Ip
    double    PLAST_IL    ; ///< показатель текучести IL

    double    ORG_CONT    ; ///< содержание органического вещества
    double    STRAT_IDX   ; ///< стратиграфический индекс
    double    IGE_NO      ; ///< номер ИГЭ
    double    GRWATER_DEEP; ///< глубина грунтовых вод
    double    BUILD_PRESS ; ///< давление от здания
    double    COTL_DEEP   ; ///< глубина котлована

    double    SKALN_SIGMA_SZH ; ///< предел прочности скального грунта, сжатие
    double    SKALN_SIGMA_RAST; ///< предел прочности скального грунта, растяжение

    TBaseRecordSpecimen () {ClearData ();}
    virtual ~TBaseRecordSpecimen () {}

private:

    virtual void ClearData ()
    {
        ID              = -1 ; ///< ID - внутренний уникальный идентификатор образца
        OBRAZEC_NO      = 0  ; ///< номер образца
        BEGIN_SIZE_H    = 0.0; ///< размер образца (высота ) до проведения эксперимента
        BEGIN_SIZE_DIAM = 0.0; ///< размер образца (диаметр) до проведения эксперимента
        DESCRIPTION     = "" ; ///< пояснение
        DATE            = QDateTime::currentDateTime (); ///< дата проведения эксперимента над данным образцом

        NATURAL_PRESSURE = 0.0; ///< Давление от собственного веса грунта (бытовое давление) (kPa)

        GRAN_P10      = 0.0;
        GRAN_10_5     = 0.0;
        GRAN_5_2      = 0.0;
        GRAN_2_1      = 0.0;
        GRAN_1_05     = 0.0;
        GRAN_05_025   = 0.0;
        GRAN_025_01   = 0.0;
        GRAN_01_005   = 0.0;
        GRAN_005_001  = 0.0;
        GRAN_001_0005 = 0.0;
        GRAN_m0005    = 0.0;

        RO_S          = 0.0;
        RO            = 0.0;
        RO_D          = 0.0;

        PORIST_N      = 0.0;
        PORIST_E      = 0.0;
        WLAZHN_W      = 0.0;
        WLAZHN_G      = 0.0;

        PLAST_GR_TEK  = 0.0;
        PLAST_GR_RAS  = 0.0;
        PLAST_IP      = 0.0;
        PLAST_IL      = 0.0;

        ORG_CONT      = 0.0;
        STRAT_IDX     = 0.0;
        IGE_NO        = 0.0;
        GRWATER_DEEP  = 0.0;
        BUILD_PRESS   = 0.0;
        COTL_DEEP     = 0.0;

        SKALN_SIGMA_SZH  = 0.0;    ///< предел прочности скального грунта, сжатие
        SKALN_SIGMA_RAST = 0.0;    ///< предел прочности скального грунта, растяжение

    }

}
//TBaseRecordSpecimen;
;

/*------------------------------------------------------------------*/
/**                  @class TNN_KN_KD
 *  @brief   код схемы проведения эксперимента
 *  @details Раньше использовался тип int:
 * - 1 - НН (неконсолидированный, недренированный),
 * - 2 - КН (  консолидированный, недренированный),
 * - 3 - КД (  консолидированный,   дренированный)
 <!---------------------------------------------------------------->*/
class TNN_KN_KD
{
  public:

    TNN_KN_KD () {Clear ();}
   ~TNN_KN_KD () {Clear ();}

    enum Values
    {
        NN = 1,    ///< 1 - НН (неконсолидированный, недренированный)
        KN = 2,    ///< 2 - КН (  консолидированный, недренированный)
        KD = 3,    ///< 3 - КД (  консолидированный,   дренированный)

        Stub = 0
    };

    void Clear () {NN_KN_KD = Stub;}

    void SetValue (TNN_KN_KD::Values Val) {NN_KN_KD = Val;}
    bool SetValueInt (int Val)
    {
        if (false) ;
        else if (Val == NN) {NN_KN_KD = NN; return true ;}
        else if (Val == KN) {NN_KN_KD = KN; return true ;}
        else if (Val == KD) {NN_KN_KD = KD; return true ;}
        else                {Clear ();      return false;}
    }
    bool SetValueString (QString Val)
    {
        if (false);

        else if ((Val == "NN") || (Val == "nn") ||
                 (Val == "НН") || (Val == "нн") ||
                 false  )
        {
            NN_KN_KD = NN;
            return true ;
        }
        else if ((Val == "KN") || (Val == "kn") ||
                 (Val == "КН") || (Val == "кн") ||
                 false  )
        {
            NN_KN_KD = KN;
            return true ;
        }
        else if ((Val == "KD") || (Val == "kd") ||
                 (Val == "CD") || (Val == "cd") ||
                 (Val == "КД") || (Val == "кд") ||
                 false  )
        {
            NN_KN_KD = KD;
            return true ;
        }

        else
        {
            Clear ();
            return false;
        }
    }


    TNN_KN_KD::Values GetValue () {return NN_KN_KD;}
    int GetValueInt () {return (int) GetValue ();}
    QString GetValueStringRus ()
    {
        switch (NN_KN_KD)
        {
            case NN: return QString ("НН");
            case KN: return QString ("КН");
            case KD: return QString ("КД");
            default: return QString ("??");
        }
    }

    bool IsEqual (TNN_KN_KD Other) {return (NN_KN_KD == Other.NN_KN_KD);}

    QString GetValueStringRusLong ()
    {
        switch (NN_KN_KD)
        {
            case NN: return QString ("Неконсолидированный-нeдренированный");
            case KN: return QString ("Консолидированный-нeдренированный");
            case KD: return QString ("Консолидированный-дренированный");
            default: return QString ("Неизвестный тип");
        }
    }

  private:

    Values NN_KN_KD;
};

/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/**         @class TExperimentDataImportParam_Prs3_Liga
 *  @brief класс параметров для импорта (в бездиалоговом режиме)
 *         данных эксперимента трёхосного сжатия, представленных в
 *         формате Лига
<!----------------------------------------------------------------->*/
class TExperimentDataImportParam_Prs3_Liga
{
public:
    int ObrazecID;

    QString FileName;

    QDateTime DATE           ; ///< дата проведения данного эксперимента
    QString   GRUNT_STATE    ; ///< состояние грунта
    QString   EQUIPMENT      ; ///< оборудование, на котором проводился эксперимент
    QString   DESCRIPTION    ; ///< пояснение

    TNN_KN_KD::Values NN_KN_KD;

    double SIGMA3; /**< всестороннее давление (кПа)
                        !!!ATT!!!
                        значение сигма3 можнет браться отсюда либо из данных эксперимента,
                        если оно там присутствует. Если значение здесь задано большим 0,
                        то используется оно. В противном случае будут использованы значения,
                        выбранное из данных эксперимента
                        */


    TExperimentDataImportParam_Prs3_Liga ()
    {
        ObrazecID = -1;
        FileName = "";
        DATE        = QDateTime(); ///< дата проведения данного эксперимента
        GRUNT_STATE = ""; ///< состояние грунта
        EQUIPMENT   = ""; ///< оборудование, на котором проводился эксперимент
        DESCRIPTION = ""; ///< пояснение

//      NN_KN_KD = 0;
        NN_KN_KD = TNN_KN_KD::Stub;
        SIGMA3 = -1.0;
    }
   ~TExperimentDataImportParam_Prs3_Liga () {}
};
// TExperimentDataImportParam_Prs3_Liga

/*------------------------------------------------------------------*/
/**         @class TExperimentDataImportParam_Cmprs_Liga
 *  @brief класс параметров для импорта (в бездиалоговом режиме)
 *         данных эксперимента компрессионного сжатия, представлен-
 *         ных в формате Лига
<!----------------------------------------------------------------->*/
class TExperimentDataImportParam_Cmprs_Liga
{
public:
    int ObrazecID;

    QString FileName;

    QDateTime DATE           ; ///< дата проведения данного эксперимента
    QString   GRUNT_STATE    ; ///< состояние грунта
    QString   EQUIPMENT      ; ///< оборудование, на котором проводился эксперимент
    QString   DESCRIPTION    ; ///< пояснение

    int DREN_TYPE; /**< код типа дренирования (0 - отсутствие дренирования,
                                               1 - одностороннее дренирование,
                                               2 - двустороннее дренирование) */
    int PRESS_TYPE; /**< код типа нагружения  (0 - нет данных,
                                               1 - ступенчатое нагружение,
                                               2 - постоянное давление) */
    double BETA;

    TExperimentDataImportParam_Cmprs_Liga ()
    {
        ObrazecID = -1;
        FileName = "";
        DATE        = QDateTime(); ///< дата проведения данного эксперимента
        GRUNT_STATE = ""; ///< состояние грунта
        EQUIPMENT   = ""; ///< оборудование, на котором проводился эксперимент
        DESCRIPTION = ""; ///< пояснение

        DREN_TYPE  = 0;
        PRESS_TYPE = 0;
        BETA = -1.0;
    }
   ~TExperimentDataImportParam_Cmprs_Liga () {}
};
// TExperimentDataImportParam_Cmprs_Liga

/*------------------------------------------------------------------*/
/**         @class TExperimentDataImportParam_Shear_Liga
 *  @brief класс параметров для импорта (в бездиалоговом режиме)
 *         данных эксперимента одноплоскостного среза,
 *         представленных в формате Лига
<!----------------------------------------------------------------->*/
class TExperimentDataImportParam_Shear_Liga
{
public:
    int ObrazecID;

    QString FileName;

    QDateTime DATE           ; ///< дата проведения данного эксперимента
    QString   GRUNT_STATE    ; ///< состояние грунта
    QString   EQUIPMENT      ; ///< оборудование, на котором проводился эксперимент
    QString   DESCRIPTION    ; ///< пояснение

    TNN_KN_KD::Values NN_KD;

    double SIGMA; /**< всестороннее давление (кПа)
                        !!!ATT!!!
                        значение сигма3 можнет браться отсюда либо из данных эксперимента,
                        если оно там присутствует. Если значение здесь задано большим 0,
                        то используется оно. В противном случае будут использованы значения,
                        выбранное из данных эксперимента
                        */


    TExperimentDataImportParam_Shear_Liga ()
    {
        ObrazecID = -1;
        FileName = "";
        DATE        = QDateTime(); ///< дата проведения данного эксперимента
        GRUNT_STATE = ""; ///< состояние грунта
        EQUIPMENT   = ""; ///< оборудование, на котором проводился эксперимент
        DESCRIPTION = ""; ///< пояснение

//      NN_KD = 0;
        NN_KD = TNN_KN_KD::Stub;
        SIGMA = -1.0;
    }
   ~TExperimentDataImportParam_Shear_Liga () {}
};
// TExperimentDataImportParam_Shear_Liga

/*------------------------------------------------------------------*/
/**         @class TExperimentDataImportParam_FrozenCmprs_Liga
 *  @brief класс параметров для импорта (в бездиалоговом режиме)
 *         данных эксперимента компрессионного сжатия мерзл. грунта,
 *         представленных в формате Лига
<!----------------------------------------------------------------->*/
class TExperimentDataImportParam_FrozenCmprs_Liga
{
public:
    int ObrazecID;

    QString FileName;

    QDateTime DATE           ; ///< дата проведения данного эксперимента
    QString   GRUNT_STATE    ; ///< состояние грунта
    QString   EQUIPMENT      ; ///< оборудование, на котором проводился эксперимент
    QString   DESCRIPTION    ; ///< пояснение

    int DREN_TYPE; /**< код типа дренирования (0 - отсутствие дренирования,
                                               1 - одностороннее дренирование,
                                               2 - двустороннее дренирование) */
    int PRESS_TYPE; /**< код типа нагружения  (0 - нет данных,
                                               1 - ступенчатое нагружение,
                                               2 - постоянное давление) */
    double BETA;

    TExperimentDataImportParam_FrozenCmprs_Liga ()
    {
        ObrazecID = -1;
        FileName = "";
        DATE        = QDateTime(); ///< дата проведения данного эксперимента
        GRUNT_STATE = ""; ///< состояние грунта
        EQUIPMENT   = ""; ///< оборудование, на котором проводился эксперимент
        DESCRIPTION = ""; ///< пояснение

        DREN_TYPE  = 0;
        PRESS_TYPE = 0;
        BETA = -1.0;
    }
   ~TExperimentDataImportParam_FrozenCmprs_Liga () {}
};
// TExperimentDataImportParam_FrozenCmprs_Liga

/*------------------------------------------------------------------*/
/**         @class TExperimentDataImportParam_Slump_Liga
 *  @brief класс параметров для импорта (в бездиалоговом режиме)
 *         данных эксперимента определения своёств просадочности,
 *         представленных в формате Лига
<!----------------------------------------------------------------->*/
class TExperimentDataImportParam_Slump_Liga
{
public:
    int ObrazecID;

    QString FileName;

    QDateTime DATE           ; ///< дата проведения данного эксперимента
    QString   GRUNT_STATE    ; ///< состояние грунта
    QString   EQUIPMENT      ; ///< оборудование, на котором проводился эксперимент
    QString   DESCRIPTION    ; ///< пояснение

    int DREN_TYPE; /**< код типа дренирования (0 - отсутствие дренирования,
                                               1 - одностороннее дренирование,
                                               2 - двустороннее дренирование) */
    int PRESS_TYPE; /**< код типа нагружения  (0 - нет данных,
                                               1 - ступенчатое нагружение,
                                               2 - постоянное давление) */
    double BETA;

    TExperimentDataImportParam_Slump_Liga ()
    {
        ObrazecID = -1;
        FileName = "";
        DATE        = QDateTime(); ///< дата проведения данного эксперимента
        GRUNT_STATE = ""; ///< состояние грунта
        EQUIPMENT   = ""; ///< оборудование, на котором проводился эксперимент
        DESCRIPTION = ""; ///< пояснение

        DREN_TYPE  = 0;
        PRESS_TYPE = 0;
        BETA = -1.0;
    }
   ~TExperimentDataImportParam_Slump_Liga () {}
};
// TExperimentDataImportParam_Slump_Liga


#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/**         @class TExperimentDataImportParam_Universal_Liga
 *  @brief класс параметров для импорта (в бездиалоговом режиме)
 *         данных произвольного эксперимента (универсальных данных
 *         эксперимента), представленных в формате Лига
<!----------------------------------------------------------------->*/
class TExperimentDataImportParam_Universal_Liga
{
public:
    int ObrazecID;

    QString FileName;

    QDateTime DATE           ; ///< дата проведения данного эксперимента
    QString   GRUNT_STATE    ; ///< состояние грунта
    QString   EQUIPMENT      ; ///< оборудование, на котором проводился эксперимент
    QString   DESCRIPTION    ; ///< пояснение

    TPropertyContainerDouble ExtraParamsDouble;    ///< Дополнительные параметры типа double
    TPropertyContainerString ExtraParamsString;    ///< Дополнительные параметры типа QString
    TPropertyContainerInt    ExtraParamsInt   ;    ///< Дополнительные параметры типа int
    TPropertyContainerBool   ExtraParamsBool  ;    ///< Дополнительные параметры типа bool

    TExperimentDataImportParam_Universal_Liga () {ClearAll ();}
   ~TExperimentDataImportParam_Universal_Liga () {ClearAll ();}

    void ClearAll ()
    {
        ObrazecID = -1;
        FileName = "";
        DATE        = QDateTime(); ///< дата проведения данного эксперимента
        GRUNT_STATE = ""; ///< состояние грунта
        EQUIPMENT   = ""; ///< оборудование, на котором проводился эксперимент
        DESCRIPTION = ""; ///< пояснение

        ExtraParamsDouble.Clear ();    ///< Дополнительные параметры типа double
        ExtraParamsString.Clear ();    ///< Дополнительные параметры типа QString
        ExtraParamsInt   .Clear ();    ///< Дополнительные параметры типа int
        ExtraParamsBool  .Clear ();    ///< Дополнительные параметры типа bool
    }
};
// TExperimentDataImportParam_Universal_Liga
#endif /*__DELETED_FRAGMENT__*/


/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/


/*------------------------------------------------------------------*/
#define GRUNT_ROLE (Qt::UserRole + 5)

/*------------------------------------------------------------------*/
/**         @class Soil
 * @brief   Класс содержит список возможных типов грунтов
<!----------------------------------------------------------------->*/
//typedef struct TDBTableRecordProba
class Soil
{
public:
    struct TypeData
    {
        int     TypeID;
        double  SomeParam1;
        double  SomeParam2;

        static TypeData invalid()
        {
            return {-1, 0, 0};
        }
    };

    static TypeData type(int idx)
    {
        return m_soilTypes.value(idx, TypeData::invalid());
    }

    static QString name(int idx)
    {
        return m_soilNames.value(idx, QObject::tr("Не выбран"));
    }

    static QString nameByTypeID (int typeID)
    {
        int idx = -1;
        for (int i=0; i<Count(); i++) {if (m_soilTypes[i].TypeID == typeID) idx = i;}
        return m_soilNames.value(idx, QObject::tr("Не выбран"));
    }

    static int Count ()
    {
        return m_soilTypes.size ();
    }

    static const QList<TypeData> &types()
    {
        return m_soilTypes;
    }

    static const QStringList &names()
    {
        return m_soilNames;
    }

private:
    Soil() {}

    static const QStringList m_soilNames;
    static const QList<TypeData> m_soilTypes;

};

//TGrunts;

#endif /*BASESTRUCT_H*/
