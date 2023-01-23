#ifndef DBTABLESTRUCT_H
#define DBTABLESTRUCT_H

#include <QtCore>

/*------------------------------------------------------------------*/
//typedef struct TDBTableRecordObject
class TDBTableRecordObject
{
  public:

    int       ID;
    QString   NAME;
    QString   DESCRIPTION;


    TDBTableRecordObject ()
    {
        ID          = 0 ;
        NAME        = "";
        DESCRIPTION = "";
    }
   ~TDBTableRecordObject () {}

}
//TDBTableRecordObject;
;

/*------------------------------------------------------------------*/
//typedef struct TDBTableRecordSkvazhina
class TDBTableRecordSkvazhina
{
  public:

    int       ID;
    QString   NAME;
    QString   DESCRIPTION;

    TDBTableRecordObject OBJECT_DATA; ///< Данные объекта, к которому относится эта скважина


    TDBTableRecordSkvazhina ()
    {
        ID          = 0 ;
        NAME        = "";
        DESCRIPTION = "";
    }
   ~TDBTableRecordSkvazhina () {}

}
//TDBTableRecordSkvazhina;
;

/*------------------------------------------------------------------*/
//typedef struct TDBTableRecordProba
class TDBTableRecordProba
{
  public:

    int       ID; ///< ID - внутренний уникальный идентификатор пробы

    QString   PROBA_NAME; ///< Лаб. № пробы
    QString   SHURF_NAME; ///< № скв. (шурфа) !!!ATT!!! должно быть то же, что и SKVAZHINA_NAME
    double    DEEP      ; ///< Глубина отбора образца, м
    QString   GRUNT_NAME; ///< Наименование грунта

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
/*
    double    PRS3_FCE_C;
    double    PRS3_FCE_FI;
    double    PRS3_FCE_E;
*/
    TDBTableRecordSkvazhina SKVAZHINA_DATA; ///< Данные скважины, из которой взята эта проба



    TDBTableRecordProba ()
    {
        ID = 0;

        PROBA_NAME = ""; ///< Лаб. № пробы
        SHURF_NAME = ""; ///< № скв. (шурфа) !!!ATT!!! должно быть то же, что и SKVAZHINA_NAME
        DEEP       = 0.0; ///< Глубина отбора образца, м
        GRUNT_NAME = ""; ///< Наименование грунта

        GRAN_P10      = 0.0; ///< Гранулометрический состав (в %): > 10 мм
        GRAN_10_5     = 0.0; ///< Гранулометрический состав (в %): 10 - 5 мм
        GRAN_5_2      = 0.0; ///< Гранулометрический состав (в %): 5 - 2 мм
        GRAN_2_1      = 0.0; ///< Гранулометрический состав (в %): 2 - 1 мм
        GRAN_1_05     = 0.0; ///< Гранулометрический состав (в %): 1 - 0,5 мм
        GRAN_05_025   = 0.0; ///< Гранулометрический состав (в %): 0,5 - 0,25 мм
        GRAN_025_01   = 0.0; ///< Гранулометрический состав (в %): 0,25 - 0,10 мм
        GRAN_01_005   = 0.0; ///< Гранулометрический состав (в %): 0,10 - 0,05 мм
        GRAN_005_001  = 0.0; ///< Гранулометрический состав (в %): 0,05 - 0,01 мм
        GRAN_001_0005 = 0.0; ///< Гранулометрический состав (в %): 0,01-0,005 мм
        GRAN_m0005    = 0.0; ///< Гранулометрический состав (в %): < 0,005 мм

        RO_S = 0.0; ///< Плотность частиц грунта, г/см3
        RO   = 0.0; ///< Плотность грунта, г/см3
        RO_D = 0.0; ///< Плотность сухого грунта, г/см3

        PORIST_N = 0.0; ///< Пористость (%)
        PORIST_E = 0.0; ///< Коэф. пористости
        WLAZHN_W = 0.0; ///< Влажность, %
        WLAZHN_G = 0.0; ///< Степень влажности

        PLAST_GR_TEK = 0.0; ///< пределы пластичности (%): граница текучести
        PLAST_GR_RAS = 0.0; ///< пределы пластичности (%): граница раскатывания
        PLAST_IP     = 0.0; ///< число пластичности Ip
        PLAST_IL     = 0.0; ///< показатель текучести IL

        ORG_CONT     = 0.0; ///< содержание органического вещества
        STRAT_IDX    = 0.0; ///< стратиграфический индекс
        IGE_NO       = 0.0; ///< номер ИГЭ
        GRWATER_DEEP = 0.0; ///< глубина грунтовых вод
        BUILD_PRESS  = 0.0; ///< давление от здания
        COTL_DEEP    = 0.0; ///< глубина котлована
    }
   ~TDBTableRecordProba (){}

}
//TDBTableRecordProba;
;

/*------------------------------------------------------------------*/
//typedef struct TDBTableRecordObrazec
class TDBTableRecordObrazec
{
public:

    int       ID             ; ///< ID - внутренний уникальный идентификатор образца
    int       OBRAZEC_NO     ; ///< номер образца
    double    BEGIN_SIZE_H   ; ///< размер образца (высота ) до проведения эксперимента
    double    BEGIN_SIZE_DIAM; ///< размер образца (диаметр) до проведения эксперимента
    QString   DESCRIPTION    ; ///< пояснение
    double    SIGMA3         ; ///< sigma 3
    int       EXPERIMENT_TYPE; ///< тип эксперимента (код типа)
    QDateTime DATE           ; ///< дата проведения эксперимента над данным образцом

    TDBTableRecordProba PROBA_DATA; ///< Данные пробы, к которой относится (из которой вырезан) этот образец



    TDBTableRecordObrazec ()
    {
        ID              = 0  ; ///< ID - внутренний уникальный идентификатор образца
        OBRAZEC_NO      = 0  ; ///< номер образца
        BEGIN_SIZE_H    = 0.0; ///< размер образца (высота ) до проведения эксперимента
        BEGIN_SIZE_DIAM = 0.0; ///< размер образца (диаметр) до проведения эксперимента
        DESCRIPTION     = "" ; ///< пояснение
        SIGMA3          = 0.0; ///< sigma 3
        EXPERIMENT_TYPE = 0  ; ///< тип эксперимента (код типа)
        DATE            = QDateTime::currentDateTime (); ///< дата проведения эксперимента над данным образцом
    }
   ~TDBTableRecordObrazec () {}

}
//TDBTableRecordObrazec;
;
/*------------------------------------------------------------------*/


Q_DECLARE_METATYPE (TDBTableRecordObject *)
//Q_DECLARE_METATYPE (TVedomostOneRecord *)
Q_DECLARE_METATYPE (TDBTableRecordSkvazhina *)
Q_DECLARE_METATYPE (TDBTableRecordProba *)
Q_DECLARE_METATYPE (TDBTableRecordObrazec *)
//Q_DECLARE_METATYPE (TExpDataPrs3OneRecord *)

Q_DECLARE_METATYPE (TDBTableRecordObject   )
Q_DECLARE_METATYPE (TDBTableRecordSkvazhina)
Q_DECLARE_METATYPE (TDBTableRecordProba    )
Q_DECLARE_METATYPE (TDBTableRecordObrazec  )


#endif // DBTABLESTRUCT_H
