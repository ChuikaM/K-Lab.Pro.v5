#ifndef IMPORT_TRIAXIALCOMPRESSION_CSV_H
#define IMPORT_TRIAXIALCOMPRESSION_CSV_H

#include "interface_import_triaxialcompression.h"

#define IMPORT_TRIAXIAL_COMPRESSION_VERSION_NO    0
#define IMPORT_TRIAXIAL_COMPRESSION_SUBVERSION_NO 1


class Import_TriaxialCompression_CSV : public Interface_Import_TriaxialCompression
{
  public:

    /*------------------------------------------------------------------*/
    /// @name служебные и вспомогательные методы
    /// @{

    /// @brief - конструктор
    Import_TriaxialCompression_CSV ();

    /// @brief - деструктор
   ~Import_TriaxialCompression_CSV () {}

    /// @brief About - Get text message about this plugin
    QString About ();

    /// @}

    /*------------------------------------------------------------------*/
    /// @name основные рабочие методы
    /// @{

    /// \brief RunImport запуск процедуры импорта данных эксперимента
    ///        трёхосного сжатия (с открытием всех необходимых диалоговых
    ///        окон). Результат импорта - собственно данные эксперимента
    ///        и структура метаданных, включающая дополнительные параметры
    ///        эксперимента и описание выбранного источника данных
    /// \param Metadata - ссылка на структуру метаданных эксперимента
    /// \param Data_TriaxialCompression - ссылка на собственно данные
    ///        эксперимента
    /// \return true если импорт прошёл успешно, false в противном
    ///        случае, например, если пользователь отменил действие
    bool RunImport (ExperimentMetadata                      &Metadata,
                    QVector <DataPoint_TriaxialCompression> &Data_TriaxialCompression);

    /// @}

    /*------------------------------------------------------------------*/

};

#endif // IMPORT_TRIAXIALCOMPRESSION_CSV_H
