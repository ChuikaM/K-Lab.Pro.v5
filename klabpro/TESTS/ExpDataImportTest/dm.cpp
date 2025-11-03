#include <QMessageBox>
#include "dm.h"
#include "interface_import_triaxialcompression.h"
#include "import_triaxialcompression_csv.h"

//ImportDataManager DM (0);


/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
ImportDataManager :: ImportDataManager(QObject *parent) : QObject(parent)
{
    FillExperimentTypes ();
}
/*------------------------------------------------------------------*/
ImportDataManager :: ~ImportDataManager ()
{
    // очистка структуры описателей типов экспериментов
    for (int i=0; i<ExperimentTypes.count(); i++)
    {
        ExperimentTypes[i].DataSources.clear ();
    }
    ExperimentTypes.clear ();

    // очистка данных эксперимента
    Data_TriaxialCompression.clear ();
}

/*------------------------------------------------------------------*/
/// @brief заполнение структуры описателей типов экспериментов
void ImportDataManager :: FillExperimentTypes ()
{
    // первоначальная очистка структуры описателей типов экспериментов
    for (int i=0; i<ExperimentTypes.count(); i++)
    {
        ExperimentTypes[i].DataSources.clear ();
    }
    ExperimentTypes.clear ();

    // заполнение данными структуры описателей типов экспериментов
    TExperimentType curr_type;
    TDataSourceType curr_source;

    ExperimentTypes.append (curr_type);
    ExperimentTypes[0].Name = "3-осное сжатие";
    ExperimentTypes[0].DataSources.append (curr_source);
    ExperimentTypes[0].DataSources[0].Name = "Выгрузка с прибора ГЕОТЕК";
    ExperimentTypes[0].DataSources.append (curr_source);
    ExperimentTypes[0].DataSources[1].Name = "Выгрузка с прибора GIESA";
    ExperimentTypes[0].DataSources.append (curr_source);
    ExperimentTypes[0].DataSources[2].Name = "файл формата csv";

    ExperimentTypes.append (curr_type);
    ExperimentTypes[1].Name = "одноплоскостной срез";
    ExperimentTypes[1].DataSources.append (curr_source);
    ExperimentTypes[1].DataSources[0].Name = "Выгрузка с прибора ГЕОТЕК";
    ExperimentTypes[1].DataSources.append (curr_source);
    ExperimentTypes[1].DataSources[1].Name = "Выгрузка с прибора GIESA";
    ExperimentTypes[1].DataSources.append (curr_source);
    ExperimentTypes[1].DataSources[2].Name = "Выгрузка с прибора GEOMATION";
    ExperimentTypes[1].DataSources.append (curr_source);
    ExperimentTypes[1].DataSources[3].Name = "файл формата csv";

    // очистка данных эксперимента
    Data_TriaxialCompression.clear ();
}

/*------------------------------------------------------------------*/
bool ImportDataManager :: ImportRun ()
{
    bool result = false;
    Interface_Import_TriaxialCompression *p_import;

    switch (SelectedExperimentTypeIdx)
    {
      case 0: // "3-осное сжатие"

        switch (SelectedDataSourceTypeIdx)
        {
          case  0: break;
          case  1: break;
          case  2:
            {
                p_import = new Import_TriaxialCompression_CSV ();
                result = p_import->RunImport (Metadata, Data_TriaxialCompression);
/*
                QString about = p_import->About ();
                QMessageBox msgBox;
                msgBox.setText (about);
                msgBox.setStandardButtons (QMessageBox::Close);
                msgBox.setIcon            (QMessageBox::Information);
                msgBox.setDefaultButton   (QMessageBox::Close);
                int res = msgBox.exec(); // собственно выдача сообщения пользователю
*/
            }
            break;
          default: break;
        }
        break;

      case 1: // "одноплоскостной срез"

        switch (SelectedDataSourceTypeIdx)
        {
          case  0:
          case  1:
          case  2:
          case  3:
          default: break;
        }
        break;

      default: break;
    }

    return result;
}
/*------------------------------------------------------------------*/
void ImportDataManager :: GetListOfExperimentTypes (QList <QString> &List)
{
    List.clear ();
    for (int i=0; i<ExperimentTypes.count(); i++)
    {
        List.append (ExperimentTypes[i].Name);
    }
}
/*------------------------------------------------------------------*/
void ImportDataManager :: GetListOfDataSourceTypes (int ExperimentTypeIdx, QList <QString> &List)
{
    List.clear ();
    if (ExperimentTypeIdx <  0                      ) return;
    if (ExperimentTypeIdx >= ExperimentTypes.count()) return;
    for (int i=0; i<ExperimentTypes[ExperimentTypeIdx].DataSources.count(); i++)
    {
        List.append (ExperimentTypes[ExperimentTypeIdx].DataSources[i].Name);
    }
}
/*------------------------------------------------------------------*/
void ImportDataManager :: SelectExperimentType (int Type)
{
    SelectedExperimentTypeIdx = Type;
}
/*------------------------------------------------------------------*/
void ImportDataManager :: SelectDataSourceType (int Type)
{
    SelectedDataSourceTypeIdx = Type;
}
/*------------------------------------------------------------------*/

