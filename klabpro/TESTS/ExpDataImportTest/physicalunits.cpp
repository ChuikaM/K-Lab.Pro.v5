#include "physicalunits.h"

/*------------------------------------------------------------------*/
PhysicalUnits :: PhysicalUnits()
{
    TOnePhysicalUnit tmp;

    // заполнение текстов для единиц измерения давления (напряжения)

    tmp.StdUnitName = "кПа";

    Pressure.clear ();
    for (int i=0; i<unitPressureUnitsCount; i++) Pressure.append (tmp);

    Pressure [unitMPA   ].Name = "МПа"    ;    Pressure [unitMPA   ].KScaleToStdUnit = 1000.0   ;
    Pressure [unitKPA   ].Name = "кПа"    ;    Pressure [unitKPA   ].KScaleToStdUnit =    1.0   ;
    Pressure [unitKGSCM2].Name = "кгс/см2";    Pressure [unitKGSCM2].KScaleToStdUnit =   98.0665;
    Pressure [unitBAR   ].Name = "бар"    ;    Pressure [unitBAR   ].KScaleToStdUnit =  100.0   ;


    // заполнение текстов для единиц измерения объёма

    tmp.StdUnitName = "мм3";

    Volume.clear ();
    for (int i=0; i<unitVolumeUnitsCount; i++) Volume.append (tmp);

    Volume [unitMM3].Name = "мм3";    Volume [unitMM3].KScaleToStdUnit = 1.0;
    Volume [unitML ].Name = "мл" ;    Volume [unitML ].KScaleToStdUnit = 1.0;

    // заполнение текстов для единиц измерения размера (расстояния)

    tmp.StdUnitName = "мм";

    Size.clear ();
    for (int i=0; i<unitSizeUnitsCount; i++) Size.append (tmp);

    Size [unitMM].Name = "мм";    Size [unitMM].KScaleToStdUnit =    1.0;
    Size [unitM ].Name = "м" ;    Size [unitM ].KScaleToStdUnit = 1000.0;
    Size [unitCM].Name = "см";    Size [unitCM].KScaleToStdUnit =  100.0;

    // заполнение текстов для единиц измерения времени

    tmp.StdUnitName = "сек";

    Time.clear ();
    for (int i=0; i<unitTimeUnitsCount; i++) Time.append (tmp);

    Time [unitSEC].Name = "сек";    Time [unitSEC].KScaleToStdUnit =  1.0;
    Time [unitMIN].Name = "мин";    Time [unitMIN].KScaleToStdUnit = 60.0;
}

/*------------------------------------------------------------------*/
int PhysicalUnits :: FindIdxByName (QString GroupName, QString Text)
{
    QList <TOnePhysicalUnit> list;


    if      (GroupName == "Pressure") list = Pressure;
    else if (GroupName == "Volume"  ) list = Volume  ;
    else if (GroupName == "Size"    ) list = Size    ;
    else if (GroupName == "Time"    ) list = Time    ;
    else                            return -1;

    for (int i=0; i<list.count(); i++)
    {
        if (Text.toUpper() == list[i].Name.toUpper()) return i;
    }

    return -1;
}
/*------------------------------------------------------------------*/
QString PhysicalUnits :: GetNameByIdx  (QString GroupName, int Idx )
{
    QList <TOnePhysicalUnit> list;


    if      (GroupName == "Pressure") list = Pressure;
    else if (GroupName == "Volume"  ) list = Volume  ;
    else if (GroupName == "Size"    ) list = Size    ;
    else if (GroupName == "Time"    ) list = Time    ;
    else                            return "";

    if (Idx < 0            ) return "";
    if (Idx >= list.count()) return "";
    return list[Idx].Name;

    return "";
}
/*------------------------------------------------------------------*/
