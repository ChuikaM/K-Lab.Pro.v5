#ifndef IMPORTINTERFACE_TRIAXIALCOMPRESSION_H
#define IMPORTINTERFACE_TRIAXIALCOMPRESSION_H

#include <QtCore>
#include <QString>
#include <QtPlugin>
#include <QWidget>

#include "experiment_metadata.h"
#include "triaxialcompression.h"

class Interface_Import_TriaxialCompression
{
  public:

    /*------------------------------------------------------------------*/
    /// @name служебные и вспомогательные методы
    /// @{

    /// @brief - деструктор
    virtual ~Interface_Import_TriaxialCompression () {}

    /// @brief About - Get text message about this plugin
    virtual QString About () = 0;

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
    virtual bool RunImport (ExperimentMetadata                      &Metadata,
                            QVector <DataPoint_TriaxialCompression> &Data_TriaxialCompression) = 0;

    /// @}

    /*------------------------------------------------------------------*/
};

#endif // IMPORTINTERFACE_TRIAXIALCOMPRESSION_H
