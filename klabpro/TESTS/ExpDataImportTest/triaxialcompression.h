#ifndef TRIAXIALCOMPRESSION_H
#define TRIAXIALCOMPRESSION_H

/*------------------------------------------------------------------*/
/// @class Точка данных эксперимента 3-осного сжатия
///
class DataPoint_TriaxialCompression
{
public:
    double TimeSec;    ///< Время измерения в секундах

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
    TAction Action;

    double SampleHeight_mm       ;
    double SampleDiameter_mm     ;
    double Deviator_kPa          ;
    double VerticalDeformation_mm;
    double CellPress_kPa         ;
    double CellVolume_mm3        ;
    double PorePress_kPa         ;
    double PoreVolume_mm3        ;
    double VerticalPress_kPa     ;

    enum TTrajectory
    {
        trjHC                     = 1,
        trjReconsolidationWoDrain = 2,
        trjConsolidation          = 3,
        trjCTC = 1,

        trjStub = 0
    };

    TTrajectory Trajectory;

    DataPoint_TriaxialCompression ()
    {
        TimeSec = 0.0;    ///< Время измерения в секундах

        Action = actStub;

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
    }

   ~DataPoint_TriaxialCompression () {}
};
/*------------------------------------------------------------------*/

#endif // TRIAXIALCOMPRESSION_H
