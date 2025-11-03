#ifndef PHYSICALUNITS_H
#define PHYSICALUNITS_H

#include <QObject>

class TOnePhysicalUnit
{
public:
    QString Name;
    double  KScaleToStdUnit;
    QString StdUnitName;

    TOnePhysicalUnit ()
    {
        Name = "";
        KScaleToStdUnit = 1.0;
        StdUnitName = "?";
    }
};

class PhysicalUnits
{
public:
    PhysicalUnits ();

    enum PressureUnits
    {
        unitMPA     = 0,
        unitKPA     = 1,
        unitKGSCM2  = 2,
        unitBAR     = 3,

        unitPressureUnitsCount = 4
    };

    enum VolumeUnits
    {
        unitMM3     = 0,
        unitML      = 1,

        unitVolumeUnitsCount = 2
    };

    enum SizeUnits
    {
        unitMM      = 0,
        unitM       = 1,
        unitCM      = 2,

        unitSizeUnitsCount = 3
    };

    enum TimeUnits
    {
        unitSEC     = 0,
        unitMIN     = 1,

        unitTimeUnitsCount = 2
    };

    int FindIdxByName_Pressure (QString Text) {return FindIdxByName ("Pressure", Text);}
    int FindIdxByName_Volume   (QString Text) {return FindIdxByName ("Volume"  , Text);}
    int FindIdxByName_Size     (QString Text) {return FindIdxByName ("Size"    , Text);}
    int FindIdxByName_Time     (QString Text) {return FindIdxByName ("Time"    , Text);}

    QString GetNameByIdx_Pressure (int Idx) {return GetNameByIdx ("Pressure", Idx);}
    QString GetNameByIdx_Volume   (int Idx) {return GetNameByIdx ("Volume"  , Idx);}
    QString GetNameByIdx_Size     (int Idx) {return GetNameByIdx ("Size"    , Idx);}
    QString GetNameByIdx_Time     (int Idx) {return GetNameByIdx ("Time"    , Idx);}

    QList <TOnePhysicalUnit> Pressure;
    QList <TOnePhysicalUnit> Volume  ;
    QList <TOnePhysicalUnit> Size    ;
    QList <TOnePhysicalUnit> Time    ;

    int     FindIdxByName (QString GroupName, QString Text);
    QString GetNameByIdx  (QString GroupName, int Idx     );
};

#endif // PHYSICALUNITS_H
