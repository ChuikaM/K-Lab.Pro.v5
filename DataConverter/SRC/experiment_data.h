#ifndef EXPERIMENT_DATA_H
#define EXPERIMENT_DATA_H
//#include "datamanager.h"
#include <QtCore>
#include <QObject>

/*==================================================================*/
/**
 *  @file Содержит описание данных для экспериментов различных
 *        типов, а также описания функций для работы с данными
 *        экспериментов
 */
/*==================================================================*/

/*------------------------------------------------------------------*/
/* типы и константы, необходимые для настройки алгоритмов пред-     */
/* варительной подготовки данных эксперимента                       */
/*------------------------------------------------------------------*/
/*
#define POINTS_AS_BASE_TO_SMOOTH         20 // число точек на границах со сглаживаем участком, по которым проводится сглаживание
#define INTERVALS_TO_CALC_SMOOTHINTERVAL  2 // число интервалов на границах со сглаживаем участком, по которым берётся средний интервал для точек сглаживания
#define POLYNOM_POWER                     3 // степень аппроксимирующего полинома при сглаживании участков графиков
*/
#define PREP_COMMON_POLYNOM_POWER         3 // степень аппроксимирующего полинома при сглаживании участков графиков
#define PREP_COMMON_POLYNOM_POWER_MAX     7 // максимальная возможная степень аппроксимирующего полинома при сглаживании участков графиков

#define PREP_SMOOTH_POINTS_AS_BASE       20 // число точек на границах со сглаживаем участком, по которым проводится сглаживание

#define PREP_COMBO_MINIMAL_POINTS_COUNT             100
#define PREP_COMBO_MINIMAL_POINTS_FOR_LOCAL_APPROX   50
#define PREP_COMBO_FIRST_INTERVALS_COUNT             50
#define PREP_COMBO_MINIMAL_INTERVALS_COUNT         (PREP_COMBO_MINIMAL_POINTS_COUNT / PREP_COMBO_MINIMAL_POINTS_FOR_LOCAL_APPROX)

#define PREP_COMBO_INTERVAL_TUNE_K1_LIMIT  1.2
#define PREP_COMBO_INTERVAL_TUNE_K2_QUANT  0.85

#define PREP_COMBO_SIGNED_INTERVALS_DIAPAPASON_COEF 0.02
#define PREP_COMBO_DIVIDE_INTERVAL_MIN_SIZE 20

#define PREP_COMBO2_ARG_POLYNOM_POWER                   3
#define PREP_COMBO2_ARG_MINIMAL_POINTS_FOR_LOCAL_APPROX 10
#define PREP_COMBO2_ARG_DEVIATION_DETECT_COEF           20.0
#define PREP_COMBO2_ARG_MAX_WRONG_POINTS_COUNT          20

#define PREP_COMBO2_VAL_POLYNOM_POWER                   2   // 4
#define PREP_COMBO2_VAL_MINIMAL_POINTS_FOR_LOCAL_APPROX 15  // 15
#define PREP_COMBO2_VAL_DEVIATION_DETECT_COEF           5.0 // 5.0
#define PREP_COMBO2_VAL_MAX_WRONG_POINTS_COUNT          100 // 14


/// @class TExperimentDataPrepareConfig - содержит настройки алгоритмов для
///        предварительной подготовки данных эксперимента
class TExperimentDataPrepareConfig
{
  public:
    TExperimentDataPrepareConfig ()
    {
        // первоначально устанавливаются значения по умолчанию
        GetDefaultValues ();

        // считываем значения из текущих настроек приложения (если они имеются)
        ReadValuesFromAppSettings ();
    }
   ~TExperimentDataPrepareConfig () {}

    void GetDefaultValues          ();
    void ReadValuesFromAppSettings ();
    void StoreValuesToAppSettings  ();

//  int    GetCommon_PolynomPower                       () {return Common_PolynomPower                      ;}
    int    GetCommon_PolynomPower                       () {return (Common_PolynomPower <= Common_PolynomPowerMax) ? Common_PolynomPower : Common_PolynomPowerMax;}
    int    GetCommon_PolynomPowerMax                    () {return Common_PolynomPowerMax                   ;}

    int    GetCommon_MinimalPointsForLocalApproximation () {return Common_MinimalPointsForLocalApproximation;}
    int    GetCommon_MinimalPointsForPrepare            () {return Common_MinimalPointsForPrepare           ;}

    int    GetSmooth_PointsAsBase                       () {return Smooth_PointsAsBase                      ;}

    int    GetPrs3Combo_FirstIntervalsCount             () {return Prs3Combo_FirstIntervalsCount            ;}
    int    GetPrs3Combo_MinimalIntervalsCount           () {return Prs3Combo_MinimalIntervalsCount          ;}
    double GetPrs3Combo_IntervalTune_K1_Limit           () {return Prs3Combo_IntervalTune_K1_Limit          ;}
    double GetPrs3Combo_IntervalTune_K2_Quant           () {return Prs3Combo_IntervalTune_K2_Quant          ;}
    int    GetPrs3Combo_IntervalTune_MinPoints          () {return Prs3Combo_IntervalTune_MinPoints         ;}
    double GetPrs3Combo_SignedInterval_DiapazonRatio    () {return Prs3Combo_SignedInterval_DiapazonRatio   ;}

    int    GetShearCombo_ArgPolynomPower                () {return ShearCombo_ArgPolynomPower               ;}
    int    GetShearCombo_ArgMinimalPointsForLocalApprox () {return ShearCombo_ArgMinimalPointsForLocalApprox;}
    double GetShearCombo_ArgDeviationDetectCoef         () {return ShearCombo_ArgDeviationDetectCoef        ;}
    int    GetShearCombo_ArgMaxWrongPointsCount         () {return ShearCombo_ArgMaxWrongPointsCount        ;}

    int    GetShearCombo_ValPolynomPower                () {return ShearCombo_ValPolynomPower               ;}
    int    GetShearCombo_ValMinimalPointsForLocalApprox () {return ShearCombo_ValMinimalPointsForLocalApprox;}
    double GetShearCombo_ValDeviationDetectCoef         () {return ShearCombo_ValDeviationDetectCoef        ;}
    int    GetShearCombo_ValMaxWrongPointsCount         () {return ShearCombo_ValMaxWrongPointsCount        ;}

//  void SetCommon_PolynomPower                       (int    Val) {Common_PolynomPower                       = Val;}
//  void SetCommon_PolynomPowerMax                    (int    Val) {Common_PolynomPowerMax                    = Val;}
    void SetCommon_PolynomPower (int Val) {Common_PolynomPower = (Val > Common_PolynomPowerMax) ? Common_PolynomPowerMax : Val;}

    void SetCommon_MinimalPointsForLocalApproximation (int    Val) {Common_MinimalPointsForLocalApproximation = Val;}
    void SetCommon_MinimalPointsForPrepare            (int    Val) {Common_MinimalPointsForPrepare            = Val;}

    void SetSmooth_PointsAsBase                       (int    Val) {Smooth_PointsAsBase                       = Val;}

    void SetPrs3Combo_FirstIntervalsCount             (int    Val) {Prs3Combo_FirstIntervalsCount             = Val;}
    void SetPrs3Combo_MinimalIntervalsCount           (int    Val) {Prs3Combo_MinimalIntervalsCount           = Val;}
    void SetPrs3Combo_IntervalTune_K1_Limit           (double Val) {Prs3Combo_IntervalTune_K1_Limit           = Val;}
    void SetPrs3Combo_IntervalTune_K2_Quant           (double Val) {Prs3Combo_IntervalTune_K2_Quant           = Val;}
    void SetPrs3Combo_IntervalTune_MinPoints          (int    Val) {Prs3Combo_IntervalTune_MinPoints          = Val;}
    void SetPrs3Combo_SignedInterval_DiapazonRatio    (double Val) {Prs3Combo_SignedInterval_DiapazonRatio    = Val;}

    void SetShearCombo_ArgPolynomPower                (int    Val) {ShearCombo_ArgPolynomPower                = Val;}
    void SetShearCombo_ArgMinimalPointsForLocalApprox (int    Val) {ShearCombo_ArgMinimalPointsForLocalApprox = Val;}
    void SetShearCombo_ArgDeviationDetectCoef         (double Val) {ShearCombo_ArgDeviationDetectCoef         = Val;}
    void SetShearCombo_ArgMaxWrongPointsCount         (int    Val) {ShearCombo_ArgMaxWrongPointsCount         = Val;}

    void SetShearCombo_ValPolynomPower                (int    Val) {ShearCombo_ValPolynomPower                = Val;}
    void SetShearCombo_ValMinimalPointsForLocalApprox (int    Val) {ShearCombo_ValMinimalPointsForLocalApprox = Val;}
    void SetShearCombo_ValDeviationDetectCoef         (double Val) {ShearCombo_ValDeviationDetectCoef         = Val;}
    void SetShearCombo_ValMaxWrongPointsCount         (int    Val) {ShearCombo_ValMaxWrongPointsCount         = Val;}

  private:
    int Common_PolynomPower                      ;    // PREP_COMMON_POLYNOM_POWER     3
    int Common_PolynomPowerMax                   ;    // PREP_COMMON_POLYNOM_POWER_MAX 7

    int Common_MinimalPointsForPrepare;               // PREP_COMBO_MINIMAL_POINTS_COUNT 100
    int Common_MinimalPointsForLocalApproximation;    // #define PREP_COMBO_MINIMAL_POINTS_FOR_LOCAL_APPROX   50

    int Smooth_PointsAsBase                      ;    // PREP_SMOOTH_POINTS_AS_BASE                           20

    int    Prs3Combo_FirstIntervalsCount;             // PREP_COMBO_FIRST_INTERVALS_COUNT             50
    int    Prs3Combo_MinimalIntervalsCount;           // PREP_COMBO_MINIMAL_INTERVALS_COUNT         (PREP_COMBO_MINIMAL_POINTS_COUNT / PREP_COMBO_MINIMAL_POINTS_FOR_LOCAL_APPROX)
    double Prs3Combo_IntervalTune_K1_Limit;           // PREP_COMBO_INTERVAL_TUNE_K1_LIMIT  1.2
    double Prs3Combo_IntervalTune_K2_Quant;           // PREP_COMBO_INTERVAL_TUNE_K2_QUANT  0.85
    int    Prs3Combo_IntervalTune_MinPoints;          // PREP_COMBO_DIVIDE_INTERVAL_MIN_SIZE 20
    double Prs3Combo_SignedInterval_DiapazonRatio;    // PREP_COMBO_SIGNED_INTERVALS_DIAPAPASON_COEF 0.02

    int    ShearCombo_ArgPolynomPower;                // PREP_COMBO2_ARG_POLYNOM_POWER                   3
    int    ShearCombo_ArgMinimalPointsForLocalApprox; // PREP_COMBO2_ARG_MINIMAL_POINTS_FOR_LOCAL_APPROX 10
    double ShearCombo_ArgDeviationDetectCoef;         // PREP_COMBO2_ARG_DEVIATION_DETECT_COEF           20.0
    int    ShearCombo_ArgMaxWrongPointsCount;         // PREP_COMBO2_ARG_MAX_WRONG_POINTS_COUNT          20

    int    ShearCombo_ValPolynomPower;                // PREP_COMBO2_VAL_POLYNOM_POWER                   3
    int    ShearCombo_ValMinimalPointsForLocalApprox; // PREP_COMBO2_VAL_MINIMAL_POINTS_FOR_LOCAL_APPROX 10
    double ShearCombo_ValDeviationDetectCoef;         // PREP_COMBO2_VAL_DEVIATION_DETECT_COEF           20.0
    int    ShearCombo_ValMaxWrongPointsCount;         // PREP_COMBO2_VAL_MAX_WRONG_POINTS_COUNT          20
};



/*------------------------------------------------------------------*/
/* Типы, необходимые для хранения непосредственно данных экспери-   */
/* мента.                                                           */
/*------------------------------------------------------------------*/


/*------------------------------------------------------------------*/
/// @class DataPoint_TriaxialCompression - Точка данных эксперимента
///        3-осного сжатия
///
class DataPoint_TriaxialCompression
{
public:
    double TimeSec;                  ///< Время измерения в секундах

    enum TAction
    {
        actStart           = 1,
        actLoadStage       = 2,
        actWait            = 3,
        actStabilization   = 4,
        actWaitLimit       = 5,
        actCyclicUnloading = 6,
        actCyclicLoading   = 7,
        actUnload          = 8,

        actStub = 0
    };
    TAction Action;                  ///< Action

    QString ActionString () const
    {
        if      (Action == actStart          ) return QString ("Start"          );
        else if (Action == actLoadStage      ) return QString ("LoadStage"      );
        else if (Action == actWait           ) return QString ("Wait"           );
        else if (Action == actStabilization  ) return QString ("Stabilization"  );
        else if (Action == actWaitLimit      ) return QString ("WaitLimit"      );
        else if (Action == actCyclicUnloading) return QString ("CyclicUnloading");
        else if (Action == actCyclicLoading  ) return QString ("CyclicLoading"  );
        else if (Action == actUnload         ) return QString ("Unload"         );
        else                                   return QString (""               );
    }

    bool Action_Changed;             ///< признак Action_Changed

    QString Action_ChangedString () const
    {
        if (Action_Changed) return QString ("True");
        else                return QString (""    );
    }

    double SampleHeight_mm       ;   ///< Высота образца в мм
    double SampleDiameter_mm     ;   ///< Диаметр образца в мм
    double Deviator_kPa          ;   ///< Девиатор напряжения в кПа
    double VerticalDeformation_mm;   ///< Вертикальная деформация в мм
    double CellPress_kPa         ;   ///< CellPress в кПа
    double CellVolume_mm3        ;   ///< CellVolume в мм3
    double PorePress_kPa         ;   ///< Поровое давление в кПа
    double PoreVolume_mm3        ;   ///< PoreVolume в мм3
    double VerticalPress_kPa     ;   ///< Вертикальное напряжение в кПа

//  bool   USE_IN_PROCESSING     ;   ///< признак "использовать данную точку при обработке данных эксперимента"

    enum TTrajectory
    {
        trjRPSReconsolidation     = 1,
        trjMoisturingBackPressure = 2,
        trjConsolidation          = 3,
        trjCTC                    = 4,
        trjHC                     = 5,
        trjReconsolidationWoDrain = 6,

        trjStub = 0
    };

    TTrajectory Trajectory;          ///< Trajectory

    QString TrajectoryString () const
    {
        if      (Trajectory == trjRPSReconsolidation    ) return QString ("RPSReconsolidation"    );
        else if (Trajectory == trjMoisturingBackPressure) return QString ("MoisturingBackPressure");
        else if (Trajectory == trjConsolidation         ) return QString ("Consolidation"         );
        else if (Trajectory == trjCTC                   ) return QString ("CTC"                   );
        else if (Trajectory == trjHC                    ) return QString ("HC"                    );
        else if (Trajectory == trjReconsolidationWoDrain) return QString ("ReconsolidationWoDrain");
        else                                              return QString (""                      );
    }

    double Epsylon1              ;    ///< относительная вертикальная деформация
    double EpsylonV              ;    ///< относительная объёмная     деформация
/*
    double ShearDeform_mm        ;    ///< Абсолютная деформация среза в мм
    double ShearPressure_kPa     ;    ///< Напряжение среза в кПа
*/

    enum
    {
/*
        colidxTIME                 =  0,  ///< Время от начала испытаний в секундах
        colidxACTION               =  1,  ///< Действие
        colidxACTION_CHANGED       =  2,  ///< признак Action_Changed
        colidxSAMPLE_HEIGHT        =  3,  ///< Высота образца в мм
        colidxSAMPLE_DIAMETER      =  4,  ///< Диаметр образца в мм
        colidxDEVIATOR             =  5,  ///< Девиатор напряжения в кПа
        colidxVERTICAL_DEFORMATION =  6,  ///< Вертикальная деформация в мм
        colidxCELL_PRESS           =  7,  ///< Давление в камере в кПа
        colidxCELL_VOLUME          =  8,  ///< Измерение объема вытесненной жидкости из камеры в мм3
        colidxPORE_PRESS           =  9,  ///< Поровое давление в кПа
        colidxPORE_VOLUME          = 10,  ///< Объем вытесненной поровой жидкости в мм3
        colidxVERTICAL_PRESS       = 11,  ///< Вертикальное напряжение в кПа
        colidxTRAJECTORY           = 12,  ///< Траектория нагружения
        colidxEPSYLON1             = 13,  ///< Относительная вертикальная деформация

        columnsCOUNT               = 14,  ///< сюда вписать общее количество полей
*/
        colidxTIME                 =  0,  ///< Время от начала испытаний в секундах
        colidxSAMPLE_HEIGHT        =  1,  ///< Высота образца в мм
        colidxSAMPLE_DIAMETER      =  2,  ///< Диаметр образца в мм
        colidxVERTICAL_DEFORMATION =  3,  ///< Вертикальная деформация в мм
        colidxEPSYLON1             =  4,  ///< Относительная вертикальная деформация
        colidxVERTICAL_PRESS       =  5,  ///< Вертикальное напряжение в кПа
        colidxDEVIATOR             =  6,  ///< Девиатор напряжения в кПа
        colidxCELL_PRESS           =  7,  ///< Давление в камере в кПа
        colidxCELL_VOLUME          =  8,  ///< Измерение объема вытесненной жидкости из камеры в мм3
        colidxPORE_PRESS           =  9,  ///< Поровое давление в кПа
        colidxPORE_VOLUME          = 10,  ///< Объем вытесненной поровой жидкости в мм3
        colidxEPSYLONV             = 11,  ///< Относительная объёмная деформация
        colidxTRAJECTORY           = 12,  ///< Траектория нагружения
        colidxACTION               = 13,  ///< Траектория нагружения
        colidxACTION_CHANGED       = 14,  ///< Траектория нагружения

        columnsCOUNT               = 15,  ///< сюда вписать общее количество полей

        colidxStub = -1
    }
    Columns;

    DataPoint_TriaxialCompression ()
    {
        TimeSec = 0.0;    ///< Время измерения в секундах

        Action = actStub;

        Action_Changed = false;

        SampleHeight_mm        = 0.0;
        SampleDiameter_mm      = 0.0;
        Deviator_kPa           = 0.0;
        VerticalDeformation_mm = 0.0;
        CellPress_kPa          = 0.0;
        CellVolume_mm3         = 0.0;
        PorePress_kPa          = 0.0;
        PoreVolume_mm3         = 0.0;
        VerticalPress_kPa      = 0.0;

        Trajectory = trjStub;

        Epsylon1               = 0.0;
        EpsylonV               = 0.0;
/*
        ShearDeform_mm         = 0.0;    ///< Абсолютная деформация среза в мм
        ShearPressure_kPa      = 0.0;    ///< Напряжение среза в кПа
*/
    }

   ~DataPoint_TriaxialCompression () {}
};


/*------------------------------------------------------------------*/
/// @class DataPoint_OedometricCompression - Точка данных эксперимента
///        компрессионного сжатия
///
class DataPoint_OedometricCompression
{
public:
    double TimeSec;                  ///< Время измерения в секундах

    enum TAction
    {
        actStart           = 1,
        actLoadStage       = 2,
        actWait            = 3,
        actStabilization   = 4,
        actWaitLimit       = 5,
        actCyclicUnloading = 6,
        actCyclicLoading   = 7,
        actUnload          = 8,

        actStub = 0
    };
    TAction Action;                  ///< Action

    QString ActionString () const
    {
        if      (Action == actStart          ) return QString ("Start"          );
        else if (Action == actLoadStage      ) return QString ("LoadStage"      );
        else if (Action == actWait           ) return QString ("Wait"           );
        else if (Action == actStabilization  ) return QString ("Stabilization"  );
        else if (Action == actWaitLimit      ) return QString ("WaitLimit"      );
        else if (Action == actCyclicUnloading) return QString ("CyclicUnloading");
        else if (Action == actCyclicLoading  ) return QString ("CyclicLoading"  );
        else if (Action == actUnload         ) return QString ("Unload"         );
        else                                   return QString (""               );
    }

    bool Action_Changed;             ///< признак Action_Changed

    QString Action_ChangedString () const
    {
        if (Action_Changed) return QString ("True");
        else                return QString (""    );
    }

    double SampleHeight_mm       ;   ///< Высота образца в мм
    double SampleDiameter_mm     ;   ///< Диаметр образца в мм
    double Deviator_kPa          ;   ///< Девиатор напряжения в кПа
    double VerticalDeformation_mm;   ///< Вертикальная деформация в мм
    double CellPress_kPa         ;   ///< CellPress в кПа
    double CellVolume_mm3        ;   ///< CellVolume в мм3
    double PorePress_kPa         ;   ///< Поровое давление в кПа
    double PoreVolume_mm3        ;   ///< PoreVolume в мм3
    double VerticalPress_kPa     ;   ///< Вертикальное напряжение в кПа

//  bool   USE_IN_PROCESSING     ;   ///< признак "использовать данную точку при обработке данных эксперимента"

    enum TTrajectory
    {
        trjRPSReconsolidation     = 1,
        trjMoisturingBackPressure = 2,
        trjConsolidation          = 3,
        trjCTC                    = 4,
        trjHC                     = 5,
        trjReconsolidationWoDrain = 6,

        trjStub = 0
    };

    TTrajectory Trajectory;          ///< Trajectory

    QString TrajectoryString () const
    {
        if      (Trajectory == trjRPSReconsolidation    ) return QString ("RPSReconsolidation"    );
        else if (Trajectory == trjMoisturingBackPressure) return QString ("MoisturingBackPressure");
        else if (Trajectory == trjConsolidation         ) return QString ("Consolidation"         );
        else if (Trajectory == trjCTC                   ) return QString ("CTC"                   );
        else if (Trajectory == trjHC                    ) return QString ("HC"                    );
        else if (Trajectory == trjReconsolidationWoDrain) return QString ("ReconsolidationWoDrain");
        else                                              return QString (""                      );
    }

    double Epsylon1              ;    ///< относительная вертикальная деформация

    int    StepNo                ;    ///< номер шага эксперимента (начиная с 1)


    enum
    {
/*
        colidxTIME                 =  0,  ///< Время измерения в секундах
        colidxACTION               =  1,  ///< Action
        colidxACTION_CHANGED       =  2,  ///< признак Action_Changed
        colidxSAMPLE_HEIGHT        =  3,  ///< Высота образца в мм
        colidxSAMPLE_DIAMETER      =  4,  ///< Диаметр образца в мм
        colidxDEVIATOR             =  5,  ///< Девиатор напряжения в кПа
        colidxVERTICAL_DEFORMATION =  6,  ///< Вертикальная деформация в мм
        colidxCELL_PRESS           =  7,  ///< CellPress в кПа
        colidxCELL_VOLUME          =  8,  ///< CellVolume в мм3
        colidxPORE_PRESS           =  9,  ///< Поровое давление в кПа
        colidxPORE_VOLUME          = 10,  ///< PoreVolume в мм3
        colidxVERTICAL_PRESS       = 11,  ///< Вертикальное напряжение в кПа
        colidxTRAJECTORY           = 12,  ///< Trajectory
        colidxEPSYLON1             = 13,  ///< Относительная вертикальная деформация

        columnsCOUNT               = 14,  ///< сюда вписать общее количество полей
*/
        colidxTIME                 =  0,  ///< Время измерения в секундах
        colidxSAMPLE_HEIGHT        =  1,  ///< Высота образца в мм
        colidxSAMPLE_DIAMETER      =  2,  ///< Диаметр образца в мм
        colidxVERTICAL_DEFORMATION =  3,  ///< Вертикальная деформация в мм
        colidxEPSYLON1             =  4,  ///< Относительная вертикальная деформация
        colidxVERTICAL_PRESS       =  5,  ///< Вертикальное напряжение в кПа
        colidxSTEP_NO              =  6,  ///< Номер шага нагружения, начиная с 1

        columnsCOUNT               =  7,  ///< сюда вписать общее количество полей

        colidxStub = -1
    }
    Columns;

    DataPoint_OedometricCompression ()
    {
        TimeSec = 0.0;    ///< Время измерения в секундах

        Action = actStub;

        Action_Changed = false;

        SampleHeight_mm        = 0.0;
        SampleDiameter_mm      = 0.0;
        Deviator_kPa           = 0.0;
        VerticalDeformation_mm = 0.0;
        CellPress_kPa          = 0.0;
        CellVolume_mm3         = 0.0;
        PorePress_kPa          = 0.0;
        PoreVolume_mm3         = 0.0;
        VerticalPress_kPa      = 0.0;

        Trajectory = trjStub;

        Epsylon1               = 0.0;

        StepNo                 =  -1;
    }

   ~DataPoint_OedometricCompression () {}
};


/*------------------------------------------------------------------*/
/// @class DataPoint_DirectShear - Точка данных эксперимента
///        одноплоскостного среза
///
class DataPoint_DirectShear
{
public:
    double TimeSec;                  ///< Время измерения в секундах

    enum TAction
    {
        actStart           = 1,
        actLoadStage       = 2,
        actWait            = 3,
        actStabilization   = 4,
        actWaitLimit       = 5,
        actCyclicUnloading = 6,
        actCyclicLoading   = 7,
        actUnload          = 8,

        actStub = 0
    };
    TAction Action;                  ///< Action

    QString ActionString () const
    {
        if      (Action == actStart          ) return QString ("Start"          );
        else if (Action == actLoadStage      ) return QString ("LoadStage"      );
        else if (Action == actWait           ) return QString ("Wait"           );
        else if (Action == actStabilization  ) return QString ("Stabilization"  );
        else if (Action == actWaitLimit      ) return QString ("WaitLimit"      );
        else if (Action == actCyclicUnloading) return QString ("CyclicUnloading");
        else if (Action == actCyclicLoading  ) return QString ("CyclicLoading"  );
        else if (Action == actUnload         ) return QString ("Unload"         );
        else                                   return QString (""               );
    }

    bool Action_Changed;             ///< признак Action_Changed

    QString Action_ChangedString () const
    {
        if (Action_Changed) return QString ("True");
        else                return QString (""    );
    }

    double SampleHeight_mm       ;   ///< Высота образца в мм
    double SampleDiameter_mm     ;   ///< Диаметр образца в мм
    double Deviator_kPa          ;   ///< Девиатор напряжения в кПа
    double VerticalDeformation_mm;   ///< Вертикальная деформация в мм
    double CellPress_kPa         ;   ///< CellPress в кПа
    double CellVolume_mm3        ;   ///< CellVolume в мм3
    double PorePress_kPa         ;   ///< Поровое давление в кПа
    double PoreVolume_mm3        ;   ///< PoreVolume в мм3
    double VerticalPress_kPa     ;   ///< Вертикальное напряжение в кПа

//  bool   USE_IN_PROCESSING     ;   ///< признак "использовать данную точку при обработке данных эксперимента"

    enum TTrajectory
    {
        trjRPSReconsolidation     = 1,
        trjMoisturingBackPressure = 2,
        trjConsolidation          = 3,
        trjCTC                    = 4,
        trjHC                     = 5,
        trjReconsolidationWoDrain = 6,

        trjStub = 0
    };

    TTrajectory Trajectory;          ///< Trajectory

    QString TrajectoryString () const
    {
        if      (Trajectory == trjRPSReconsolidation    ) return QString ("RPSReconsolidation"    );
        else if (Trajectory == trjMoisturingBackPressure) return QString ("MoisturingBackPressure");
        else if (Trajectory == trjConsolidation         ) return QString ("Consolidation"         );
        else if (Trajectory == trjCTC                   ) return QString ("CTC"                   );
        else if (Trajectory == trjHC                    ) return QString ("HC"                    );
        else if (Trajectory == trjReconsolidationWoDrain) return QString ("ReconsolidationWoDrain");
        else                                              return QString (""                      );
    }

    double Epsylon1              ;    ///< относительная вертикальная деформация

    double ShearDeform_mm        ;    ///< Абсолютная деформация среза в мм
    double ShearPressure_kPa     ;    ///< Напряжение среза в кПа


    enum
    {
/*
        colidxTIME                 =  0,  ///< Время от начала испытаний в секундах
        colidxACTION               =  1,  ///< Действие
        colidxACTION_CHANGED       =  2,  ///< признак Action_Changed
        colidxSAMPLE_HEIGHT        =  3,  ///< Высота образца в мм
        colidxSAMPLE_DIAMETER      =  4,  ///< Диаметр образца в мм
        colidxDEVIATOR             =  5,  ///< Девиатор напряжения в кПа
        colidxVERTICAL_DEFORMATION =  6,  ///< Вертикальная деформация в мм
        colidxCELL_PRESS           =  7,  ///< Давление в камере в кПа
        colidxCELL_VOLUME          =  8,  ///< Измерение объема вытесненной жидкости из камеры в мм3
        colidxPORE_PRESS           =  9,  ///< Поровое давление в кПа
        colidxPORE_VOLUME          = 10,  ///< Объем вытесненной поровой жидкости в мм3
        colidxVERTICAL_PRESS       = 11,  ///< Вертикальное напряжение в кПа
        colidxTRAJECTORY           = 12,  ///< Траектория нагружения
        colidxEPSYLON1             = 13,  ///< Относительная вертикальная деформация

        columnsCOUNT               = 14,  ///< сюда вписать общее количество полей
*/
/*      colidxTIME                 =  0,  ///< Время от начала испытаний в секундах
        colidxSAMPLE_HEIGHT        =  1,  ///< Высота образца в мм
        colidxSAMPLE_DIAMETER      =  2,  ///< Диаметр образца в мм
        colidxVERTICAL_DEFORMATION =  3,  ///< Вертикальная деформация в мм
        colidxEPSYLON1             =  4,  ///< Относительная вертикальная деформация
        colidxVERTICAL_PRESS       =  5,  ///< Вертикальное напряжение в кПа
        colidxDEVIATOR             =  6,  ///< Девиатор напряжения в кПа
        colidxCELL_PRESS           =  7,  ///< Давление в камере в кПа
        colidxCELL_VOLUME          =  8,  ///< Измерение объема вытесненной жидкости из камеры в мм3
        colidxPORE_PRESS           =  9,  ///< Поровое давление в кПа
        colidxPORE_VOLUME          = 10,  ///< Объем вытесненной поровой жидкости в мм3

        columnsCOUNT               = 11,  ///< сюда вписать общее количество полей
*/
        colidxTIME                 =  0,  ///< Время от начала испытаний в секундах
        colidxSAMPLE_HEIGHT        =  1,  ///< Высота образца в мм
        colidxSAMPLE_DIAMETER      =  2,  ///< Диаметр образца в мм
        colidxSHEAR_DEFORMATION    =  3,  ///< Горизонтальная деформация в мм
        colidxSHEAR_PRESS          =  4,  ///< Касательное напряжение в кПа
//      colidxVERTICAL_DEFORMATION =  5,  ///< Вертикальная деформация в мм
//      colidxEPSYLON1             =  6,  ///< Относительная вертикальная деформация
//      colidxVERTICAL_PRESS       =  7,  ///< Вертикальное напряжение в кПа

//      columnsCOUNT               =  8,  ///< сюда вписать общее количество полей
        columnsCOUNT               =  5,  ///< сюда вписать общее количество полей

        colidxStub = -1
    }
    Columns;

    DataPoint_DirectShear ()
    {
        TimeSec = 0.0;    ///< Время измерения в секундах

        Action = actStub;

        Action_Changed = false;

        SampleHeight_mm        = 0.0;
        SampleDiameter_mm      = 0.0;
        Deviator_kPa           = 0.0;
        VerticalDeformation_mm = 0.0;
        CellPress_kPa          = 0.0;
        CellVolume_mm3         = 0.0;
        PorePress_kPa          = 0.0;
        PoreVolume_mm3         = 0.0;
        VerticalPress_kPa      = 0.0;

        Trajectory = trjStub;

        Epsylon1               = 0.0;

        ShearDeform_mm         = 0.0;    ///< Абсолютная деформация среза в мм
        ShearPressure_kPa      = 0.0;    ///< Напряжение среза в кПа

    }

   ~DataPoint_DirectShear () {}
};


#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/// @class DataPoint_OedometricCompression - Точка данных эксперимента
///        компрессионного сжатия
///
class DataPoint_FrozenOedCompr
{
public:
    double TimeSec;                  ///< Время измерения в секундах

    enum TAction
    {
        actStart           = 1,
        actLoadStage       = 2,
        actWait            = 3,
        actStabilization   = 4,
        actWaitLimit       = 5,
        actCyclicUnloading = 6,
        actCyclicLoading   = 7,
        actUnload          = 8,

        actStub = 0
    };
    TAction Action;                  ///< Action

    enum TMode
    {
        modeKinematicDeviator      = 1,    ///< KinematicDeviator - кинематическое девиаторное, возможно, с разгрузкой/повторной нагрузкой
        modeSaturation             = 2,    ///< Saturation - водонасыщение (ВФС или противодавление)
        modeConsolidationAlt     = 103,    ///< ConsolidationAlt - уплотнение (сделано, но не используется)
        modeConsolidation          = 3,    ///< Consolidation - консолидация
        modeKinematicCompression   = 4,    ///< KinematicCompression - кинематическое компрессионное нагружение (одометр)
//      modeKinematicDeviator    = 101,    ///< KinematicDeviator - кинематическое трёхосное (закомментированоб потому что выше такое поле уже описано)
        modeKinematicShear         = 5,    ///< KinematicShear - кинематический срез
        modeStaticCompression      = 6,    ///< StaticCompression - одометр, статическое
        modeStaticDeviator         = 7,    ///< StaticDeviator - статическое девиаторное
        modeStaticShear            = 8,    ///< StaticShear - статический срез
        FrozenCompression          = 9,    ///< FrozenCompression - одометр, мерзлотные грунты
        ThawedCompression         = 10,    ///< ThawedCompression - одометр, мерзлотные грунты, режим оттаивания
        RelaxedCompression        = 11,    ///< RelaxedCompression - одометр, испытания методом релаксации

        modeStub = 0
    };

    TMode Mode;          ///< Mode

    QString ActionString () const
    {
        if      (Action == actStart          ) return QString ("Start"          );
        else if (Action == actLoadStage      ) return QString ("LoadStage"      );
        else if (Action == actWait           ) return QString ("Wait"           );
        else if (Action == actStabilization  ) return QString ("Stabilization"  );
        else if (Action == actWaitLimit      ) return QString ("WaitLimit"      );
        else if (Action == actCyclicUnloading) return QString ("CyclicUnloading");
        else if (Action == actCyclicLoading  ) return QString ("CyclicLoading"  );
        else if (Action == actUnload         ) return QString ("Unload"         );
        else                                   return QString (""               );
    }

    bool Action_Changed;             ///< признак Action_Changed

    QString Action_ChangedString () const
    {
        if (Action_Changed) return QString ("True");
        else                return QString (""    );
    }

    double SampleHeight_mm       ;   ///< Высота образца в мм
    double SampleDiameter_mm     ;   ///< Диаметр образца в мм
    double Deviator_kPa          ;   ///< Девиатор напряжения в кПа
    double VerticalDeformation_mm;   ///< Вертикальная деформация в мм
    double CellPress_kPa         ;   ///< CellPress в кПа
    double CellVolume_mm3        ;   ///< CellVolume в мм3
    double PorePress_kPa         ;   ///< Поровое давление в кПа
    double PoreVolume_mm3        ;   ///< PoreVolume в мм3
    double VerticalPress_kPa     ;   ///< Вертикальное напряжение в кПа

//  bool   USE_IN_PROCESSING     ;   ///< признак "использовать данную точку при обработке данных эксперимента"

    enum TTrajectory
    {
        trjRPSReconsolidation     = 1,
        trjMoisturingBackPressure = 2,
        trjConsolidation          = 3,
        trjCTC                    = 4,
        trjHC                     = 5,
        trjReconsolidationWoDrain = 6,

        trjStub = 0
    };

    TTrajectory Trajectory;          ///< Trajectory

    QString TrajectoryString () const
    {
        if      (Trajectory == trjRPSReconsolidation    ) return QString ("RPSReconsolidation"    );
        else if (Trajectory == trjMoisturingBackPressure) return QString ("MoisturingBackPressure");
        else if (Trajectory == trjConsolidation         ) return QString ("Consolidation"         );
        else if (Trajectory == trjCTC                   ) return QString ("CTC"                   );
        else if (Trajectory == trjHC                    ) return QString ("HC"                    );
        else if (Trajectory == trjReconsolidationWoDrain) return QString ("ReconsolidationWoDrain");
        else                                              return QString (""                      );
    }

    double Epsylon1              ;    ///< относительная вертикальная деформация

    int    StepNo                ;    ///< номер шага эксперимента (начиная с 1)


    enum
    {
        colidxTIME                 =  0,  ///< Время измерения в секундах
        colidxSAMPLE_HEIGHT        =  1,  ///< Высота образца в мм
        colidxSAMPLE_DIAMETER      =  2,  ///< Диаметр образца в мм
        colidxVERTICAL_DEFORMATION =  3,  ///< Вертикальная деформация в мм
        colidxEPSYLON1             =  4,  ///< Относительная вертикальная деформация
        colidxVERTICAL_PRESS       =  5,  ///< Вертикальное напряжение в кПа
        colidxSTEP_NO              =  6,  ///< Номер шага нагружения, начиная с 1

        columnsCOUNT               =  7,  ///< сюда вписать общее количество полей

        colidxStub = -1
    }
    Columns;

    DataPoint_FrozenOedCompr ()
    {
        TimeSec = 0.0;    ///< Время измерения в секундах

        Action = actStub;

        Action_Changed = false;

        SampleHeight_mm        = 0.0;
        SampleDiameter_mm      = 0.0;
        Deviator_kPa           = 0.0;
        VerticalDeformation_mm = 0.0;
        CellPress_kPa          = 0.0;
        CellVolume_mm3         = 0.0;
        PorePress_kPa          = 0.0;
        PoreVolume_mm3         = 0.0;
        VerticalPress_kPa      = 0.0;

        Trajectory = trjStub;

        Epsylon1               = 0.0;

        StepNo                 =  -1;
    }

   ~DataPoint_FrozenOedCompr () {}
};
#endif /*__DELETED_FRAGMENT__*/


/*------------------------------------------------------------------*/
/// @class DataPoint_Universal - Точка данных эксперимента
///        любого поддерживаемого типа
///
class DataPoint_Universal
{
public:
    double TimeSec;                  ///< Время измерения в секундах

    enum TAction
    {
        actStart           = 1,
        actLoadStage       = 2,
        actWait            = 3,
        actStabilization   = 4,
        actWaitLimit       = 5,
        actCyclicUnloading = 6,
        actCyclicLoading   = 7,
        actUnload          = 8,
        actCIDLoadStage    = 9,

        actStub = 0
    };
    TAction Action;                  ///< Action

    QString ActionString () const
    {
        if      (Action == actStart          ) return QString ("Start"          );
        else if (Action == actLoadStage      ) return QString ("LoadStage"      );
        else if (Action == actWait           ) return QString ("Wait"           );
        else if (Action == actStabilization  ) return QString ("Stabilization"  );
        else if (Action == actWaitLimit      ) return QString ("WaitLimit"      );
        else if (Action == actCyclicUnloading) return QString ("CyclicUnloading");
        else if (Action == actCyclicLoading  ) return QString ("CyclicLoading"  );
        else if (Action == actUnload         ) return QString ("Unload"         );
        else if (Action == actCIDLoadStage   ) return QString ("CIDLoadStage"   );
        else                                   return QString (""               );
    }

    bool Action_Changed;             ///< признак Action_Changed

    QString Action_ChangedString () const
    {
        if (Action_Changed) return QString ("True");
        else                return QString (""    );
    }

    double SampleHeight_mm       ;   ///< Высота образца в мм
    double SampleDiameter_mm     ;   ///< Диаметр образца в мм
    double Deviator_kPa          ;   ///< Девиатор напряжения в кПа
    double VerticalDeformation_mm;   ///< Вертикальная деформация в мм
    double CellPress_kPa         ;   ///< CellPress в кПа
    double CellVolume_mm3        ;   ///< CellVolume в мм3
    double PorePress_kPa         ;   ///< Поровое давление в кПа
    double PoreVolume_mm3        ;   ///< PoreVolume в мм3
    double VerticalPress_kPa     ;   ///< Вертикальное напряжение в кПа
//  double VolumeDeformation_mm3 ;   ///< Вертикальная деформация в мм3

//  bool   USE_IN_PROCESSING     ;   ///< признак "использовать данную точку при обработке данных эксперимента"

    enum TTrajectory
    {
        trjRPSReconsolidation     = 1,
        trjMoisturingBackPressure = 2,
        trjConsolidation          = 3,
        trjCTC                    = 4,
        trjHC                     = 5,
        trjReconsolidationWoDrain = 6,

        trjStub = 0
    };

    TTrajectory Trajectory;          ///< Trajectory

    QString TrajectoryString () const
    {
        if      (Trajectory == trjRPSReconsolidation    ) return QString ("RPSReconsolidation"    );
        else if (Trajectory == trjMoisturingBackPressure) return QString ("MoisturingBackPressure");
        else if (Trajectory == trjConsolidation         ) return QString ("Consolidation"         );
        else if (Trajectory == trjCTC                   ) return QString ("CTC"                   );
        else if (Trajectory == trjHC                    ) return QString ("HC"                    );
        else if (Trajectory == trjReconsolidationWoDrain) return QString ("ReconsolidationWoDrain");
        else                                              return QString (""                      );
    }

    double Epsylon1              ;    ///< относительная вертикальная деформация
    double EpsylonV              ;    ///< относительная объёмная     деформация

    double ShearDeformation_mm   ;    ///< Абсолютная деформация среза в мм
    double ShearPress_kPa        ;    ///< Напряжение среза в кПа

    enum TMode
    {
        modeKinematicDeviator      = 1,    ///< KinematicDeviator - кинематическое девиаторное, возможно, с разгрузкой/повторной нагрузкой
        modeSaturation             = 2,    ///< Saturation - водонасыщение (ВФС или противодавление)
        modeConsolidationAlt     = 103,    ///< ConsolidationAlt - уплотнение (сделано, но не используется)
        modeConsolidation          = 3,    ///< Consolidation - консолидация
        modeKinematicCompression   = 4,    ///< KinematicCompression - кинематическое компрессионное нагружение (одометр)
//      modeKinematicDeviator    = 101,    ///< KinematicDeviator - кинематическое трёхосное (закомментированоб потому что выше такое поле уже описано)
        modeKinematicShear         = 5,    ///< KinematicShear - кинематический срез
        modeStaticCompression      = 6,    ///< StaticCompression - одометр, статическое
        modeStaticDeviator         = 7,    ///< StaticDeviator - статическое девиаторное
        modeStaticShear            = 8,    ///< StaticShear - статический срез
        modeFrozenCompression      = 9,    ///< FrozenCompression - одометр, мерзлотные грунты
        modeThawedCompression     = 10,    ///< ThawedCompression - одометр, мерзлотные грунты, режим оттаивания
        modeRelaxedCompression    = 11,    ///< RelaxedCompression - одометр, испытания методом релаксации
        modeSoakedCompression     = 12,    ///< SoakedCompression - одометр, обычные грунты, просадочные испытания

        modeStub = 0
    };

    TMode Mode;          ///< Mode

    QString ModeString () const
    {
        if      (Mode == modeKinematicDeviator   ) return QString ("KinematicDeviator"   );
        else if (Mode == modeSaturation          ) return QString ("Saturation"          );
        else if (Mode == modeConsolidationAlt    ) return QString ("ConsolidationAlt"    );
        else if (Mode == modeConsolidation       ) return QString ("Consolidation"       );
        else if (Mode == modeKinematicCompression) return QString ("KinematicCompression");
//        else if (Mode == modeKinematicDeviator   ) return QString ("KinematicDeviator"   );
        else if (Mode == modeKinematicShear      ) return QString ("KinematicShear"      );
        else if (Mode == modeStaticCompression   ) return QString ("StaticCompression"   );
        else if (Mode == modeStaticDeviator      ) return QString ("StaticDeviator"      );
        else if (Mode == modeStaticShear         ) return QString ("StaticShear"         );
        else if (Mode == modeFrozenCompression   ) return QString ("FrozenCompression"   );
        else if (Mode == modeThawedCompression   ) return QString ("ThawedCompression"   );
        else if (Mode == modeRelaxedCompression  ) return QString ("RelaxationCompression");
        else if (Mode == modeSoakedCompression   ) return QString ("SoakedCompression"   );
        else                                       return QString (""                    );
    }

    int    StepNo                ;    ///< номер шага эксперимента (начиная с 1)

    double TarDeformation_mm; ///< Тарировочная деформация, мм (используется в компрессионном испытании)

    enum TStage
    {
        stageCompression     = 1,    ///< "Компрессия"
        stageStart           = 2,    ///< "Пуск"
        stageVerticalLoading = 3,    ///< "Вертикальное нагружение"
        stageShear           = 4,    ///< "Срез"

        stageStub = 0
    };

    TStage Stage;          ///< Stage - Стадия испытания (используется в компрессионном и арезовом испытаниях)

    QString StageString () const
    {
        if      (Stage == stageCompression    ) return QString ("Компрессия"             );
        else if (Stage == stageStart          ) return QString ("Пуск"                   );
        else if (Stage == stageVerticalLoading) return QString ("Вертикальное нагружение");
        else if (Stage == stageShear          ) return QString ("Срез"                   );
        else                                    return QString (""                       );
    }

    int FiltrationType;    ///< Тип фильтрации (1 - односторонняя, 2 - двусторонняя. Используется в компрессионном испытании)



    enum
    {
        colidxTIME                 =  0,  ///< Время от начала испытаний в секундах
        colidxSAMPLE_HEIGHT        =  1,  ///< Высота образца в мм
        colidxSAMPLE_DIAMETER      =  2,  ///< Диаметр образца в мм
        colidxVERTICAL_DEFORMATION =  3,  ///< Вертикальная деформация в мм
        colidxEPSYLON1             =  4,  ///< Относительная вертикальная деформация
        colidxVERTICAL_PRESS       =  5,  ///< Вертикальное напряжение в кПа
        colidxDEVIATOR             =  6,  ///< Девиатор напряжения в кПа
        colidxCELL_PRESS           =  7,  ///< Давление в камере в кПа
        colidxCELL_VOLUME          =  8,  ///< Измерение объема вытесненной жидкости из камеры в мм3
        colidxPORE_PRESS           =  9,  ///< Поровое давление в кПа
        colidxPORE_VOLUME          = 10,  ///< Объем вытесненной поровой жидкости в мм3
        colidxEPSYLONV             = 11,  ///< Относительная объёмная деформация
        colidxTRAJECTORY           = 12,  ///< Траектория нагружения
        colidxACTION               = 13,  ///< Текущее действие
        colidxACTION_CHANGED       = 14,  ///< Признак смены текущего действия

        colidxMODE                 = 15,  ///< Текущий режим (действие) в формате Liga
        colidxSTEP_NO              = 16,  ///< Номер шага нагружения, начиная с 1/номер ступени (0 если не предусмотрен)

        colidxSHEAR_DEFORMATION    = 17,  ///< Горизонтальная деформация в мм
        colidxSHEAR_PRESS          = 18,  ///< Касательное напряжение в кПа

        colidxTAR_DEFORMATION      = 19,  ///< Тарировочная деформация, мм (используется в компрессионном испытании)
        colidxSTAGE                = 20,  ///< Stage - Стадия испытания (используется в компрессионном и арезовом испытаниях)
        colidxFILTRATION_TYPE      = 21,  ///< Тип фильтрации (1 - односторонняя, 2 - двусторонняя. Используется в компрессионном испытании)

        columnsCOUNT               = 22,  ///< сюда вписать общее количество полей

        colidxStub = -1
    }
    Columns;


    /// <!------------------------------------------------------>
    /// \brief DataPoint_Universal - конструктор
    DataPoint_Universal ()
    {
        TimeSec = 0.0;    ///< Время измерения в секундах

        Action = actStub;

        Action_Changed = false;

        SampleHeight_mm        = 0.0;
        SampleDiameter_mm      = 0.0;
        Deviator_kPa           = 0.0;
        VerticalDeformation_mm = 0.0;
        CellPress_kPa          = 0.0;
        CellVolume_mm3         = 0.0;
        PorePress_kPa          = 0.0;
        PoreVolume_mm3         = 0.0;
        VerticalPress_kPa      = 0.0;

        Trajectory = trjStub;

        Epsylon1               = 0.0;
        EpsylonV               = 0.0;

        Mode                   = modeStub;
        StepNo                 =  -1;

        ShearDeformation_mm    = 0.0;    ///< Абсолютная деформация среза в мм
        ShearPress_kPa         = 0.0;    ///< Напряжение среза в кПа

        TarDeformation_mm      = 0.0;
        Stage = stageStub;
        FiltrationType         =   0;
    }

   ~DataPoint_Universal () {}
};
/*------------------------------------------------------------------*/


class TExperimentDataPart
{
  public:
    TExperimentDataPart () : TExperimentDataPart (QString()) {}
    TExperimentDataPart (QString argName)
    {
        Name = argName;
        BeginPoint = -1;
        EndPoint   = -1;
    }

    QString Name  ;
    int BeginPoint;
    int EndPoint  ;
};

/*------------------------------------------------------------------*/
/* Базовый класс для работы с данными эксперимента                  */
/*------------------------------------------------------------------*/
class TExperimentData : public QObject
{
    Q_OBJECT

  public:
//  explicit TExperimentData (QObject *pParent = 0, TDataManager *argpMainObject = 0);
    explicit TExperimentData (QObject *pParent = 0);
   ~TExperimentData ();

//  void    SetDBDirName   (QString argDBDirName) {DBDirName = argDBDirName;}
    void    SetFileArchieveDirName   (QString argDirName) {DBDirName = argDirName;}

//  QVector <DataPoint_TriaxialCompression  > * GetData () {return &Data;}
//  QVector <DataPoint_OedometricCompression> * GetData () {return &Data;}
    virtual void ClearData () = 0;
    virtual bool ReadDataFormFileWithInternalFormat (QString FileName) = 0;
    virtual bool WriteDataToFileWithInternalFormat  (QString FileName) = 0;

    // ----- вспомогательные необязательные дела -----
    QWidget *GetParentWidget (                   ) {return pParentWidget;}
    void     SetParentWidget (QWidget *pArgWidget) {pParentWidget = pArgWidget;}

    // ----- работа с архивными данными программы -----

    // считывание данных из архивных файлов программы
    bool ReadFromArchiveFile (QString ArchiveFileName);
    // запись данных в архивные файлы программы
    bool WriteToArchiveFile  (QString ArchiveFileName);
    // формирование имени для нового архивного файла
    // на основании имени исходного внешнего источника
    // данных (внешнего файла)
    QString MakeNewArchiveFileName (QString ExtSourceName);

    // ----- считывание данных из внешних источников (импорт) -----
    // ----- !!!ATT!!! для поддержки импорта новых типов      -----
    // -----           источников данных, добавить сюда       -----
    // -----           соответствующие методы                 -----

    // считывание данных из файла выгрузки Лига
//  virtual bool ReadFromExtFile_Liga   (QString FileName) = 0;
    // считывание данных из файла выгрузки ГеоТек
//  virtual bool ReadFromExtFile_GeoTek (QString FileName) = 0;

    bool    IsError        () {return IsErrorFlag;}
    QString GetErrorString () {return ErrorString;}

    void SetSampleHeight_mm   (double Value) {CommonSampleHeight_mm   = Value;}
    void SetSampleDiameter_mm (double Value) {CommonSampleDiameter_mm = Value;}
    double GetSampleHeight_mm   () {return CommonSampleHeight_mm   ;}
    double GetSampleDiameter_mm () {return CommonSampleDiameter_mm ;}
    void SetFiltrationType (int Value) {CommonFiltrationType = Value;}
    int  GetFiltrationType () {return CommonFiltrationType;}

    virtual void Prepare_DeletePointsFromTo (int IdxFrom, int IdxTo  ) = 0; ///< удаление элементов данных начиная с индекса IdxFrom и заканчивая индексом IdxTo включительно
    virtual void Prepare_DeletePointsTo     (             int IdxTo  ) = 0; ///< удаление элементов данных от начала данных и заканчивая индексом IdxTo включительно
    virtual void Prepare_DeletePointsFrom   (int IdxFrom             ) = 0; ///< удаление элементов данных начиная с индекса IdxFrom и до конца данных
    virtual void Prepare_MoveBeginToZero    (                        ) = 0; ///< смещение данных так, чтобы первая точка была в начале координат
    virtual void Prepare_SmoothInterval     (int IdxFrom, int IdxTo  ) = 0; ///< замена участка данных сглаженным аппроксимирующим фрагментом (с наложением шума)
    virtual void Prepare_AutoCalc           (                        ) = 0; ///< расчёт отсутствующих значений параметров, там, где это возможно
    virtual bool Prepare_Combo001           (                        ) = 0; ///< комбинированная автоматическая обработка, тип 1
    virtual bool Prepare_Combo002           (                        ) = 0; ///< комбинированная автоматическая обработка, тип 2
    virtual bool Prepare_ScaleLowLimit      (int ParIdx, double Value) = 0; ///< Установка нижней  границы параметра с масштабированием всех необходимых значений
    virtual bool Prepare_ScaleHighLimit     (int ParIdx, double Value) = 0; ///< Установка верхней границы параметра с масштабированием всех необходимых значений

    // ----- типы, данные и методы для различных алгоритмов -----
    // ----- подготовки данных эксперимента                 -----
    class one_interval_data
    {
      public:

        int begin;
        int end  ;
        double max_dev;
        double mid_dev;

        bool wybros;

        bool deleted;
        double polynom_coef [PREP_COMMON_POLYNOM_POWER_MAX+1];

        one_interval_data ()
        {
            begin = -1;
            end   = -1;
            max_dev = 0.0;
            mid_dev = 0.0;

            wybros = false;

            deleted = false;
            for (int i=0; i<=PREP_COMMON_POLYNOM_POWER_MAX; i++) polynom_coef [i] = 0.0;
        }
    };

    bool GetDebugFlag (        ) {return DebugFlag;}
    void SetDebugFlag (bool Val) {DebugFlag = Val ;}

    // поиск максимальных/минимальных значений данных
    bool GetParamMaxValue (int ParIdx, double &Value, int &PointIdx);
    bool GetParamMinValue (int ParIdx, double &Value, int &PointIdx);

  protected:

    // распаковка архивного файла с данными эксперимента во временный файл
    bool UnpackDataFile (QString ArchiveFileName);
    // удаление временного файла/каталога после распаковки и считывания данных
    bool RemoveTmp ();

    void         ClearError (                    ) {IsErrorFlag = false; ErrorString = ""          ;}
    void         SetError   (QString argErrString) {IsErrorFlag = true ; ErrorString = argErrString;}

    // ----- типы, данные и методы для различных алгоритмов -----
    // ----- подготовки данных эксперимента                 -----
    bool IndexesOfReferencePoints_ForApproximateDataInterval (int DataSize, int IntervalBeginIdx, int IntervalEndIdx, int ApproxBaseSize,
                                                              int & LeftPartBeginIdx, int & LeftPartEndIdx, int & RightPartBeginIdx, int & RightPartEndIdx);
    double Polynom           (double ArgX, int PolynomPower, double * CoeffArray);
    double PolynomDeriv      (double ArgX, int PolynomPower, double * CoeffArray);
    double PolynomDerivDeriv (double ArgX, int PolynomPower, double * CoeffArray);
    void   FluctuationRangeAboutPolynom (int Count, double *X, double *Y, int PolynomPower, double * CoeffArray, double &FluctMin, double &FluctMax);

    bool   InitialMakeIntervalsOfData (int Count);
    QVector <one_interval_data> ApproxIntervals;

    typedef struct TPrepXYDataPoint
    {
        bool   Enabled;
        double X;
        double Y;
        double Y_approx  ;
        double dY_approx ;
        double ddY_approx;
        double ApproxDev ;

    } TPrepXYDataPoint;

    virtual void StoreToPrepXYDataArray () {}
    virtual void GetFromPrepXYDataArray () {}
    QVector <TPrepXYDataPoint>  PrepXYDataArray;

    bool ApproximateXYByIntervals        ();
    bool MarkIntervalsWithBigDeviation   ();
    bool DivideIntervalsWithBigDeviation ();
    double DeviationLimit;

    virtual bool GetParamMinMaxValues (int ParIdx, double &MinValue, int &MinPointIdx, double &MaxValue, int &MaxPointIdx) = 0;

  private:

//  TDataManager *pMainObject;
    QWidget      *pParentWidget;
    QString      DBDirName;

    // хранилище данных эксперимента
//  QVector <DataPoint_TriaxialCompression> Data;

    // ----- методы и элементы, связанные с распаковкою архивного     -----
    // ----- файла, содержащего данные эксперимента во временный файл -----
    QString TmpFileNameFull;
    QString TmpFileNameWithoutPath;
    QString TmpUnpackDirName;
    QString TmpDirCheckString;

    bool         IsErrorFlag;
    QString      ErrorString;

    double CommonSampleHeight_mm  ;
    double CommonSampleDiameter_mm;
    int    CommonFiltrationType;

    // internal data and methods for experiment-data prepare
    void DivideInterval (int IntervalBegin, int IntervalEnd, QVector <one_interval_data> &SubIntervals, double BoundaryValue);

    bool DebugFlag;
};

/*------------------------------------------------------------------*/
/* Класс для работы с данными эксперимента трёхосного сжатия        */
/*------------------------------------------------------------------*/
class TExperimentData_Prs3 : public TExperimentData
{
    Q_OBJECT

  public:
//  explicit TExperimentData_Prs3 (QObject *pParent = 0, TDataManager *argpMainObject = 0);
    explicit TExperimentData_Prs3 (QObject *pParent = 0);
   ~TExperimentData_Prs3 ();

    double RodDiameter_mm        ;   ///< Диаметр штока в мм

    double GetRodDiameter_mm    () {return RodDiameter_mm;}

    QVector <DataPoint_TriaxialCompression> * GetData () {return &Data;}
    virtual void ClearData ()
    {
        Data.clear();
        RodDiameter_mm = 20.0;    // пока по умолчанию установлен диаметр штока камеры прибора ГеоТек
        // !!!ATT!!! временно
        CFG_FillUnloadParts_HiRatio = 0.60;
        CFG_FillUnloadParts_LoRatio = 0.35;
    }
    virtual bool ReadDataFormFileWithInternalFormat (QString FileName);
    virtual bool WriteDataToFileWithInternalFormat  (QString FileName);
    virtual bool WriteDataToFileWithFormatGeoTekXML (QString FileName);
    virtual bool WriteDataToFileWithFormatGeoTekCSV_Test    (QString FileName);
    virtual bool WriteDataToFileWithFormatGeoTekCSV_General (QString FileName);

    // ----- считывание данных из внешних источников (импорт) -----
    // ----- !!!ATT!!! для поддержки импорта новых типов      -----
    // -----           источников данных, добавить сюда       -----
    // -----           соответствующие методы                 -----

    // считывание данных из файла выгрузки Лига
    virtual bool ReadFromExtFile_Liga   (QString FileName);

    // считывание данных из файла выгрузки ГеоТек
    virtual bool ReadFromExtFile_GeoTek (QString FileName);

    // считывание данных из готового набора точек
    virtual bool ReadFromPointsList (QVector <DataPoint_TriaxialCompression> &PointsList);

    // определяет, содержит ли файл GeoTek данные по высоте и диаметру образца
    virtual bool GeoTekFile_HasHeightAndDiameter (QString FileName);

    // устанавливает новое значение sigma3 во все записи, относящиеся к этапу нагружения (CTC)
    // и пересчитывает для этих записей значения вертикальной деформации sigma1 по введённому
    // значению sigma3 и значению девиатора
    void   SetCTCSigma3AndRecalcSigma1 (double Value_kPa);
    // устанавливает новое значение sigma3 во все записи, относящиеся к этапу нагружения (CTC)
    // и пересчитывает для этих записей значения девиатора по введённому
    // значению sigma3 и значению вертикальной деформации sigma1
    void   SetCTCSigma3AndRecalcDeviator (double Value_kPa);
    // проверяет все записи, относящиеся к этапу нагружения (CTC) и находит значение
    // sigma3, действовавшее на этом этапе (как среднее округлённое значение по всем записям CTC)
    double GetCTCSigma3_kPa ();
    // проверяет все записи, относящиеся к этапу среза (SHEAR) и находит значение
    // sigma_vertical, действовавшее на этом этапе (как среднее округлённое значение по всем записям SHEAR)
//  double GetShearSigmaVertical_kPa ();

    virtual void Prepare_DeletePointsFromTo (int IdxFrom, int IdxTo  ); ///< удаление элементов данных начиная с индекса IdxFrom и заканчивая индексом IdxTo включительно
    virtual void Prepare_DeletePointsTo     (             int IdxTo  ); ///< удаление элементов данных от начала данных и заканчивая индексом IdxTo включительно
    virtual void Prepare_DeletePointsFrom   (int IdxFrom             ); ///< удаление элементов данных начиная с индекса IdxFrom и до конца данных
    virtual void Prepare_MoveBeginToZero    (                        ); ///< смещение данных так, чтобы первая точка была в начале координат
    virtual void Prepare_SmoothInterval     (int IdxFrom, int IdxTo  ); ///< замена участка данных сглаженным аппроксимирующим фрагментом (с наложением шума)
    virtual void Prepare_AutoCalc           (                        ); ///< расчёт отсутствующих значений параметров, там, где это возможно
    virtual bool Prepare_Combo001           (                        ); ///< комбинированная автоматическая обработка, тип 1
//  virtual bool Prepare_Combo002           (                        ); ///< комбинированная автоматическая обработка, тип 2
    virtual bool Prepare_Combo002           () {return true;}         ///< комбинированная автоматическая обработка, тип 2
    virtual bool Prepare_ScaleLowLimit      (int ParIdx, double Value); ///< Установка нижней  границы параметра с масштабированием всех необходимых значений
    virtual bool Prepare_ScaleHighLimit     (int ParIdx, double Value); ///< Установка верхней границы параметра с масштабированием всех необходимых значений

// !!!ATT!!! временно
QList <TExperimentDataPart> UnloadParts;
void FillUnloadParts ();
double CFG_FillUnloadParts_HiRatio;
double CFG_FillUnloadParts_LoRatio;

    // поиск максимальных/минимальных значений данных
//  virtual bool GetParamMaxValue (int ParIdx, double &Value, int &PointIdx);
//  virtual bool GetParamMinValue (int ParIdx, double &Value, int &PointIdx);

  protected:

    virtual bool GetParamMinMaxValues (int ParIdx, double &MinValue, int &MinPointIdx, double &MaxValue, int &MaxPointIdx);

  private:

    // хранилище данных эксперимента
    QVector <DataPoint_TriaxialCompression> Data;

    bool GetCommonSampleSizesFromReadedDataSource ();

    virtual void StoreToPrepXYDataArray ();
    virtual void GetFromPrepXYDataArray ();
/*
    void StoreToPrepXYDataArray_Shear ();
    void GetFromPrepXYDataArray_Shear ();
*/
    bool DeletePointsWhereEpsylon1LessThanPrevious ();
//  bool DeletePointsWhereDeformationLessThanPrevious_Shear ();
    bool DeletePointsWithWrongArgument ();
    bool ApproximatePointsWithWrongValues ();
    bool DeleteFirstNonActualIntervals   ();

    bool CalcEpsylon1ByVerticalDeform_GeoTek ();
    bool CalcEpsylonVByPoreValue_GeoTek ();
    bool CalcEpsylonVByCellValue_GeoTek ();

    typedef struct
    {
        QString name;
        QString caption;
        QString csType;
        QString formatString;
    }
    TGeoTekLogColumn;

    QList <TGeoTekLogColumn> GeoTekExportFields_Test;
    void StoreGeoTekExportFields_Test ()
    {
        GeoTekExportFields_Test.clear ();

        TGeoTekLogColumn s;

        s.name = "Time"                  ;    s.caption = "Время от начала испытания, c"                        ;    s.csType = "System.Double" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "Action"                ;    s.caption = "Действие"                                            ;    s.csType = "System.String" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "Action_Changed"        ;    s.caption = ""                                                    ;    s.csType = "System.Boolean";    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "SampleHeight_mm"       ;    s.caption = "Высота образца, мм"                                  ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "SampleDiameter_mm"     ;    s.caption = "Диаметр образца, мм"                                 ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "Deviator_kPa"          ;    s.caption = "Девиатор, кПа"                                       ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "VerticalDeformation_mm";    s.caption = "Вертикальная деформация, мм"                         ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "CellPress_kPa"         ;    s.caption = "Давление в камере, кПа"                              ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "CellVolume_mm3"        ;    s.caption = "Измерение объема вытесненной жидкости из камеры, мм3";    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "PorePress_kPa"         ;    s.caption = "Давление поровой жидкости, кПа"                      ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "PoreVolume_mm3"        ;    s.caption = "Измерение объема вытесненной поровой жидкости, мм3"  ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "VerticalPress_kPa"     ;    s.caption = "Вертикальная нагрузка, кПа"                          ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "Trajectory"            ;    s.caption = "Траектория нагружения"                               ;    s.csType = "System.String" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "Deviator_MPa"          ;    s.caption = "Девиатор, МПа"                                       ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "VerticalPress_MPa"     ;    s.caption = "Вертикальная нагрузка, МПа"                          ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
    }
    QList <TGeoTekLogColumn> GeoTekExportFields_General;
    void StoreGeoTekExportFields_General ()
    {
        GeoTekExportFields_General.clear ();

        TGeoTekLogColumn s;

        s.name = "SampleHeight_mm"       ;    s.caption = "Высота образца, мм"                                  ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_General.append  (s);
        s.name = "SampleDiameter_mm"     ;    s.caption = "Диаметр образца, мм"                                 ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_General.append  (s);
    }
};
/*------------------------------------------------------------------*/
/* Класс для работы с данными эксперимента компрессионного сжатия   */
/*------------------------------------------------------------------*/
class TExperimentData_Cmprs : public TExperimentData
{
    Q_OBJECT

  public:
//  explicit TExperimentData_Cmprs (QObject *pParent = 0, TDataManager *argpMainObject = 0);
    explicit TExperimentData_Cmprs (QObject *pParent = 0);
   ~TExperimentData_Cmprs ();

    QVector <DataPoint_OedometricCompression> * GetData () {return &Data;}
    virtual void ClearData () {Data.clear();}
    virtual bool ReadDataFormFileWithInternalFormat (QString FileName);
    virtual bool WriteDataToFileWithInternalFormat  (QString FileName);

    // ----- считывание данных из внешних источников (импорт) -----
    // ----- !!!ATT!!! для поддержки импорта новых типов      -----
    // -----           источников данных, добавить сюда       -----
    // -----           соответствующие методы                 -----

    // считывание данных из файла выгрузки Лига
    virtual bool ReadFromExtFile_Liga   (QString FileName);

    // считывание данных из файла выгрузки ГеоТек
    virtual bool ReadFromExtFile_GeoTek (QString FileName);

    // считывание данных из готового набора точек
    virtual bool ReadFromPointsList (QVector <DataPoint_OedometricCompression> &PointsList);

    virtual void Prepare_DeletePointsFromTo (int IdxFrom, int IdxTo  ); ///< удаление элементов данных начиная с индекса IdxFrom и заканчивая индексом IdxTo включительно
    virtual void Prepare_DeletePointsTo     (             int IdxTo  ); ///< удаление элементов данных от начала данных и заканчивая индексом IdxTo включительно
    virtual void Prepare_DeletePointsFrom   (int IdxFrom             ); ///< удаление элементов данных начиная с индекса IdxFrom и до конца данных
    virtual void Prepare_MoveBeginToZero    (                        ); ///< смещение данных так, чтобы первая точка была в начале координат
    virtual void Prepare_SmoothInterval     (int IdxFrom, int IdxTo  ); ///< замена участка данных сглаженным аппроксимирующим фрагментом (с наложением шума)
    virtual void Prepare_AutoCalc           (                        ); ///< расчёт отсутствующих значений параметров, там, где это возможно
    virtual bool Prepare_Combo001           (                        ); ///< комбинированная автоматическая обработка, тип 1
    virtual bool Prepare_Combo002           (                        ); ///< комбинированная автоматическая обработка, тип 2
    virtual bool Prepare_ScaleLowLimit      (int ParIdx, double Value); ///< Установка нижней  границы параметра с масштабированием всех необходимых значений
    virtual bool Prepare_ScaleHighLimit     (int ParIdx, double Value); ///< Установка верхней границы параметра с масштабированием всех необходимых значений

    // поиск максимальных/минимальных значений данных
//  virtual bool GetParamMaxValue (int ParIdx, double &Value, int &PointIdx);
//  virtual bool GetParamMinValue (int ParIdx, double &Value, int &PointIdx);

  protected:

    virtual bool GetParamMinMaxValues (int ParIdx, double &MinValue, int &MinPointIdx, double &MaxValue, int &MaxPointIdx);

  private:

    // хранилище данных эксперимента
    QVector <DataPoint_OedometricCompression> Data;

    bool GetCommonSampleSizesFromReadedDataSource ();

    virtual void StoreToPrepXYDataArray ();
    virtual void GetFromPrepXYDataArray ();

};

/*------------------------------------------------------------------*/
/* Класс для работы с данными эксперимента одноплосостного среза    */
/*------------------------------------------------------------------*/
class TExperimentData_Shear : public TExperimentData
{
    Q_OBJECT

  public:
//  explicit TExperimentData_Shear (QObject *pParent = 0, TDataManager *argpMainObject = 0);
    explicit TExperimentData_Shear (QObject *pParent = 0);
   ~TExperimentData_Shear ();

    QVector <DataPoint_DirectShear> * GetData () {return &Data;}
    virtual void ClearData () {Data.clear();}
    virtual bool ReadDataFormFileWithInternalFormat (QString FileName);
    virtual bool WriteDataToFileWithInternalFormat  (QString FileName);

    // ----- считывание данных из внешних источников (импорт) -----
    // ----- !!!ATT!!! для поддержки импорта новых типов      -----
    // -----           источников данных, добавить сюда       -----
    // -----           соответствующие методы                 -----

    // считывание данных из файла выгрузки Лига
    virtual bool ReadFromExtFile_Liga   (QString FileName);

    // считывание данных из файла выгрузки ГеоТек
    virtual bool ReadFromExtFile_GeoTek (QString FileName);

    // считывание данных из готового набора точек
    virtual bool ReadFromPointsList (QVector <DataPoint_DirectShear> &PointsList);

    // определяет, содержит ли файл GeoTek данные по высоте и диаметру образца
    virtual bool GeoTekFile_HasHeightAndDiameter (QString FileName);
/*
    // устанавливает новое значение sigma во все записи, относящиеся к этапу нагружения (CTC)
    // и пересчитывает для этих записей значения вертикальной деформации sigma1 по введённому
    // значению sigma3 и значению девиатора
    void   SetCTCSigma3AndRecalcSigma1 (double Value_kPa);
    // устанавливает новое значение sigma3 во все записи, относящиеся к этапу нагружения (CTC)
    // и пересчитывает для этих записей значения девиатора по введённому
    // значению sigma3 и значению вертикальной деформации sigma1
    void   SetCTCSigma3AndRecalcDeviator (double Value_kPa);
    // проверяет все записи, относящиеся к этапу нагружения (CTC) и находит значение
    // sigma3, действовавшее на этом этапе (как среднее округлённое значение по всем записям CTC)
    double GetCTCSigma3_kPa ();
*/
    // проверяет все записи, относящиеся к этапу среза (SHEAR) и находит значение
    // sigma_vertical, действовавшее на этом этапе (как среднее округлённое значение по всем записям SHEAR)
    double GetShearSigmaVertical_kPa ();

    virtual void Prepare_DeletePointsFromTo (int IdxFrom, int IdxTo  ); ///< удаление элементов данных начиная с индекса IdxFrom и заканчивая индексом IdxTo включительно
    virtual void Prepare_DeletePointsTo     (             int IdxTo  ); ///< удаление элементов данных от начала данных и заканчивая индексом IdxTo включительно
    virtual void Prepare_DeletePointsFrom   (int IdxFrom             ); ///< удаление элементов данных начиная с индекса IdxFrom и до конца данных
    virtual void Prepare_MoveBeginToZero    (                        ); ///< смещение данных так, чтобы первая точка была в начале координат
    virtual void Prepare_SmoothInterval     (int IdxFrom, int IdxTo  ); ///< замена участка данных сглаженным аппроксимирующим фрагментом (с наложением шума)
    virtual void Prepare_AutoCalc           (                        ); ///< расчёт отсутствующих значений параметров, там, где это возможно
//  virtual bool Prepare_Combo001           (                        ); ///< комбинированная автоматическая обработка, тип 1
    virtual bool Prepare_Combo001           () {return true;}           ///< комбинированная автоматическая обработка, тип 1
    virtual bool Prepare_Combo002           (                        ); ///< комбинированная автоматическая обработка, тип 2
    virtual bool Prepare_ScaleLowLimit      (int ParIdx, double Value); ///< Установка нижней  границы параметра с масштабированием всех необходимых значений
    virtual bool Prepare_ScaleHighLimit     (int ParIdx, double Value); ///< Установка верхней границы параметра с масштабированием всех необходимых значений

    // поиск максимальных/минимальных значений данных
//  virtual bool GetParamMaxValue (int ParIdx, double &Value, int &PointIdx);
//  virtual bool GetParamMinValue (int ParIdx, double &Value, int &PointIdx);

  protected:

    virtual bool GetParamMinMaxValues (int ParIdx, double &MinValue, int &MinPointIdx, double &MaxValue, int &MaxPointIdx);

  private:

    // хранилище данных эксперимента
    QVector <DataPoint_DirectShear> Data;

    bool GetCommonSampleSizesFromReadedDataSource ();

    virtual void StoreToPrepXYDataArray ();
    virtual void GetFromPrepXYDataArray ();
/*
    void StoreToPrepXYDataArray_Shear ();
    void GetFromPrepXYDataArray_Shear ();
*/
//  bool DeletePointsWhereEpsylon1LessThanPrevious ();
    bool DeletePointsWhereDeformationLessThanPrevious ();
    bool DeletePointsWithWrongArgument ();
    bool ApproximatePointsWithWrongValues ();
    bool DeleteFirstNonActualIntervals   ();
};


/*------------------------------------------------------------------*/
/* Класс для работы с данными эксперимента любого поддерживаемого типа */
/*------------------------------------------------------------------*/
class TExperimentData_Universal : public TExperimentData
{
    Q_OBJECT

  public:

    explicit TExperimentData_Universal (QObject *pParent = 0);
   ~TExperimentData_Universal ();

    double RodDiameter_mm        ;   ///< Диаметр штока в мм

    double GetRodDiameter_mm    () {return RodDiameter_mm;}

    void SetFrozenCmprsIsThawing (bool aVal) {FrozenCmprs_IsThawing = aVal;}
    bool GetFrozenCmprsIsThawing (         ) {return FrozenCmprs_IsThawing;}

    void SetSlumpLastStepSoak (bool aVal) {Slump_LastStepSoak = aVal;}
    bool GetSlumpLastStepSoak (         ) {return Slump_LastStepSoak;}

    QVector <DataPoint_Universal> * GetData () {return &Data;}
    virtual void ClearData ()
    {
        Data.clear();
        RodDiameter_mm = 20.0;    // пока по умолчанию установлен диаметр штока камеры прибора ГеоТек
        // !!!ATT!!! временно
        CFG_FillUnloadParts_HiRatio = 0.60;
        CFG_FillUnloadParts_LoRatio = 0.35;
        FrozenCmprs_IsThawing = false;
        Slump_LastStepSoak = false;
    }
    virtual bool ReadDataFormFileWithInternalFormat (QString FileName);
    virtual bool WriteDataToFileWithInternalFormat  (QString FileName);
    virtual bool WriteDataToFileWithFormatGeoTekXML (QString FileName);
    virtual bool WriteDataToFileWithFormatGeoTekCSV_Test    (QString FileName);
    virtual bool WriteDataToFileWithFormatGeoTekCSV_General (QString FileName);

    // ----- считывание данных из внешних источников (импорт) -----
    // ----- !!!ATT!!! для поддержки импорта новых типов      -----
    // -----           источников данных, добавить сюда       -----
    // -----           соответствующие методы                 -----

    // считывание данных из файла выгрузки Лига
    virtual bool ReadFromExtFile_Liga   (QString FileName);

    // считывание данных из файла выгрузки ГеоТек
    virtual bool ReadFromExtFile_GeoTek (QString FileName);

    // считывание данных из готового набора точек
    virtual bool ReadFromPointsList (QVector <DataPoint_Universal> &PointsList);

    // определяет, содержит ли файл GeoTek данные по высоте и диаметру образца
    virtual bool GeoTekFile_HasHeightAndDiameter (QString FileName);

    // устанавливает новое значение sigma3 во все записи, относящиеся к этапу нагружения (CTC)
    // и пересчитывает для этих записей значения вертикальной деформации sigma1 по введённому
    // значению sigma3 и значению девиатора
    void   SetCTCSigma3AndRecalcSigma1 (double Value_kPa);
    // устанавливает новое значение sigma3 во все записи, относящиеся к этапу нагружения (CTC)
    // и пересчитывает для этих записей значения девиатора по введённому
    // значению sigma3 и значению вертикальной деформации sigma1
    void   SetCTCSigma3AndRecalcDeviator (double Value_kPa);
    // проверяет все записи, относящиеся к этапу нагружения (CTC) и находит значение
    // sigma3, действовавшее на этом этапе (как среднее округлённое значение по всем записям CTC)
    double GetCTCSigma3_kPa ();
    // проверяет все записи, относящиеся к этапу среза (SHEAR) и находит значение
    // sigma_vertical, действовавшее на этом этапе (как среднее округлённое значение по всем записям SHEAR)
    double GetShearSigmaVertical_kPa ();

    virtual void Prepare_DeletePointsFromTo (int IdxFrom, int IdxTo  ); ///< удаление элементов данных начиная с индекса IdxFrom и заканчивая индексом IdxTo включительно
    virtual void Prepare_DeletePointsTo     (             int IdxTo  ); ///< удаление элементов данных от начала данных и заканчивая индексом IdxTo включительно
    virtual void Prepare_DeletePointsFrom   (int IdxFrom             ); ///< удаление элементов данных начиная с индекса IdxFrom и до конца данных
    virtual void Prepare_MoveBeginToZero    (                        ); ///< смещение данных так, чтобы первая точка была в начале координат
    virtual void Prepare_SmoothInterval     (int IdxFrom, int IdxTo  ); ///< замена участка данных сглаженным аппроксимирующим фрагментом (с наложением шума)
    virtual void Prepare_AutoCalc           (                        ); ///< расчёт отсутствующих значений параметров, там, где это возможно
    virtual bool Prepare_Combo001           (                        ); ///< комбинированная автоматическая обработка, тип 1
//  virtual bool Prepare_Combo002           (                        ); ///< комбинированная автоматическая обработка, тип 2
    virtual bool Prepare_Combo002           () {return true;}           ///< комбинированная автоматическая обработка, тип 2
    virtual bool Prepare_ScaleLowLimit      (int ParIdx, double Value); ///< Установка нижней  границы параметра с масштабированием всех необходимых значений
    virtual bool Prepare_ScaleHighLimit     (int ParIdx, double Value); ///< Установка верхней границы параметра с масштабированием всех необходимых значений

// !!!ATT!!! временно
QList <TExperimentDataPart> UnloadParts;
void FillUnloadParts ();
double CFG_FillUnloadParts_HiRatio;
double CFG_FillUnloadParts_LoRatio;

    // поиск максимальных/минимальных значений данных
//  virtual bool GetParamMaxValue (int ParIdx, double &Value, int &PointIdx);
//  virtual bool GetParamMinValue (int ParIdx, double &Value, int &PointIdx);

  protected:

    virtual bool GetParamMinMaxValues (int ParIdx, double &MinValue, int &MinPointIdx, double &MaxValue, int &MaxPointIdx);

  private:

    // хранилище данных эксперимента
    QVector <DataPoint_Universal> Data;

    bool GetCommonSampleSizesFromReadedDataSource ();
    bool GetFrozenCmprsIsThawingFromReadedDataSource ();

    virtual void StoreToPrepXYDataArray ();
    virtual void GetFromPrepXYDataArray ();
/*
    void StoreToPrepXYDataArray_Shear ();
    void GetFromPrepXYDataArray_Shear ();
*/
    bool DeletePointsWhereEpsylon1LessThanPrevious ();
    bool DeletePointsWhereDeformationLessThanPrevious_Shear ();
//  bool DeletePointsWhereDeformationLessThanPrevious ();
    bool DeletePointsWithWrongArgument ();
    bool ApproximatePointsWithWrongValues ();
    bool DeleteFirstNonActualIntervals   ();

    bool CalcEpsylon1ByVerticalDeform_GeoTek ();
    bool CalcEpsylonVByPoreValue_GeoTek ();
    bool CalcEpsylonVByCellValue_GeoTek ();

    bool FrozenCmprs_IsThawing;
    bool Slump_LastStepSoak;

    typedef struct
    {
        QString name;
        QString caption;
        QString csType;
        QString formatString;
    }
    TCSVFileColumn;

    QList <TCSVFileColumn> GeoTekExportFields_Test;
    void StoreGeoTekExportFields_Test ()
    {
        GeoTekExportFields_Test.clear ();

        TCSVFileColumn s;

        s.name = "Time"                  ;    s.caption = "Время от начала испытания, c"                        ;    s.csType = "System.Double" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "Action"                ;    s.caption = "Действие"                                            ;    s.csType = "System.String" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "Action_Changed"        ;    s.caption = ""                                                    ;    s.csType = "System.Boolean";    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "SampleHeight_mm"       ;    s.caption = "Высота образца, мм"                                  ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "SampleDiameter_mm"     ;    s.caption = "Диаметр образца, мм"                                 ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "Deviator_kPa"          ;    s.caption = "Девиатор, кПа"                                       ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "VerticalDeformation_mm";    s.caption = "Вертикальная деформация, мм"                         ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "CellPress_kPa"         ;    s.caption = "Давление в камере, кПа"                              ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "CellVolume_mm3"        ;    s.caption = "Измерение объема вытесненной жидкости из камеры, мм3";    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "PorePress_kPa"         ;    s.caption = "Давление поровой жидкости, кПа"                      ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "PoreVolume_mm3"        ;    s.caption = "Измерение объема вытесненной поровой жидкости, мм3"  ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "VerticalPress_kPa"     ;    s.caption = "Вертикальная нагрузка, кПа"                          ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "Trajectory"            ;    s.caption = "Траектория нагружения"                               ;    s.csType = "System.String" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "Deviator_MPa"          ;    s.caption = "Девиатор, МПа"                                       ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "VerticalPress_MPa"     ;    s.caption = "Вертикальная нагрузка, МПа"                          ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "CellPress_MPa"         ;    s.caption = "Давление в камере, МПа"                              ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "PorePress_MPa"         ;    s.caption = "Давление поровой жидкости, МПа"                      ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "TarDeformation_mm"     ;    s.caption = "Тарировочная деформация, мм"                         ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "Stage"                 ;    s.caption = "Стадия испытания"                                    ;    s.csType = "System.String" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "FiltrationType"        ;    s.caption = "Тип фильтрации (1 - односторонняя, 2 - двусторонняя)";    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "VolumeDeformation_cm3" ;    s.caption = "Объемная деформация образца, см3"                    ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "ShearDeformation_mm"   ;    s.caption = "Абсолютная деформация среза в мм"                    ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "ShearPress_kPa"        ;    s.caption = "Напряжение среза в кПа"                              ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
        s.name = "ShearPress_MPa"        ;    s.caption = "Напряжение среза, МПа"                               ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_Test.append  (s);
    }
    QList <TCSVFileColumn> GeoTekExportFields_General;
    void StoreGeoTekExportFields_General ()
    {
        GeoTekExportFields_General.clear ();

        TCSVFileColumn s;

        s.name = "SampleHeight_mm"       ;    s.caption = "Высота образца, мм"                                  ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_General.append  (s);
        s.name = "SampleDiameter_mm"     ;    s.caption = "Диаметр образца, мм"                                 ;    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_General.append  (s);
        s.name = "FiltrationType"        ;    s.caption = "Тип фильтрации (1 - односторонняя, 2 - двусторонняя)";    s.csType = "System.Single" ;    s.formatString = "";    GeoTekExportFields_General.append  (s);
    }

    QList <TCSVFileColumn> InternalFormatFileFields;
    void StoreInternalFormatFileFields ()
    {
        InternalFormatFileFields.clear ();

        TCSVFileColumn s;

        s.name = "Time"                  ;    s.caption = "Время от начала испытания, c"                        ;    s.csType = "System.Double" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "Mode"                  ;    s.caption = "Режим"                                               ;    s.csType = "System.String" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "Step"                  ;    s.caption = "Номер шага"                                          ;    s.csType = "System.Single" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "Action"                ;    s.caption = "Действие"                                            ;    s.csType = "System.String" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "Action_Changed"        ;    s.caption = ""                                                    ;    s.csType = "System.Boolean";    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "SampleHeight_mm"       ;    s.caption = "Высота образца, мм"                                  ;    s.csType = "System.Single" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "SampleDiameter_mm"     ;    s.caption = "Диаметр образца, мм"                                 ;    s.csType = "System.Single" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "Deviator_kPa"          ;    s.caption = "Девиатор, кПа"                                       ;    s.csType = "System.Single" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "VerticalDeformation_mm";    s.caption = "Вертикальная деформация, мм"                         ;    s.csType = "System.Single" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "CellPress_kPa"         ;    s.caption = "Давление в камере, кПа"                              ;    s.csType = "System.Single" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "CellVolume_mm3"        ;    s.caption = "Измерение объема вытесненной жидкости из камеры, мм3";    s.csType = "System.Single" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "PorePress_kPa"         ;    s.caption = "Давление поровой жидкости, кПа"                      ;    s.csType = "System.Single" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "PoreVolume_mm3"        ;    s.caption = "Измерение объема вытесненной поровой жидкости, мм3"  ;    s.csType = "System.Single" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "VerticalPress_kPa"     ;    s.caption = "Вертикальная нагрузка, кПа"                          ;    s.csType = "System.Single" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "Trajectory"            ;    s.caption = "Траектория нагружения"                               ;    s.csType = "System.String" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "Deviator_MPa"          ;    s.caption = "Девиатор, МПа"                                       ;    s.csType = "System.Single" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "VerticalPress_MPa"     ;    s.caption = "Вертикальная нагрузка, МПа"                          ;    s.csType = "System.Single" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "CellPress_MPa"         ;    s.caption = "Давление в камере, МПа"                              ;    s.csType = "System.Single" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "PorePress_MPa"         ;    s.caption = "Давление поровой жидкости, МПа"                      ;    s.csType = "System.Single" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "TarDeformation_mm"     ;    s.caption = "Тарировочная деформация, мм"                         ;    s.csType = "System.Single" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "Stage"                 ;    s.caption = "Стадия испытания"                                    ;    s.csType = "System.String" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "FiltrationType"        ;    s.caption = "Тип фильтрации (1 - односторонняя, 2 - двусторонняя)";    s.csType = "System.Single" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "VolumeDeformation_cm3" ;    s.caption = "Объемная деформация образца, см3"                    ;    s.csType = "System.Single" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "Epsilon1"              ;    s.caption = "Отн. вертикальная деформация д. е."                  ;    s.csType = "System.Single" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
        s.name = "EpsilonV"              ;    s.caption = "Отн. объёмная деформация д. е."                      ;    s.csType = "System.Single" ;    s.formatString = "";    InternalFormatFileFields.append  (s);
    }
};
/*------------------------------------------------------------------*/

#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/**
 * @brief ReadExperimentDataFromIntFile - считывание
 *        данных эксперимента трёхосного сжатия из внутреннего файла,
 *        находящегося в архиве программы
 * @param FileName - имя внутреннего файла
 * @param pData - набор точек с данными эксперимента
 * @return true если считывание прошло успешно, false - в про-
 *        тивном случае
 */
bool ReadExperimentDataFromIntFile (QString FileName, QVector <DataPoint_TriaxialCompression> *pData);

/*------------------------------------------------------------------*/
/**
 * @brief WriteExperimentDataToIntFile - запись
 *        данных эксперимента трёхосного сжатия во внутренний файл
 *        в архиве программы
 * @param FileName - имя внутреннего файла
 * @param pData - набор точек с данными эксперимента
 * @return true если считывание прошло успешно, false - в про-
 *        тивном случае
 */
bool WriteExperimentDataToIntFile (QString FileName, QVector <DataPoint_TriaxialCompression> *pData);

/*------------------------------------------------------------------*/
// Подготовка имени для временного файла для распаковки архивного
// файла с данными эксперимента
bool MakeIntTmpFileName (QString DataFileName, QString &TmpFileName);

/*------------------------------------------------------------------*/
// распаковка архивного файла с данными эксперимента во временный файл
bool UnpackDataFile (QString DataFileName, QString &TmpFileName);

/*------------------------------------------------------------------*/
/**
 * @brief ReadExperimentDataFromExtFile_GeoTekPrs3 - считывание
 *        данных эксперимента трёхосного сжатия из внешнего файла
 *        выгрузки прибора ГеоТек
 * @param FileName - имя внешнего файла
 * @param pData - набор точек с данными эксперимента
 * @return true если считывание прошло успешно, false - в про-
 *        тивном случае
 */
bool ReadExperimentDataFromExtFile_GeoTekPrs3 (QString FileName, QVector <DataPoint_TriaxialCompression> *pData);


/*------------------------------------------------------------------*/
#endif /*__DELETED_FRAGMENT__*/

#endif // EXPERIMENT_DATA_H
