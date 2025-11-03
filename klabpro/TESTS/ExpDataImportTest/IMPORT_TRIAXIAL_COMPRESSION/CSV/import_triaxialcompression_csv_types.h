#ifndef IMPORT_TRIAXIALCOMPRESSION_CSV_TYPES_H
#define IMPORT_TRIAXIALCOMPRESSION_CSV_TYPES_H

/*------------------------------------------------------------------*/

typedef struct TOneValueSettings
{
    bool Use     ;
    int  Column  ;
    int  UnitsIdx;
}
TOneValueSettings;

/*------------------------------------------------------------------*/
/**
 * @brief The TDataImportParams class
 *
 * В данном классе содержатся все
 * настройки импорта, которые будут меняться с помощью интерфейса диалога.
 * Также предполагается, что класс будет иметь возможность сохранить и считать все
 * параметры импорта в файл либо в реестр для того, чтобы пользователю не приходилось
 * в будущем при каждом импорте данных производить долгую настройку
 */
class TDataImportParams
{
  public:

    QString Name;

    TOneValueSettings PointNo            ;
    TOneValueSettings Time               ;
    TOneValueSettings SampleHeight       ;
    TOneValueSettings SampleDiameter     ;
    TOneValueSettings Deviator           ;
    TOneValueSettings VerticalDeformation;
    TOneValueSettings CellPress          ;
    TOneValueSettings CellVolume         ;
    TOneValueSettings PorePress          ;
    TOneValueSettings PoreVolume         ;
    TOneValueSettings VerticalPress      ;
    TOneValueSettings RelVerticalDeform  ;
    TOneValueSettings VolumeDeformation  ;
    TOneValueSettings RelVolumeDeform    ;

    enum TDelimiter
    {
        delimTAB       = 1,
        delimSEMICOLON = 2,

        delimStub = 0
    };
    TDelimiter Delimiter;

    enum TDecimalPoint
    {
        decpointPOINT = 1,
        decpointCOMMA = 2,

        decpointStub = 0
    };
    TDecimalPoint DecimalPoint;

    enum TUseLinesFrom
    {
        usefromBOF    = 1,
        usefromLINENO = 2,

        usefromStub = 0
    };
    TUseLinesFrom UseLineFromType;
    int           UseLineFromIndex;

    enum TUseLinesTo
    {
        usetoEOF    = 1,
        usetoLINENO = 2,

        usetoStub = 0
    };
    TUseLinesTo UseLineToType;
    int         UseLineToIndex;

    bool        UseLineWithFiltrFlag;
    QString     UseLineWithFiltrText;
    int         UseLineWithFiltrColumn;

    TDataImportParams () {Clear ();}

    void Clear ()
    {
        Name = "";

        PointNo            .Use = false;
        Time               .Use = false;
        SampleHeight       .Use = false;
        SampleDiameter     .Use = false;
        Deviator           .Use = false;
        VerticalDeformation.Use = false;
        CellPress          .Use = false;
        CellVolume         .Use = false;
        PorePress          .Use = false;
        PoreVolume         .Use = false;
        VerticalPress      .Use = false;
        RelVerticalDeform  .Use = false;
        VolumeDeformation  .Use = false;
        RelVolumeDeform    .Use = false;

        PointNo            .Column = -1;
        Time               .Column = -1;
        SampleHeight       .Column = -1;
        SampleDiameter     .Column = -1;
        Deviator           .Column = -1;
        VerticalDeformation.Column = -1;
        CellPress          .Column = -1;
        CellVolume         .Column = -1;
        PorePress          .Column = -1;
        PoreVolume         .Column = -1;
        VerticalPress      .Column = -1;
        RelVerticalDeform  .Column = -1;
        VolumeDeformation  .Column = -1;
        RelVolumeDeform    .Column = -1;

        PointNo            .UnitsIdx = -1; /*unitStub;*/
        Time               .UnitsIdx = -1; /*unitStub;*/
        SampleHeight       .UnitsIdx = -1; /*unitStub;*/
        SampleDiameter     .UnitsIdx = -1; /*unitStub;*/
        Deviator           .UnitsIdx = -1; /*unitStub;*/
        VerticalDeformation.UnitsIdx = -1; /*unitStub;*/
        CellPress          .UnitsIdx = -1; /*unitStub;*/
        CellVolume         .UnitsIdx = -1; /*unitStub;*/
        PorePress          .UnitsIdx = -1; /*unitStub;*/
        PoreVolume         .UnitsIdx = -1; /*unitStub;*/
        VerticalPress      .UnitsIdx = -1; /*unitStub;*/
        RelVerticalDeform  .UnitsIdx = -1; /*unitStub;*/
        VolumeDeformation  .UnitsIdx = -1; /*unitStub;*/
        RelVolumeDeform    .UnitsIdx = -1; /*unitStub;*/

        Delimiter    = delimTAB     ;
        DecimalPoint = decpointCOMMA;
        UseLineFromType  = usefromBOF;
        UseLineFromIndex = 0;
        UseLineToType  = usetoEOF;
        UseLineToIndex = 0;
        UseLineWithFiltrFlag   = false;
        UseLineWithFiltrText   = "";
        UseLineWithFiltrColumn = 0;
    }

   ~TDataImportParams () {Clear();}

  private:
};


/*------------------------------------------------------------------*/
#endif // IMPORT_TRIAXIALCOMPRESSION_CSV_TYPES_H
