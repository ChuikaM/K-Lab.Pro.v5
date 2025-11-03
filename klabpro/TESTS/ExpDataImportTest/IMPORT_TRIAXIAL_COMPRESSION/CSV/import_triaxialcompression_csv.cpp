#include "import_triaxialcompression_csv.h"
#include "import_triaxialcompression_csv_dialog.h"

/*------------------------------------------------------------------*/
/* @brief - конструктор                                             */
/*------------------------------------------------------------------*/
Import_TriaxialCompression_CSV :: Import_TriaxialCompression_CSV ()
{

}
/*------------------------------------------------------------------*/
/* About - Get text message about this class                        */
/*------------------------------------------------------------------*/
QString Import_TriaxialCompression_CSV :: About ()
{
    QString about = QString ("Import data of triaxial compression experiment\n");
    about = about + QString ("Version ") +
                    QString::number(IMPORT_TRIAXIAL_COMPRESSION_VERSION_NO) +
                    "." +
                    QString::number(IMPORT_TRIAXIAL_COMPRESSION_SUBVERSION_NO) +
                    QString (", build ") +
                    QString (__DATE__)   +
                    QString (" ")        +
                    QString (__TIME__)   ;
    return about;
}

/*------------------------------------------------------------------*/
/* \brief RunImport запуск процедуры импорта данных эксперимента    */
/*        трёхосного сжатия (с открытием всех необходимых           */
/*        диалоговых окон).                                         */
/*        Результат импорта - собственно данные эксперимента        */
/*        и структура метаданных, включающая дополнительные         */
/*        параметры                                                 */
/*        эксперимента и описание выбранного источника данных       */
/* \param Metadata - ссылка на структуру метаданных эксперимента    */
/* \param Data_TriaxialCompression - ссылка на собственно данные    */
/*        эксперимента                                              */
/* \return true если импорт прошёл успешно, false в противном       */
/*        случае, например, если пользователь отменил действие      */
/*------------------------------------------------------------------*/
bool Import_TriaxialCompression_CSV :: RunImport (ExperimentMetadata                      &Metadata,
                                                  QVector <DataPoint_TriaxialCompression> &Data_TriaxialCompression)
{
    Dialog_Import_TriaxialCompression_CSV *p_dlg = new Dialog_Import_TriaxialCompression_CSV (0);
    p_dlg->exec ();
}

/*------------------------------------------------------------------*/
