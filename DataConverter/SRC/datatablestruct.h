/**
  ******************************************************************
  * @file    datatablestruct.h
  * @author  ProgressGeo
  * @version 0.2
  * @date    first commit: 06.03.2018
  * @date    last update : 18.02.2022
  * @brief   LigaProc
  * @details data types definitions
  ******************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2017-2022 ProgressGeo</center></h2>
  * All rights reserved
  *
  ******************************************************************
  */

#ifndef DBTABLESTRUCT_H
#define DBTABLESTRUCT_H

#ifndef PREP_FOR_DOC

#include <QtCore>
#include <QObject>
#include <QStringList>
#include <QColor>

#endif /* PREP_FOR_DOC */

#include "basestruct.h"

#include "void_value_work.h"
#include "property_container.h"

/*------------------------------------------------------------------*/
#define GRUNT_ROLE (Qt::UserRole + 5)

#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/**         @class Soil
 * @brief   Класс содержит список возможных типов грунтов
<!----------------------------------------------------------------->*/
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
#endif /*__DELETED_FRAGMENT__*/

/*------------------------------------------------------------------*/
/**
 * @brief Функция сравнения двух физических параметров расчёта, для
 *        которых справедливо, что значение 0 то же, что и отсутствие
 *        значения
<!----------------------------------------------------------------->*/
static bool IsPhysicalValuesEqual (double a, double b)
{
    bool is_equal = true ;
    if (TVoidValueWork::HasValue (a) && TVoidValueWork::HasValue (b)) // если оба числа содержат значения - сравниваем
    {
        if (a != b) is_equal = false;
    }
    else if ((!TVoidValueWork::HasValue (a)) && (!TVoidValueWork::HasValue (b))) ; // если оба числа НЕ содержат значения - пропускаем
    else if ((!TVoidValueWork::HasValue (a)) && (b == 0.0                     )) ; // если оба числа НЕ содержат значения - пропускаем
    else if ((a == 0.0                     ) && (!TVoidValueWork::HasValue (b))) ; // если оба числа НЕ содержат значения - пропускаем
    else is_equal = false; // иначе, когда один элемент имеет значение, а другой нет - элементы не равны
    return is_equal;
}


/*------------------------------------------------------------------*/
/**         @class TSystemData
 * @brief тип, содержащий общие системные настройки, которые
 *      сохраняются в базе данных
<!----------------------------------------------------------------->*/
class TSystemData
{
public :
    QString FILE_ARCHIEVE_PATH;
//  QString LAST_REPORT_PATH  ;
    QString REPORTS_PATH      ;

    int DBStructureVersion_Major;
    int DBStructureVersion_Minor;

    TSystemData ()
    {
        FILE_ARCHIEVE_PATH = "";
//      LAST_REPORT_PATH   = "";
        REPORTS_PATH       = "";

        DBStructureVersion_Major = 0;
        DBStructureVersion_Minor = 0;
    }

    void CompareWith (TSystemData &Other, bool &IsEqual, QString &DiffText)
    {
        IsEqual = true ;
        DiffText = "";

//      if (ID          != Other.ID         ) {IsEqual = false; DiffText = DiffText + "Не совпадают ID: 1-"                + QString::number(ID) + " 2-" + QString::number(Other.ID) + "\n";}

//      if (DATE.date() != Other.DATE.date()) {IsEqual = false; DiffText = DiffText + "Не совпадают даты: 1-" + DATE.toString() + " 2-" + Other.DATE.toString() + "\n";}

        if (DBStructureVersion_Major != Other.DBStructureVersion_Major) {IsEqual = false; DiffText = DiffText + "Разные номера версий (A): 1-" + QString::number(DBStructureVersion_Major) + " 2-" + QString::number(Other.DBStructureVersion_Major) + "\n";}
        if (DBStructureVersion_Minor != Other.DBStructureVersion_Minor) {IsEqual = false; DiffText = DiffText + "Разные номера версий (B): 1-" + QString::number(DBStructureVersion_Minor) + " 2-" + QString::number(Other.DBStructureVersion_Minor) + "\n";}

        if (FILE_ARCHIEVE_PATH != Other.FILE_ARCHIEVE_PATH) {IsEqual = false; DiffText = DiffText + "Не совпадают пути к файловому архиву: 1-"  + FILE_ARCHIEVE_PATH + " 2-" + Other.FILE_ARCHIEVE_PATH + "\n";}
        if (REPORTS_PATH       != Other.REPORTS_PATH      ) {IsEqual = false; DiffText = DiffText + "Не совпадают пути к хранилищу отчётов: 1-" + REPORTS_PATH       + " 2-" + Other.REPORTS_PATH       + "\n";}

        if (!DiffText.isEmpty ()) DiffText = QString ("Системные данные базы 1") +
                                             QString (" не совпадают с системными данными базы 2") +
                                             QString ("\n") + DiffText;
    }


};

/*------------------------------------------------------------------*/
/**         @class TDBTableRecordObject
 * @brief тип, содержащий данные объекта (заказчика), которые
 *     сохраняются в базе данных
<!----------------------------------------------------------------->*/
class TDBTableRecordObject : public TBaseRecordObject
{
  public:

/* !!!ATT!!! 01.02.2022 г. Теперь этот фрагмент содержится в базовом классе
             Если всё будет работать, то отсюда можно его удалять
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
*/
    TDBTableRecordObject () : TBaseRecordObject() {}
    virtual ~TDBTableRecordObject () {}

    void CompareWith (TDBTableRecordObject &Other, bool &IsEqual, QString &DiffText)
    {
        IsEqual = true ;
        DiffText = "";

        if (ID          != Other.ID         ) {IsEqual = false; DiffText = DiffText + "Не совпадают ID: 1-" + QString::number(ID) + " 2-" + QString::number(Other.ID) + "\n";}
        if (NAME        != Other.NAME       ) {IsEqual = false; DiffText = DiffText + "Не совпадают названия: 1-" + NAME + " 2-" + Other.NAME + "\n";}
        if (DESCRIPTION != Other.DESCRIPTION) {IsEqual = false; DiffText = DiffText + "Не совпадают описания: 1-" + DESCRIPTION + " 2-" + Other.DESCRIPTION + "\n";}

        if (!DiffText.isEmpty ()) DiffText = QString ("Данные объекта 1 (ID=") + QString::number (ID) +
                                             QString (") не совпадают с данными объекта 2 (") + QString::number (Other.ID) + QString (")") +
                                             QString ("\n") + DiffText;
    }

};

/*------------------------------------------------------------------*/
/**         @class TDBTableRecordSkvazhina
 * @brief тип, содержащий данные скважины (выработки), которые
 *     сохраняются в базе данных
<!----------------------------------------------------------------->*/
class TDBTableRecordSkvazhina : public TBaseRecordBorehole
{
  public:

/* !!!ATT!!! 01.02.2022 г. Теперь этот фрагмент содержится в базовом классе
             Если всё будет работать, то отсюда можно его удалять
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
*/
    TDBTableRecordSkvazhina () : TBaseRecordBorehole() {}
    virtual ~TDBTableRecordSkvazhina () {}

//  TDBTableRecordObject OBJECT_DATA; ///< Данные объекта, к которому относится эта скважина

    void CompareWith (TDBTableRecordSkvazhina &Other, bool &IsEqual, QString &DiffText)
    {
        IsEqual = true ;
        DiffText = "";

        if (ID          != Other.ID         ) {IsEqual = false; DiffText = DiffText + "Не совпадают ID: 1-" + QString::number(ID) + " 2-" + QString::number(Other.ID) + "\n";}
        if (NAME        != Other.NAME       ) {IsEqual = false; DiffText = DiffText + "Не совпадают названия: 1-" + NAME + " 2-" + Other.NAME + "\n";}
        if (DESCRIPTION != Other.DESCRIPTION) {IsEqual = false; DiffText = DiffText + "Не совпадают описания: 1-" + DESCRIPTION + " 2-" + Other.DESCRIPTION + "\n";}

        if (!DiffText.isEmpty ()) DiffText = QString ("Данные скважины 1 (ID=") + QString::number (ID) +
                                             QString (") не совпадают с данными скважины 2 (") + QString::number (Other.ID) + QString (")") +
                                             QString ("\n") + DiffText;
    }
};

/*------------------------------------------------------------------*/
/**         @class TDBTableRecordProba
 * @brief тип, содержащий данные монолита (пробы), которые
 *     сохраняются в базе данных
<!----------------------------------------------------------------->*/
class TDBTableRecordProba : public TBaseRecordMonolith
{
  public:

/* !!!ATT!!! 01.02.2022 г. Теперь этот фрагмент содержится в базовом классе
             Если всё будет работать, то отсюда можно его удалять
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
*/

    double    GetS_r ()
    {
        double s_r = TVoidValueWork::GetValue ();
        double ro_h2o = 1.0;    // плотность воды, г/см3
        double wlazhn_d_e;      // влажность в долях единицы

        // защита от неверных исходных данных
        if (!TVoidValueWork::HasValue (PORIST_E)) goto END;
        if (!TVoidValueWork::HasValue (WLAZHN_W)) goto END;
        if (!TVoidValueWork::HasValue (RO_S    )) goto END;
        if (PORIST_E < 1.0e-4                   ) goto END;
        if (WLAZHN_W < 0.0                      ) goto END;
        if (RO_S     < 0.0                      ) goto END;

        // собственно расчётная формула
        wlazhn_d_e = WLAZHN_W / 100.0; // перевод влажности из % в доли единицы
        s_r = (wlazhn_d_e * RO_S) / (PORIST_E * ro_h2o);

        END: return s_r;
    }

    QString PRS3_FCE_ReportFileName;
    QString PRS3_FC_ReportFileName ;
    QString PRS3_E_ReportFileName  ;
    QString PRS3_CU_ReportFileName ;
    QString PRS3_ReportFileName ;

    QString CMPRS_ReportFileName   ;

    QString SHEAR_ReportFileName   ;

    QString FROZENCMPRS_ReportFileName   ;

    TPropertyContainerString ReportFileNames;

//  TDBTableRecordSkvazhina SKVAZHINA_DATA; ///< Данные скважины, из которой взята эта проба

    /** @todo Разобраться, используются ли эти данные. 10.03.2021 г. */
    int  PRS3_EXPERIMENT_DATA_CNT        ; ///< трёхосное      сжатие    : число экспериментов c имеющимися данными, которые относятся к данной пробе (её образцам)
    int  CMPRS_EXPERIMENT_DATA_CNT       ; ///< компрессионное сжатие    : число экспериментов c имеющимися данными, которые относятся к данной пробе (её образцам)
    int  SHEAR_EXPERIMENT_DATA_CNT       ; ///< одноплоскостной  срез    : число экспериментов c имеющимися данными, которые относятся к данной пробе (её образцам)
    int  FROZENCMPRS_EXPERIMENT_DATA_CNT ; ///< компр. сж. мерзл. грунтов: число экспериментов c имеющимися данными, которые относятся к данной пробе (её образцам)
    TPropertyContainerInt EXPERIMENT_DATA_CNT;    ///< число экспериментов по типам c имеющимися данными, которые относятся к данной пробе (её образцам)

    TDBTableRecordProba ()
    {
        ID = 0;

        PROBA_NAME =  ""; ///< Лаб. № пробы
        SHURF_NAME =  ""; ///< № скв. (шурфа) !!!ATT!!! должно быть то же, что и SKVAZHINA_NAME
        DEEP       = 0.0; ///< Глубина отбора образца, м
        GRUNT_NAME =  ""; ///< Наименование грунта
        GRUNT_TYPE =   0; ///< Номер типа грунта

        TVoidValueWork :: SetNoValue (NATURAL_PRESSURE); ///< Давление от собственного веса грунта (бытовое давление) (kPa)

        TVoidValueWork :: SetNoValue (GRAN_P10     );
        TVoidValueWork :: SetNoValue (GRAN_10_5    );
        TVoidValueWork :: SetNoValue (GRAN_5_2     );
        TVoidValueWork :: SetNoValue (GRAN_2_1     );
        TVoidValueWork :: SetNoValue (GRAN_1_05    );
        TVoidValueWork :: SetNoValue (GRAN_05_025  );
        TVoidValueWork :: SetNoValue (GRAN_025_01  );
        TVoidValueWork :: SetNoValue (GRAN_01_005  );
        TVoidValueWork :: SetNoValue (GRAN_005_001 );
        TVoidValueWork :: SetNoValue (GRAN_001_0005);
        TVoidValueWork :: SetNoValue (GRAN_m0005   );

        TVoidValueWork :: SetNoValue (RO_S         );
        TVoidValueWork :: SetNoValue (RO           );
        TVoidValueWork :: SetNoValue (RO_D         );

        TVoidValueWork :: SetNoValue (PORIST_N     );
        TVoidValueWork :: SetNoValue (PORIST_E     );
        TVoidValueWork :: SetNoValue (WLAZHN_W     );
        TVoidValueWork :: SetNoValue (WLAZHN_G     );

        TVoidValueWork :: SetNoValue (PLAST_GR_TEK );
        TVoidValueWork :: SetNoValue (PLAST_GR_RAS );
        TVoidValueWork :: SetNoValue (PLAST_IP     );
        TVoidValueWork :: SetNoValue (PLAST_IL     );

        TVoidValueWork :: SetNoValue (ORG_CONT     );
        TVoidValueWork :: SetNoValue (STRAT_IDX    );
        TVoidValueWork :: SetNoValue (IGE_NO       );
        TVoidValueWork :: SetNoValue (GRWATER_DEEP );
        TVoidValueWork :: SetNoValue (BUILD_PRESS  );
        TVoidValueWork :: SetNoValue (COTL_DEEP    );

        TVoidValueWork :: SetNoValue (SKALN_SIGMA_SZH );    ///< предел прочности скального грунта, сжатие
        TVoidValueWork :: SetNoValue (SKALN_SIGMA_RAST);    ///< предел прочности скального грунта, растяжение

        PRS3_EXPERIMENT_DATA_CNT        = 0; ///< трёхосное      сжатие    : число экспериментов c имеющимися данными, которые относятся к данной пробе (её образцам)
        CMPRS_EXPERIMENT_DATA_CNT       = 0; ///< компрессионное сжатие    : число экспериментов c имеющимися данными, которые относятся к данной пробе (её образцам)
        SHEAR_EXPERIMENT_DATA_CNT       = 0; ///< одноплоскостной срез     : число экспериментов c имеющимися данными, которые относятся к данной пробе (её образцам)
        FROZENCMPRS_EXPERIMENT_DATA_CNT = 0; ///< компр. сж. мерзл. грунтов: число экспериментов c имеющимися данными, которые относятся к данной пробе (её образцам)
        EXPERIMENT_DATA_CNT.Clear ();        ///< число экспериментов по типам c имеющимися данными, которые относятся к данной пробе (её образцам)

        PRS3_FCE_ReportFileName = "";
        PRS3_FC_ReportFileName  = "";
        PRS3_E_ReportFileName   = "";
        PRS3_CU_ReportFileName  = "";
        PRS3_ReportFileName     = "";

        CMPRS_ReportFileName    = "";

        SHEAR_ReportFileName    = "";

        FROZENCMPRS_ReportFileName = "";

        ReportFileNames.Clear ();

//      ResetAlreadyWarnedBeforeEdit ();
    }
    virtual ~TDBTableRecordProba (){}

    bool IsReported_Prs3_FCE () const {return (PRS3_FCE_ReportFileName != "");} ///< трёхосное сжатие: признак того, что по данной пробе создан отчёт (для случая расчёта fi, c и e)
    bool IsReported_Prs3_FC  () const {return (PRS3_FC_ReportFileName  != "");} ///< трёхосное сжатие: признак того, что по данной пробе создан отчёт (для случая расчёта fi, c    )
    bool IsReported_Prs3_E   () const {return (PRS3_E_ReportFileName   != "");} ///< трёхосное сжатие: признак того, что по данной пробе создан отчёт (для случая расчёта         e)
    bool IsReported_Prs3_CU  () const {return (PRS3_CU_ReportFileName  != "");} ///< трёхосное сжатие: признак того, что по данной пробе создан отчёт (для случая расчёта        Cu)
    bool IsReported_Prs3     () const {return (PRS3_ReportFileName     != "");} ///< трёхосное сжатие: признак того, что по данной пробе создан отчёт

    bool IsReported_Cmprs    () const {return (CMPRS_ReportFileName    != "");} ///< компрессионное сжатие: признак того, что по данной пробе создан отчёт

    bool IsReported_Shear    () const {return (SHEAR_ReportFileName    != "");} ///< дноплоскостной срез: признак того, что по данной пробе создан отчёт

    bool IsReported_FrozenCmprs () const {return (FROZENCMPRS_ReportFileName != "");} ///< компр. сж. мерзл. грунтов: признак того, что по данной пробе создан отчёт

    bool IsReported_ExpType  (QString aExperimentTypeName) const ///< признак того, что по данной пробе создан отчёт, относящийся к эксперименту указанного типа
    {
        return ReportFileNames.HasVal (aExperimentTypeName);
    }

    bool IsReported_AnyType  () const {return ( IsReported_Prs3_FCE    () ||
                                                IsReported_Prs3_FC     () ||
                                                IsReported_Prs3_E      () ||
                                                IsReported_Prs3_CU     () ||
                                                IsReported_Prs3        () ||
                                                IsReported_Cmprs       () ||
                                                IsReported_Shear       () ||
                                                IsReported_FrozenCmprs () ||
                                                (ReportFileNames.Count() > 0) ||
                                                false); }
/*
    bool WasAlreadyWarnedBeforeEdit   () {return AlreadyWarnedBeforeEdit ;}
    void SetAlreadyWarnedBeforeEdit   () {AlreadyWarnedBeforeEdit = true ;}
    void ResetAlreadyWarnedBeforeEdit () {AlreadyWarnedBeforeEdit = false;}

private:

    bool AlreadyWarnedBeforeEdit;

*/
    void CompareWith (TDBTableRecordProba &Other, bool &IsEqual, QString &DiffText)
    {
        IsEqual = true ;
        DiffText = "";

        if (ID         != Other.ID        ) {IsEqual = false; DiffText = DiffText + "Не совпадают ID: 1-"                  + QString::number(ID) + " 2-" + QString::number(Other.ID) + "\n";}
        if (PROBA_NAME != Other.PROBA_NAME) {IsEqual = false; DiffText = DiffText + "Не совпадают Лаб. № пробы: 1-"        + PROBA_NAME + " 2-" + Other.PROBA_NAME + "\n";}
        if (SHURF_NAME != Other.SHURF_NAME) {IsEqual = false; DiffText = DiffText + "Не совпадают № скв. (шурфа): 1-"      + SHURF_NAME + " 2-" + Other.SHURF_NAME + "\n";}
        if (DEEP       != Other.DEEP      ) {IsEqual = false; DiffText = DiffText + "Не совпадают Глубина отбора: 1-"      + QString::number(DEEP) + " 2-" + QString::number(Other.DEEP)+ "\n";}
        if (GRUNT_NAME != Other.GRUNT_NAME) {IsEqual = false; DiffText = DiffText + "Не совпадают Наименование грунта: 1-" + GRUNT_NAME + " 2-" + Other.GRUNT_NAME + "\n";}
        if (GRUNT_TYPE != Other.GRUNT_TYPE) {IsEqual = false; DiffText = DiffText + "Не совпадают Номер типа грунта: 1-"   + QString::number(GRUNT_TYPE) + " 2-" + QString::number(Other.GRUNT_TYPE) + "\n";}

//      это сравнение отсюда перенесено ниже, туда, где сравниваются параметры типа double
//      if (NATURAL_PRESSURE != Other.NATURAL_PRESSURE) {IsEqual = false; DiffText = DiffText + "Не совпадают величины бытового давл.: 1-" + NATURAL_PRESSURE + " 2-" + Other.NATURAL_PRESSURE + "\n";}

        int i = 1;
        while (true )
        {
            double val_this, val_other;
            QString param_name = "";

            // выбор параметра для сравнения
            if (0);

            else if (i ==  1) {val_this = GRAN_P10     ; val_other = Other.GRAN_P10     ; param_name = "Гран. состав: > 10 мм";}
            else if (i ==  2) {val_this = GRAN_10_5    ; val_other = Other.GRAN_10_5    ; param_name = "Гран. состав: 10 - 5 мм";}
            else if (i ==  3) {val_this = GRAN_5_2     ; val_other = Other.GRAN_5_2     ; param_name = "Гран. состав: 5 - 2 мм";}
            else if (i ==  4) {val_this = GRAN_2_1     ; val_other = Other.GRAN_2_1     ; param_name = "Гран. состав: 2 - 1 мм";}
            else if (i ==  5) {val_this = GRAN_1_05    ; val_other = Other.GRAN_1_05    ; param_name = "Гран. состав: 1 - 0,5 мм";}
            else if (i ==  6) {val_this = GRAN_05_025  ; val_other = Other.GRAN_05_025  ; param_name = "Гран. состав: 0,5 - 0,25 мм";}
            else if (i ==  7) {val_this = GRAN_025_01  ; val_other = Other.GRAN_025_01  ; param_name = "Гран. состав: 0,25 - 0,10 мм";}
            else if (i ==  8) {val_this = GRAN_01_005  ; val_other = Other.GRAN_01_005  ; param_name = "Гран. состав: 0,10 - 0,05 мм";}
            else if (i ==  9) {val_this = GRAN_005_001 ; val_other = Other.GRAN_005_001 ; param_name = "Гран. состав: 0,05 - 0,01 мм";}
            else if (i == 10) {val_this = GRAN_001_0005; val_other = Other.GRAN_001_0005; param_name = "Гран. состав: 0,01-0,005 мм";}
            else if (i == 11) {val_this = GRAN_m0005   ; val_other = Other.GRAN_m0005   ; param_name = "Гран. состав: < 0,005 мм";}

            else if (i == 12) {val_this = RO_S         ; val_other = Other.RO_S         ; param_name = "Плотность частиц грунта, г/см3";}
            else if (i == 13) {val_this = RO           ; val_other = Other.RO           ; param_name = "Плотность грунта, г/см3";}
            else if (i == 14) {val_this = RO_D         ; val_other = Other.RO_D         ; param_name = "Плотность сухого грунта, г/см3";}

            else if (i == 15) {val_this = PORIST_N     ; val_other = Other.PORIST_N     ; param_name = "Пористость (%)";}
            else if (i == 16) {val_this = PORIST_E     ; val_other = Other.PORIST_E     ; param_name = "Коэф. пористости";}
            else if (i == 17) {val_this = WLAZHN_W     ; val_other = Other.WLAZHN_W     ; param_name = "Влажность, %";}
            else if (i == 18) {val_this = WLAZHN_G     ; val_other = Other.WLAZHN_G     ; param_name = "Степень влажности";}

            else if (i == 19) {val_this = PLAST_GR_TEK ; val_other = Other.PLAST_GR_TEK ; param_name = "пределы пластичности (%): граница текучести";}
            else if (i == 20) {val_this = PLAST_GR_RAS ; val_other = Other.PLAST_GR_RAS ; param_name = "пределы пластичности (%): граница раскатывания";}
            else if (i == 21) {val_this = PLAST_IP     ; val_other = Other.PLAST_IP     ; param_name = "число пластичности Ip";}
            else if (i == 22) {val_this = PLAST_IL     ; val_other = Other.PLAST_IL     ; param_name = "показатель текучести IL";}

            else if (i == 23) {val_this = ORG_CONT     ; val_other = Other.ORG_CONT     ; param_name = "содержание органического вещества";}
            else if (i == 24) {val_this = STRAT_IDX    ; val_other = Other.STRAT_IDX    ; param_name = "стратиграфический индекс";}
            else if (i == 25) {val_this = IGE_NO       ; val_other = Other.IGE_NO       ; param_name = "номер ИГЭ";}
            else if (i == 26) {val_this = GRWATER_DEEP ; val_other = Other.GRWATER_DEEP ; param_name = "глубина грунтовых вод";}
            else if (i == 27) {val_this = BUILD_PRESS  ; val_other = Other.BUILD_PRESS  ; param_name = "давление от здания";}
            else if (i == 28) {val_this = COTL_DEEP    ; val_other = Other.COTL_DEEP    ; param_name = "глубина котлована";}

            else if (i == 29) {val_this = SKALN_SIGMA_SZH ; val_other = Other.SKALN_SIGMA_SZH ; param_name = "скальн. предел прочн. сж."  ;}
            else if (i == 30) {val_this = SKALN_SIGMA_RAST; val_other = Other.SKALN_SIGMA_RAST; param_name = "скальн. предел прочн. раст.";}

            else if (i == 31) {val_this = NATURAL_PRESSURE; val_other = Other.NATURAL_PRESSURE; param_name = "величины бытового давл.";}

            else break;

            // собственно сравнение
/*
            bool is_equal = true ;
            if (TVoidValueWork::HasValue (val_this) && TVoidValueWork::HasValue (val_other)) // если оба числа содержат значения - сравниваем
            {
                if (val_this != val_other) is_equal = false;
            }
            else if ((!TVoidValueWork::HasValue (val_this)) && (!TVoidValueWork::HasValue (val_other))) ; // если оба числа НЕ содержат значения - пропускаем
            else if ((!TVoidValueWork::HasValue (val_this)) && (val_other == 0.0                     )) ; // если оба числа НЕ содержат значения - пропускаем
            else if ((val_this == 0.0                     ) && (!TVoidValueWork::HasValue (val_other))) ; // если оба числа НЕ содержат значения - пропускаем
            else is_equal = false; // иначе элементы не равны
*/
            bool is_equal = IsPhysicalValuesEqual (val_this, val_other);

            if (!is_equal)
            {
                IsEqual = false;
                DiffText = DiffText + "Не совпадают " + param_name + ": 1-" + QString::number(val_this) + " 2-" + QString::number(val_other) + "\n";
                break;
            }

            i ++ ;
        }

        if (PRS3_FCE_ReportFileName != Other.PRS3_FCE_ReportFileName) {IsEqual = false; DiffText = DiffText + "Не совпадают назв. отчёта: 1-" + PRS3_FCE_ReportFileName + " 2-" + Other.PRS3_FCE_ReportFileName + "\n";}
        if (PRS3_FC_ReportFileName  != Other.PRS3_FC_ReportFileName ) {IsEqual = false; DiffText = DiffText + "Не совпадают назв. отчёта: 1-" + PRS3_FC_ReportFileName  + " 2-" + Other.PRS3_FC_ReportFileName  + "\n";}
        if (PRS3_E_ReportFileName   != Other.PRS3_E_ReportFileName  ) {IsEqual = false; DiffText = DiffText + "Не совпадают назв. отчёта: 1-" + PRS3_E_ReportFileName   + " 2-" + Other.PRS3_E_ReportFileName   + "\n";}
        if (PRS3_CU_ReportFileName  != Other.PRS3_CU_ReportFileName ) {IsEqual = false; DiffText = DiffText + "Не совпадают назв. отчёта: 1-" + PRS3_CU_ReportFileName  + " 2-" + Other.PRS3_CU_ReportFileName  + "\n";}
        if (PRS3_ReportFileName     != Other.PRS3_ReportFileName    ) {IsEqual = false; DiffText = DiffText + "Не совпадают назв. отчёта: 1-" + PRS3_ReportFileName     + " 2-" + Other.PRS3_ReportFileName     + "\n";}

        if (CMPRS_ReportFileName    != Other.CMPRS_ReportFileName   ) {IsEqual = false; DiffText = DiffText + "Не совпадают назв. отчёта: 1-" + CMPRS_ReportFileName    + " 2-" + Other.CMPRS_ReportFileName    + "\n";}

        if (SHEAR_ReportFileName    != Other.SHEAR_ReportFileName   ) {IsEqual = false; DiffText = DiffText + "Не совпадают назв. отчёта: 1-" + SHEAR_ReportFileName    + " 2-" + Other.SHEAR_ReportFileName    + "\n";}

        if (FROZENCMPRS_ReportFileName != Other.FROZENCMPRS_ReportFileName) {IsEqual = false; DiffText = DiffText + "Не совпадают назв. отчёта: 1-" + FROZENCMPRS_ReportFileName + " 2-" + Other.FROZENCMPRS_ReportFileName + "\n";}
        if (ReportFileNames         != Other.ReportFileNames        ) {IsEqual = false; DiffText = DiffText + "Не совпадают списки названий отчётов 1 и 2" + "\n";}

        if (PRS3_EXPERIMENT_DATA_CNT        != Other.PRS3_EXPERIMENT_DATA_CNT       ) {IsEqual = false; DiffText = DiffText + "Разное число эксп. трёхосн.: 1-"      + QString::number(PRS3_EXPERIMENT_DATA_CNT       ) + " 2-" + QString::number(Other.PRS3_EXPERIMENT_DATA_CNT       ) + "\n";}
        if (CMPRS_EXPERIMENT_DATA_CNT       != Other.CMPRS_EXPERIMENT_DATA_CNT      ) {IsEqual = false; DiffText = DiffText + "Разное число эксп. компрес.: 1-"      + QString::number(CMPRS_EXPERIMENT_DATA_CNT      ) + " 2-" + QString::number(Other.CMPRS_EXPERIMENT_DATA_CNT      ) + "\n";}
        if (SHEAR_EXPERIMENT_DATA_CNT       != Other.SHEAR_EXPERIMENT_DATA_CNT      ) {IsEqual = false; DiffText = DiffText + "Разное число эксп. срезов.: 1-"       + QString::number(SHEAR_EXPERIMENT_DATA_CNT      ) + " 2-" + QString::number(Other.SHEAR_EXPERIMENT_DATA_CNT      ) + "\n";}
        if (FROZENCMPRS_EXPERIMENT_DATA_CNT != Other.FROZENCMPRS_EXPERIMENT_DATA_CNT) {IsEqual = false; DiffText = DiffText + "Разное число эксп. мерзл. компр.: 1-" + QString::number(FROZENCMPRS_EXPERIMENT_DATA_CNT) + " 2-" + QString::number(Other.FROZENCMPRS_EXPERIMENT_DATA_CNT) + "\n";}
        if (EXPERIMENT_DATA_CNT             != Other.EXPERIMENT_DATA_CNT            ) {IsEqual = false; DiffText = DiffText + "Не совпадают списки 1 и 2 количества экспериментов по типам" + "\n";}
    }

}
//TDBTableRecordProba;
;




class TDBTableExperimentMetaData_Prs3 ;
class TDBTableExperimentMetaData_Shear;
class TDBTableExperimentMetaData_Cmprs;
class TDBTableExperimentMetaData_FrozenCmprs;
class TDBTableExperimentMetaData_Universal;


/*------------------------------------------------------------------*/
/**         @class TDBTableRecordObrazec
 * @brief тип, содержащий данные образца (кольца), которые
 *     сохраняются в базе данных
<!----------------------------------------------------------------->*/
class TDBTableRecordObrazec : public TBaseRecordSpecimen
{
public:

/* !!!ATT!!! 01.02.2022 г. Теперь этот фрагмент содержится в базовом классе
             Если всё будет работать, то отсюда можно его удалять
    int       ID             ; ///< ID - внутренний уникальный идентификатор образца
    int       OBRAZEC_NO     ; ///< номер образца
    double    BEGIN_SIZE_H   ; ///< размер образца (высота ) в метрах до проведения эксперимента
    double    BEGIN_SIZE_DIAM; ///< размер образца (диаметр) в метрах до проведения эксперимента
    QString   DESCRIPTION    ; ///< пояснение
    QDateTime DATE           ; ///< дата проведения эксперимента над данным образцом

    double    NATURAL_PRESSURE; ///< Давление от собственного веса грунта (бытовое давление) (кПа)

    TDBTableRecordProba PROBA_DATA; ///< Данные пробы, к которой относится (из которой вырезан) этот образец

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
*/

//  TDBTableRecordProba PROBA_DATA; ///< Данные пробы, к которой относится (из которой вырезан) этот образец
/*
    // тип для кода состояния "данные эксперимента/обработка"
    // (такой код у образца должен быть для каждого типа эксперимента)
    typedef enum TExpDataAndProcessState
    {
        expprocNONE                           = 0, // у образца нет данных эксперимента
        expprocEXPERIMENT_DATA                = 1, // у образца есть данные эксперимента, но они ещё не использованы при обработке
//      expprocEXPERIMENT_DATA_AND_PROCESSING = 2, // у образца есть данные эксперимента и по ним уже проводилась обработка

        expprocStub = 0
    }
    TExpDataAndProcessState;

    TExpDataAndProcessState EXP_PROC_STATE_PRS3; // код состояния "данные эксперимента/обработка" для экспериментов трёхосного сжатия
*/
//  bool PRS3_IS_EXPERIMENT_DATA;
    bool PRS3_IS_CALCULATED_E   ;
    bool USED_IN_PROC_PRS3_FCE  ;
    bool USED_IN_PROC_PRS3_FC   ;
    bool USED_IN_PROC_PRS3_E    ;
    bool USED_IN_PROC_PRS3_CU   ;
    bool USED_IN_PROC_PRS3      ;
//  bool CMPRS_IS_EXPERIMENT_DATA;
    bool USED_IN_PROC_CMPRS     ;
//  bool SHEAR_IS_EXPERIMENT_DATA;
    bool USED_IN_PROC_SHEAR     ;
    bool USED_IN_PROC_FROZENCMPRS;
    TPropertyContainerBool USED_IN_PROC;

    bool IsUsedInAnyProcess ()
    {
        if (USED_IN_PROC_PRS3_FCE   ) return true;
        if (USED_IN_PROC_PRS3_FC    ) return true;
        if (USED_IN_PROC_PRS3_E     ) return true;
        if (USED_IN_PROC_PRS3_CU    ) return true;
        if (USED_IN_PROC_CMPRS      ) return true;
        if (USED_IN_PROC_SHEAR      ) return true;
        if (USED_IN_PROC_FROZENCMPRS) return true;

        if (IsUsedInProcessUniversal ()) return true ;

        return false;
    }

    bool IsUsedInProcessUniversal ()
    {
        for (int i=0; i<USED_IN_PROC.Count(); i++)
        {
            bool    get_result;
            QString name      = ""   ;
            bool    used_flag = false;
            QString descr     = ""   ;
            QString unit      = ""   ;
            get_result = USED_IN_PROC.Get (i, name, used_flag, descr, unit);
            if (get_result && used_flag) return true;
        }

        return false;
    }

    TDBTableExperimentMetaData_Prs3        *pEXPERIMENT_DATA_PRS3       ;
    TDBTableExperimentMetaData_Shear       *pEXPERIMENT_DATA_SHEAR      ;
    TDBTableExperimentMetaData_Cmprs       *pEXPERIMENT_DATA_CMPRS      ;
    TDBTableExperimentMetaData_FrozenCmprs *pEXPERIMENT_DATA_FROZENCMPRS;
    TPropertyContainerUniversal <TDBTableExperimentMetaData_Universal *> pEXPERIMENT_DATA;

    bool PRS3_IS_EXPERIMENT_DATA        () const;
    bool CMPRS_IS_EXPERIMENT_DATA       () const;
    bool SHEAR_IS_EXPERIMENT_DATA       () const;
    bool FROZENCMPRS_IS_EXPERIMENT_DATA () const;
    bool IS_EXPERIMENT_DATA_ByType      (QString aExperimentTypeName) const;
    bool IS_EXPERIMENT_DATA_AnyType     () const;


    TDBTableRecordObrazec ()
    {
        ID              = -1 ; ///< ID - внутренний уникальный идентификатор образца
        OBRAZEC_NO      = 0  ; ///< номер образца
        BEGIN_SIZE_H    = 0.0; ///< размер образца (высота ) до проведения эксперимента
        BEGIN_SIZE_DIAM = 0.0; ///< размер образца (диаметр) до проведения эксперимента
        DESCRIPTION     = "" ; ///< пояснение
        DATE            = QDateTime::currentDateTime (); ///< дата проведения эксперимента над данным образцом

        TVoidValueWork :: SetNoValue (NATURAL_PRESSURE); ///< Давление от собственного веса грунта (бытовое давление) (kPa)

        TVoidValueWork :: SetNoValue (GRAN_P10     );
        TVoidValueWork :: SetNoValue (GRAN_10_5    );
        TVoidValueWork :: SetNoValue (GRAN_5_2     );
        TVoidValueWork :: SetNoValue (GRAN_2_1     );
        TVoidValueWork :: SetNoValue (GRAN_1_05    );
        TVoidValueWork :: SetNoValue (GRAN_05_025  );
        TVoidValueWork :: SetNoValue (GRAN_025_01  );
        TVoidValueWork :: SetNoValue (GRAN_01_005  );
        TVoidValueWork :: SetNoValue (GRAN_005_001 );
        TVoidValueWork :: SetNoValue (GRAN_001_0005);
        TVoidValueWork :: SetNoValue (GRAN_m0005   );

        TVoidValueWork :: SetNoValue (RO_S         );
        TVoidValueWork :: SetNoValue (RO           );
        TVoidValueWork :: SetNoValue (RO_D         );

        TVoidValueWork :: SetNoValue (PORIST_N     );
        TVoidValueWork :: SetNoValue (PORIST_E     );
        TVoidValueWork :: SetNoValue (WLAZHN_W     );
        TVoidValueWork :: SetNoValue (WLAZHN_G     );

        TVoidValueWork :: SetNoValue (PLAST_GR_TEK );
        TVoidValueWork :: SetNoValue (PLAST_GR_RAS );
        TVoidValueWork :: SetNoValue (PLAST_IP     );
        TVoidValueWork :: SetNoValue (PLAST_IL     );

        TVoidValueWork :: SetNoValue (ORG_CONT     );
        TVoidValueWork :: SetNoValue (STRAT_IDX    );
        TVoidValueWork :: SetNoValue (IGE_NO       );
        TVoidValueWork :: SetNoValue (GRWATER_DEEP );
        TVoidValueWork :: SetNoValue (BUILD_PRESS  );
        TVoidValueWork :: SetNoValue (COTL_DEEP    );

        TVoidValueWork :: SetNoValue (SKALN_SIGMA_SZH );    ///< предел прочности скального грунта, сжатие
        TVoidValueWork :: SetNoValue (SKALN_SIGMA_RAST);    ///< предел прочности скального грунта, растяжение

//      EXP_PROC_STATE_PRS3 = expprocNONE; ///< код состояния "данные эксперимента/обработка" для экспериментов трёхосного сжатия
//      PRS3_IS_EXPERIMENT_DATA = false;
        PRS3_IS_CALCULATED_E    = false;
        USED_IN_PROC_PRS3_FCE   = false;
        USED_IN_PROC_PRS3_FC    = false;
        USED_IN_PROC_PRS3_E     = false;
        USED_IN_PROC_PRS3_CU    = false;
        USED_IN_PROC_PRS3       = false;
        USED_IN_PROC_CMPRS       = false;
        USED_IN_PROC_SHEAR       = false;
        USED_IN_PROC_FROZENCMPRS = false;
        USED_IN_PROC.Clear ();

        pEXPERIMENT_DATA_PRS3        = (TDBTableExperimentMetaData_Prs3        *) 0;
        pEXPERIMENT_DATA_SHEAR       = (TDBTableExperimentMetaData_Shear       *) 0;
        pEXPERIMENT_DATA_CMPRS       = (TDBTableExperimentMetaData_Cmprs       *) 0;
        pEXPERIMENT_DATA_FROZENCMPRS = (TDBTableExperimentMetaData_FrozenCmprs *) 0;
        pEXPERIMENT_DATA.Clear ();

    }
    virtual ~TDBTableRecordObrazec () {}

    void ClearExperimentDataElements ();

    void CompareWith (TDBTableRecordObrazec &Other, bool &IsEqual, QString &DiffText)
    {
        IsEqual = true ;
        DiffText = "";

        if (ID              != Other.ID             ) {IsEqual = false; DiffText = DiffText + "Не совпадают ID: 1-"        + QString::number(ID             ) + " 2-" + QString::number(Other.ID             ) + "\n";}
        if (OBRAZEC_NO      != Other.OBRAZEC_NO     ) {IsEqual = false; DiffText = DiffText + "Не совпадают № образца: 1-" + QString::number(OBRAZEC_NO     ) + " 2-" + QString::number(Other.OBRAZEC_NO     ) + "\n";}
        if (BEGIN_SIZE_H    != Other.BEGIN_SIZE_H   ) {IsEqual = false; DiffText = DiffText + "Не совпадают высоты: 1-"    + QString::number(BEGIN_SIZE_H   ) + " 2-" + QString::number(Other.BEGIN_SIZE_H   ) + "\n";}
        if (BEGIN_SIZE_DIAM != Other.BEGIN_SIZE_DIAM) {IsEqual = false; DiffText = DiffText + "Не совпадают диам.: 1-"     + QString::number(BEGIN_SIZE_DIAM) + " 2-" + QString::number(Other.BEGIN_SIZE_DIAM) + "\n";}
        if (DESCRIPTION     != Other.DESCRIPTION    ) {IsEqual = false; DiffText = DiffText + "Не совпадают описания: 1-"  + DESCRIPTION                      + " 2-" + Other.DESCRIPTION                      + "\n";}

        if (DATE.date() != Other.DATE.date()) {IsEqual = false; DiffText = DiffText + "Не совпадают даты: 1-"  + DATE.toString () + " 2-" + Other.DATE.toString () + "\n";}

//      это сравнение отсюда перенесено ниже, туда, где сравниваются параметры типа double
//      if (NATURAL_PRESSURE != Other.NATURAL_PRESSURE) {IsEqual = false; DiffText = DiffText + "Не совпадают величины бытового давл.: 1-" + NATURAL_PRESSURE + " 2-" + Other.NATURAL_PRESSURE + "\n";}

        int i = 1;
        while (true )
        {
            double val_this, val_other;
            QString param_name = "";

            // выбор параметра для сравнения
            if (0);

            else if (i ==  1) {val_this = GRAN_P10     ; val_other = Other.GRAN_P10     ; param_name = "Гран. состав: > 10 мм";}
            else if (i ==  2) {val_this = GRAN_10_5    ; val_other = Other.GRAN_10_5    ; param_name = "Гран. состав: 10 - 5 мм";}
            else if (i ==  3) {val_this = GRAN_5_2     ; val_other = Other.GRAN_5_2     ; param_name = "Гран. состав: 5 - 2 мм";}
            else if (i ==  4) {val_this = GRAN_2_1     ; val_other = Other.GRAN_2_1     ; param_name = "Гран. состав: 2 - 1 мм";}
            else if (i ==  5) {val_this = GRAN_1_05    ; val_other = Other.GRAN_1_05    ; param_name = "Гран. состав: 1 - 0,5 мм";}
            else if (i ==  6) {val_this = GRAN_05_025  ; val_other = Other.GRAN_05_025  ; param_name = "Гран. состав: 0,5 - 0,25 мм";}
            else if (i ==  7) {val_this = GRAN_025_01  ; val_other = Other.GRAN_025_01  ; param_name = "Гран. состав: 0,25 - 0,10 мм";}
            else if (i ==  8) {val_this = GRAN_01_005  ; val_other = Other.GRAN_01_005  ; param_name = "Гран. состав: 0,10 - 0,05 мм";}
            else if (i ==  9) {val_this = GRAN_005_001 ; val_other = Other.GRAN_005_001 ; param_name = "Гран. состав: 0,05 - 0,01 мм";}
            else if (i == 10) {val_this = GRAN_001_0005; val_other = Other.GRAN_001_0005; param_name = "Гран. состав: 0,01-0,005 мм";}
            else if (i == 11) {val_this = GRAN_m0005   ; val_other = Other.GRAN_m0005   ; param_name = "Гран. состав: < 0,005 мм";}

            else if (i == 12) {val_this = RO_S         ; val_other = Other.RO_S         ; param_name = "Плотность частиц грунта, г/см3";}
            else if (i == 13) {val_this = RO           ; val_other = Other.RO           ; param_name = "Плотность грунта, г/см3";}
            else if (i == 14) {val_this = RO_D         ; val_other = Other.RO_D         ; param_name = "Плотность сухого грунта, г/см3";}

            else if (i == 15) {val_this = PORIST_N     ; val_other = Other.PORIST_N     ; param_name = "Пористость (%)";}
            else if (i == 16) {val_this = PORIST_E     ; val_other = Other.PORIST_E     ; param_name = "Коэф. пористости";}
            else if (i == 17) {val_this = WLAZHN_W     ; val_other = Other.WLAZHN_W     ; param_name = "Влажность, %";}
            else if (i == 18) {val_this = WLAZHN_G     ; val_other = Other.WLAZHN_G     ; param_name = "Степень влажности";}

            else if (i == 19) {val_this = PLAST_GR_TEK ; val_other = Other.PLAST_GR_TEK ; param_name = "пределы пластичности (%): граница текучести";}
            else if (i == 20) {val_this = PLAST_GR_RAS ; val_other = Other.PLAST_GR_RAS ; param_name = "пределы пластичности (%): граница раскатывания";}
            else if (i == 21) {val_this = PLAST_IP     ; val_other = Other.PLAST_IP     ; param_name = "число пластичности Ip";}
            else if (i == 22) {val_this = PLAST_IL     ; val_other = Other.PLAST_IL     ; param_name = "показатель текучести IL";}

            else if (i == 23) {val_this = ORG_CONT     ; val_other = Other.ORG_CONT     ; param_name = "содержание органического вещества";}
            else if (i == 24) {val_this = STRAT_IDX    ; val_other = Other.STRAT_IDX    ; param_name = "стратиграфический индекс";}
            else if (i == 25) {val_this = IGE_NO       ; val_other = Other.IGE_NO       ; param_name = "номер ИГЭ";}
            else if (i == 26) {val_this = GRWATER_DEEP ; val_other = Other.GRWATER_DEEP ; param_name = "глубина грунтовых вод";}
            else if (i == 27) {val_this = BUILD_PRESS  ; val_other = Other.BUILD_PRESS  ; param_name = "давление от здания";}
            else if (i == 28) {val_this = COTL_DEEP    ; val_other = Other.COTL_DEEP    ; param_name = "глубина котлована";}

            else if (i == 29) {val_this = SKALN_SIGMA_SZH ; val_other = Other.SKALN_SIGMA_SZH ; param_name = "скальн. предел прочн. сж."  ;}
            else if (i == 30) {val_this = SKALN_SIGMA_RAST; val_other = Other.SKALN_SIGMA_RAST; param_name = "скальн. предел прочн. раст.";}

            else if (i == 31) {val_this = NATURAL_PRESSURE; val_other = Other.NATURAL_PRESSURE; param_name = "величины бытового давл.";}

            else break;

            // собственно сравнение
            bool is_equal = IsPhysicalValuesEqual (val_this, val_other);

            if (!is_equal)
            {
                IsEqual = false;
                DiffText = DiffText + "Не совпадают " + param_name + ": 1-" + QString::number(val_this) + " 2-" + QString::number(val_other) + "\n";
                break;
            }

            i ++ ;
        }

        if (USED_IN_PROC_PRS3_FCE != Other.USED_IN_PROC_PRS3_FCE) {IsEqual = false; DiffText = DiffText + "Разные признаки исп. в обраб. трёхосн. (fi, c, e): 1-" + (USED_IN_PROC_PRS3_FCE ? "1" : "0") + " 2-" + (Other.USED_IN_PROC_PRS3_FCE ? "1" : "0") + "\n";}
        if (USED_IN_PROC_PRS3_FC  != Other.USED_IN_PROC_PRS3_FC ) {IsEqual = false; DiffText = DiffText + "Разные признаки исп. в обраб. трёхосн. (fi, c): 1-"    + (USED_IN_PROC_PRS3_FC  ? "1" : "0") + " 2-" + (Other.USED_IN_PROC_PRS3_FC  ? "1" : "0") + "\n";}
        if (USED_IN_PROC_PRS3_E   != Other.USED_IN_PROC_PRS3_E  ) {IsEqual = false; DiffText = DiffText + "Разные признаки исп. в обраб. трёхосн. (e): 1-"        + (USED_IN_PROC_PRS3_E   ? "1" : "0") + " 2-" + (Other.USED_IN_PROC_PRS3_E   ? "1" : "0") + "\n";}
        if (USED_IN_PROC_PRS3_CU  != Other.USED_IN_PROC_PRS3_CU ) {IsEqual = false; DiffText = DiffText + "Разные признаки исп. в обраб. трёхосн. Cu: 1-"         + (USED_IN_PROC_PRS3_CU  ? "1" : "0") + " 2-" + (Other.USED_IN_PROC_PRS3_CU  ? "1" : "0") + "\n";}
        if (USED_IN_PROC_PRS3     != Other.USED_IN_PROC_PRS3    ) {IsEqual = false; DiffText = DiffText + "Разные признаки исп. в обраб. трёхосн.: 1-"            + (USED_IN_PROC_PRS3     ? "1" : "0") + " 2-" + (Other.USED_IN_PROC_PRS3     ? "1" : "0") + "\n";}
        if (USED_IN_PROC_CMPRS    != Other.USED_IN_PROC_CMPRS   ) {IsEqual = false; DiffText = DiffText + "Разные признаки исп. в обраб. компресс.: 1-"           + (USED_IN_PROC_CMPRS    ? "1" : "0") + " 2-" + (Other.USED_IN_PROC_CMPRS    ? "1" : "0") + "\n";}
        if (USED_IN_PROC_SHEAR    != Other.USED_IN_PROC_SHEAR   ) {IsEqual = false; DiffText = DiffText + "Разные признаки исп. в обраб. сдвиг.: 1-"              + (USED_IN_PROC_SHEAR    ? "1" : "0") + " 2-" + (Other.USED_IN_PROC_SHEAR    ? "1" : "0") + "\n";}
        if (USED_IN_PROC_FROZENCMPRS != Other.USED_IN_PROC_FROZENCMPRS) {IsEqual = false; DiffText = DiffText + "Разные признаки исп. в обраб. мерзл. компр.: 1-" + (USED_IN_PROC_FROZENCMPRS ? "1" : "0") + " 2-" + (Other.USED_IN_PROC_FROZENCMPRS ? "1" : "0") + "\n";}
        if (USED_IN_PROC          != Other.USED_IN_PROC         ) {IsEqual = false; DiffText = DiffText + "Разные 1 и 2 списки признаков исп. в обработках по типам" + "\n";}
    }

}
//TDBTableRecordObrazec;
;
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/**         @class TDBTableExperimentMetaData_Common
 *  @brief тип, содержащий общие параметры описателя данных
 *  эксперимента, то есть, те параметры, которые относятся к
 *  экспериментам всех типов (и трёхосного сжатию и одноосного и
 *  плоскостного среза и т.д.)
<!----------------------------------------------------------------->*/
class TDBTableExperimentMetaData_Common
{
public:

    int       ID             ; ///< ID - внутренний уникальный идентификатор описателя эксперимента

    TDBTableRecordObrazec OBRAZEC_DATA; ///< Данные образца, над которым произведён эксперимент

    QDateTime DATE           ; ///< дата проведения данного эксперимента
    QString   GRUNT_STATE    ; ///< состояние грунта
    QString   EQUIPMENT      ; ///< оборудование, на котором проводился эксперимент
    QString   DESCRIPTION    ; ///< пояснение

    int       DATASOURCE_TYPE; ///< тип источника данных (код типа)

    enum TDataSourceType
    {
        dstLIGA_AUTO       = 0,
        dstLIGA_FILE       = 0,
        dstGEOTEK_FILE     = 1,
        dstGIESA_FILE      = 2,
        dstCSV_FILE        = 3,
        dstGEOMATION_FILE  = 4,
        dstCOPY_FROM_TABLE = 5,
        dstMANUAL          = 6,

        dstDATASOURCE_TYPES_COUNT = 7,

        dstStub = -1
    };

    /// дополнительные параметры источника данных. Зависят от типа

    /// Для источников данных типа "Файл выгрузки Лига":
    /// DATASOURCE_SETTINGS01 - имя файла в хранилище программы
    /// DATASOURCE_SETTINGS02 - имя исходного файла выгрузки, из
    ///                         которого производился импорт в программу

    /// Для источников данных типа "Файл выгрузки ГеоТек":
    /// DATASOURCE_SETTINGS01 - имя файла в хранилище программы
    /// DATASOURCE_SETTINGS02 - имя исходного файла выгрузки, из
    ///                         которого производился импорт в программу

    /// Для источников данных типа "Файл csv"
    /// DATASOURCE_SETTINGS01 - имя файла в хранилище программы
    /// DATASOURCE_SETTINGS02 - имя исходного файла выгрузки, из
    ///                         которого производился импорт в программу
    /// DATASOURCE_SETTINGS03 - название описателя формата (имя xml-файла
    ///                         или секции в едином xml-файле, где содержатся
    ///                         все параметры формата, позволяющие извлечь
    ///                         данные из файла-источника данных)
    /// DATASOURCE_SETTINGS04 - строка, в которой записаны условия использования
    ///                         строк файла-источника данных (вида
    ///                         "ALL", "Start;BOF;Stop;1250;Filter;5;CTC")
    QString   DATASOURCE_SETTINGS01;
    QString   DATASOURCE_SETTINGS02;
    QString   DATASOURCE_SETTINGS03;
    QString   DATASOURCE_SETTINGS04;
    QString   DATASOURCE_SETTINGS05;

    TDBTableExperimentMetaData_Common ()
    {
        ID              = 0  ; ///< ID - внутренний уникальный идентификатор описателя эксперимента
        DATE            = QDateTime::currentDateTime ();; ///< дата проведения данного эксперимента
        GRUNT_STATE     = "" ; ///< состояние грунта
        EQUIPMENT       = "" ; ///< оборудование, на котором проводился эксперимент
        DESCRIPTION     = "" ; ///< пояснение

        DATASOURCE_TYPE = 0  ; ///< тип источника данных (код типа)

        DATASOURCE_SETTINGS01 = "";
        DATASOURCE_SETTINGS02 = "";
        DATASOURCE_SETTINGS03 = "";
        DATASOURCE_SETTINGS04 = "";
        DATASOURCE_SETTINGS05 = "";
    }
   ~TDBTableExperimentMetaData_Common () {}

    void CompareWith (TDBTableExperimentMetaData_Common &Other, bool &IsEqual, QString &DiffText)
    {
        IsEqual = true ;
        DiffText = "";

//      if (ID          != Other.ID         ) {IsEqual = false; DiffText = DiffText + "Не совпадают ID: 1-"                + QString::number(ID) + " 2-" + QString::number(Other.ID) + "\n";}
        if (GRUNT_STATE != Other.GRUNT_STATE) {IsEqual = false; DiffText = DiffText + "Не совпадают состояния грунта: 1-"  + GRUNT_STATE         + " 2-" + Other.GRUNT_STATE + "\n";}
        if (EQUIPMENT   != Other.EQUIPMENT  ) {IsEqual = false; DiffText = DiffText + "Не совпадают типы оборудования: 1-" + EQUIPMENT           + " 2-" + Other.EQUIPMENT   + "\n";}
        if (DESCRIPTION != Other.DESCRIPTION) {IsEqual = false; DiffText = DiffText + "Не совпадают пояснения: 1-"         + DESCRIPTION         + " 2-" + Other.DESCRIPTION + "\n";}

        if (DATE.date() != Other.DATE.date()) {IsEqual = false; DiffText = DiffText + "Не совпадают даты: 1-" + DATE.toString() + " 2-" + Other.DATE.toString() + "\n";}

        if (DATASOURCE_TYPE != Other.DATASOURCE_TYPE) {IsEqual = false; DiffText = DiffText + "Не совпадают типы источника данных\n";}

        if (DATASOURCE_SETTINGS01 != Other.DATASOURCE_SETTINGS01) {IsEqual = false; DiffText = DiffText + "Разные описания 01 источника данных: 1-" + DATASOURCE_SETTINGS01 + " 2-" + Other.DATASOURCE_SETTINGS01 + "\n";}
        if (DATASOURCE_SETTINGS02 != Other.DATASOURCE_SETTINGS02) {IsEqual = false; DiffText = DiffText + "Разные описания 02 источника данных: 1-" + DATASOURCE_SETTINGS02 + " 2-" + Other.DATASOURCE_SETTINGS02 + "\n";}
        if (DATASOURCE_SETTINGS03 != Other.DATASOURCE_SETTINGS03) {IsEqual = false; DiffText = DiffText + "Разные описания 03 источника данных: 1-" + DATASOURCE_SETTINGS03 + " 2-" + Other.DATASOURCE_SETTINGS03 + "\n";}
        if (DATASOURCE_SETTINGS04 != Other.DATASOURCE_SETTINGS04) {IsEqual = false; DiffText = DiffText + "Разные описания 04 источника данных: 1-" + DATASOURCE_SETTINGS04 + " 2-" + Other.DATASOURCE_SETTINGS04 + "\n";}
        if (DATASOURCE_SETTINGS05 != Other.DATASOURCE_SETTINGS05) {IsEqual = false; DiffText = DiffText + "Разные описания 05 источника данных: 1-" + DATASOURCE_SETTINGS05 + " 2-" + Other.DATASOURCE_SETTINGS05 + "\n";}

        if (!DiffText.isEmpty ()) DiffText = QString ("Общие параметры описателя данных эксперимента 1 (ID=") + QString::number (ID) +
                                             QString (") не совпадают с данными описателя 2 (") + QString::number (Other.ID) + QString (")") +
                                             QString ("\n") + DiffText;
    }

};
//TDBTableExperimentMetaData_Common;


/*------------------------------------------------------------------*/
/*
typedef enum
{
    nn_kn_kd_NN = 0,
    nn_kn_kd_KN = 1,
    nn_kn_kd_KD = 2,

    nn_kn_kd_Stub = -1
}
TNN_KN_KD;
*/
/*------------------------------------------------------------------*/

#ifdef __DELETED_FRAGMENT__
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
#endif /*__DELETED_FRAGMENT__*/

/*------------------------------------------------------------------*/
/**         @class TDBTableExperimentMetaData_Prs3
 *  @brief тип, содержащий описатель данных эксперимента трёхосного
 * сжатию
<!----------------------------------------------------------------->*/
//typedef struct TDBTableRecordMetaDataPrs3
class TDBTableExperimentMetaData_Prs3
{
public:
    TDBTableExperimentMetaData_Common CDATA;

    TNN_KN_KD NN_KN_KD;

    double SIGMA3;

    TDBTableExperimentMetaData_Prs3 ()
    {
//      NN_KN_KD = 0;
        NN_KN_KD.Clear ();
        SIGMA3 = 0.0;
    }
// ~TDBTableExperimentMetaData_Prs3 () {}

    void CompareWith (TDBTableExperimentMetaData_Prs3 &Other, bool &IsEqual, QString &DiffText)
    {
        QString diff_text_common = "";

        IsEqual = true ;
        DiffText = "";

        CDATA.CompareWith (Other.CDATA, IsEqual, diff_text_common);

//      if (NN_KN_KD != Other.NN_KN_KD) {IsEqual = false; DiffText = DiffText + "Не совпадают коды НН/КН/КД: 1-" + QString::number(NN_KN_KD) + " 2-" + QString::number(Other.NN_KN_KD) + "\n";}
//      if (SIGMA3   != Other.SIGMA3  ) {IsEqual = false; DiffText = DiffText + "Не совпадают значения Sigma3: 1-"        + QString::number(SIGMA3  ) + " 2-" + QString::number(Other.SIGMA3  ) + "\n";}
        if (!NN_KN_KD.IsEqual (Other.NN_KN_KD)) {IsEqual = false; DiffText = DiffText + "Не совпадают коды НН/КН/КД: 1-" + QString::number(NN_KN_KD.GetValueInt()) + " 2-" + QString::number(Other.NN_KN_KD.GetValueInt()) + "\n";}
        if (SIGMA3   != Other.SIGMA3          ) {IsEqual = false; DiffText = DiffText + "Не совпадают значения Sigma3: 1-"        + QString::number(SIGMA3  ) + " 2-" + QString::number(Other.SIGMA3  ) + "\n";}

        if (!DiffText.isEmpty ()) DiffText = QString ("Описатель данных эксперимента трёхосн. 1 (ID=") + QString::number (CDATA.ID) +
                                             QString (") не совпадают с данными описателя 2 (") + QString::number (Other.CDATA.ID) + QString (")") +
                                             QString ("\n") + DiffText;

        if      ((!diff_text_common.isEmpty ()) && (!DiffText.isEmpty ())) DiffText = diff_text_common + "\n" + DiffText;
        else if ( !diff_text_common.isEmpty ()                           ) DiffText = diff_text_common;
        else if (                                   !DiffText.isEmpty () ) DiffText =                           DiffText;
        else                                                               DiffText = "";
    }

};
//TDBTableExperimentMetaData_Prs3;

/*------------------------------------------------------------------*/
/**         @class TDBTableExperimentMetaData_Cmprs
 *  @brief тип, содержащий описатель данных эксперимента
 *  компрессионного сжатию
<!----------------------------------------------------------------->*/
//typedef struct TDBTableRecordMetaDataCmprs
class TDBTableExperimentMetaData_Cmprs
{
public:
    TDBTableExperimentMetaData_Common CDATA;

    ///< @todo !!!ATT!!! перевести с констант на enum
    int DREN_TYPE; /**< код типа дренирования (0 - отсутствие дренирования,
                                               1 - одностороннее дренирование,
                                               2 - двустороннее дренирование) */
    int PRESS_TYPE; /**< код типа нагружения  (0 - нет данных,
                                               1 - ступенчатое нагружение,
                                               2 - постоянное давление) */
    double BETA;

    TDBTableExperimentMetaData_Cmprs ()
    {
        DREN_TYPE  = 0;
        PRESS_TYPE = 0;
        BETA = 0.0;
    }
// ~TDBTableExperimentMetaData_Cmprs () {}

    void CompareWith (TDBTableExperimentMetaData_Cmprs &Other, bool &IsEqual, QString &DiffText)
    {
        QString diff_text_common = "";

        IsEqual = true ;
        DiffText = "";

        CDATA.CompareWith (Other.CDATA, IsEqual, diff_text_common);

        if (DREN_TYPE  != Other.DREN_TYPE ) {IsEqual = false; DiffText = DiffText + "Не совпадают коды типа дренир.: 1-" + QString::number(DREN_TYPE ) + " 2-" + QString::number(Other.DREN_TYPE ) + "\n";}
        if (PRESS_TYPE != Other.PRESS_TYPE) {IsEqual = false; DiffText = DiffText + "Не совпадают коды типа нагруж.: 1-" + QString::number(PRESS_TYPE) + " 2-" + QString::number(Other.PRESS_TYPE) + "\n";}
        if (BETA       != Other.BETA      ) {IsEqual = false; DiffText = DiffText + "Не совпадают значения Beta: 1-"     + QString::number(BETA      ) + " 2-" + QString::number(Other.BETA      ) + "\n";}

        if (!DiffText.isEmpty ()) DiffText = QString ("Описатель данных эксперимента компресс. 1 (ID=") + QString::number (CDATA.ID) +
                                             QString (") не совпадают с данными описателя 2 (") + QString::number (Other.CDATA.ID) + QString (")") +
                                             QString ("\n") + DiffText;

        if      ((!diff_text_common.isEmpty ()) && (!DiffText.isEmpty ())) DiffText = diff_text_common + "\n" + DiffText;
        else if ( !diff_text_common.isEmpty ()                           ) DiffText = diff_text_common;
        else if (                                   !DiffText.isEmpty () ) DiffText =                           DiffText;
        else                                                               DiffText = "";
    }

};
//TDBTableExperimentMetaData_Cmprs;

/*------------------------------------------------------------------*/
/**         @class TDBTableExperimentMetaData_Shear
 *  @brief тип, содержащий описатель данных эксперимента
 *  одноплоскостного среза
<!----------------------------------------------------------------->*/
//typedef struct TDBTableRecordMetaDataSrez
class TDBTableExperimentMetaData_Shear
{
public:
    TDBTableExperimentMetaData_Common CDATA;

    TNN_KN_KD NN_KD;

    double SIGMA;

    TDBTableExperimentMetaData_Shear ()
    {
//      NN_KD = 0;
        NN_KD.Clear ();
        SIGMA = 0.0;
    }
// ~TDBTableExperimentMetaData_Shear () {}

    void CompareWith (TDBTableExperimentMetaData_Shear &Other, bool &IsEqual, QString &DiffText)
    {
        QString diff_text_common = "";

        IsEqual = true ;
        DiffText = "";

        CDATA.CompareWith (Other.CDATA, IsEqual, diff_text_common);

//      if (NN_KD != Other.NN_KD) {IsEqual = false; DiffText = DiffText + "Не совпадают коды НН/КД: 1-"     + QString::number(NN_KD) + " 2-" + QString::number(Other.NN_KD) + "\n";}
//      if (SIGMA != Other.SIGMA) {IsEqual = false; DiffText = DiffText + "Не совпадают значения Sigma: 1-" + QString::number(SIGMA) + " 2-" + QString::number(Other.SIGMA) + "\n";}
        if (!NN_KD.IsEqual (Other.NN_KD)) {IsEqual = false; DiffText = DiffText + "Не совпадают коды НН/КД: 1-"     + QString::number(NN_KD.GetValueInt()) + " 2-" + QString::number(Other.NN_KD.GetValueInt()) + "\n";}
        if (SIGMA != Other.SIGMA        ) {IsEqual = false; DiffText = DiffText + "Не совпадают значения Sigma: 1-" + QString::number(SIGMA)               + " 2-" + QString::number(Other.SIGMA              ) + "\n";}

        if (!DiffText.isEmpty ()) DiffText = QString ("Описатель данных эксперимента сдвига 1 (ID=") + QString::number (CDATA.ID) +
                                             QString (") не совпадают с данными описателя 2 (") + QString::number (Other.CDATA.ID) + QString (")") +
                                             QString ("\n") + DiffText;

        if      ((!diff_text_common.isEmpty ()) && (!DiffText.isEmpty ())) DiffText = diff_text_common + "\n" + DiffText;
        else if ( !diff_text_common.isEmpty ()                           ) DiffText = diff_text_common;
        else if (                                   !DiffText.isEmpty () ) DiffText =                           DiffText;
        else                                                               DiffText = "";
    }

};
//TDBTableExperimentMetaData_Shear;

/*------------------------------------------------------------------*/
/**         @class TDBTableExperimentMetaData_FrozenCmprs
 *  @brief тип, содержащий описатель данных эксперимента
 *  компрессионного сжатию мерзлых грунтов
<!----------------------------------------------------------------->*/
class TDBTableExperimentMetaData_FrozenCmprs
{
public:
    TDBTableExperimentMetaData_Common CDATA;

    ///< @todo !!!ATT!!! перевести с констант на enum
//  В ГОСТ 12248.10 (на 2021 г.) для этого вида испытаний не указываются типы дренирования
/*  int DREN_TYPE; / **< код типа дренирования (0 - отсутствие дренирования,
                                               1 - одностороннее дренирование,
                                               2 - двустороннее дренирование) */
//  В ГОСТ 12248.10 (на 2021 г.) для этого вида испытаний не указываются типа нагружения
/*  int PRESS_TYPE; / **< код типа нагружения  (0 - нет данных,
                                               1 - ступенчатое нагружение,
                                               2 - постоянное давление) */
    double  BETA       ;    /**< Beta, используемое при расчёте Ek (В соответствии с ГОСТ 12248.10 на 2021 г. всегда равно 0.8) */
    bool    IS_THAWING ;    /**< thawing - признак того, что проводилось нагружение с оттаиванием после 1-ой ступени */
    QString Temperature;    /**< Temperature - строка, описывающая температуру при проведении испытаний.
                                               Применена строка, а не число, так как, во-первых, может быть описана одна температура, а
                                               может быть несколько (например, "-10 / +0.5", а, во вторых, эти значения не используются
                                               при расчёте. Если нужно будет применять температуру в расчёте, то потребуется
                                               добавить поле типа double */

    TDBTableExperimentMetaData_FrozenCmprs () {ClearData ();}
// ~TDBTableExperimentMetaData_FrozenCmprs () {}

    void ClearData ()
    {
//      CDATA.ClearData ();    !!!ATT!!! можно сделать такой метод - очистку всего кроме ID

//      DREN_TYPE  = 0;
//      PRESS_TYPE = 0;
        BETA = 0.8;    // В соответствии с ГОСТ 12248.10 (на 2021 г.) Beta, используемое при расчёте Ek всегда равно 0.8
        IS_THAWING = false;
        Temperature = "";
    }

    void CompareWith (TDBTableExperimentMetaData_FrozenCmprs &Other, bool &IsEqual, QString &DiffText)
    {
        QString diff_text_common = "";

        IsEqual = true ;
        DiffText = "";

        CDATA.CompareWith (Other.CDATA, IsEqual, diff_text_common);

//      if (DREN_TYPE   != Other.DREN_TYPE  ) {IsEqual = false; DiffText = DiffText + "Не совпадают коды типа дренир.: 1-"   + QString::number(DREN_TYPE  ) + " 2-" + QString::number(Other.DREN_TYPE  ) + "\n";}
//      if (PRESS_TYPE  != Other.PRESS_TYPE ) {IsEqual = false; DiffText = DiffText + "Не совпадают коды типа нагруж.: 1-"   + QString::number(PRESS_TYPE ) + " 2-" + QString::number(Other.PRESS_TYPE ) + "\n";}
        if (BETA        != Other.BETA       ) {IsEqual = false; DiffText = DiffText + "Не совпадают значения Beta: 1-"       + QString::number(BETA       ) + " 2-" + QString::number(Other.BETA       ) + "\n";}
        if (IS_THAWING  != Other.IS_THAWING ) {IsEqual = false; DiffText = DiffText + "Не совпадают признаки оттаивания: 1-" + QString::number(IS_THAWING ) + " 2-" + QString::number(Other.IS_THAWING ) + "\n";}
        if (Temperature != Other.Temperature) {IsEqual = false; DiffText = DiffText + "Не совпадают температуры: 1-"         + Temperature                  + " 2-" + Other.Temperature                  + "\n";}

        if (!DiffText.isEmpty ()) DiffText = QString ("Описатель данных эксперимента компресс. 1 (ID=") + QString::number (CDATA.ID) +
                                             QString (") не совпадают с данными описателя 2 (") + QString::number (Other.CDATA.ID) + QString (")") +
                                             QString ("\n") + DiffText;

        if      ((!diff_text_common.isEmpty ()) && (!DiffText.isEmpty ())) DiffText = diff_text_common + "\n" + DiffText;
        else if ( !diff_text_common.isEmpty ()                           ) DiffText = diff_text_common;
        else if (                                   !DiffText.isEmpty () ) DiffText =                           DiffText;
        else                                                               DiffText = "";
    }

};
//TDBTableExperimentMetaData_FrozenCmprs;

#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/**         @class TDBTableExperimentMetaData_Slump
 *  @brief тип, содержащий описатель данных эксперимента
 *  определения свойств просадочности
<!----------------------------------------------------------------->*/
class TDBTableExperimentMetaData_Slump
{
public:
    TDBTableExperimentMetaData_Common CDATA;

    double  BETA       ;    /**< Beta, используемое при расчёте Ek (В соответствии с ГОСТ 12248.10 на 2021 г. всегда равно 0.8) */
    bool    IS_THAWING ;    /**< thawing - признак того, что проводилось нагружение с оттаиванием после 1-ой ступени */
    QString Temperature;    /**< Temperature - строка, описывающая температуру при проведении испытаний.
                                               Применена строка, а не число, так как, во-первых, может быть описана одна температура, а
                                               может быть несколько (например, "-10 / +0.5", а, во вторых, эти значения не используются
                                               при расчёте. Если нужно будет применять температуру в расчёте, то потребуется
                                               добавить поле типа double */

    TDBTableExperimentMetaData_Slump ()
    {
        BETA = 0.8;    // В соответствии с ГОСТ 12248.10 (на 2021 г.) Beta, используемое при расчёте Ek всегда равно 0.8
        IS_THAWING = false;
        Temperature = "";
    }
// ~TDBTableExperimentMetaData_Cmprs () {}

    void CompareWith (TDBTableExperimentMetaData_Slump &Other, bool &IsEqual, QString &DiffText)
    {
        QString diff_text_common = "";

        IsEqual = true ;
        DiffText = "";

        CDATA.CompareWith (Other.CDATA, IsEqual, diff_text_common);

        if (BETA        != Other.BETA       ) {IsEqual = false; DiffText = DiffText + "Не совпадают значения Beta: 1-"       + QString::number(BETA       ) + " 2-" + QString::number(Other.BETA       ) + "\n";}
        if (IS_THAWING  != Other.IS_THAWING ) {IsEqual = false; DiffText = DiffText + "Не совпадают признаки оттаивания: 1-" + QString::number(IS_THAWING ) + " 2-" + QString::number(Other.IS_THAWING ) + "\n";}
        if (Temperature != Other.Temperature) {IsEqual = false; DiffText = DiffText + "Не совпадают температуры: 1-"         + Temperature                  + " 2-" + Other.Temperature                  + "\n";}

        if (!DiffText.isEmpty ()) DiffText = QString ("Описатель данных эксперимента компресс. 1 (ID=") + QString::number (CDATA.ID) +
                                             QString (") не совпадают с данными описателя 2 (") + QString::number (Other.CDATA.ID) + QString (")") +
                                             QString ("\n") + DiffText;

        if      ((!diff_text_common.isEmpty ()) && (!DiffText.isEmpty ())) DiffText = diff_text_common + "\n" + DiffText;
        else if ( !diff_text_common.isEmpty ()                           ) DiffText = diff_text_common;
        else if (                                   !DiffText.isEmpty () ) DiffText =                           DiffText;
        else                                                               DiffText = "";
    }

};
//TDBTableExperimentMetaData_Slump;
#endif /*__DELETED_FRAGMENT__*/

/*------------------------------------------------------------------*/
/**         @class TDBTableExperimentMetaData_Universal
 *  @brief тип, содержащий универсальный описатель данных эксперимента
<!----------------------------------------------------------------->*/
class TDBTableExperimentMetaData_Universal
{
public:
    TDBTableExperimentMetaData_Common CDATA;

    TPropertyContainerDouble PropertiesDouble;
    TPropertyContainerString PropertiesString;
    TPropertyContainerInt    PropertiesInt   ;
    TPropertyContainerBool   PropertiesBool  ;

    TDBTableExperimentMetaData_Universal () {ClearData ();}
// ~TDBTableExperimentMetaData_Universal () {}

   void ClearData ()
   {
//      CDATA.ClearData ();    !!!ATT!!! можно сделать такой метод - очистку всего кроме ID

        PropertiesDouble.Clear ();
        PropertiesString.Clear ();
        PropertiesInt   .Clear ();
        PropertiesBool  .Clear ();
   }

    void CompareWith (TDBTableExperimentMetaData_Universal &Other, bool &IsEqual, QString &DiffText)
    {
        QString diff_text_common = "";

        IsEqual = true ;
        DiffText = "";

        CDATA.CompareWith (Other.CDATA, IsEqual, diff_text_common);

        if (PropertiesDouble != Other.PropertiesDouble) {IsEqual = false; DiffText = DiffText + "Не совпадают 1 и 2 списки полей типа double" + "\n";}
        if (PropertiesString != Other.PropertiesString) {IsEqual = false; DiffText = DiffText + "Не совпадают 1 и 2 списки полей типа string" + "\n";}
        if (PropertiesInt    != Other.PropertiesInt   ) {IsEqual = false; DiffText = DiffText + "Не совпадают 1 и 2 списки полей типа int   " + "\n";}
        if (PropertiesBool   != Other.PropertiesBool  ) {IsEqual = false; DiffText = DiffText + "Не совпадают 1 и 2 списки полей типа bool  " + "\n";}


        if (!DiffText.isEmpty ()) DiffText = QString ("Описатель данных эксперимента компресс. 1 (ID=") + QString::number (CDATA.ID) +
                                             QString (") не совпадают с данными описателя 2 (") + QString::number (Other.CDATA.ID) + QString (")") +
                                             QString ("\n") + DiffText;

        if      ((!diff_text_common.isEmpty ()) && (!DiffText.isEmpty ())) DiffText = diff_text_common + "\n" + DiffText;
        else if ( !diff_text_common.isEmpty ()                           ) DiffText = diff_text_common;
        else if (                                   !DiffText.isEmpty () ) DiffText =                           DiffText;
        else                                                               DiffText = "";
    }

};
//TDBTableExperimentMetaData_Universal;

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/**         @class TExperimentInProcessUsingDescription
 *  @brief тип, содержащий описатель использования эксперимента в
 *         обработке
<!----------------------------------------------------------------->*/
class TExperimentInProcessUsingDescription
{
public:
    int     ExpID;         ///< ExpID - идентификатор эксперимента
    QColor  TrendColor;    ///< Цвет, которым данные эксперимента будут отображаться на графиках обработки
    QString PartName;      ///< Название части обработки, если нужно, то есть, если обработка этого типа
                           ///  эксперимента выполняется разными алгоритмами.
                           ///  Например, в трёхосном эксперименте - часть расчёта Fi, C, часть расчёта E50 и т.д.

    TExperimentInProcessUsingDescription () {ClearData ();}
/*  TExperimentInProcessUsingDescription (TExperimentInProcessUsingDescription & aSrc)
    {
        ClearData ();
        *this = aSrc;
    }
*/
    void ClearData ()
    {
        ExpID = -1;
//      TrendColor = QColor (0, 0, 0);
        TrendColor = QColor ();
        PartName   = QString ();
    }

    const TExperimentInProcessUsingDescription &  operator= (const TExperimentInProcessUsingDescription & aSrc)
    {
        if (&aSrc == this) return *this;    // защита от самоприсваивания

        this->ExpID      = aSrc.ExpID;
        this->TrendColor = aSrc.TrendColor;
        this->PartName   = aSrc.PartName;

        return *this;
    }

#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/

//  friend bool operator== (const TExperimentInProcessUsingDescription &arg1, const TExperimentInProcessUsingDescription &arg2);
//  friend bool operator!= (const TExperimentInProcessUsingDescription &arg1, const TExperimentInProcessUsingDescription &arg2);
};


/*------------------------------------------------------------------*/
/**         @class TDBTableProcess_Prs3
 *  @brief тип, содержащий описатель обработки эксперимента
 *  трёхосного сжатию с расчётом параметров Fi, c, E
<!----------------------------------------------------------------->*/
class TDBTableProcess_Prs3
{
public:
    int    ID             ; ///< ID - внутренний уникальный идентификатор обработки данных

    double Fi ;
    double C  ;
private:
    double Etangent;        ///< E касательный, то есть, просто E. В отличии от E секущего, то есть, E50
    double E50;
public:
    double Eur;
    double Cu ;
    double Puasson;
    double Dilatan;

private:
    double ENuRangeP1_Sigma1  ;
    double ENuRangeP1_Epsylon1;
    double ENuRangeP1_EpsylonV;

    double ENuRangeP2_Sigma1  ;
    double ENuRangeP2_Epsylon1;
    double ENuRangeP2_EpsylonV;


    double EurRangeP1_Sigma1  ;
    double EurRangeP1_Epsylon1;

    double EurRangeP2_Sigma1  ;
    double EurRangeP2_Epsylon1;


    double DilatanRangeP1_Sigma1  ;
    double DilatanRangeP1_Deviator;
    double DilatanRangeP1_Epsylon1;
    double DilatanRangeP1_EpsylonV;

    double DilatanRangeP2_Sigma1  ;
    double DilatanRangeP2_Deviator;
    double DilatanRangeP2_Epsylon1;
    double DilatanRangeP2_EpsylonV;
public:
    void Set_ENuRangeP1 (double argSigma1, double argEpsylon1, double argEpsylonV)
    {
        ENuRangeP1_Sigma1 = argSigma1;    ENuRangeP1_Epsylon1 = argEpsylon1;    ENuRangeP1_EpsylonV = argEpsylonV;
    }
    void Set_ENuRangeP2 (double argSigma1, double argEpsylon1, double argEpsylonV)
    {
        ENuRangeP2_Sigma1 = argSigma1;    ENuRangeP2_Epsylon1 = argEpsylon1;    ENuRangeP2_EpsylonV = argEpsylonV;
    }
    double Get_ENuRangeP1_Sigma1   () {return ENuRangeP1_Sigma1  ;}
    double Get_ENuRangeP1_Epsylon1 () {return ENuRangeP1_Epsylon1;}
    double Get_ENuRangeP1_EpsylonV () {return ENuRangeP1_EpsylonV;}
    double Get_ENuRangeP2_Sigma1   () {return ENuRangeP2_Sigma1  ;}
    double Get_ENuRangeP2_Epsylon1 () {return ENuRangeP2_Epsylon1;}
    double Get_ENuRangeP2_EpsylonV () {return ENuRangeP2_EpsylonV;}

    void Set_EurRangeP1 (double argSigma1, double argEpsylon1)
    {
        EurRangeP1_Sigma1 = argSigma1;    EurRangeP1_Epsylon1 = argEpsylon1;
    }
    void Set_EurRangeP2 (double argSigma1, double argEpsylon1)
    {
        EurRangeP2_Sigma1 = argSigma1;    EurRangeP2_Epsylon1 = argEpsylon1;
    }
    double Get_EurRangeP1_Sigma1   () {return EurRangeP1_Sigma1  ;}
    double Get_EurRangeP1_Epsylon1 () {return EurRangeP1_Epsylon1;}
    double Get_EurRangeP2_Sigma1   () {return EurRangeP2_Sigma1  ;}
    double Get_EurRangeP2_Epsylon1 () {return EurRangeP2_Epsylon1;}

    void Set_DilatanRangeP1 (double argSigma1, double argDeviator, double argEpsylon1, double argEpsylonV)
    {
        DilatanRangeP1_Sigma1 = argSigma1;    DilatanRangeP1_Deviator = argDeviator;    DilatanRangeP1_Epsylon1 = argEpsylon1;    DilatanRangeP1_EpsylonV = argEpsylonV;
    }
    void Set_DilatanRangeP2 (double argSigma1, double argDeviator, double argEpsylon1, double argEpsylonV)
    {
        DilatanRangeP2_Sigma1 = argSigma1;    DilatanRangeP2_Deviator = argDeviator;    DilatanRangeP2_Epsylon1 = argEpsylon1;    DilatanRangeP2_EpsylonV = argEpsylonV;
    }
    double Get_DilatanRangeP1_Sigma1   () {return DilatanRangeP1_Sigma1  ;}
    double Get_DilatanRangeP1_Deviator () {return DilatanRangeP1_Deviator;}
    double Get_DilatanRangeP1_Epsylon1 () {return DilatanRangeP1_Epsylon1;}
    double Get_DilatanRangeP1_EpsylonV () {return DilatanRangeP1_EpsylonV;}
    double Get_DilatanRangeP2_Sigma1   () {return DilatanRangeP2_Sigma1  ;}
    double Get_DilatanRangeP2_Deviator () {return DilatanRangeP2_Deviator;}
    double Get_DilatanRangeP2_Epsylon1 () {return DilatanRangeP2_Epsylon1;}
    double Get_DilatanRangeP2_EpsylonV () {return DilatanRangeP2_EpsylonV;}

/*
    bool Calculated_Fi ;
    bool Calculated_C  ;
    bool Calculated_E50;
*/
/* !!!ATT!!! Удалить когда произойдёт полный переход к TExperimentInProcessUsingDescription USED_EXP_XXXX вместо int USED_EXP_ID_XXXX
//  int USED_EXP_ID_FC01;
    int USED_EXP_ID_FC02;
    int USED_EXP_ID_FC03;
    int USED_EXP_ID_FC04;
    int USED_EXP_ID_FC05;
    int USED_EXP_ID_FC06;
    int USED_EXP_ID_FC07;
    int USED_EXP_ID_FC08;
    int USED_EXP_ID_FC09;
    int USED_EXP_ID_FC10;

    int USED_EXP_ID_ETANGENT;
    int USED_EXP_ID_E50     ;
    int USED_EXP_ID_EUR     ;
    int USED_EXP_ID_CU      ;
    int USED_EXP_ID_PUASSON ;
    int USED_EXP_ID_DILATAN ;
*/
//  QColor USED_EXP_FC01_COLOR;

    TExperimentInProcessUsingDescription USED_EXP_FC01;
    TExperimentInProcessUsingDescription USED_EXP_FC02;
    TExperimentInProcessUsingDescription USED_EXP_FC03;
    TExperimentInProcessUsingDescription USED_EXP_FC04;
    TExperimentInProcessUsingDescription USED_EXP_FC05;
    TExperimentInProcessUsingDescription USED_EXP_FC06;
    TExperimentInProcessUsingDescription USED_EXP_FC07;
    TExperimentInProcessUsingDescription USED_EXP_FC08;
    TExperimentInProcessUsingDescription USED_EXP_FC09;
    TExperimentInProcessUsingDescription USED_EXP_FC10;

    TExperimentInProcessUsingDescription USED_EXP_ETANGENT;
    TExperimentInProcessUsingDescription USED_EXP_E50     ;
    TExperimentInProcessUsingDescription USED_EXP_EUR     ;
    TExperimentInProcessUsingDescription USED_EXP_CU      ;
    TExperimentInProcessUsingDescription USED_EXP_PUASSON ;
    TExperimentInProcessUsingDescription USED_EXP_DILATAN ;

    QDateTime DATE           ; ///< дата проведения расчёта

    QString ReportFileName;

#ifdef __DELETED_FRAGMENT__
    const TDBTableProcess_Prs3& operator= (const TDBTableProcess_Prs3 & aSrc)
    {
        if (&aSrc == this) return *this;    // защита от самоприсваивания

        ID = aSrc.ID             ; ///< ID - внутренний уникальный идентификатор обработки данных

        Fi = aSrc.Fi ;
        C  = aSrc.C  ;

        Etangent = aSrc.Etangent;        ///< E касательный, то есть, просто E. В отличии от E секущего, то есть, E50
        E50      = aSrc.E50     ;

        Eur     = aSrc.Eur    ;
        Cu      = aSrc.Cu     ;
        Puasson = aSrc.Puasson;
        Dilatan = aSrc.Dilatan;

        ENuRangeP1_Sigma1   = aSrc.ENuRangeP1_Sigma1  ;
        ENuRangeP1_Epsylon1 = aSrc.ENuRangeP1_Epsylon1;
        ENuRangeP1_EpsylonV = aSrc.ENuRangeP1_EpsylonV;

        ENuRangeP2_Sigma1   = aSrc.ENuRangeP2_Sigma1  ;
        ENuRangeP2_Epsylon1 = aSrc.ENuRangeP2_Epsylon1;
        ENuRangeP2_EpsylonV = aSrc.ENuRangeP2_EpsylonV;


        EurRangeP1_Sigma1   = aSrc.EurRangeP1_Sigma1  ;
        EurRangeP1_Epsylon1 = aSrc.EurRangeP1_Epsylon1;

        EurRangeP2_Sigma1   = aSrc.EurRangeP2_Sigma1  ;
        EurRangeP2_Epsylon1 = aSrc.EurRangeP2_Epsylon1;


        DilatanRangeP1_Sigma1   = aSrc.DilatanRangeP1_Sigma1  ;
        DilatanRangeP1_Deviator = aSrc.DilatanRangeP1_Deviator;
        DilatanRangeP1_Epsylon1 = aSrc.DilatanRangeP1_Epsylon1;
        DilatanRangeP1_EpsylonV = aSrc.DilatanRangeP1_EpsylonV;

        DilatanRangeP2_Sigma1   = aSrc.DilatanRangeP2_Sigma1  ;
        DilatanRangeP2_Deviator = aSrc.DilatanRangeP2_Deviator;
        DilatanRangeP2_Epsylon1 = aSrc.DilatanRangeP2_Epsylon1;
        DilatanRangeP2_EpsylonV = aSrc.DilatanRangeP2_EpsylonV;

        DATE           = aSrc.DATE;

        ReportFileName = aSrc.ReportFileName;

        USED_EXP_FC01     = aSrc.USED_EXP_FC01    ;
        USED_EXP_FC02     = aSrc.USED_EXP_FC02    ;
        USED_EXP_FC03     = aSrc.USED_EXP_FC03    ;
        USED_EXP_FC04     = aSrc.USED_EXP_FC04    ;
        USED_EXP_FC05     = aSrc.USED_EXP_FC05    ;
        USED_EXP_FC06     = aSrc.USED_EXP_FC06    ;
        USED_EXP_FC07     = aSrc.USED_EXP_FC07    ;
        USED_EXP_FC08     = aSrc.USED_EXP_FC08    ;
        USED_EXP_FC09     = aSrc.USED_EXP_FC09    ;
        USED_EXP_FC10     = aSrc.USED_EXP_FC10    ;

        USED_EXP_ETANGENT = aSrc.USED_EXP_ETANGENT;
        USED_EXP_E50      = aSrc.USED_EXP_E50     ;
        USED_EXP_EUR      = aSrc.USED_EXP_EUR     ;
        USED_EXP_CU       = aSrc.USED_EXP_CU      ;
        USED_EXP_PUASSON  = aSrc.USED_EXP_PUASSON ;
        USED_EXP_DILATAN  = aSrc.USED_EXP_DILATAN ;

        return *this;
    }
#endif /*__DELETED_FRAGMENT__*/

private:
//  double Old_E50; // !!!ATT!!! старый вариант, здесь в одних случаях хранились E, в других E50
//  int USED_EXP_ID_OLD_E_E50;

    void Check_Old_E_E50 (bool &argIsProcessed, double &argVal, int &argUSED_EXP_ID, QColor &argTrendColor) const
    {
        // если есть рассчитанное значение и индекс используемого эксперимента
        //     и для Etangent и для E50, то возвращается значение E50
        // если есть рассчитанное значение и индекс используемого эксперимента
        //     для одного из Etangent и E50, то возвращается это значение
        // если нет рассчитанного значения или индекса используемого эксперимента
        //     ни для Etangent ни для E50, возвращается пустое число
        if ( (TVoidValueWork::HasValue(Etangent)) && (USED_EXP_ETANGENT.ExpID > 0) &&
             (TVoidValueWork::HasValue(E50     )) && (USED_EXP_E50     .ExpID > 0)  )
        {
            argIsProcessed = true;
            argVal         = E50 ;
            argUSED_EXP_ID = USED_EXP_E50.ExpID;
            argTrendColor  = USED_EXP_E50.TrendColor;
            return;
        }
        else if ( (TVoidValueWork::HasValue(E50)) && (USED_EXP_E50.ExpID > 0) )
        {
            argIsProcessed = true;
            argVal         = E50 ;
            argUSED_EXP_ID = USED_EXP_E50.ExpID;
            argTrendColor  = USED_EXP_E50.TrendColor;
            return;
        }
        else if ( (TVoidValueWork::HasValue(Etangent)) && (USED_EXP_ETANGENT.ExpID > 0) )
        {
            argIsProcessed = true;
//          argVal         = Etangent;
            argVal         = -Etangent;
            argUSED_EXP_ID = USED_EXP_ETANGENT.ExpID;
            argTrendColor  = USED_EXP_ETANGENT.TrendColor;
            return;
        }
        else
        {
            argIsProcessed = false;
            double nothing;
            TVoidValueWork :: SetNoValue (nothing);
            argVal = nothing;
            argUSED_EXP_ID = -1;
            argTrendColor  = QColor ();
            return;
        }
        return;
    }

public:

    double Get_E50      () const {return E50;}
    double Get_Etangent () const {return fabs (Etangent);}
    void   Set_E50      (double Val) {E50      = Val;}
    void   Set_Etangent (double Val) {Etangent = Val;}

//  void   Set_Old_E_E50 (double Val) {Old_E50 = Val;}
//  double Get_Old_E_E50 () const {return Old_E50;}
    double Get_Old_E_E50 () const
    {
        bool   is_proc;
        double value  ;
        int    used_id;
        QColor trend_color;
        Check_Old_E_E50 (is_proc, value, used_id, trend_color);
        return value;
    }
//  void   Set_USED_EXP_ID_OLD_E_E50 (int Index) {USED_EXP_ID_OLD_E_E50 = Index;}
//  int    Get_USED_EXP_ID_OLD_E_E50 () const {return USED_EXP_ID_OLD_E_E50;}
    int    Get_USED_EXP_ID_OLD_E_E50 () const
    {
        bool   is_proc;
        double value  ;
        int    used_id;
        QColor trend_color;
        Check_Old_E_E50 (is_proc, value, used_id, trend_color);
        return used_id;
    }
    QColor Get_USED_EXP_COLOR_OLD_E_E50 () const
    {
        bool   is_proc;
        double value  ;
        int    used_id;
        QColor trend_color;
        Check_Old_E_E50 (is_proc, value, used_id, trend_color);
        return trend_color;
    }
    void   Set_Old_E_E50 (double Val, int ExpIndex, QColor TrendColor)
    {
//      Old_E50               = Val;
//      USED_EXP_ID_OLD_E_E50 = ExpIndex;

        double nothing; TVoidValueWork :: SetNoValue (nothing);

        if (Val >= 0.0)
        {
            // если значение параметра положительное, то
            // записывается значение E50
            E50                     = Val     ;
            USED_EXP_E50.ExpID      = ExpIndex;
            USED_EXP_E50.TrendColor = TrendColor;
            // а значение E (Etangent) стирается
            Etangent                     = nothing;
            USED_EXP_ETANGENT.ExpID      = -1;
            USED_EXP_ETANGENT.TrendColor = QColor ();
        }
        else
        {
            // иначе, если значение параметра отрицательное, то
            // записывается значение Etangent
            Etangent                     = fabs (Val);
            USED_EXP_ETANGENT.ExpID      = ExpIndex;
            USED_EXP_ETANGENT.TrendColor = TrendColor;
            // а значение E50 стирается
            E50                     = nothing;
            USED_EXP_E50.ExpID      = -1;
            USED_EXP_E50.TrendColor = QColor ();
        }
    }

    TDBTableProcess_Prs3 () {ClearFull ();}
/*
    TDBTableProcess_Prs3 () {Clear ();}

    void Clear ()
*/
    void ClearData ()
    {
//      ID = -1;
/*
        Fi  = 0.0;
        C   = 0.0;
        E50 = 0.0;
*/
        TVoidValueWork :: SetNoValue (Fi      );
        TVoidValueWork :: SetNoValue (C       );
        TVoidValueWork :: SetNoValue (Etangent);
        TVoidValueWork :: SetNoValue (E50     );
        TVoidValueWork :: SetNoValue (Eur     );
        TVoidValueWork :: SetNoValue (Cu      );
        TVoidValueWork :: SetNoValue (Puasson );
        TVoidValueWork :: SetNoValue (Dilatan );

        TVoidValueWork :: SetNoValue (ENuRangeP1_Sigma1  );
        TVoidValueWork :: SetNoValue (ENuRangeP1_Epsylon1);
        TVoidValueWork :: SetNoValue (ENuRangeP1_EpsylonV);
        TVoidValueWork :: SetNoValue (ENuRangeP2_Sigma1  );
        TVoidValueWork :: SetNoValue (ENuRangeP2_Epsylon1);
        TVoidValueWork :: SetNoValue (ENuRangeP2_EpsylonV);

        TVoidValueWork :: SetNoValue (EurRangeP1_Sigma1  );
        TVoidValueWork :: SetNoValue (EurRangeP1_Epsylon1);
        TVoidValueWork :: SetNoValue (EurRangeP2_Sigma1  );
        TVoidValueWork :: SetNoValue (EurRangeP2_Epsylon1);

        TVoidValueWork :: SetNoValue (DilatanRangeP1_Sigma1  );
        TVoidValueWork :: SetNoValue (DilatanRangeP1_Deviator);
        TVoidValueWork :: SetNoValue (DilatanRangeP1_Epsylon1);
        TVoidValueWork :: SetNoValue (DilatanRangeP1_EpsylonV);

        TVoidValueWork :: SetNoValue (DilatanRangeP2_Sigma1  );
        TVoidValueWork :: SetNoValue (DilatanRangeP2_Deviator);
        TVoidValueWork :: SetNoValue (DilatanRangeP2_Epsylon1);
        TVoidValueWork :: SetNoValue (DilatanRangeP2_EpsylonV);

//      TVoidValueWork :: SetNoValue (Old_E50);
/*
        Calculated_Fi  = false;
        Calculated_C   = false;
        Calculated_E50 = false;
*/
/* !!!ATT!!! Удалить когда произойдёт полный переход к TExperimentInProcessUsingDescription USED_EXP_XXXX вместо int USED_EXP_ID_XXXX
        USED_EXP_ID_FC01 = -1;
        USED_EXP_ID_FC02 = -1;
        USED_EXP_ID_FC03 = -1;
        USED_EXP_ID_FC04 = -1;
        USED_EXP_ID_FC05 = -1;
        USED_EXP_ID_FC06 = -1;
        USED_EXP_ID_FC07 = -1;
        USED_EXP_ID_FC08 = -1;
        USED_EXP_ID_FC09 = -1;
        USED_EXP_ID_FC10 = -1;

        USED_EXP_ID_ETANGENT = -1;
        USED_EXP_ID_E50      = -1;
        USED_EXP_ID_EUR      = -1;
        USED_EXP_ID_CU       = -1;
        USED_EXP_ID_PUASSON  = -1;
        USED_EXP_ID_DILATAN  = -1;

//      USED_EXP_ID_OLD_E_E50 = -1;
*/
        USED_EXP_FC01    .ClearData ();
        USED_EXP_FC02    .ClearData ();
        USED_EXP_FC03    .ClearData ();
        USED_EXP_FC04    .ClearData ();
        USED_EXP_FC05    .ClearData ();
        USED_EXP_FC06    .ClearData ();
        USED_EXP_FC07    .ClearData ();
        USED_EXP_FC08    .ClearData ();
        USED_EXP_FC09    .ClearData ();
        USED_EXP_FC10    .ClearData ();

        USED_EXP_ETANGENT.ClearData ();
        USED_EXP_E50     .ClearData ();
        USED_EXP_EUR     .ClearData ();
        USED_EXP_CU      .ClearData ();
        USED_EXP_PUASSON .ClearData ();
        USED_EXP_DILATAN .ClearData ();

        DATE = QDateTime ();

        ReportFileName = "";
    }

    void ClearFull () {ClearData (); ID = -1;}


   ~TDBTableProcess_Prs3 () {ClearFull ();}

#ifdef __DELETED_FRAGMENT__
    bool IsProcessed_Fi () const {return ((TVoidValueWork::HasValue (Fi )) /*&& (Fi  >= 0.0)*/);} ///< трёхосное сжатие: признак того, что по данной пробе рассчитаны значения fi
    bool IsProcessed_C  () const {return ((TVoidValueWork::HasValue (C  )) /*&& (C   >= 0.0)*/);} ///< трёхосное сжатие: признак того, что по данной пробе рассчитаны значения c
    bool IsProcessed_E  () const {return ((TVoidValueWork::HasValue (Old_E50)) /*&& (E50 >= 0.0)*/);} ///< трёхосное сжатие: признак того, что по данной пробе рассчитано значение e
    bool IsProcessed_Cu () const {return ((TVoidValueWork::HasValue (Cu )) /*&& (Cu  >= 0.0)*/);} ///< трёхосное сжатие: признак того, что по данной пробе рассчитано значение Cu
    bool IsProcessed_Puasson () const {return ((TVoidValueWork::HasValue (Puasson)) /*&& (Puasson  >= 0.0)*/);} ///< трёхосное сжатие: признак того, что по данной пробе рассчитано значение Puasson
#endif /*__DELETED_FRAGMENT__*/
    bool IsProcessed_Fi       () const {return ((TVoidValueWork::HasValue (Fi      )));} ///< трёхосное сжатие: признак того, что по данной пробе рассчитаны значения Fi
    bool IsProcessed_C        () const {return ((TVoidValueWork::HasValue (C       )));} ///< трёхосное сжатие: признак того, что по данной пробе рассчитаны значения C
    bool IsProcessed_Etangent () const {return ((TVoidValueWork::HasValue (Etangent)));} ///< трёхосное сжатие: признак того, что по данной пробе рассчитаны значения Etangent
    bool IsProcessed_E50      () const {return ((TVoidValueWork::HasValue (E50     )));} ///< трёхосное сжатие: признак того, что по данной пробе рассчитаны значения E50
    bool IsProcessed_Eur      () const {return ((TVoidValueWork::HasValue (Eur     )));} ///< трёхосное сжатие: признак того, что по данной пробе рассчитаны значения Eur
    bool IsProcessed_Cu       () const {return ((TVoidValueWork::HasValue (Cu      )));} ///< трёхосное сжатие: признак того, что по данной пробе рассчитаны значения Cu
    bool IsProcessed_Puasson  () const {return ((TVoidValueWork::HasValue (Puasson )));} ///< трёхосное сжатие: признак того, что по данной пробе рассчитаны значения Puasson
    bool IsProcessed_Dilatan  () const {return ((TVoidValueWork::HasValue (Dilatan )));} ///< трёхосное сжатие: признак того, что по данной пробе рассчитаны значения Dilatan

//  bool IsProcessed_Old_E50  () const {return ((TVoidValueWork::HasValue (Old_E50)) /*&& (E50 >= 0.0)*/);} ///< трёхосное сжатие: признак того, что по данной пробе рассчитано значение e
    bool IsProcessed_Old_E_E50 () const
    {
        bool   is_proc;
        double value  ;
        int    used_id;
        QColor trend_color;
        Check_Old_E_E50 (is_proc, value, used_id, trend_color);
        return is_proc;
    }


    void CompareWith (TDBTableProcess_Prs3 &Other, bool &IsEqual, QString &DiffText)
    {
        IsEqual = true ;
        DiffText = "";

//      if (ID          != Other.ID         ) {IsEqual = false; DiffText = DiffText + "Не совпадают ID: 1-"                + QString::number(ID) + " 2-" + QString::number(Other.ID) + "\n";}

        if (!IsPhysicalValuesEqual (Fi      , Other.Fi      )) {IsEqual = false; DiffText = DiffText + "Не совпадают Fi      : 1-"  + QString::number(Fi      ) + " 2-" + QString::number(Other.Fi      ) + "\n";}
        if (!IsPhysicalValuesEqual (C       , Other.C       )) {IsEqual = false; DiffText = DiffText + "Не совпадают C       : 1-"  + QString::number(C       ) + " 2-" + QString::number(Other.C       ) + "\n";}
        if (!IsPhysicalValuesEqual (Etangent, Other.Etangent)) {IsEqual = false; DiffText = DiffText + "Не совпадают Etangent: 1-"  + QString::number(Etangent) + " 2-" + QString::number(Other.Etangent) + "\n";}
        if (!IsPhysicalValuesEqual (E50     , Other.E50     )) {IsEqual = false; DiffText = DiffText + "Не совпадают E50     : 1-"  + QString::number(E50     ) + " 2-" + QString::number(Other.E50     ) + "\n";}
        if (!IsPhysicalValuesEqual (Eur     , Other.Eur     )) {IsEqual = false; DiffText = DiffText + "Не совпадают Eur     : 1-"  + QString::number(Eur     ) + " 2-" + QString::number(Other.Eur     ) + "\n";}
        if (!IsPhysicalValuesEqual (Cu      , Other.Cu      )) {IsEqual = false; DiffText = DiffText + "Не совпадают Cu      : 1-"  + QString::number(Cu      ) + " 2-" + QString::number(Other.Cu      ) + "\n";}
        if (!IsPhysicalValuesEqual (Puasson , Other.Puasson )) {IsEqual = false; DiffText = DiffText + "Не совпадают Puasson : 1-"  + QString::number(Puasson ) + " 2-" + QString::number(Other.Puasson ) + "\n";}
        if (!IsPhysicalValuesEqual (Dilatan , Other.Dilatan )) {IsEqual = false; DiffText = DiffText + "Не совпадают Dilatan : 1-"  + QString::number(Dilatan ) + " 2-" + QString::number(Other.Dilatan ) + "\n";}

        if (!IsPhysicalValuesEqual (ENuRangeP1_Sigma1  , Other.ENuRangeP1_Sigma1  )) {IsEqual = false; DiffText = DiffText + "Не совпадают ENuRangeP1: 1-"  + QString::number(ENuRangeP1_Sigma1  ) + " 2-" + QString::number(Other.ENuRangeP1_Sigma1  ) + "\n";}
        if (!IsPhysicalValuesEqual (ENuRangeP1_Epsylon1, Other.ENuRangeP1_Epsylon1)) {IsEqual = false; DiffText = DiffText + "Не совпадают ENuRangeP1: 1-"  + QString::number(ENuRangeP1_Epsylon1) + " 2-" + QString::number(Other.ENuRangeP1_Epsylon1) + "\n";}
        if (!IsPhysicalValuesEqual (ENuRangeP1_EpsylonV, Other.ENuRangeP1_EpsylonV)) {IsEqual = false; DiffText = DiffText + "Не совпадают ENuRangeP1: 1-"  + QString::number(ENuRangeP1_EpsylonV) + " 2-" + QString::number(Other.ENuRangeP1_EpsylonV) + "\n";}
        if (!IsPhysicalValuesEqual (ENuRangeP2_Sigma1  , Other.ENuRangeP2_Sigma1  )) {IsEqual = false; DiffText = DiffText + "Не совпадают ENuRangeP2: 1-"  + QString::number(ENuRangeP2_Sigma1  ) + " 2-" + QString::number(Other.ENuRangeP2_Sigma1  ) + "\n";}
        if (!IsPhysicalValuesEqual (ENuRangeP2_Epsylon1, Other.ENuRangeP2_Epsylon1)) {IsEqual = false; DiffText = DiffText + "Не совпадают ENuRangeP2: 1-"  + QString::number(ENuRangeP2_Epsylon1) + " 2-" + QString::number(Other.ENuRangeP2_Epsylon1) + "\n";}
        if (!IsPhysicalValuesEqual (ENuRangeP2_EpsylonV, Other.ENuRangeP2_EpsylonV)) {IsEqual = false; DiffText = DiffText + "Не совпадают ENuRangeP2: 1-"  + QString::number(ENuRangeP2_EpsylonV) + " 2-" + QString::number(Other.ENuRangeP2_EpsylonV) + "\n";}

//      if (!IsPhysicalValuesEqual (Old_E50, Other.Old_E50)) {IsEqual = false; DiffText = DiffText + "Не совпадают E50(old) : 1-"  + QString::number(Old_E50) + " 2-" + QString::number(Other.Old_E50) + "\n";}


        if (DATE.date() != Other.DATE.date()) {IsEqual = false; DiffText = DiffText + "Не совпадают даты: 1-" + DATE.toString() + " 2-" + Other.DATE.toString() + "\n";}

/* !!!ATT!!! Удалить когда произойдёт полный переход к TExperimentInProcessUsingDescription USED_EXP_XXXX вместо int USED_EXP_ID_XXXX
        if (USED_EXP_ID_FC01     != Other.USED_EXP_ID_FC01    ) {IsEqual = false; DiffText = DiffText + "Разные ID образца 01 (fi, c): 1-" + QString::number(USED_EXP_ID_FC01    ) + " 2-" + QString::number(Other.USED_EXP_ID_FC01    ) + "\n";}
        if (USED_EXP_ID_FC02     != Other.USED_EXP_ID_FC02    ) {IsEqual = false; DiffText = DiffText + "Разные ID образца 02 (fi, c): 1-" + QString::number(USED_EXP_ID_FC02    ) + " 2-" + QString::number(Other.USED_EXP_ID_FC02    ) + "\n";}
        if (USED_EXP_ID_FC03     != Other.USED_EXP_ID_FC03    ) {IsEqual = false; DiffText = DiffText + "Разные ID образца 03 (fi, c): 1-" + QString::number(USED_EXP_ID_FC03    ) + " 2-" + QString::number(Other.USED_EXP_ID_FC03    ) + "\n";}
        if (USED_EXP_ID_FC04     != Other.USED_EXP_ID_FC04    ) {IsEqual = false; DiffText = DiffText + "Разные ID образца 04 (fi, c): 1-" + QString::number(USED_EXP_ID_FC04    ) + " 2-" + QString::number(Other.USED_EXP_ID_FC04    ) + "\n";}
        if (USED_EXP_ID_FC05     != Other.USED_EXP_ID_FC05    ) {IsEqual = false; DiffText = DiffText + "Разные ID образца 05 (fi, c): 1-" + QString::number(USED_EXP_ID_FC05    ) + " 2-" + QString::number(Other.USED_EXP_ID_FC05    ) + "\n";}
        if (USED_EXP_ID_FC06     != Other.USED_EXP_ID_FC06    ) {IsEqual = false; DiffText = DiffText + "Разные ID образца 06 (fi, c): 1-" + QString::number(USED_EXP_ID_FC06    ) + " 2-" + QString::number(Other.USED_EXP_ID_FC06    ) + "\n";}
        if (USED_EXP_ID_FC07     != Other.USED_EXP_ID_FC07    ) {IsEqual = false; DiffText = DiffText + "Разные ID образца 07 (fi, c): 1-" + QString::number(USED_EXP_ID_FC07    ) + " 2-" + QString::number(Other.USED_EXP_ID_FC07    ) + "\n";}
        if (USED_EXP_ID_FC08     != Other.USED_EXP_ID_FC08    ) {IsEqual = false; DiffText = DiffText + "Разные ID образца 08 (fi, c): 1-" + QString::number(USED_EXP_ID_FC08    ) + " 2-" + QString::number(Other.USED_EXP_ID_FC08    ) + "\n";}
        if (USED_EXP_ID_FC09     != Other.USED_EXP_ID_FC09    ) {IsEqual = false; DiffText = DiffText + "Разные ID образца 09 (fi, c): 1-" + QString::number(USED_EXP_ID_FC09    ) + " 2-" + QString::number(Other.USED_EXP_ID_FC09    ) + "\n";}
        if (USED_EXP_ID_FC10     != Other.USED_EXP_ID_FC10    ) {IsEqual = false; DiffText = DiffText + "Разные ID образца 10 (fi, c): 1-" + QString::number(USED_EXP_ID_FC10    ) + " 2-" + QString::number(Other.USED_EXP_ID_FC10    ) + "\n";}

        if (USED_EXP_ID_ETANGENT != Other.USED_EXP_ID_ETANGENT) {IsEqual = false; DiffText = DiffText + "Разные ID образца (Etangent): 1-" + QString::number(USED_EXP_ID_ETANGENT) + " 2-" + QString::number(Other.USED_EXP_ID_ETANGENT) + "\n";}
        if (USED_EXP_ID_E50      != Other.USED_EXP_ID_E50     ) {IsEqual = false; DiffText = DiffText + "Разные ID образца (E50     ): 1-" + QString::number(USED_EXP_ID_E50     ) + " 2-" + QString::number(Other.USED_EXP_ID_E50     ) + "\n";}
        if (USED_EXP_ID_EUR      != Other.USED_EXP_ID_EUR     ) {IsEqual = false; DiffText = DiffText + "Разные ID образца (Eur     ): 1-" + QString::number(USED_EXP_ID_EUR     ) + " 2-" + QString::number(Other.USED_EXP_ID_EUR     ) + "\n";}
        if (USED_EXP_ID_CU       != Other.USED_EXP_ID_CU      ) {IsEqual = false; DiffText = DiffText + "Разные ID образца (CU      ): 1-" + QString::number(USED_EXP_ID_CU      ) + " 2-" + QString::number(Other.USED_EXP_ID_CU      ) + "\n";}
        if (USED_EXP_ID_PUASSON  != Other.USED_EXP_ID_PUASSON ) {IsEqual = false; DiffText = DiffText + "Разные ID образца (Puasson ): 1-" + QString::number(USED_EXP_ID_PUASSON ) + " 2-" + QString::number(Other.USED_EXP_ID_PUASSON ) + "\n";}
        if (USED_EXP_ID_DILATAN  != Other.USED_EXP_ID_DILATAN ) {IsEqual = false; DiffText = DiffText + "Разные ID образца (Dilatan ): 1-" + QString::number(USED_EXP_ID_DILATAN ) + " 2-" + QString::number(Other.USED_EXP_ID_DILATAN ) + "\n";}
*/
        if (USED_EXP_FC01    .ExpID != Other.USED_EXP_FC01    .ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 01 (fi, c): 1-" + QString::number(USED_EXP_FC01    .ExpID) + " 2-" + QString::number(Other.USED_EXP_FC01    .ExpID) + "\n";}
        if (USED_EXP_FC02    .ExpID != Other.USED_EXP_FC02    .ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 02 (fi, c): 1-" + QString::number(USED_EXP_FC02    .ExpID) + " 2-" + QString::number(Other.USED_EXP_FC02    .ExpID) + "\n";}
        if (USED_EXP_FC03    .ExpID != Other.USED_EXP_FC03    .ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 03 (fi, c): 1-" + QString::number(USED_EXP_FC03    .ExpID) + " 2-" + QString::number(Other.USED_EXP_FC03    .ExpID) + "\n";}
        if (USED_EXP_FC04    .ExpID != Other.USED_EXP_FC04    .ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 04 (fi, c): 1-" + QString::number(USED_EXP_FC04    .ExpID) + " 2-" + QString::number(Other.USED_EXP_FC04    .ExpID) + "\n";}
        if (USED_EXP_FC05    .ExpID != Other.USED_EXP_FC05    .ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 05 (fi, c): 1-" + QString::number(USED_EXP_FC05    .ExpID) + " 2-" + QString::number(Other.USED_EXP_FC05    .ExpID) + "\n";}
        if (USED_EXP_FC06    .ExpID != Other.USED_EXP_FC06    .ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 06 (fi, c): 1-" + QString::number(USED_EXP_FC06    .ExpID) + " 2-" + QString::number(Other.USED_EXP_FC06    .ExpID) + "\n";}
        if (USED_EXP_FC07    .ExpID != Other.USED_EXP_FC07    .ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 07 (fi, c): 1-" + QString::number(USED_EXP_FC07    .ExpID) + " 2-" + QString::number(Other.USED_EXP_FC07    .ExpID) + "\n";}
        if (USED_EXP_FC08    .ExpID != Other.USED_EXP_FC08    .ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 08 (fi, c): 1-" + QString::number(USED_EXP_FC08    .ExpID) + " 2-" + QString::number(Other.USED_EXP_FC08    .ExpID) + "\n";}
        if (USED_EXP_FC09    .ExpID != Other.USED_EXP_FC09    .ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 09 (fi, c): 1-" + QString::number(USED_EXP_FC09    .ExpID) + " 2-" + QString::number(Other.USED_EXP_FC09    .ExpID) + "\n";}
        if (USED_EXP_FC10    .ExpID != Other.USED_EXP_FC10    .ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 10 (fi, c): 1-" + QString::number(USED_EXP_FC10    .ExpID) + " 2-" + QString::number(Other.USED_EXP_FC10    .ExpID) + "\n";}

        if (USED_EXP_ETANGENT.ExpID != Other.USED_EXP_ETANGENT.ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца (Etangent): 1-" + QString::number(USED_EXP_ETANGENT.ExpID) + " 2-" + QString::number(Other.USED_EXP_ETANGENT.ExpID) + "\n";}
        if (USED_EXP_E50     .ExpID != Other.USED_EXP_E50     .ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца (E50     ): 1-" + QString::number(USED_EXP_E50     .ExpID) + " 2-" + QString::number(Other.USED_EXP_E50     .ExpID) + "\n";}
        if (USED_EXP_EUR     .ExpID != Other.USED_EXP_EUR     .ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца (Eur     ): 1-" + QString::number(USED_EXP_EUR     .ExpID) + " 2-" + QString::number(Other.USED_EXP_EUR     .ExpID) + "\n";}
        if (USED_EXP_CU      .ExpID != Other.USED_EXP_CU      .ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца (CU      ): 1-" + QString::number(USED_EXP_CU      .ExpID) + " 2-" + QString::number(Other.USED_EXP_CU      .ExpID) + "\n";}
        if (USED_EXP_PUASSON .ExpID != Other.USED_EXP_PUASSON .ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца (Puasson ): 1-" + QString::number(USED_EXP_PUASSON .ExpID) + " 2-" + QString::number(Other.USED_EXP_PUASSON .ExpID) + "\n";}
        if (USED_EXP_DILATAN .ExpID != Other.USED_EXP_DILATAN .ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца (Dilatan ): 1-" + QString::number(USED_EXP_DILATAN .ExpID) + " 2-" + QString::number(Other.USED_EXP_DILATAN .ExpID) + "\n";}

//      if (USED_EXP_ID_OLD_E_E50 != Other.USED_EXP_ID_OLD_E_E50) {IsEqual = false; DiffText = DiffText + "Разные ID образца (E/E50): 1-"      + QString::number(USED_EXP_ID_OLD_E_E50) + " 2-" + QString::number(Other.USED_EXP_ID_OLD_E_E50) + "\n";}

        if (ReportFileName != Other.ReportFileName) {IsEqual = false; DiffText = DiffText + "Не совпадают назв. отчёта: 1-" + ReportFileName + " 2-" + Other.ReportFileName + "\n";}

        if (!DiffText.isEmpty ()) DiffText = QString ("Обработка эксп. трёхосного сжатия 1 (ID=") + QString::number (ID) +
                                             QString (") не совпадают с обработкой 2 (") + QString::number (Other.ID) + QString (")") +
                                             QString ("\n") + DiffText;
    }

};
//TDBTableProcess_Prs3;

#define PROCESS_CMPRS_PARAM_APPROX_TYPE_LINEAR     "LINEAR"
#define PROCESS_CMPRS_PARAM_APPROX_TYPE_PPA        "PPA"
#define PROCESS_CMPRS_PARAM_APPROX_TYPE_SPLINT     "SplInt"

/*------------------------------------------------------------------*/
/**         @class TDBTableProcess_Cmprs
 *  @brief тип, содержащий описатель обработки эксперимента
 *  компрессионного сжатию с расчётом параметров Eoed, Eoed_ref, Ek, m
<!----------------------------------------------------------------->*/
class TDBTableProcess_Cmprs
{
public:
    int    ID             ; ///< ID - внутренний уникальный идентификатор обработки данных

    double Porist_e0  ;
    double beta       ;

    double Pi_1       ;
    double Pi         ;
    double Epsyloni_1 ;
    double Epsyloni   ;
    double DeltaHi_1  ;
    double DeltaHi    ;
    double Porist_ei_1;
    double Porist_ei  ;

    double Eoed       ;
    double m0         ;
    double Ek         ;

    double Pref       ;
    double Eoed_ref   ;
    double m          ;

//  double Eoed_k     ;
//  double Eur        ;
//  double Ka         ;

    /// @brief дополнительные (к указанным выше) параметры обработки
    ///        типа double
    TPropertyContainerDouble ExtraPropertiesDouble;

    static /*const*/ QString EXTRA_PROPERTY_EoedK           ; // = "E_OED_K"           ;
    static /*const*/ QString EXTRA_PROPERTY_EoedK_P1_Epsylon; // = "E_OED_K_P1_EPSYLON";
    static /*const*/ QString EXTRA_PROPERTY_EoedK_P1_Sigma  ; // = "E_OED_K_P1_SIGMA"  ;
    static /*const*/ QString EXTRA_PROPERTY_EoedK_P2_Epsylon; // = "E_OED_K_P2_EPSYLON";
    static /*const*/ QString EXTRA_PROPERTY_EoedK_P2_Sigma  ; // = "E_OED_K_P2_SIGMA"  ;
    static /*const*/ QString EXTRA_PROPERTY_EoedK_SigmaZG   ; // = "E_OED_K_SIGMA_ZG"  ;
    static /*const*/ QString EXTRA_PROPERTY_EoedK_EpsylonZG ; // = "E_OED_K_EPSYLON_ZG";
    static /*const*/ QString EXTRA_PROPERTY_EoedK_EpsylonA  ; // = "E_OED_K_EPSYLON_A" ;

    /// @brief дополнительные (к указанным выше) параметры обработки
    ///        типа double
    TPropertyContainerString ExtraPropertiesString;

    static /*const*/ QString EXTRA_PROPERTY_ApproxType      ; // = "APPROX_TYPE"           ;

//  int USED_EXP_ID;
    TExperimentInProcessUsingDescription USED_EXP;

    QDateTime DATE           ; ///< дата проведения расчёта

    QString ReportFileName;
/*
    /// @brief TApproxType - код алгоритма для проведения сглаживающей кривой между точками эксперимента
    typedef enum TApproxType
    {
        approxtypeLINEAR = 0,    ///< Линейная интерполяция между точками
        approxtypePPA    = 1,    ///< Кусочно-полиномиальная аппроксимация между точками
        approxtypeSplInt = 2,    ///< Интерполяция кубическим сплайном

        approxtypeStub  = -1
    }
    TApproxType;
    // Метод проведения сглаживающей кривой между точками данных эксперимента.
    // Сглаживание используется при расчёте EoedK для определения касательной
    // в точке SigmaZG, а также просто для отрисовки графика
    TApproxType ApproxType;
*/
    TDBTableProcess_Cmprs () {ClearFull ();}

//  void Clear ()
    void ClearData ()
    {
//      ID = -1;

        TVoidValueWork :: SetNoValue (Porist_e0  );
        TVoidValueWork :: SetNoValue (beta       );

        TVoidValueWork :: SetNoValue (Pi_1       );
        TVoidValueWork :: SetNoValue (Pi         );
        TVoidValueWork :: SetNoValue (Epsyloni_1 );
        TVoidValueWork :: SetNoValue (Epsyloni   );
        TVoidValueWork :: SetNoValue (DeltaHi_1  );
        TVoidValueWork :: SetNoValue (DeltaHi    );
        TVoidValueWork :: SetNoValue (Porist_ei_1);
        TVoidValueWork :: SetNoValue (Porist_ei  );

        TVoidValueWork :: SetNoValue (Eoed       );
        TVoidValueWork :: SetNoValue (m0         );
        TVoidValueWork :: SetNoValue (Ek         );

        TVoidValueWork :: SetNoValue (Pref       );
        TVoidValueWork :: SetNoValue (Eoed_ref   );
        TVoidValueWork :: SetNoValue (m          );

        ExtraPropertiesDouble.Clear ();
        ExtraPropertiesString.Clear ();

//      USED_EXP_ID = -1;
        USED_EXP.ClearData ();


        DATE = QDateTime ();

        ReportFileName = "";

//      ApproxType = approxtypeStub;
    }

    void ClearFull () {ClearData (); ID = -1;}

   ~TDBTableProcess_Cmprs () {}

    bool IsProcessed_Eoed     () const {return (    TVoidValueWork::HasValue (Eoed     )  ///< компрессионное сжатие: признак того, что по данной пробе рассчитано значение Eoed
                                                 && TVoidValueWork::HasValue (Pi_1     )
                                                 && TVoidValueWork::HasValue (Pi       )
                                               );}
    bool IsProcessed_m0       () const {return (    TVoidValueWork::HasValue (m0       )  ///< компрессионное сжатие: признак того, что по данной пробе рассчитано значение m0
                                                 && TVoidValueWork::HasValue (Pi_1     )
                                                 && TVoidValueWork::HasValue (Pi       )
                                                 && TVoidValueWork::HasValue (Porist_e0)
                                               );}
    bool IsProcessed_Ek       () const {return (    TVoidValueWork::HasValue (Ek       )  ///< компрессионное сжатие: признак того, что по данной пробе рассчитано значение Ek
                                                 && TVoidValueWork::HasValue (Pi_1     )
                                                 && TVoidValueWork::HasValue (Pi       )
                                                 && TVoidValueWork::HasValue (Eoed     )
                                                 && TVoidValueWork::HasValue (beta     )
                                               );}
    bool IsProcessed_Eoed_ref () const {return (    TVoidValueWork::HasValue (Eoed_ref )  ///< компрессионное сжатие: признак того, что по данной пробе рассчитано значение Eoed_ref
                                                 && TVoidValueWork::HasValue (Pref     )
                                               );}
    bool IsProcessed_m        () const {return (    TVoidValueWork::HasValue (m        )  ///< компрессионное сжатие: признак того, что по данной пробе рассчитано значение m
                                                 && TVoidValueWork::HasValue (Pref     )
                                                 && TVoidValueWork::HasValue (Eoed_ref )
                                               );}

    void CompareWith (TDBTableProcess_Cmprs &Other, bool &IsEqual, QString &DiffText)
    {
        IsEqual = true ;
        DiffText = "";

//      if (ID          != Other.ID         ) {IsEqual = false; DiffText = DiffText + "Не совпадают ID: 1-"                + QString::number(ID) + " 2-" + QString::number(Other.ID) + "\n";}

        if (!IsPhysicalValuesEqual (Porist_e0  , Other.Porist_e0  )) {IsEqual = false; DiffText = DiffText + "Не совпадают Porist_e0  : 1-"  + QString::number(Porist_e0  ) + " 2-" + QString::number(Other.Porist_e0  ) + "\n";}
        if (!IsPhysicalValuesEqual (beta       , Other.beta       )) {IsEqual = false; DiffText = DiffText + "Не совпадают beta       : 1-"  + QString::number(beta       ) + " 2-" + QString::number(Other.beta       ) + "\n";}

        if (!IsPhysicalValuesEqual (Pi_1       , Other.Pi_1       )) {IsEqual = false; DiffText = DiffText + "Не совпадают Pi_1       : 1-"  + QString::number(Pi_1       ) + " 2-" + QString::number(Other.Pi_1       ) + "\n";}
        if (!IsPhysicalValuesEqual (Pi         , Other.Pi         )) {IsEqual = false; DiffText = DiffText + "Не совпадают Pi         : 1-"  + QString::number(Pi         ) + " 2-" + QString::number(Other.Pi         ) + "\n";}
        if (!IsPhysicalValuesEqual (Epsyloni_1 , Other.Epsyloni_1 )) {IsEqual = false; DiffText = DiffText + "Не совпадают Epsyloni_1 : 1-"  + QString::number(Epsyloni_1 ) + " 2-" + QString::number(Other.Epsyloni_1 ) + "\n";}
        if (!IsPhysicalValuesEqual (Epsyloni   , Other.Epsyloni   )) {IsEqual = false; DiffText = DiffText + "Не совпадают Epsyloni   : 1-"  + QString::number(Epsyloni   ) + " 2-" + QString::number(Other.Epsyloni   ) + "\n";}
        if (!IsPhysicalValuesEqual (DeltaHi_1  , Other.DeltaHi_1  )) {IsEqual = false; DiffText = DiffText + "Не совпадают DeltaHi_1  : 1-"  + QString::number(DeltaHi_1  ) + " 2-" + QString::number(Other.DeltaHi_1  ) + "\n";}
        if (!IsPhysicalValuesEqual (DeltaHi    , Other.DeltaHi    )) {IsEqual = false; DiffText = DiffText + "Не совпадают DeltaHi    : 1-"  + QString::number(DeltaHi    ) + " 2-" + QString::number(Other.DeltaHi    ) + "\n";}
        if (!IsPhysicalValuesEqual (Porist_ei_1, Other.Porist_ei_1)) {IsEqual = false; DiffText = DiffText + "Не совпадают Porist_ei_1: 1-"  + QString::number(Porist_ei_1) + " 2-" + QString::number(Other.Porist_ei_1) + "\n";}
        if (!IsPhysicalValuesEqual (Porist_ei  , Other.Porist_ei  )) {IsEqual = false; DiffText = DiffText + "Не совпадают Porist_ei  : 1-"  + QString::number(Porist_ei  ) + " 2-" + QString::number(Other.Porist_ei  ) + "\n";}

        if (!IsPhysicalValuesEqual (Eoed       , Other.Eoed       )) {IsEqual = false; DiffText = DiffText + "Не совпадают Eoed       : 1-"  + QString::number(Eoed       ) + " 2-" + QString::number(Other.Eoed       ) + "\n";}
        if (!IsPhysicalValuesEqual (m0         , Other.m0         )) {IsEqual = false; DiffText = DiffText + "Не совпадают m0         : 1-"  + QString::number(m0         ) + " 2-" + QString::number(Other.m0         ) + "\n";}
        if (!IsPhysicalValuesEqual (Ek         , Other.Ek         )) {IsEqual = false; DiffText = DiffText + "Не совпадают Ek         : 1-"  + QString::number(Ek         ) + " 2-" + QString::number(Other.Ek         ) + "\n";}

        if (!IsPhysicalValuesEqual (Pref       , Other.Pref       )) {IsEqual = false; DiffText = DiffText + "Не совпадают Pref       : 1-"  + QString::number(Pref       ) + " 2-" + QString::number(Other.Pref       ) + "\n";}
        if (!IsPhysicalValuesEqual (Eoed_ref   , Other.Eoed_ref   )) {IsEqual = false; DiffText = DiffText + "Не совпадают Eoed_ref   : 1-"  + QString::number(Eoed_ref   ) + " 2-" + QString::number(Other.Eoed_ref   ) + "\n";}
        if (!IsPhysicalValuesEqual (m          , Other.m          )) {IsEqual = false; DiffText = DiffText + "Не совпадают m          : 1-"  + QString::number(m          ) + " 2-" + QString::number(Other.m          ) + "\n";}

        if (DATE.date() != Other.DATE.date()) {IsEqual = false; DiffText = DiffText + "Не совпадают даты: 1-" + DATE.toString() + " 2-" + Other.DATE.toString() + "\n";}

        if (USED_EXP.ExpID != Other.USED_EXP.ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 01 (fi, c): 1-" + QString::number(USED_EXP.ExpID) + " 2-" + QString::number(Other.USED_EXP.ExpID) + "\n";}

        if (ReportFileName != Other.ReportFileName) {IsEqual = false; DiffText = DiffText + "Не совпадают назв. отчёта: 1-" + ReportFileName + " 2-" + Other.ReportFileName + "\n";}

        if (!DiffText.isEmpty ()) DiffText = QString ("Обработка эксп. компреccионного сжатия 1 (ID=") + QString::number (ID) +
                                             QString (") не совпадают с обработкой 2 (") + QString::number (Other.ID) + QString (")") +
                                             QString ("\n") + DiffText;
    }

};
//TDBTableProcess_Cmprs;



/*------------------------------------------------------------------*/
/**         @class TDBTableProcess_Shear
 *  @brief тип, содержащий описатель обработки эксперимента
 *  одноплоскостного среза с расчётом параметров Fi, c
<!----------------------------------------------------------------->*/
class TDBTableProcess_Shear
{
public:
    int    ID             ; ///< ID - внутренний уникальный идентификатор обработки данных

    double Fi ;
    double C  ;
//  double E50;

//  double Cu ;
/*
    bool Calculated_Fi ;
    bool Calculated_C  ;
    bool Calculated_E50;
*/
    TExperimentInProcessUsingDescription USED_EXP_FC01;
    TExperimentInProcessUsingDescription USED_EXP_FC02;
    TExperimentInProcessUsingDescription USED_EXP_FC03;
    TExperimentInProcessUsingDescription USED_EXP_FC04;
    TExperimentInProcessUsingDescription USED_EXP_FC05;
    TExperimentInProcessUsingDescription USED_EXP_FC06;
    TExperimentInProcessUsingDescription USED_EXP_FC07;
    TExperimentInProcessUsingDescription USED_EXP_FC08;
    TExperimentInProcessUsingDescription USED_EXP_FC09;
    TExperimentInProcessUsingDescription USED_EXP_FC10;

    QDateTime DATE           ; ///< дата проведения расчёта

    QString ReportFileName;

    TDBTableProcess_Shear () {ClearFull ();}

//  void Clear ()
    void ClearData ()
    {
//      ID = -1;
/*
        Fi  = 0.0;
        C   = 0.0;
        E50 = 0.0;
*/
        TVoidValueWork :: SetNoValue (Fi );
        TVoidValueWork :: SetNoValue (C  );
//      TVoidValueWork :: SetNoValue (E50);

//      TVoidValueWork :: SetNoValue (Cu );
/*
        Calculated_Fi  = false;
        Calculated_C   = false;
        Calculated_E50 = false;
*/
        USED_EXP_FC01    .ClearData ();
        USED_EXP_FC02    .ClearData ();
        USED_EXP_FC03    .ClearData ();
        USED_EXP_FC04    .ClearData ();
        USED_EXP_FC05    .ClearData ();
        USED_EXP_FC06    .ClearData ();
        USED_EXP_FC07    .ClearData ();
        USED_EXP_FC08    .ClearData ();
        USED_EXP_FC09    .ClearData ();
        USED_EXP_FC10    .ClearData ();

        DATE = QDateTime ();

        ReportFileName = "";
    }

    void ClearFull () {ClearData (); ID = -1;}

   ~TDBTableProcess_Shear () {}

    bool IsProcessed_Fi () const {return ((TVoidValueWork::HasValue (Fi )) /*&& (Fi  >= 0.0)*/);} ///< трёхосное сжатие: признак того, что по данной пробе рассчитаны значения fi (для случая расчёта fi, c и e)
    bool IsProcessed_C  () const {return ((TVoidValueWork::HasValue (C  )) /*&& (C   >= 0.0)*/);} ///< трёхосное сжатие: признак того, что по данной пробе рассчитаны значения c  (для случая расчёта fi, c и e)
//  bool IsProcessed_E  () const {return ((TVoidValueWork::HasValue (E50)) /*&& (E50 >= 0.0)*/);} ///< трёхосное сжатие: признак того, что по данной пробе рассчитано значение e  (для случая расчёта fi, c и e)
//  bool IsProcessed_Cu () const {return ((TVoidValueWork::HasValue (Cu )) /*&& (Cu  >= 0.0)*/);} ///< трёхосное сжатие: признак того, что по данной пробе рассчитано значение Cu (для случая расчёта fi, c и e)

    void CompareWith (TDBTableProcess_Shear &Other, bool &IsEqual, QString &DiffText)
    {
        IsEqual = true ;
        DiffText = "";

//      if (ID          != Other.ID         ) {IsEqual = false; DiffText = DiffText + "Не совпадают ID: 1-"                + QString::number(ID) + " 2-" + QString::number(Other.ID) + "\n";}

        if (!IsPhysicalValuesEqual (Fi , Other.Fi )) {IsEqual = false; DiffText = DiffText + "Не совпадают Fi : 1-"  + QString::number(Fi ) + " 2-" + QString::number(Other.Fi ) + "\n";}
        if (!IsPhysicalValuesEqual (C  , Other.C  )) {IsEqual = false; DiffText = DiffText + "Не совпадают C  : 1-"  + QString::number(C  ) + " 2-" + QString::number(Other.C  ) + "\n";}

        if (DATE.date() != Other.DATE.date()) {IsEqual = false; DiffText = DiffText + "Не совпадают даты: 1-" + DATE.toString() + " 2-" + Other.DATE.toString() + "\n";}

        if (USED_EXP_FC01.ExpID != Other.USED_EXP_FC01.ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 01 (fi, c): 1-" + QString::number(USED_EXP_FC01.ExpID) + " 2-" + QString::number(Other.USED_EXP_FC01.ExpID) + "\n";}
        if (USED_EXP_FC02.ExpID != Other.USED_EXP_FC02.ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 02 (fi, c): 1-" + QString::number(USED_EXP_FC02.ExpID) + " 2-" + QString::number(Other.USED_EXP_FC02.ExpID) + "\n";}
        if (USED_EXP_FC03.ExpID != Other.USED_EXP_FC03.ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 03 (fi, c): 1-" + QString::number(USED_EXP_FC03.ExpID) + " 2-" + QString::number(Other.USED_EXP_FC03.ExpID) + "\n";}
        if (USED_EXP_FC04.ExpID != Other.USED_EXP_FC04.ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 04 (fi, c): 1-" + QString::number(USED_EXP_FC04.ExpID) + " 2-" + QString::number(Other.USED_EXP_FC04.ExpID) + "\n";}
        if (USED_EXP_FC05.ExpID != Other.USED_EXP_FC05.ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 05 (fi, c): 1-" + QString::number(USED_EXP_FC05.ExpID) + " 2-" + QString::number(Other.USED_EXP_FC05.ExpID) + "\n";}
        if (USED_EXP_FC06.ExpID != Other.USED_EXP_FC06.ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 06 (fi, c): 1-" + QString::number(USED_EXP_FC06.ExpID) + " 2-" + QString::number(Other.USED_EXP_FC06.ExpID) + "\n";}
        if (USED_EXP_FC07.ExpID != Other.USED_EXP_FC07.ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 07 (fi, c): 1-" + QString::number(USED_EXP_FC07.ExpID) + " 2-" + QString::number(Other.USED_EXP_FC07.ExpID) + "\n";}
        if (USED_EXP_FC08.ExpID != Other.USED_EXP_FC08.ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 08 (fi, c): 1-" + QString::number(USED_EXP_FC08.ExpID) + " 2-" + QString::number(Other.USED_EXP_FC08.ExpID) + "\n";}
        if (USED_EXP_FC09.ExpID != Other.USED_EXP_FC09.ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 09 (fi, c): 1-" + QString::number(USED_EXP_FC09.ExpID) + " 2-" + QString::number(Other.USED_EXP_FC09.ExpID) + "\n";}
        if (USED_EXP_FC10.ExpID != Other.USED_EXP_FC10.ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 10 (fi, c): 1-" + QString::number(USED_EXP_FC10.ExpID) + " 2-" + QString::number(Other.USED_EXP_FC10.ExpID) + "\n";}

        if (ReportFileName != Other.ReportFileName) {IsEqual = false; DiffText = DiffText + "Не совпадают назв. отчёта: 1-" + ReportFileName + " 2-" + Other.ReportFileName + "\n";}

        if (!DiffText.isEmpty ()) DiffText = QString ("Обработка эксп. одноплоскостного сдвига 1 (ID=") + QString::number (ID) +
                                             QString (") не совпадают с обработкой 2 (") + QString::number (Other.ID) + QString (")") +
                                             QString ("\n") + DiffText;
    }

};
//TDBTableProcess_Shear;


/*------------------------------------------------------------------*/
/**         @class TDBTableProcess_FrozenCmprs
 *  @brief тип, содержащий описатель обработки эксперимента
 *  компрессионного сжатию мерзлых грунтов
<!----------------------------------------------------------------->*/
class TDBTableProcess_FrozenCmprs
{
public:
    int    ID             ; ///< ID - внутренний уникальный идентификатор обработки данных

    double Pi_1      ;
    double Pi        ;
    double Ef        ;
    double mf        ;
    double Porist_e0 ;
    double Kporist   ;
    double beta      ;
//  double Pref      ;
//  double Eoed_ref  ;

    double mth       ;
    double Ath       ;

    double Epsyloni_1;
    double Epsyloni  ;
    double DeltaHi_1 ;
    double DeltaHi   ;


//  int USED_EXP_ID;
    TExperimentInProcessUsingDescription USED_EXP;


    QDateTime DATE           ; ///< дата проведения расчёта

    QString ReportFileName;

    TDBTableProcess_FrozenCmprs () {ClearFull ();}

//  void Clear ()
    void ClearData ()
    {
//      ID = -1;

        TVoidValueWork :: SetNoValue (Pi_1      );
        TVoidValueWork :: SetNoValue (Pi        );
        TVoidValueWork :: SetNoValue (Ef        );
        TVoidValueWork :: SetNoValue (mf        );
        TVoidValueWork :: SetNoValue (Porist_e0 );
        TVoidValueWork :: SetNoValue (Kporist   );
        TVoidValueWork :: SetNoValue (beta      );
//      TVoidValueWork :: SetNoValue (Pref      );
//      TVoidValueWork :: SetNoValue (Eoed_ref  );

        TVoidValueWork :: SetNoValue (mth       );
        TVoidValueWork :: SetNoValue (Ath       );

        TVoidValueWork :: SetNoValue (Epsyloni_1);
        TVoidValueWork :: SetNoValue (Epsyloni  );
        TVoidValueWork :: SetNoValue (DeltaHi_1 );
        TVoidValueWork :: SetNoValue (DeltaHi   );

//      USED_EXP_ID = -1;
        USED_EXP.ClearData ();

        DATE = QDateTime ();

        ReportFileName = "";
    }

    void ClearFull () {ClearData (); ID = -1;}

   ~TDBTableProcess_FrozenCmprs () {}

    bool IsProcessed_Ef       () const {return (    TVoidValueWork::HasValue (Ef       )  ///< компр. сж. мерзл. грунтов: признак того, что по данной пробе рассчитано значение Ef
                                                 && TVoidValueWork::HasValue (Pi_1     )
                                                 && TVoidValueWork::HasValue (Pi       )
//                                               && TVoidValueWork::HasValue (beta     )
                                                 && TVoidValueWork::HasValue (mf       )
                                               );}
    bool IsProcessed_mf       () const {return (    TVoidValueWork::HasValue (mf       )  ///< компр. сж. мерзл. грунтов: признак того, что по данной пробе рассчитано значение mf
                                                 && TVoidValueWork::HasValue (Pi_1     )
                                                 && TVoidValueWork::HasValue (Pi       )
                                               );}
    bool IsProcessed_Kporist  () const {return (    TVoidValueWork::HasValue (Kporist  )  ///< компр. сж. мерзл. грунтов: признак того, что по данной пробе рассчитано значение Kporist
                                                 && TVoidValueWork::HasValue (Pi_1     )
                                                 && TVoidValueWork::HasValue (Pi       )
                                                 && TVoidValueWork::HasValue (Porist_e0)
                                               );}
    bool IsProcessed_mth      () const {return (TVoidValueWork::HasValue (mth));}  ///< компр. сж. мерзл. грунтов: признак того, что по данной пробе рассчитано значение m
    bool IsProcessed_Ath      () const {return (TVoidValueWork::HasValue (Ath));}  ///< компр. сж. мерзл. грунтов: признак того, что по данной пробе рассчитано значение Ath

    // Так как обработка может быть произведена без расчёта Ef, mf, m и Ath (эксперимент
    // без оттаивания и без выбора диапазона), то потребуется признак. что какой-то расчёт был сделан.
    // По наличию рассчитанного m или Ath тут уже не опредeлить.
    // Для этих подходит признак наличия USED_EXP_ID
    bool IsUsedExperimentID () const {return (USED_EXP.ExpID > 0);}    ///< компр. сж. мерзл. грунтов: признак того, используются данные эксперимента, то есть, какой-то расчёт сделан

    void CompareWith (TDBTableProcess_FrozenCmprs &Other, bool &IsEqual, QString &DiffText)
    {
        IsEqual = true ;
        DiffText = "";

//      if (ID          != Other.ID         ) {IsEqual = false; DiffText = DiffText + "Не совпадают ID: 1-"                + QString::number(ID) + " 2-" + QString::number(Other.ID) + "\n";}

        if (!IsPhysicalValuesEqual (Pi_1      , Other.Pi_1      )) {IsEqual = false; DiffText = DiffText + "Не совпадают Pi_1      : 1-"  + QString::number(Pi_1      ) + " 2-" + QString::number(Other.Pi_1      ) + "\n";}
        if (!IsPhysicalValuesEqual (Pi        , Other.Pi        )) {IsEqual = false; DiffText = DiffText + "Не совпадают Pi        : 1-"  + QString::number(Pi        ) + " 2-" + QString::number(Other.Pi        ) + "\n";}
        if (!IsPhysicalValuesEqual (Ef        , Other.Ef        )) {IsEqual = false; DiffText = DiffText + "Не совпадают Ef        : 1-"  + QString::number(Ef        ) + " 2-" + QString::number(Other.Ef        ) + "\n";}
        if (!IsPhysicalValuesEqual (mf        , Other.mf        )) {IsEqual = false; DiffText = DiffText + "Не совпадают mf        : 1-"  + QString::number(mf        ) + " 2-" + QString::number(Other.mf        ) + "\n";}
        if (!IsPhysicalValuesEqual (Porist_e0 , Other.Porist_e0 )) {IsEqual = false; DiffText = DiffText + "Не совпадают Porist_e0 : 1-"  + QString::number(Porist_e0 ) + " 2-" + QString::number(Other.Porist_e0 ) + "\n";}
        if (!IsPhysicalValuesEqual (Kporist   , Other.Kporist   )) {IsEqual = false; DiffText = DiffText + "Не совпадают Kporist   : 1-"  + QString::number(Kporist   ) + " 2-" + QString::number(Other.Kporist   ) + "\n";}
        if (!IsPhysicalValuesEqual (beta      , Other.beta      )) {IsEqual = false; DiffText = DiffText + "Не совпадают beta      : 1-"  + QString::number(beta      ) + " 2-" + QString::number(Other.beta      ) + "\n";}
/*
        if (!IsPhysicalValuesEqual (Pref      , Other.Pref      )) {IsEqual = false; DiffText = DiffText + "Не совпадают Pref      : 1-"  + QString::number(Pref      ) + " 2-" + QString::number(Other.Pref      ) + "\n";}
        if (!IsPhysicalValuesEqual (Eoed_ref  , Other.Eoed_ref  )) {IsEqual = false; DiffText = DiffText + "Не совпадают Eoed_ref  : 1-"  + QString::number(Eoed_ref  ) + " 2-" + QString::number(Other.Eoed_ref  ) + "\n";}
        if (!IsPhysicalValuesEqual (m         , Other.m         )) {IsEqual = false; DiffText = DiffText + "Не совпадают m         : 1-"  + QString::number(m         ) + " 2-" + QString::number(Other.m         ) + "\n";}
*/
        if (!IsPhysicalValuesEqual (Epsyloni_1, Other.Epsyloni_1)) {IsEqual = false; DiffText = DiffText + "Не совпадают Epsyloni_1: 1-"  + QString::number(Epsyloni_1) + " 2-" + QString::number(Other.Epsyloni_1) + "\n";}
        if (!IsPhysicalValuesEqual (Epsyloni  , Other.Epsyloni  )) {IsEqual = false; DiffText = DiffText + "Не совпадают Epsyloni  : 1-"  + QString::number(Epsyloni  ) + " 2-" + QString::number(Other.Epsyloni  ) + "\n";}
        if (!IsPhysicalValuesEqual (DeltaHi_1 , Other.DeltaHi_1 )) {IsEqual = false; DiffText = DiffText + "Не совпадают DeltaHi_1 : 1-"  + QString::number(DeltaHi_1 ) + " 2-" + QString::number(Other.DeltaHi_1 ) + "\n";}
        if (!IsPhysicalValuesEqual (DeltaHi   , Other.DeltaHi   )) {IsEqual = false; DiffText = DiffText + "Не совпадают DeltaHi   : 1-"  + QString::number(DeltaHi   ) + " 2-" + QString::number(Other.DeltaHi   ) + "\n";}

        if (!IsPhysicalValuesEqual (mth       , Other.mth       )) {IsEqual = false; DiffText = DiffText + "Не совпадают m         : 1-"  + QString::number(mth       ) + " 2-" + QString::number(Other.mth       ) + "\n";}
        if (!IsPhysicalValuesEqual (Ath       , Other.Ath       )) {IsEqual = false; DiffText = DiffText + "Не совпадают Ath       : 1-"  + QString::number(Ath       ) + " 2-" + QString::number(Other.Ath       ) + "\n";}

        if (DATE.date() != Other.DATE.date()) {IsEqual = false; DiffText = DiffText + "Не совпадают даты: 1-" + DATE.toString() + " 2-" + Other.DATE.toString() + "\n";}

        if (USED_EXP.ExpID != Other.USED_EXP.ExpID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 01 (fi, c): 1-" + QString::number(USED_EXP.ExpID) + " 2-" + QString::number(Other.USED_EXP.ExpID) + "\n";}

        if (ReportFileName != Other.ReportFileName) {IsEqual = false; DiffText = DiffText + "Не совпадают назв. отчёта: 1-" + ReportFileName + " 2-" + Other.ReportFileName + "\n";}

        if (!DiffText.isEmpty ()) DiffText = QString ("Обработка эксп. компр. сж. мерзл. 1 (ID=") + QString::number (ID) +
                                             QString (") не совпадают с обработкой 2 (") + QString::number (Other.ID) + QString (")") +
                                             QString ("\n") + DiffText;
    }

};
//TDBTableProcess_FrozenCmprs;



#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/**         @class TDBTableProcess_Slump
 *  @brief тип, содержащий описатель обработки эксперимента
 *  определения свойств просадочности
<!----------------------------------------------------------------->*/
class TDBTableProcess_Slump
{
public:
    int    ID             ; ///< ID - внутренний уникальный идентификатор обработки данных

    double Pi_1      ;
    double Pi        ;
    double Ef        ;
    double mf        ;
    double Porist_e0 ;
    double Kporist   ;
    double beta      ;
//  double Pref      ;
//  double Eoed_ref  ;

    double mth       ;
    double Ath       ;

    double Epsyloni_1;
    double Epsyloni  ;
    double DeltaHi_1 ;
    double DeltaHi   ;


    /// @brief дополнительные (к указанным выше) параметры обработки
    ///        типа double
    TPropertyContainerDouble ExtraPropertiesDouble;

    static /*const*/ QString EXTRA_PROPERTY_EoedK           ; // = "E_OED_K"           ;
    static /*const*/ QString EXTRA_PROPERTY_EoedK_P1_Epsylon; // = "E_OED_K_P1_EPSYLON";
    static /*const*/ QString EXTRA_PROPERTY_EoedK_P1_Sigma  ; // = "E_OED_K_P1_SIGMA"  ;
    static /*const*/ QString EXTRA_PROPERTY_EoedK_P2_Epsylon; // = "E_OED_K_P2_EPSYLON";
    static /*const*/ QString EXTRA_PROPERTY_EoedK_P2_Sigma  ; // = "E_OED_K_P2_SIGMA"  ;
    static /*const*/ QString EXTRA_PROPERTY_EoedK_SigmaZG   ; // = "E_OED_K_SIGMA_ZG"  ;
    static /*const*/ QString EXTRA_PROPERTY_EoedK_EpsylonZG ; // = "E_OED_K_EPSYLON_ZG";
    static /*const*/ QString EXTRA_PROPERTY_EoedK_EpsylonA  ; // = "E_OED_K_EPSYLON_A" ;

    /// @brief дополнительные (к указанным выше) параметры обработки
    ///        типа double
    TPropertyContainerString ExtraPropertiesString;

    static /*const*/ QString EXTRA_PROPERTY_ApproxType      ; // = "APPROX_TYPE"           ;

    TExperimentInProcessUsingDescription USED_EXP_ONE ;    // ID эксперимента  , используемого для расчёта по методу "одной кривой"
    TExperimentInProcessUsingDescription USED_EXP_TWO1;    // ID эксперимента 1, используемого для расчёта по методу "двух кривых"
    TExperimentInProcessUsingDescription USED_EXP_TWO2;    // ID эксперимента 2, используемого для расчёта по методу "двух кривых"

    QDateTime DATE           ; ///< дата проведения расчёта

    QString ReportFileName;

    TDBTableProcess_Slump () {ClearFull ();}

    void ClearData ()
    {
        TVoidValueWork :: SetNoValue (Pi_1      );
        TVoidValueWork :: SetNoValue (Pi        );
        TVoidValueWork :: SetNoValue (Ef        );
        TVoidValueWork :: SetNoValue (mf        );
        TVoidValueWork :: SetNoValue (Porist_e0 );
        TVoidValueWork :: SetNoValue (Kporist   );
        TVoidValueWork :: SetNoValue (beta      );

        TVoidValueWork :: SetNoValue (mth       );
        TVoidValueWork :: SetNoValue (Ath       );

        TVoidValueWork :: SetNoValue (Epsyloni_1);
        TVoidValueWork :: SetNoValue (Epsyloni  );
        TVoidValueWork :: SetNoValue (DeltaHi_1 );
        TVoidValueWork :: SetNoValue (DeltaHi   );

        USED_EXP_ONE .ClearData ();
        USED_EXP_TWO1.ClearData ();
        USED_EXP_TWO2.ClearData ();

        DATE = QDateTime ();

        ReportFileName = "";
    }

    void ClearFull () {ClearData (); ID = -1;}

   ~TDBTableProcess_Slump () {}

    bool IsProcessed_Ef       () const {return (    TVoidValueWork::HasValue (Ef       )  ///< компр. сж. мерзл. грунтов: признак того, что по данной пробе рассчитано значение Ef
                                                 && TVoidValueWork::HasValue (Pi_1     )
                                                 && TVoidValueWork::HasValue (Pi       )
//                                               && TVoidValueWork::HasValue (beta     )
                                                 && TVoidValueWork::HasValue (mf       )
                                               );}
    bool IsProcessed_mf       () const {return (    TVoidValueWork::HasValue (mf       )  ///< компр. сж. мерзл. грунтов: признак того, что по данной пробе рассчитано значение mf
                                                 && TVoidValueWork::HasValue (Pi_1     )
                                                 && TVoidValueWork::HasValue (Pi       )
                                               );}
    bool IsProcessed_Kporist  () const {return (    TVoidValueWork::HasValue (Kporist  )  ///< компр. сж. мерзл. грунтов: признак того, что по данной пробе рассчитано значение Kporist
                                                 && TVoidValueWork::HasValue (Pi_1     )
                                                 && TVoidValueWork::HasValue (Pi       )
                                                 && TVoidValueWork::HasValue (Porist_e0)
                                               );}
    bool IsProcessed_mth      () const {return (TVoidValueWork::HasValue (mth));}  ///< компр. сж. мерзл. грунтов: признак того, что по данной пробе рассчитано значение m
    bool IsProcessed_Ath      () const {return (TVoidValueWork::HasValue (Ath));}  ///< компр. сж. мерзл. грунтов: признак того, что по данной пробе рассчитано значение Ath

    // Так как обработка может быть произведена без расчёта Ef, mf, m и Ath (эксперимент
    // без оттаивания и без выбора диапазона), то потребуется признак. что какой-то расчёт был сделан.
    // По наличию рассчитанного m или Ath тут уже не опредeлить.
    // Для этих подходит признак наличия USED_EXP_ID
    bool IsUsedExperimentID () const {return ((USED_EXP_ONE.ID > 0) || (USED_EXP_TWO1.ID > 0) || (USED_EXP_TWO2.ID > 0));}   ///< компр. сж. мерзл. грунтов: признак того, используются данные эксперимента, то есть, какой-то расчёт сделан

    void CompareWith (TDBTableProcess_Slump &Other, bool &IsEqual, QString &DiffText)
    {
        IsEqual = true ;
        DiffText = "";

        if (!IsPhysicalValuesEqual (Pi_1      , Other.Pi_1      )) {IsEqual = false; DiffText = DiffText + "Не совпадают Pi_1      : 1-"  + QString::number(Pi_1      ) + " 2-" + QString::number(Other.Pi_1      ) + "\n";}
        if (!IsPhysicalValuesEqual (Pi        , Other.Pi        )) {IsEqual = false; DiffText = DiffText + "Не совпадают Pi        : 1-"  + QString::number(Pi        ) + " 2-" + QString::number(Other.Pi        ) + "\n";}
        if (!IsPhysicalValuesEqual (Ef        , Other.Ef        )) {IsEqual = false; DiffText = DiffText + "Не совпадают Ef        : 1-"  + QString::number(Ef        ) + " 2-" + QString::number(Other.Ef        ) + "\n";}
        if (!IsPhysicalValuesEqual (mf        , Other.mf        )) {IsEqual = false; DiffText = DiffText + "Не совпадают mf        : 1-"  + QString::number(mf        ) + " 2-" + QString::number(Other.mf        ) + "\n";}
        if (!IsPhysicalValuesEqual (Porist_e0 , Other.Porist_e0 )) {IsEqual = false; DiffText = DiffText + "Не совпадают Porist_e0 : 1-"  + QString::number(Porist_e0 ) + " 2-" + QString::number(Other.Porist_e0 ) + "\n";}
        if (!IsPhysicalValuesEqual (Kporist   , Other.Kporist   )) {IsEqual = false; DiffText = DiffText + "Не совпадают Kporist   : 1-"  + QString::number(Kporist   ) + " 2-" + QString::number(Other.Kporist   ) + "\n";}
        if (!IsPhysicalValuesEqual (beta      , Other.beta      )) {IsEqual = false; DiffText = DiffText + "Не совпадают beta      : 1-"  + QString::number(beta      ) + " 2-" + QString::number(Other.beta      ) + "\n";}

        if (!IsPhysicalValuesEqual (Epsyloni_1, Other.Epsyloni_1)) {IsEqual = false; DiffText = DiffText + "Не совпадают Epsyloni_1: 1-"  + QString::number(Epsyloni_1) + " 2-" + QString::number(Other.Epsyloni_1) + "\n";}
        if (!IsPhysicalValuesEqual (Epsyloni  , Other.Epsyloni  )) {IsEqual = false; DiffText = DiffText + "Не совпадают Epsyloni  : 1-"  + QString::number(Epsyloni  ) + " 2-" + QString::number(Other.Epsyloni  ) + "\n";}
        if (!IsPhysicalValuesEqual (DeltaHi_1 , Other.DeltaHi_1 )) {IsEqual = false; DiffText = DiffText + "Не совпадают DeltaHi_1 : 1-"  + QString::number(DeltaHi_1 ) + " 2-" + QString::number(Other.DeltaHi_1 ) + "\n";}
        if (!IsPhysicalValuesEqual (DeltaHi   , Other.DeltaHi   )) {IsEqual = false; DiffText = DiffText + "Не совпадают DeltaHi   : 1-"  + QString::number(DeltaHi   ) + " 2-" + QString::number(Other.DeltaHi   ) + "\n";}

        if (!IsPhysicalValuesEqual (mth       , Other.mth       )) {IsEqual = false; DiffText = DiffText + "Не совпадают m         : 1-"  + QString::number(mth       ) + " 2-" + QString::number(Other.mth       ) + "\n";}
        if (!IsPhysicalValuesEqual (Ath       , Other.Ath       )) {IsEqual = false; DiffText = DiffText + "Не совпадают Ath       : 1-"  + QString::number(Ath       ) + " 2-" + QString::number(Other.Ath       ) + "\n";}

        if (DATE.date() != Other.DATE.date()) {IsEqual = false; DiffText = DiffText + "Не совпадают даты: 1-" + DATE.toString() + " 2-" + Other.DATE.toString() + "\n";}

        if (USED_EXP_ONE .ID != Other.USED_EXP_ONE .ID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 00 (fi, c): 1-" + QString::number(USED_EXP_ONE .ID) + " 2-" + QString::number(Other.USED_EXP_ONE .ID) + "\n";}
        if (USED_EXP_TWO1.ID != Other.USED_EXP_TWO1.ID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 01 (fi, c): 1-" + QString::number(USED_EXP_TWO1.ID) + " 2-" + QString::number(Other.USED_EXP_TWO1.ID) + "\n";}
        if (USED_EXP_TWO2.ID != Other.USED_EXP_TWO2.ID) {IsEqual = false; DiffText = DiffText + "Разные ID образца 02 (fi, c): 1-" + QString::number(USED_EXP_TWO2.ID) + " 2-" + QString::number(Other.USED_EXP_TWO2.ID) + "\n";}

        if (ReportFileName != Other.ReportFileName) {IsEqual = false; DiffText = DiffText + "Не совпадают назв. отчёта: 1-" + ReportFileName + " 2-" + Other.ReportFileName + "\n";}

        if (!DiffText.isEmpty ()) DiffText = QString ("Обработка эксп. компр. сж. мерзл. 1 (ID=") + QString::number (ID) +
                                             QString (") не совпадают с обработкой 2 (") + QString::number (Other.ID) + QString (")") +
                                             QString ("\n") + DiffText;
    }

};
//TDBTableProcess_Slump;
#endif /*__DELETED_FRAGMENT__*/

bool operator== (const TExperimentInProcessUsingDescription arg1, const TExperimentInProcessUsingDescription arg2);
bool operator!= (const TExperimentInProcessUsingDescription arg1, const TExperimentInProcessUsingDescription arg2);

/*------------------------------------------------------------------*/
/**         @class TDBTableProcess_Universal
 *  @brief тип, содержащий универсальный описатель обработки
 *         эксперимента
<!----------------------------------------------------------------->*/
class TDBTableProcess_Universal
{
public:
    int    ID             ; ///< ID - внутренний уникальный идентификатор обработки данных

    TPropertyContainerDouble PropertiesDouble;    ///< параметры обработки типа double
    TPropertyContainerString PropertiesString;    ///< параметры обработки типа string
    TPropertyContainerInt    PropertiesInt   ;    ///< параметры обработки типа int
    TPropertyContainerBool   PropertiesBool  ;    ///< параметры обработки типа bool

//  TPropertyContainerUniversal <TExperimentInProcessUsingDescription> USED_EXP; // список ID экспериментов, используемых для расчёта
    QList <TExperimentInProcessUsingDescription> USED_EXP; // список ID экспериментов, используемых для расчёта

    QDateTime DATE           ; ///< дата проведения расчёта

    QString ReportFileName;

    TDBTableProcess_Universal () {ClearFull ();}

    void ClearData ()
    {
        PropertiesDouble.Clear ();
        PropertiesString.Clear ();
        PropertiesInt   .Clear ();
        PropertiesBool  .Clear ();

//      USED_EXP.Clear ();
        USED_EXP.clear ();

        DATE = QDateTime ();

        ReportFileName = "";
    }

    void ClearFull () {ClearData (); ID = -1;}

   ~TDBTableProcess_Universal () {}

    bool IsProcessedParam_Double (QString aName) const
    {
        if (!PropertiesDouble.HasVal (aName)) return false;
        double val = PropertiesDouble.GetVal (aName);
        return (TVoidValueWork::HasValue (val));
    }
    bool IsProcessedParam_String (QString aName) const
    {
        if (!PropertiesString.HasVal (aName)) return false;
        QString val = PropertiesString.GetVal (aName);
        return ((val != QString()) && (val.size() > 0) && (val != ""));
    }
    bool IsProcessedParam_Bool (QString aName) const
    {
        if (!PropertiesBool.HasVal (aName)) return false;
        else                                return true ;
    }
    bool IsProcessedParam_Int (QString aName) const
    {
        if (!PropertiesInt.HasVal (aName)) return false;
        else                               return true ;
    }

//  bool IsUsedExperimentID_Any    () const {return (USED_EXP.Count());}
    bool IsUsedExperimentID_Any    () const {return (USED_EXP.count());}
/*
    bool IsUsedExperimentID_ByType (QString aTypeName) const
    {
        if (!USED_EXP.HasVal (aTypeName)) return false;
        TExperimentInProcessUsingDescription d = USED_EXP.GetVal (aTypeName);
        if (d.ID > 0) return true ;
        else          return false;
    }
*/
    void CompareWith (TDBTableProcess_Universal &Other, bool &IsEqual, QString &DiffText)
    {
        IsEqual = true ;
        DiffText = "";

        if (PropertiesDouble != Other.PropertiesDouble) {IsEqual = false; DiffText = DiffText + "Не совпадают 1 и 2 списки параметров типа double" + "\n";}
        if (PropertiesString != Other.PropertiesString) {IsEqual = false; DiffText = DiffText + "Не совпадают 1 и 2 списки параметров типа string" + "\n";}
        if (PropertiesInt    != Other.PropertiesInt   ) {IsEqual = false; DiffText = DiffText + "Не совпадают 1 и 2 списки параметров типа int   " + "\n";}
        if (PropertiesBool   != Other.PropertiesBool  ) {IsEqual = false; DiffText = DiffText + "Не совпадают 1 и 2 списки параметров типа bool  " + "\n";}

        if (DATE.date() != Other.DATE.date()) {IsEqual = false; DiffText = DiffText + "Не совпадают даты: 1-" + DATE.toString() + " 2-" + Other.DATE.toString() + "\n";}

//      if (USED_EXP != Other.USED_EXP) {IsEqual = false; DiffText = DiffText + "Не совпадают 1 и 2 списки ID использованных экспериментов" + "\n";}
        {
        if (USED_EXP.count() != Other.USED_EXP.count()) {IsEqual = false; DiffText = DiffText + "Не совпадают 1 и 2 списки ID использованных экспериментов" + "\n";}
        for (int j=0; j<USED_EXP.count(); j++)
        {
            bool found = false;
            for (int k=0; k<USED_EXP.count(); k++)
            {
                if (USED_EXP.at(j) == Other.USED_EXP.at(k)) {found = true ; break;}
            }
            if (!found)                                 {IsEqual = false; DiffText = DiffText + "Не совпадают 1 и 2 списки ID использованных экспериментов" + ", ID1=" + QString::number(USED_EXP.at(j).ExpID) + "\n";}
        }
        }

        if (ReportFileName != Other.ReportFileName) {IsEqual = false; DiffText = DiffText + "Не совпадают назв. отчёта: 1-" + ReportFileName + " 2-" + Other.ReportFileName + "\n";}

        if (!DiffText.isEmpty ()) DiffText = QString ("Обработка экспериментов 1 (ID=") + QString::number (ID) +
                                             QString (") не совпадают с обработкой 2 (") + QString::number (Other.ID) + QString (")") +
                                             QString ("\n") + DiffText;
    }

};
//TDBTableProcess_Universal;


#ifdef __DELETED_FRAGMENT__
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
/// @defgroup GRP_TDBAllProcessOfProba
/// @brief класс, содержащий все обработки по пробе и необходимые
///     для него константы
/// @{
/*------------------------------------------------------------------*/

#include "experiment_type_names.h"

#define PARAM_SHORT_NAME_PRS3_FCE_FI      "PRS3_FCE_FI"    /**< Трёхосное сжатие, расчёт Fi, C, E (старый вариант): параметр Fi    */
#define PARAM_SHORT_NAME_PRS3_FCE_C       "PRS3_FCE_C"     /**< Трёхосное сжатие, расчёт Fi, C, E (старый вариант): параметр C     */
#define PARAM_SHORT_NAME_PRS3_FCE_E_E50   "PRS3_FCE_E_E50" /**< Трёхосное сжатие, расчёт Fi, C, E (старый вариант): параметр E/E50 */

#define PARAM_SHORT_NAME_PRS3_FC_FI       "PRS3_FC_FI"     /**< Трёхосное сжатие, расчёт Fi, C    (старый вариант): параметр Fi    */
#define PARAM_SHORT_NAME_PRS3_FC_C        "PRS3_FC_C"      /**< Трёхосное сжатие, расчёт Fi, C    (старый вариант): параметр C     */
#define PARAM_SHORT_NAME_PRS3_FC_E_E50    "PRS3_FC_E_E50"  /**< Трёхосное сжатие, расчёт Fi, C    (старый вариант): параметр E/E50 */

#define PARAM_SHORT_NAME_PRS3_E_FI        "PRS3_E_FI"      /**< Трёхосное сжатие, расчёт        E (старый вариант): параметр Fi    */
#define PARAM_SHORT_NAME_PRS3_E_C         "PRS3_E_C"       /**< Трёхосное сжатие, расчёт        E (старый вариант): параметр C     */
#define PARAM_SHORT_NAME_PRS3_E_E_E50     "PRS3_E_E_E50"   /**< Трёхосное сжатие, расчёт        E (старый вариант): параметр E/E50 */

#define PARAM_SHORT_NAME_PRS3_CU_Old      "PRS3_CU_Old"    /**< Трёхосное сжатие, расчёт Cu       (старый вариант): параметр Cu */

#define PARAM_SHORT_NAME_PRS3_FI          "PRS3_FI"        /**< Трёхосное сжатие, общий расчёт (новый вариант): параметр Fi                   */
#define PARAM_SHORT_NAME_PRS3_C           "PRS3_C"         /**< Трёхосное сжатие, общий расчёт (новый вариант): параметр C                    */
#define PARAM_SHORT_NAME_PRS3_E           "PRS3_E"         /**< Трёхосное сжатие, общий расчёт (новый вариант): параметр E                    */
#define PARAM_SHORT_NAME_PRS3_E50         "PRS3_E50"       /**< Трёхосное сжатие, общий расчёт (новый вариант): параметр E50                  */
#define PARAM_SHORT_NAME_PRS3_EUR         "PRS3_EUR"       /**< Трёхосное сжатие, общий расчёт (новый вариант): параметр Eur                  */
#define PARAM_SHORT_NAME_PRS3_CU          "PRS3_CU"        /**< Трёхосное сжатие, общий расчёт (новый вариант): параметр Cu                   */
#define PARAM_SHORT_NAME_PRS3_PUASSON     "PRS3_PUASSON"   /**< Трёхосное сжатие, общий расчёт (новый вариант): параметр Коэффициент Пуассона */
#define PARAM_SHORT_NAME_PRS3_DILATAN     "PRS3_DILATAN"   /**< Трёхосное сжатие, общий расчёт (новый вариант): параметр Угол Дилатансии      */

#define PARAM_SHORT_NAME_COMBINED_PRS3_FI      "COMBINED_PRS3_FI"      /**< Трёхосное сжатие, комбинация всех видов расчёта (старых и новых): параметр Fi                   */
#define PARAM_SHORT_NAME_COMBINED_PRS3_C       "COMBINED_PRS3_C"       /**< Трёхосное сжатие, комбинация всех видов расчёта (старых и новых): параметр C                    */
#define PARAM_SHORT_NAME_COMBINED_PRS3_E       "COMBINED_PRS3_E"       /**< Трёхосное сжатие, комбинация всех видов расчёта (старых и новых): параметр E                    */
#define PARAM_SHORT_NAME_COMBINED_PRS3_E50     "COMBINED_PRS3_E50"     /**< Трёхосное сжатие, комбинация всех видов расчёта (старых и новых): параметр E50                  */
#define PARAM_SHORT_NAME_COMBINED_PRS3_EUR     "COMBINED_PRS3_EUR"     /**< Трёхосное сжатие, комбинация всех видов расчёта (старых и новых): параметр Eur                  */
#define PARAM_SHORT_NAME_COMBINED_PRS3_CU      "COMBINED_PRS3_CU"      /**< Трёхосное сжатие, комбинация всех видов расчёта (старых и новых): параметр Cu                   */
#define PARAM_SHORT_NAME_COMBINED_PRS3_PUASSON "COMBINED_PRS3_PUASSON" /**< Трёхосное сжатие, комбинация всех видов расчёта (старых и новых): параметр Коэффициент Пуассона */
#define PARAM_SHORT_NAME_COMBINED_PRS3_DILATAN "COMBINED_PRS3_DILATAN" /**< Трёхосное сжатие, комбинация всех видов расчёта (старых и новых): параметр Угол Дилатансии      */

#define PARAM_SHORT_NAME_CMPRS_EOED    "CMPRS_EOED"       /**< Компрессионноe сжатие: параметр Eoed     */
#define PARAM_SHORT_NAME_CMPRS_EK      "CMPRS_EK"         /**< Компрессионноe сжатие: параметр Ek       */
#define PARAM_SHORT_NAME_CMPRS_M0      "CMPRS_M0"         /**< Компрессионноe сжатие: параметр m0       */
#define PARAM_SHORT_NAME_CMPRS_PREF    "CMPRS_PREF"       /**< Компрессионноe сжатие: параметр P ref    */
#define PARAM_SHORT_NAME_CMPRS_EOEDREF "CMPRS_EOEDREF"    /**< Компрессионноe сжатие: параметр Eoed ref */
#define PARAM_SHORT_NAME_CMPRS_M       "CMPRS_M"          /**< Компрессионноe сжатие: параметр m        */
#define PARAM_SHORT_NAME_CMPRS_EOEDK   "CMPRS_EOEDK"      /**< Компрессионноe сжатие: параметр Eoed K   */
#define PARAM_SHORT_NAME_CMPRS_EUR     "CMPRS_EUR"        /**< Компрессионноe сжатие: параметр Eur      */
#define PARAM_SHORT_NAME_CMPRS_KA      "CMPRS_KA"         /**< Компрессионноe сжатие: параметр Ka       */

#define PARAM_SHORT_NAME_SHEAR_FI      "SHEAR_FI"         /**< Одноплоскостной срез: параметр Fi */
#define PARAM_SHORT_NAME_SHEAR_C       "SHEAR_C"          /**< Одноплоскостной срез: параметр C  */

#define PARAM_SHORT_NAME_FROZENCMPRS_EF      "FROZENCMPRS_EF"         /**< Компрессионноe сжатие мерзл. грунта: параметр Ef       */
#define PARAM_SHORT_NAME_FROZENCMPRS_MF      "FROZENCMPRS_MF"         /**< Компрессионноe сжатие мерзл. грунта: параметр mf       */
#define PARAM_SHORT_NAME_FROZENCMPRS_KPORIST "FROZENCMPRS_KPORIST"    /**< Компрессионноe сжатие мерзл. грунта: параметр Kporist  */
#define PARAM_SHORT_NAME_FROZENCMPRS_MTH     "FROZENCMPRS_MTH"        /**< Компрессионноe сжатие мерзл. грунта: параметр m        */
#define PARAM_SHORT_NAME_FROZENCMPRS_ATH     "FROZENCMPRS_ATH"        /**< Компрессионноe сжатие мерзл. грунта: параметр Ath      */

#define PARAM_SHORT_NAME_SLUMP_EPSYLON_SL      PROCESS_VALUES_SLUMP_EpsylonSl_d_ed         /**< Просадочность: параметр epsylon_sl */
#define PARAM_SHORT_NAME_SLUMP_P_SL            PROCESS_VALUES_SLUMP_Psl_kPa                /**< Просадочность: параметр p_sl       */
#define PARAM_SHORT_NAME_SLUMP_W_SL            PROCESS_VALUES_SLUMP_Wsl_d_ed               /**< Просадочность: параметр w_sl       */

// добавлено 18.06.2020 г.

/*------------------------------------------------------------------*/
/** @class TDBAllProcessOfProba
 *  @brief класс, содержащий все обработки по пробе
<!----------------------------------------------------------------->*/
class TDBAllProcessOfProba
{
  public:

    TDBAllProcessOfProba () {Clear ();}
   ~TDBAllProcessOfProba () {Clear ();}

    int ProbaID;

    double    Get_PRS3_FCE_C      () const {return process_prs3_fce.C    ;}
    double    Get_PRS3_FCE_FI     () const {return process_prs3_fce.Fi   ;}
//  double    Get_PRS3_FCE_E      () const {return fabs (process_prs3_fce.Etangent);}
//  double    Get_PRS3_FCE_E50    () const {return process_prs3_fce.E50     ;}
    double    Get_PRS3_FCE_E      () const {return process_prs3_fce.Get_Etangent ();}
    double    Get_PRS3_FCE_E50    () const {return process_prs3_fce.Get_E50      ();}
    double    Get_PRS3_FCE_E_E50  () const
    {
        if (0);
        else if (HasValue_PRS3_FCE_E50 ()) return Get_PRS3_FCE_E50 ();
        else if (HasValue_PRS3_FCE_E   ()) return Get_PRS3_FCE_E   ();
        else                               return TVoidValueWork :: GetValue ();
    }

    double    Get_PRS3_FC_C       () const {return process_prs3_fc.C     ;}
    double    Get_PRS3_FC_FI      () const {return process_prs3_fc.Fi    ;}
    double    Get_PRS3_FC_E50     () const {return TVoidValueWork :: GetValue ();}
    double    Get_PRS3_FC_E       () const {return TVoidValueWork :: GetValue ();}
    double    Get_PRS3_FC_E_E50   () const {return TVoidValueWork :: GetValue ();}

    double    Get_PRS3_E_C        () const {return TVoidValueWork :: GetValue ();}
    double    Get_PRS3_E_FI       () const {return TVoidValueWork :: GetValue ();}
//  double    Get_PRS3_E_E        () const {return fabs (process_prs3_e.Etangent);}
//  double    Get_PRS3_E_E50      () const {return process_prs3_e.E50     ;}
    double    Get_PRS3_E_E        () const {return process_prs3_e.Get_Etangent ();}
    double    Get_PRS3_E_E50      () const {return process_prs3_e.Get_E50      ();}
    double    Get_PRS3_E_E_E50    () const
    {
        if (0);
        else if (HasValue_PRS3_E_E50 ()) return Get_PRS3_E_E50 ();
        else if (HasValue_PRS3_E_E   ()) return Get_PRS3_E_E   ();
        else                             return TVoidValueWork :: GetValue ();
    }

    double    Get_PRS3_Cu_Old     () const {return process_prs3_cu.Cu ;}

//private:
    double    Get_PRS3_C          () const {return process_prs3.C        ;}    ///< удельное сцепление
    double    Get_PRS3_FI         () const {return process_prs3.Fi       ;}    ///< угол внутреннего трения
//  double    Get_PRS3_E_TANGENT  () const {return process_prs3.Etangent ;}    ///< модуль деформации E (здесь его для отличия назвали E касательный)
//  double    Get_PRS3_E50        () const {return process_prs3.E50      ;}    ///< секущий модуль деформации Е50
    double    Get_PRS3_E_TANGENT  () const {return process_prs3.Get_Etangent ();}
    double    Get_PRS3_E50        () const {return process_prs3.Get_E50      ();}
    double    Get_PRS3_E_UR       () const {return process_prs3.Eur      ;}    ///< модуль деформации повторного нагружения Еur
    double    Get_PRS3_CU         () const {return process_prs3.Cu       ;}    ///< сопротивление недренированному сдвигу сu
    double    Get_PRS3_PUASSON    () const {return process_prs3.Puasson  ;}    ///< коэффициент поперечной деформации ϑ (коэффициент Пуассона)
    double    Get_PRS3_DILATAN    () const {return process_prs3.Dilatan  ;}    ///< угол дилатансии ψ

//public:
/*
    double    Get_CMPRS_EOED      () const {return process_cmprs.Eoed    ;}
    double    Get_CMPRS_M0        () const {return process_cmprs.m0      ;}
    double    Get_CMPRS_EK        () const {return process_cmprs.Ek      ;}
    double    Get_CMPRS_EOEDREF   () const {return process_cmprs.Eoed_ref;}
    double    Get_CMPRS_M         () const {return process_cmprs.m       ;}
*/
    double    Get_CMPRS_EOED      () const {return process_cmprs.Eoed    ;}
    double    Get_CMPRS_EK        () const {return process_cmprs.Ek      ;}
    double    Get_CMPRS_M0        () const {return process_cmprs.m0      ;}
    double    Get_CMPRS_PREF      () const {return process_cmprs.Pref    ;}
    double    Get_CMPRS_EOEDREF   () const {return process_cmprs.Eoed_ref;}
    double    Get_CMPRS_M         () const {return process_cmprs.m       ;}
//  double    Get_CMPRS_EOEDK     () const {return process_cmprs.Eoed_k  ;}
//  double    Get_CMPRS_EUR       () const {return process_cmprs.Eur     ;}
//  double    Get_CMPRS_KA        () const {return process_cmprs.Ka      ;}
//  double    Get_CMPRS_EOEDK     () const {return process_cmprs.ExtraPropertiesDouble.GetVal (PARAM_SHORT_NAME_CMPRS_EOEDK);}
//  double    Get_CMPRS_EUR       () const {return process_cmprs.ExtraPropertiesDouble.GetVal (PARAM_SHORT_NAME_CMPRS_EUR  );}
//  double    Get_CMPRS_KA        () const {return process_cmprs.ExtraPropertiesDouble.GetVal (PARAM_SHORT_NAME_CMPRS_KA   );}
    double    Get_CMPRS_ExtraDouble (QString aName) const {return process_cmprs.ExtraPropertiesDouble.GetVal (aName);}
    QString   Get_CMPRS_ExtraString (QString aName) const {return process_cmprs.ExtraPropertiesString.GetVal (aName);}

    double    Get_SHEAR_C         () const {return process_shear.C       ;}
    double    Get_SHEAR_FI        () const {return process_shear.Fi      ;}

    double    Get_FROZENCMPRS_EF        () const {return process_frozencmprs.Ef      ;}
    double    Get_FROZENCMPRS_MF        () const {return process_frozencmprs.mf      ;}
    double    Get_FROZENCMPRS_KPORIST   () const {return process_frozencmprs.Kporist ;}
    double    Get_FROZENCMPRS_MTH       () const {return process_frozencmprs.mth     ;}
    double    Get_FROZENCMPRS_ATH       () const {return process_frozencmprs.Ath     ;}

//  double    Get_SLUMP_EF        () const {return process_slump.Ef      ;}
//  double    Get_SLUMP_MF        () const {return process_slump.mf      ;}
//  double    Get_SLUMP_KPORIST   () const {return process_slump.Kporist ;}
//  double    Get_SLUMP_MTH       () const {return process_slump.mth     ;}
//  double    Get_SLUMP_ATH       () const {return process_slump.Ath     ;}
    double    Get_SLUMP_ParamByName (QString inParamName) const {return process_slump.PropertiesDouble.GetVal (inParamName);}

    bool HasValue_PRS3_FCE_C      () const {return TVoidValueWork::HasValue (process_prs3_fce.C    );}
    bool HasValue_PRS3_FCE_FI     () const {return TVoidValueWork::HasValue (process_prs3_fce.Fi   );}
//  bool HasValue_PRS3_FCE_E50    () const {return TVoidValueWork::HasValue (process_prs3_fce.E50     );}
//  bool HasValue_PRS3_FCE_E      () const {return TVoidValueWork::HasValue (process_prs3_fce.Etangent);}
    bool HasValue_PRS3_FCE_E50    () const {return TVoidValueWork::HasValue (process_prs3_fce.Get_E50      ());}
    bool HasValue_PRS3_FCE_E      () const {return TVoidValueWork::HasValue (process_prs3_fce.Get_Etangent ());}
    bool HasValue_PRS3_FCE_E_E50  () const {return (HasValue_PRS3_FCE_E50 () || HasValue_PRS3_FCE_E ());}

    bool HasValue_PRS3_FC_C       () const {return TVoidValueWork::HasValue (process_prs3_fc.C     );}
    bool HasValue_PRS3_FC_FI      () const {return TVoidValueWork::HasValue (process_prs3_fc.Fi    );}
    bool HasValue_PRS3_FC_E50     () const {return false;}
    bool HasValue_PRS3_FC_E       () const {return false;}
    bool HasValue_PRS3_FC_E_E50   () const {return false;}

    bool HasValue_PRS3_E_C        () const {return false;}
    bool HasValue_PRS3_E_FI       () const {return false;}
//  bool HasValue_PRS3_E_E50      () const {return TVoidValueWork::HasValue (process_prs3_e.E50     );}
//  bool HasValue_PRS3_E_E        () const {return TVoidValueWork::HasValue (process_prs3_e.Etangent);}
    bool HasValue_PRS3_E_E50      () const {return TVoidValueWork::HasValue (process_prs3_e.Get_E50      ());}
    bool HasValue_PRS3_E_E        () const {return TVoidValueWork::HasValue (process_prs3_e.Get_Etangent ());}
    bool HasValue_PRS3_E_E_E50    () const {return (HasValue_PRS3_E_E50 () || HasValue_PRS3_E_E ());}

    bool HasValue_PRS3_CU_Old     () const {return TVoidValueWork::HasValue (process_prs3_cu.Cu    );}

//private:
    bool HasValue_PRS3_C          () const {return TVoidValueWork::HasValue (process_prs3.C        );}    ///< удельное сцепление
    bool HasValue_PRS3_FI         () const {return TVoidValueWork::HasValue (process_prs3.Fi       );}    ///< угол внутреннего трения
//  bool HasValue_PRS3_E_TANGENT  () const {return TVoidValueWork::HasValue (process_prs3.Etangent );}    ///< модуль деформации E (здесь его для отличия назвали E касательный)
//  bool HasValue_PRS3_E50        () const {return TVoidValueWork::HasValue (process_prs3.E50      );}    ///< секущий модуль деформации Е50
    bool HasValue_PRS3_E_TANGENT  () const {return TVoidValueWork::HasValue (process_prs3.Get_Etangent ());}    ///< модуль деформации E (здесь его для отличия назвали E касательный)
    bool HasValue_PRS3_E50        () const {return TVoidValueWork::HasValue (process_prs3.Get_E50      ());}    ///< секущий модуль деформации Е50
    bool HasValue_PRS3_E_UR       () const {return TVoidValueWork::HasValue (process_prs3.Eur      );}    ///< модуль деформации повторного нагружения Еur
    bool HasValue_PRS3_CU         () const {return TVoidValueWork::HasValue (process_prs3.Cu       );}    ///< сопротивление недренированному сдвигу сu
    bool HasValue_PRS3_PUASSON    () const {return TVoidValueWork::HasValue (process_prs3.Puasson  );}    ///< коэффициент поперечной деформации ϑ (коэффициент Пуассона)
    bool HasValue_PRS3_DILATAN    () const {return TVoidValueWork::HasValue (process_prs3.Dilatan  );}    ///< угол дилатансии ψ

//public:
/*
    bool HasValue_CMPRS_EOED      () const {return TVoidValueWork::HasValue (process_cmprs.Eoed    );}
    bool HasValue_CMPRS_M0        () const {return TVoidValueWork::HasValue (process_cmprs.m0      );}
    bool HasValue_CMPRS_EK        () const {return TVoidValueWork::HasValue (process_cmprs.Ek      );}
    bool HasValue_CMPRS_EOEDREF   () const {return TVoidValueWork::HasValue (process_cmprs.Eoed_ref);}
    bool HasValue_CMPRS_M         () const {return TVoidValueWork::HasValue (process_cmprs.m       );}
*/
    bool HasValue_CMPRS_EOED      () const {return TVoidValueWork::HasValue (process_cmprs.Eoed    );}
    bool HasValue_CMPRS_EK        () const {return TVoidValueWork::HasValue (process_cmprs.Ek      );}
    bool HasValue_CMPRS_M0        () const {return TVoidValueWork::HasValue (process_cmprs.m0      );}
    bool HasValue_CMPRS_PREF      () const {return TVoidValueWork::HasValue (process_cmprs.Pref    );}
    bool HasValue_CMPRS_EOEDREF   () const {return TVoidValueWork::HasValue (process_cmprs.Eoed_ref);}
    bool HasValue_CMPRS_M         () const {return TVoidValueWork::HasValue (process_cmprs.m       );}
//  bool HasValue_CMPRS_EOEDK     () const {return TVoidValueWork::HasValue (process_cmprs.Eoed_k  );}
//  bool HasValue_CMPRS_EUR       () const {return TVoidValueWork::HasValue (process_cmprs.Eur     );}
//  bool HasValue_CMPRS_KA        () const {return TVoidValueWork::HasValue (process_cmprs.Ka      );}
    bool HasValue_CMPRS_ExtraDouble (QString aName) const {return process_cmprs.ExtraPropertiesDouble.HasVal (aName);}
    bool HasValue_CMPRS_ExtraString (QString aName) const {return process_cmprs.ExtraPropertiesString.HasVal (aName);}

    bool HasValue_SHEAR_C         () const {return TVoidValueWork::HasValue (process_shear.C       );}
    bool HasValue_SHEAR_FI        () const {return TVoidValueWork::HasValue (process_shear.Fi      );}

    bool HasValue_FROZENCMPRS_EF        () const {return process_frozencmprs.IsProcessed_Ef      ();}
    bool HasValue_FROZENCMPRS_MF        () const {return process_frozencmprs.IsProcessed_mf      ();}
    bool HasValue_FROZENCMPRS_KPORIST   () const {return process_frozencmprs.IsProcessed_Kporist ();}
    bool HasValue_FROZENCMPRS_MTH       () const {return process_frozencmprs.IsProcessed_mth     ();}
    bool HasValue_FROZENCMPRS_ATH       () const {return process_frozencmprs.IsProcessed_Ath     ();}
    bool HasValue_FROZENCMPRS_ANY       () const {return process_frozencmprs.IsUsedExperimentID  ();}

//  bool HasValue_SLUMP_EF        () const {return process_slump.IsProcessed_Ef      ();}
//  bool HasValue_SLUMP_MF        () const {return process_slump.IsProcessed_mf      ();}
//  bool HasValue_SLUMP_KPORIST   () const {return process_slump.IsProcessed_Kporist ();}
//  bool HasValue_SLUMP_MTH       () const {return process_slump.IsProcessed_mth     ();}
//  bool HasValue_SLUMP_ATH       () const {return process_slump.IsProcessed_Ath     ();}
//  bool HasValue_SLUMP_ANY       () const {return process_slump.IsUsedExperimentID  ();}
    bool HasValue_SLUMP_ParamByName (QString inParamName) const {return process_slump.PropertiesDouble.HasVal (inParamName);}
    bool HasValue_SLUMP_ANY       () const {return process_slump.IsUsedExperimentID_Any ();}

    double Get_COMBINED_PRS3_C          () const/**/;
    double Get_COMBINED_PRS3_FI         () const/**/;
    double Get_COMBINED_PRS3_E_TANGENT  () const/**/;
    double Get_COMBINED_PRS3_E50        () const/**/;
    double Get_COMBINED_PRS3_E_UR       () const/**/;
    double Get_COMBINED_PRS3_CU         () const/**/;
    double Get_COMBINED_PRS3_PUASSON    () const/**/;
    double Get_COMBINED_PRS3_DILATAN    () const/**/;

    bool HasValue_COMBINED_PRS3_C          () const/**/;
    bool HasValue_COMBINED_PRS3_FI         () const/**/;
    bool HasValue_COMBINED_PRS3_E_TANGENT  () const/**/;
    bool HasValue_COMBINED_PRS3_E50        () const/**/;
    bool HasValue_COMBINED_PRS3_E_UR       () const/**/;
    bool HasValue_COMBINED_PRS3_CU         () const/**/;
    bool HasValue_COMBINED_PRS3_PUASSON    () const/**/;
    bool HasValue_COMBINED_PRS3_DILATAN    () const/**/;

    void SetProcess_PRS3_FCE    (TDBTableProcess_Prs3        Proc) {process_prs3_fce    = Proc; MakeCombinedPrs3Proc ();}
    void SetProcess_PRS3_FC     (TDBTableProcess_Prs3        Proc) {process_prs3_fc     = Proc; MakeCombinedPrs3Proc ();}
    void SetProcess_PRS3_E      (TDBTableProcess_Prs3        Proc) {process_prs3_e      = Proc; MakeCombinedPrs3Proc ();}
    void SetProcess_PRS3_CU     (TDBTableProcess_Prs3        Proc) {process_prs3_cu     = Proc; MakeCombinedPrs3Proc ();}
    void SetProcess_PRS3        (TDBTableProcess_Prs3        Proc) {process_prs3        = Proc; MakeCombinedPrs3Proc ();}
    void SetProcess_CMPRS       (TDBTableProcess_Cmprs       Proc) {process_cmprs       = Proc;                         }
    void SetProcess_SHEAR       (TDBTableProcess_Shear       Proc) {process_shear       = Proc;                         }
    void SetProcess_FROZENCMPRS (TDBTableProcess_FrozenCmprs Proc) {process_frozencmprs = Proc;                         }
//  void SetProcess_SLUMP       (TDBTableProcess_Slump       Proc) {process_slump       = Proc;                         }
    void SetProcess_SLUMP       (TDBTableProcess_Universal   Proc) {process_slump       = Proc;                         }

    bool IsProcess_ByParamName (QString argParamName) const;
    bool IsReport_ByParamName  (QString argParamName) const;

    TDBTableProcess_Prs3        GetProcess_PRS3_FCE () const {return process_prs3_fce;}
    TDBTableProcess_Prs3        GetProcess_PRS3_FC  () const {return process_prs3_fc ;}
    TDBTableProcess_Prs3        GetProcess_PRS3_E   () const {return process_prs3_e  ;}
    TDBTableProcess_Prs3        GetProcess_PRS3_CU  () const {return process_prs3_cu ;}
    TDBTableProcess_Prs3        GetProcess_PRS3     () const {return process_prs3    ;}
    TDBTableProcess_Prs3        GetProcess_Combined_PRS3 () const;
    TDBTableProcess_Cmprs       GetProcess_CMPRS    () const {return process_cmprs   ;}
    TDBTableProcess_Shear       GetProcess_SHEAR    () const {return process_shear   ;}
    TDBTableProcess_FrozenCmprs GetProcess_FROZENCMPRS   () const {return process_frozencmprs;}
//  TDBTableProcess_Slump       GetProcess_SLUMP    () const {return process_slump   ;}
    TDBTableProcess_Universal   GetProcess_SLUMP    () const {return process_slump   ;}

    TDBTableProcess_Prs3        GetProcess_PRS3_FromCombined (QString argParamName) const;

    TDBTableProcess_Prs3        GetProcess_PRS3_ByParamName        (QString argParamName) const;
    TDBTableProcess_Cmprs       GetProcess_CMPRS_ByParamName       (QString argParamName) const;
    TDBTableProcess_Shear       GetProcess_SHEAR_ByParamName       (QString argParamName) const;
    TDBTableProcess_FrozenCmprs GetProcess_FROZENCMPRS_ByParamName (QString argParamName) const;
//  TDBTableProcess_Slump       GetProcess_SLUMP_ByParamName       (QString argParamName) const;
    TDBTableProcess_Universal   GetProcess_SLUMP_ByParamName       (QString argParamName) const;

    enum TProcType
    {
        usedprocNONE     = -1,

        usedprocPRS3     =  0,
        usedprocPRS3_FCE =  1,
        usedprocPRS3_FC  =  2,
        usedprocPRS3_E   =  3,
        usedprocPRS3_CU  =  4,

        usedprocCMPRS    =  5,

        usedprocSHEAR    =  6,

        usedprocFROZENCMPRS    =  7,
        usedprocSLUMP    =  8,


        usedprocStub = -1
    };

    TProcType GetProcType_PRS3_FromCombined (QString argParamName);


    bool IsSomeProcess (QString & ReasonString)
    {
        bool result = false;

        if (HasValue_PRS3_FCE_C () || HasValue_PRS3_FCE_FI () || HasValue_PRS3_FCE_E50 () || HasValue_PRS3_FCE_E ())
        {
            result = true;
            ReasonString = ReasonString + " (φ, c, E)";
        }
        if (HasValue_PRS3_FC_C  () || HasValue_PRS3_FC_FI  ())
        {
            result = true;
            ReasonString = ReasonString + " (φ, c)";
        }
        if (HasValue_PRS3_FCE_E50 () || HasValue_PRS3_FCE_E ())
        {
            result = true;
            ReasonString = ReasonString + " (E)";
        }
        if (HasValue_PRS3_CU_Old ())
        {
            result = true;
            ReasonString = ReasonString + " (Cu)";
        }
        if (HasValue_PRS3_C    () || HasValue_PRS3_FI () || HasValue_PRS3_E50     () || HasValue_PRS3_E_TANGENT () ||
            HasValue_PRS3_E_UR () || HasValue_PRS3_CU () || HasValue_PRS3_PUASSON () || HasValue_PRS3_DILATAN   ()  )
        {
            result = true;
            ReasonString = ReasonString + " (трёхосн.)";
        }
        if (HasValue_CMPRS_EOED    () || HasValue_CMPRS_M0 () || HasValue_CMPRS_EK () ||
            HasValue_CMPRS_EOEDREF () || HasValue_CMPRS_M ()  )
        {
            result = true;
            ReasonString = ReasonString + " (компрес.)";
        }
        if (HasValue_SHEAR_C  () || HasValue_SHEAR_FI  ())
        {
            result = true;
            ReasonString = ReasonString + " (сдвиг)";
        }

        if (HasValue_FROZENCMPRS_EF  () || HasValue_FROZENCMPRS_MF  () || HasValue_FROZENCMPRS_KPORIST () ||
            HasValue_FROZENCMPRS_ATH () || HasValue_FROZENCMPRS_MTH () || HasValue_FROZENCMPRS_ANY     ()  )
        {
            result = true;
            ReasonString = ReasonString + " (компрес. мерзл.)";
        }

//      if (HasValue_SLUMP_EF  () || HasValue_SLUMP_MF  () || HasValue_SLUMP_KPORIST () ||
//          HasValue_SLUMP_ATH () || HasValue_SLUMP_MTH () || HasValue_SLUMP_ANY     ()  )
        if (HasValue_SLUMP_ANY ())
        {
            result = true;
            ReasonString = ReasonString + " (просадочн.)";
        }

        return result;
    }

    void MakeCombinedPrs3Proc ();

    void Clear ()
    {
        ProbaID = -1;

        process_prs3_fce   .ClearFull ();
        process_prs3_fc    .ClearFull ();
        process_prs3_e     .ClearFull ();
        process_prs3_cu    .ClearFull ();
        process_prs3       .ClearFull ();
        process_cmprs      .ClearFull ();
        process_shear      .ClearFull ();
        process_frozencmprs.ClearFull ();
        process_slump      .ClearFull ();

        process_combined_prs3.ClearFull ();
        ProcUsedInCombined_Fi_C = usedprocNONE;
        ProcUsedInCombined_E    = usedprocNONE;
        ProcUsedInCombined_E50  = usedprocNONE;
        ProcUsedInCombined_Cu   = usedprocNONE;
    }

  private:

    TDBTableProcess_Prs3        process_prs3_fce   ;    // трёхосное сжатие, расчёт fce (прежний вариант)
    TDBTableProcess_Prs3        process_prs3_fc    ;    // трёхосное сжатие, расчёт fc  (прежний вариант)
    TDBTableProcess_Prs3        process_prs3_e     ;    // трёхосное сжатие, расчёт e   (прежний вариант)
    TDBTableProcess_Prs3        process_prs3_cu    ;    // трёхосное сжатие, расчёт cu  (прежний вариант)
    TDBTableProcess_Prs3        process_prs3       ;    // трёхосное сжатие
    TDBTableProcess_Cmprs       process_cmprs      ;    // компрессионное сжатие
    TDBTableProcess_Shear       process_shear      ;    // одноплоскостной срез
    TDBTableProcess_FrozenCmprs process_frozencmprs;    // компрессионное сжатие мерзлых грунтов
//  TDBTableProcess_Slump       process_slump      ;    // просадочность
    TDBTableProcess_Universal   process_slump      ;    // просадочность

    double E_from_old_E_E50 (double Old_E_E50) const
    {
        if ((TVoidValueWork::HasValue(Old_E_E50)) && (Old_E_E50 < 0.0))
        {
            return fabs (Old_E_E50);
        }
        else
        {
            double val;
            TVoidValueWork :: SetNoValue (val);
            return val;
        }
    }
    double E50_from_old_E_E50 (double Old_E_E50) const
    {
        if ((TVoidValueWork::HasValue(Old_E_E50)) && (Old_E_E50 >= 0.0))
        {
            return fabs (Old_E_E50);
        }
        else
        {
            double val;
            TVoidValueWork :: SetNoValue (val);
            return val;
        }
    }

    TDBTableProcess_Prs3  process_combined_prs3    ;    // трёхосное сжатие, комбинированные данные обработки
    TProcType ProcUsedInCombined_Fi_C;
    TProcType ProcUsedInCombined_E   ;
    TProcType ProcUsedInCombined_E50 ;
    TProcType ProcUsedInCombined_Cu  ;

    void GetProcessAndType_PRS3_FromCombined (QString argParamName, TProcType &argProcType, TDBTableProcess_Prs3 &argProcess) const;
};

/// @} <!-- end of @defgroup GRP_TDBAllProcessOfProba -->

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/**         @class TProbaDataExperimentFieldGroups
 * @brief   Тип список групп полей данных экспериментов
 * @details тип служит для информирования View-элементов (таблиц) о
 * том, какие столбцы модели относятся к данным экспериментов
 * различных типов это, в частности, позволит объединять ячейки,
 * относящиеся к одному типу
<!----------------------------------------------------------------->*/
class TProbaDataExperimentFieldGroups
{
  public:

    TProbaDataExperimentFieldGroups () {Clear ();}
   ~TProbaDataExperimentFieldGroups () {Clear ();}
    // Конструктор копирования
    TProbaDataExperimentFieldGroups (const TProbaDataExperimentFieldGroups &argFieldGroups)
    {
        Clear ();
        for (int i=0; i<argFieldGroups.ColGroups.count(); i++) ColGroups.append (argFieldGroups.ColGroups.at(i));
    }

    void Clear ()
    {
        ColGroups.clear ();
    }

    bool AddExpGroup (QString argExpName, int argColBegin, int argColEnd)
    {
        TFieldsGroup exp_group;
        exp_group.ExperimentTypeName = argExpName;
        exp_group.ColBegin = argColBegin;
        exp_group.ColEnd   = argColEnd  ;
        exp_group.ColCount = exp_group.ColEnd - exp_group.ColBegin + 1;

        if (exp_group.ColCount <= 0) return false;

        ColGroups.append (exp_group);

        return true;
    }

    int GetGroupsCount () {return ColGroups.count ();}

    QString GetExpTypeName (int argIdx)
    {
        if (argIdx <  0                ) return "";
        if (argIdx >= ColGroups.count()) return "";

        return ColGroups.at(argIdx).ExperimentTypeName;
    }

    int GetColBegin (int argIdx)
    {
        if (argIdx <  0                ) return -1;
        if (argIdx >= ColGroups.count()) return -1;

        return ColGroups.at(argIdx).ColBegin;
    }

    int GetColEnd (int argIdx)
    {
        if (argIdx <  0                ) return -1;
        if (argIdx >= ColGroups.count()) return -1;

        return ColGroups.at(argIdx).ColEnd;
    }

    int GetColCount (int argIdx)
    {
        if (argIdx <  0                ) return -1;
        if (argIdx >= ColGroups.count()) return -1;

        return ColGroups.at(argIdx).ColCount;
    }

private:

    struct TFieldsGroup
    {
        QString ExperimentTypeName;    // название типа эксперимента

        int ColBegin;    ///< номер столбца начала данных этого эксперимента
        int ColEnd  ;    ///< номер столбца конца  данных этого эксперимента
        int ColCount;    ///< число столбцов данных этого эксперимента
    };

    QVector <TFieldsGroup> ColGroups;


};

/*------------------------------------------------------------------*/




Q_DECLARE_METATYPE (TDBTableRecordObject *)
//Q_DECLARE_METATYPE (TVedomostOneRecord *)
Q_DECLARE_METATYPE (TDBTableRecordSkvazhina *)
Q_DECLARE_METATYPE (TDBTableRecordProba *)
Q_DECLARE_METATYPE (TDBTableRecordObrazec *)
//Q_DECLARE_METATYPE (TExpDataPrs3OneRecord *)
//Q_DECLARE_METATYPE (TDBTableRecordExperimentMetaData *)
Q_DECLARE_METATYPE (TDBTableExperimentMetaData_Common *)
Q_DECLARE_METATYPE (TDBTableExperimentMetaData_Prs3   *)
Q_DECLARE_METATYPE (TDBTableExperimentMetaData_Cmprs  *)
Q_DECLARE_METATYPE (TDBTableExperimentMetaData_Shear  *)
Q_DECLARE_METATYPE (TDBTableExperimentMetaData_FrozenCmprs  *)
//Q_DECLARE_METATYPE (TDBTableExperimentMetaData_Slump  *)
Q_DECLARE_METATYPE (TDBTableExperimentMetaData_Universal  *)
Q_DECLARE_METATYPE (TNN_KN_KD *)
Q_DECLARE_METATYPE (TDBAllProcessOfProba   *)


Q_DECLARE_METATYPE (TDBTableRecordObject   )
Q_DECLARE_METATYPE (TDBTableRecordSkvazhina)
Q_DECLARE_METATYPE (TDBTableRecordProba    )
Q_DECLARE_METATYPE (TDBTableRecordObrazec  )
//Q_DECLARE_METATYPE (TDBTableRecordExperimentMetaData)
Q_DECLARE_METATYPE (TDBTableExperimentMetaData_Common)
Q_DECLARE_METATYPE (TDBTableExperimentMetaData_Prs3  )
Q_DECLARE_METATYPE (TDBTableExperimentMetaData_Cmprs )
Q_DECLARE_METATYPE (TDBTableExperimentMetaData_Shear )
Q_DECLARE_METATYPE (TDBTableExperimentMetaData_FrozenCmprs )
//Q_DECLARE_METATYPE (TDBTableExperimentMetaData_Slump )
Q_DECLARE_METATYPE (TDBTableExperimentMetaData_Universal)
Q_DECLARE_METATYPE (TNN_KN_KD)
Q_DECLARE_METATYPE (TDBAllProcessOfProba)

Q_DECLARE_METATYPE (TProbaDataExperimentFieldGroups *)
Q_DECLARE_METATYPE (TProbaDataExperimentFieldGroups  )


#endif // DBTABLESTRUCT_H
