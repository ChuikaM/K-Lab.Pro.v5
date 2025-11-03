#ifndef DM_H
#define DM_H

#include <QObject>
#include <QtCore>
#include <QDateTime>

#include "experiment_metadata.h"
#include "triaxialcompression.h"

//class ImportDataManager;

//extern ImportDataManager DM;

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
class ImportDataManager : public QObject
{
    Q_OBJECT
public:
    explicit ImportDataManager (QObject *parent = 0);
            ~ImportDataManager (                   );

    void GetListOfExperimentTypes (QList <QString> &List);
    void GetListOfDataSourceTypes (int ExperimentTypeIdx, QList <QString> &List);

    void SelectExperimentType (int Type);
    void SelectDataSourceType (int Type);
    int  GetSelectedExperimentType () {return SelectedExperimentTypeIdx;}
    int  GetSelectedDataSourceType () {return SelectedDataSourceTypeIdx;}

    bool ImportRun ();

signals:

public slots:

private:
    typedef struct TDataSourceType
    {
        QString Name;
    }
    TDataSourceType;

    typedef struct TExperimentType
    {
        QString Name;
        QList <TDataSourceType> DataSources;
    }
    TExperimentType;

    QList <TExperimentType> ExperimentTypes;

    void FillExperimentTypes ();

    ExperimentMetadata Metadata;
    QVector <DataPoint_TriaxialCompression> Data_TriaxialCompression;

    int SelectedExperimentTypeIdx;
    int SelectedDataSourceTypeIdx;
};
/*------------------------------------------------------------------*/

#endif // DM_H
