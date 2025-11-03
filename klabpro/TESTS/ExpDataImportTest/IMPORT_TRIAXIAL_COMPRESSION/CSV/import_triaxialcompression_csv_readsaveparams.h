#ifndef IMPORT_TRIAXIALCOMPRESSION_CSV_READSAVEPARAMS_H
#define IMPORT_TRIAXIALCOMPRESSION_CSV_READSAVEPARAMS_H

#include <QObject>
#include "import_triaxialcompression_csv_types.h"

class ReadSaveParams
{
public:
    ReadSaveParams ();

    void    SetXMLFileName (QString Name) {XMLFileName = Name;}
    QString GetXMLFileName (            ) {return XMLFileName;}

//  bool Read (QVector <TDataImportParams> &Params);
//  bool Save (QVector <TDataImportParams> &Params);

    bool ReadParamsProfile (TDataImportParams &ParamsProfile);
    bool SaveParamsProfile (TDataImportParams &ParamsProfile);

private:
    QString XMLFileName;
};

#endif // IMPORT_TRIAXIALCOMPRESSION_CSV_READSAVEPARAMS_H
