/**
  ******************************************************************
  * @file    experiment_datatype_SLUMP.h
  * @author  Kamenika-Lab
  * @version 0.2
  * @date    first commit: 27.01.2022
  * @date    last update : 18.02.2022
  * @brief   K-Lab.Pro
  * @details header-file for internal types definition of the
  *          slump experiment
  ******************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2017-2021 ProgressGeo</center></h2>
  * All rights reserved
  *
  ******************************************************************
  */

#ifndef EXPERIMENT_DATATYPE_SLUMP_H
#define EXPERIMENT_DATATYPE_SLUMP_H

#include <QTimer>
#include <QColor>
#include <QString>
#include "void_value_work.h"

#include "datatablestruct.h"

namespace spcExpType_SLUMP
{

    /// <!-- ---------------------------------------------------------- -->
    /// \brief схема обработки эксперимента (экспериментов)
    /// <!-- ---------------------------------------------------------- -->
    typedef enum TScheme
    {
        scheme_UNKNOWN         = 0,
        scheme_NONE            = 0,    ///< отсутствие обработки

        scheme_ONE_CURVE       = 1,    ///< по методу "одной кривой" (см. ГОСТ 23161-2012)
        scheme_TWO_CURVE       = 2,    ///< по методу "двух кривых"  (см. ГОСТ 23161-2012)
        scheme_COMBINED        = 3,    ///< "комбинированным" или "ускоренным" методом (см. ГОСТ 23161-2012, приложение В)
        scheme_FOUR_FIVE_CURVE = 4,    ///< по методу "четырёх-пяти кривых"" (см. ГОСТ 23161-2012, приложение Г)

        scheme_Stub = -1
    }
    TScheme;


    /// <!-- ---------------------------------------------------------- -->
    /// \brief Одна точка данных эксперимента
    /// <!-- ---------------------------------------------------------- -->
    class TExperimentOnePointData
    {
    public:
        TExperimentOnePointData () {Init();}
       ~TExperimentOnePointData () {Init();}

        int    StepNo  ;    ///< номер шага (ступени) нагружения

        double Time_min;    ///< время от начала эксперимента (в минутах)
        double dH_mm   ;    ///< вертикальная деформация (мм)

                            ///< оно же значения абсолютного сжатия
                            ///< (осадки и просадки) образца грунта
                            ///< (см. ГОСТ 23161-2012, п. 8.1а)

        double epsylon_d_ed;    ///< относительная вертикальная деформация (мм)

                            ///< оно же значения относительного сжатия образцов грунта
                            ///< при соответствующих значениях давления pi и условно
                            /// стабилизированных осадках и просадках
                            ///< (см. ГОСТ 23161-2012, п. 8.1б)

        double r_mm;        ///< поправка на упругую деформацию прибора (мм)

                            ///< \details поправка на упругую деформацию прибора при давлении pi,
                            ///< определяемая по результатам тарировки
                            ///< (см. ГОСТ 23161-2012, п. 8.1б)
                            ///< <br /> ***!!!ATT!!! если поправка уже учтена в dH_mm, то r_mm не нужен***

        double P_kPa   ;    ///< вертикальное давление на образец (кПа)

        double e_d_ed  ;    ///< коэффициент пористости

        void Clear () {Init ();}

        void SetAsBeginDataPoint ()
        {
            StepNo = 1;
            Time_min = 0.0;
            dH_mm = 0.0;
            epsylon_d_ed = 0.0;
            r_mm = 0.0;
            P_kPa = 0.0;
            e_d_ed = 0.0;
        }

    private:

        void Init ()
        {
            StepNo = -1;
            TVoidValueWork::SetNoValue (Time_min);
            TVoidValueWork::SetNoValue (dH_mm   );
            TVoidValueWork::SetNoValue (epsylon_d_ed);
            TVoidValueWork::SetNoValue (r_mm    );
            TVoidValueWork::SetNoValue (P_kPa   );
            TVoidValueWork::SetNoValue (e_d_ed  );
        }
    };

    bool operator== (const TExperimentOnePointData arg1, const TExperimentOnePointData arg2);
    bool operator!= (const TExperimentOnePointData arg1, const TExperimentOnePointData arg2);

    /// <!-- ---------------------------------------------------------- -->
    /// \brief Данные эксперимента (образца), передаваемые для обработки
    /// <!-- ---------------------------------------------------------- -->
    class TObrazecAndExperimentData
    {
    public:
        TObrazecAndExperimentData () {Init();}
       ~TObrazecAndExperimentData () {Init();}

        int ID;    ///< ID-образца

        QString ObrazecName;    ///< Обозначение образцв

                                ///< \details Также носит название номер образца или лабораторный номер.
                                ///< Это некий идентификатор, которым образец отмечается в отчётах.
                                ///< Может формироваться, например, из имени пробы и порядкового номера
                                ///< образца

//        QString SoilState  ;    ///< Состояние грунта
//        QString Equipment  ;    ///< Оборудование, на котором проводился эксперимент
//        QString ExperimentModeOrDescription;    ///< дополнительное описание (описание схемы или режима проведения эксперимента)
//        int     OBRAZEC_NO ; ///< номер образца
//    double    BEGIN_SIZE_H   ; ///< размер образца (высота ) в метрах до проведения эксперимента
//    double    BEGIN_SIZE_DIAM; ///< размер образца (диаметр) в метрах до проведения эксперимента
//    QString   DESCRIPTION    ; ///< пояснение
//    QDateTime DATE           ; ///< дата проведения эксперимента над данным образцом



        double We_perc;    ///< Влажность (в процентах)
        double Wp_perc;    ///< Влажность (в процентах)
        double WL_perc;    ///< Влажность (в процентах)

        double Ip_perc;    ///< Число пластичности (в процентах)
        double IL_d_ed;    ///< Показатель текучести (в долях единицы)

        double RoS_g_cm3;    ///< Плотность (в процентах)
        double Ro_g_cm3 ;    ///< Плотность (в процентах)
        double RoD_g_cm3;    ///< Плотность (в процентах)

        double e0_d_ed;    ///< Коэффициент пористости начальный (в долях единицы)

        double Sr_d_ed;    ///< Степень влажности (в долях единицы)

        double h0_mm;      ///< высота образца с природной влажностью (в мм)

                           ///< \details высота образца грунта с природной влажностью при
                           ///< природном давлении (на глубине отбора образца)
                           ///< (см. ГОСТ 23161-2012, п. 8.1б)

        double hN_mm;      ///< начальная высота образца (в мм)

                           ///< \details начальная высота образца грунта
                           ///< (высота рабочего кольца)
                           ///< (см. ГОСТ 23161-2012, п. 8.1б)

        double  DiameterN_mm;    ///< начальный диаметр образца (в мм)

        double dHe_mm;     ///<  сжатие образца с природной влажностью при природном давлении (в мм)

                           ///< \details абсолютное сжатие образца грунта с
                           ///< природной влажностью при природном давлении
                           ///< (см. ГОСТ 23161-2012, п. 8.1б)


        double Pset_kPa;   ///< заданное давление рЗ (kPa)

        double dHsl_mm;   ///<  дополнительное сжатие (просадка) грунта в результате замачивания (в мм)

                           ///< (см. ГОСТ 23161-2012, п. 8.3)

        double Hapos_mm;   ///< высота образца грунта с природной влажностью при заданном давлении (в мм)

                           ///< (см. ГОСТ 23161-2012, п. 8.3)

        double HsatP_mm;   ///< высота образца грунта после дополнительного сжатия (просадки) в результате замачивания (в мм)

                           ///< (см. ГОСТ 23161-2012, п. 8.3)

        double beta;       ///< величина коэффициента Beta, учитывающего отсутствие поперечного расширения грунта в компрессионном приборе

        QList <TExperimentOnePointData> ExperimentData; ///< Полный набор точек сырых данных эксперимента

                                                        ///< Здесь присутствуют только те параметры, которые
                                                        ///< непоредственно снимаются с прибора. Но, в отличии от
                                                        ///< данных, непосредственно участыующих в расчёте, 
                                                        ///< здесь находятся все точки, а не только
                                                        ///< точки на границах ступеней нагружения.

        /// \brief Сохранение данных по образцу в структуру, используемую
        ///        при работе с базой данных TDBTableRecordObrazec
        void SaveObrazecDataToDBStruct (TDBTableRecordObrazec *outPObr);
        /// \brief Считывание данных по образцу из структуры, используемой
        ///        при работе с базой данных TDBTableRecordObrazec
        void ReadObrazecDataFromDBStruct (TDBTableRecordObrazec *inPObr);

        /// \brief Сохранение данных эксперимента определения просадочности образца
        ///        в структуру, используемую при работе с базой данных TDBTableExperimentMetaData_Universal
        void SaveExperimentDataToDBStruct (TDBTableExperimentMetaData_Universal *outPExpMetaData);
        /// \brief Считывание данных эксперимента определения просадочности образца
        ///        из структуры, используемой при работе с базой данных TDBTableExperimentMetaData_Universal
        bool ReadExperimentDataFromDBStruct (TDBTableExperimentMetaData_Universal *inPExpMetaData, QString inFileArchieveDirPath);

    private:

        void Init ()
        {
            ID = -1;

            ObrazecName = "";

            TVoidValueWork::SetNoValue (We_perc);
            TVoidValueWork::SetNoValue (Wp_perc);
            TVoidValueWork::SetNoValue (WL_perc);

            TVoidValueWork::SetNoValue (Ip_perc);
            TVoidValueWork::SetNoValue (IL_d_ed);

            TVoidValueWork::SetNoValue (RoS_g_cm3);
            TVoidValueWork::SetNoValue (Ro_g_cm3 );
            TVoidValueWork::SetNoValue (RoD_g_cm3);

            TVoidValueWork::SetNoValue (e0_d_ed);
            TVoidValueWork::SetNoValue (Sr_d_ed);

            TVoidValueWork::SetNoValue (h0_mm   );
            TVoidValueWork::SetNoValue (hN_mm   );
            TVoidValueWork::SetNoValue (dHe_mm  );
            TVoidValueWork::SetNoValue (Pset_kPa);
            TVoidValueWork::SetNoValue (dHsl_mm );
            TVoidValueWork::SetNoValue (Hapos_mm);
            TVoidValueWork::SetNoValue (HsatP_mm);

            TVoidValueWork::SetNoValue (beta);

            TVoidValueWork::SetNoValue (DiameterN_mm);

            ExperimentData.clear ();
        }
    };


    /// <!-- ---------------------------------------------------------- -->
    /// \brief Исходные и расчётные данные эксперимента, описывающие
    ///        один интервал (шаг, ступень нагружения)
    /// <!-- ---------------------------------------------------------- -->
    class TOneIntervalData
    {
    public:
        TOneIntervalData () {Init();}
       ~TOneIntervalData () {Init();}

        TExperimentOnePointData Begin;    ///< Данные точки начала интервала
        TExperimentOnePointData End  ;    ///< Данные точки завершения интервала

        int StepNo;    ///< номер шага, соответствующий интервалу

        QString StateText;    ///< текстовое описание шага (например, "замачивание", "оттаивание" и т.д.)

        double Eoed_kPa;    ///< Одометрический модуль деформации (кПа)
        double Ek_kPa  ;    ///< Компрессионный модуль деформации (кПа)
        double m0_d_ed ;    ///< коэффициент пористости (в долях единицы)

        void Clear ()
        {
            StepNo = -1;

            StateText = QString ();

            Begin.Clear ();
            End  .Clear ();

            TVoidValueWork::SetNoValue (m0_d_ed );
            TVoidValueWork::SetNoValue (Eoed_kPa);
            TVoidValueWork::SetNoValue (Ek_kPa  );
        }

    private:
        void Init () {Clear ();}
    };

    bool operator== (const TOneIntervalData arg1, const TOneIntervalData arg2);
    bool operator!= (const TOneIntervalData arg1, const TOneIntervalData arg2);


    /// <!-- ---------------------------------------------------------- -->
    /// \brief Данные эксперимента, использованного при обработке
    /// <!-- ---------------------------------------------------------- -->
    class TExperimentDataUsedInProcess
    {
    public:
        TExperimentDataUsedInProcess () {Init();}
       ~TExperimentDataUsedInProcess () {Init();}

        TObrazecAndExperimentData Obrazec;              ///< Данные эксперимента и параметры образца

//      QList <TExperimentOnePointData> DataForProc;    ///< Набор точек данных при соответствующих значениях

        QList <TOneIntervalData> DataForProc;           ///< Набор точек данных при соответствующих значениях
                                                        ///< давления pi и условно стабилизированных осадках и просадках

                                                        ///< \details То есть, в данном массиве содержатся не все точки из
                                                        ///< выгрузки прибора, а только точки завершения стабилизации.
                                                        ///< Здесь условиями стабилизации считаются границы ступеней нагружения.
                                                        ///< Это точки, непосредственно участвующие в расчётах.

        QColor TrendColor;                              ///< Цвет, которым данные этого эксперимента отображаются на графиках расчёта

        /// роль (способ использования) эксперимента в обработке
        typedef enum TRoleApplied
        {
            roleNotUsed      = -1,   ///< Не используется

            roleSoakAtEnd    =  1,    ///< Используется как эксперимент с замачиванием на последней ступени ("первая кривая")
            roleSoakAtBegin  =  2,    ///< Используется как эксперимент с предварительным замачиванием      ("вторая кривая")
            roleSoakCombined =  3,    ///< Используется как эксперимент с "комбинированным замачиванием"
            roleSoakPartial  =  4,    ///< Используется как эксперимент с частичным предв. замачиванием и доувлажнением на посл. ступени

            roleStub         =  0
        }
        TRoleApplied;

        TRoleApplied RoleApplied;                       ///< Код, описывающий то, в какой роли использован данный эксперимент
                                                        ///< в обработке

                                                        ///< Например, при расчёте по нескольким кривым (экспериментам), один
                                                        ///< из них может использоваться для расчёта epsylon_sl (замачивание в конце),
                                                        ///< другой - для расчёта Psl и т.д.

        QString RoleAppliedToString () const
        {
            if (0);
            else if (RoleApplied == roleNotUsed     ) return QString ("roleNotUsed"     );

            else if (RoleApplied == roleSoakAtEnd   ) return QString ("roleSoakAtEnd"   );
            else if (RoleApplied == roleSoakAtBegin ) return QString ("roleSoakAtBegin" );
            else if (RoleApplied == roleSoakCombined) return QString ("roleSoakCombined");
            else if (RoleApplied == roleSoakPartial ) return QString ("roleSoakPartial" );

            else if (RoleApplied == roleStub        ) return QString ("roleStub"        );
            else                                      return QString ("roleStub"        );
        }

        void RoleAppliedFromString (QString s)
        {
            if (0);
            else if (s == QString ("roleNotUsed"     )) RoleApplied = roleNotUsed     ;

            else if (s == QString ("roleSoakAtEnd"   )) RoleApplied = roleSoakAtEnd   ;
            else if (s == QString ("roleSoakAtBegin" )) RoleApplied = roleSoakAtBegin ;
            else if (s == QString ("roleSoakCombined")) RoleApplied = roleSoakCombined;
            else if (s == QString ("roleSoakPartial" )) RoleApplied = roleSoakPartial ;

            else if (s == QString ("roleStub"        )) RoleApplied = roleStub        ;

            else                                        RoleApplied = roleStub        ;
        }

    private:

        void Init ()
        {
            DataForProc . clear   ();
            TrendColor  = QColor  ();
            RoleApplied = roleNotUsed;
        }
    };

    bool operator== (const TExperimentDataUsedInProcess arg1, const TExperimentDataUsedInProcess arg2);
    bool operator!= (const TExperimentDataUsedInProcess arg1, const TExperimentDataUsedInProcess arg2);

    /// <!-- ---------------------------------------------------------- -->
    /// \brief данные обработки эксперимента для внутреннего представления
    /// <!-- ---------------------------------------------------------- -->
    class TProcessData_Slump
    {
    public:
        TProcessData_Slump () {Init();}
       ~TProcessData_Slump () {}

        int ID;    ///< ID записи в БД для этой обработки


        TScheme Scheme;    ///< схема проведения эксперимента (и, соответственно, обработки)

        double  EpsylonSl_d_ed;    ///< Отн. просадочность (в долях единицы)

                                   ///< \details Определяется при замачивании в
                                   ///  конце или в процессе нагружения

        /// данные одной точки графика EpsylonSL от P (см. обработка "по двум кривым")
        typedef struct
        {
            double EpsylonSl_d_ed;
            double P_kPa         ;

            double EpsylonW_d_ed;
            double EpsylonE_d_ed;
        }
        TEpsylonSL_P_OnePoint;

        QList <TEpsylonSL_P_OnePoint> EpsylonSl_P;    ///< Набор точек для графика
                                   /// Отн. просадочность (в долях единицы) от
                                   /// давления (кПа). Определяется по методу
                                   /// "двух кривых'

                                   ///< \details Определяется при замачивании в
                                   ///  конце или в процессе нагружения

        double  Psl_kPa       ;    ///< Просадочное давление (в кПа)

                                   ///< \details Определяется при использовании
                                   ///  более чем одной кривой

        double  EpsylonSW_d_ed;    ///< Своб. отн. набухание (в долях единицы)

                                   ///< \details Определяется при замачивании
                                   ///  перед началом нагружения

        double  Wsl_d_ed      ;    ///< Начальная просадочная влажность (в долях единицы)

                                   ///< \details Определяется только по методу
                                   ///  "четырёх-пяти кривых"

        double  SoakAtEnd_H0_mm;    ///< высота образца грунта с природной влажностью при
                                   ///  природном давлении (на глубине отбора образца)


        double  SoakAtEnd_deltaHsl_mm;    ///< дополнительное сжатие (просадка) грунта
                                   ///  в результате замачивания

        double  Pset_kPa      ;    ///< заданное давление рЗ (kPa)

        QList <TExperimentDataUsedInProcess> UsedExperiments;

        void Clear () {Init ();}

        void ClearResValues ()
        {
            TVoidValueWork::SetNoValue (EpsylonSl_d_ed);
            TVoidValueWork::SetNoValue (Psl_kPa       );
            TVoidValueWork::SetNoValue (EpsylonSW_d_ed);
            TVoidValueWork::SetNoValue (Wsl_d_ed      );
            TVoidValueWork::SetNoValue (Pset_kPa      );
            TVoidValueWork::SetNoValue (SoakAtEnd_H0_mm      );
            TVoidValueWork::SetNoValue (SoakAtEnd_deltaHsl_mm);

            EpsylonSl_P.clear ();

            return;
        }

        /// \brief Сохранение данных по расчёту (обработке) в структуру, используемую
        ///        при работе с базой данных TDBTableProcess_Universal
        void SaveToDBStruct (TDBTableProcess_Universal *outPProcData);
        /// \brief Считывание данных по расчёту (обработке) из структуры, используемой
        ///        при работе с базой данных TDBTableProcess_Universal
        void ReadFromDBStruct (TDBTableProcess_Universal *inPProcData);


        /// \brief Проверка, данная обработка может считаться выполненной
        bool IsProcessed ();

    private:
        void Init ()
        {
            ID = -1;

            Scheme = scheme_NONE;

            UsedExperiments.clear ();

            ClearResValues ();
        }
    };

    bool operator== (const TProcessData_Slump arg1, const TProcessData_Slump arg2);
    bool operator!= (const TProcessData_Slump arg1, const TProcessData_Slump arg2);

} // end namespace spcExpType_SLUMP

/*------------------------------------------------------------------*/

#endif /*EXPERIMENT_DATATYPE_SLUMP_H*/
