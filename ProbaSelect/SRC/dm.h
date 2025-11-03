#ifndef TDATAMANAGER_H
#define TDATAMANAGER_H

#include "database.h"
#include "dbtreemodel.h"

class TDataManager : public QObject
{

    Q_OBJECT

public:
    TDataManager();
    ~TDataManager();

    /*------------------------------------------------------------------*/
    /// @name методы для работы с базою данных
    /// @{

    /// @brief SetDBFileName - Задание имени файла базы данных
    /// @param s - имя файла базы данных
    void    SetDBFileName (QString s);
    /// @brief GetDBFileName - Считывание имени файла базы данных
    /// @return имя файла базы данных
    QString GetDBFileName ();
    /// @brief ConnectDB - Соединение с базою данных c использованием ранее
    ///                    введённого имени файла (см. SetDBFileName).
    /// @return true если подключение произошло, false в противоположном случае
    bool ConnectDB     ();
    /// @brief ConnectDBWithDialog - Соединение с базою данных. Будет
    ///                    открыт диалог выбора имени файла базы данных.
    ///                    Если ранее уже была открыта другая база дан-
    ///                    ных, то будет сделан запрос, нужно ли её за-
    ///                    крыть и открыть новую, либо же оставить всё
    ///                    как есть.
    /// @return true если произошло подключение к новой базе данных.
    ///              если подключение не состоялось или было выбрано
    ///              решение оставить уже существовавшее соединение,
    ///              то будет возвращено false
    bool ConnectDBWithDialog ();
    /// @brief DisconnectDB - Отcоединение от базы данных
    void DisconnectDB  ();
    /// @brief IsConnectedDB - Проверка наличия соединения с базою данных
    /// @return true если в данный момент есть подключение к базе данных, false в противоположном случае
    bool IsConnectedDB ();
    /// @brief GetDB - Получение элемента, позволяющего использовать базу данных
    /// @warning
    /// !!!ATT!!! данная функция скорее всего не потребуется
//  QSqlDatabase GetDB ();

    /// @}

    /*------------------------------------------------------------------*/
    /// @name методы работы с древовидною моделью представления данных
    /// @{

    /// @brief GetpTreeModel - получение ссылки на древовидную модель данных
    /// @return ссылка на древовидную модель данных
    QAbstractItemModel * GetTreeModel      () {return pTreeModel     ;}
    /// @brief GetpTreeProxyModel - получение ссылки на proxy-модель - обёртку
    ///        над древовидной моделью данных, которая обеспечивает необходимую
    ///        фильтрацию и сортировку
    /// @return ссылка proxy-модель
    QSortFilterProxyModel * GetTreeProxyModel () {return pTreeProxyModel;}

    /// @brief ResetFiltrForTreeModel - сброс фильтра над древовидной моделью
    ///        (работает через proxy-модель)
    void ResetFiltrForTreeModel  ();
    /// @brief SetFiltrForTreeModel - установка фильтра над древовидною моделью
    ///        (работает через proxy-модель)
    /// @param Type - тип фильтрации
    ///        -  0 - фильтрация не используется
    ///        -  1 - показываются только узлы (объекты, скважины, пробы, образцы),
    ///               объект которых имеет ID (в текстовом представлении), совпада-
    ///               ющий со значением аргумента Text
    ///        -  2 - показываются только узлы, у которых объект имеет в названии
    ///               подстроку - значение аргумента Text
    /// @param Text - строка, используемая в фильтре
    void SetFiltrForTreeModel    (int Type, QString Text);
    /// @brief метод GetObjectFilterType считывает код типа фильтрации
    ///        по объекту (работает через proxy-модель)
    /// @return значение типа int (TTreeSortFiltrModel::TFilterType), определяющее способ использования фильтра по объекту
    /// <br> TTreeSortFiltrModel::fltrtypeNONE      (0) - отсутствие фильтрации
    /// <br> TTreeSortFiltrModel::fltrtypeID_EQ     (1) - жёсткое равенство ИДЕНТИФИКАТОРА
    ///      объекта в текстовом представлении значению, переданному через параметр Text
    /// <br> TTreeSortFiltrModel::fltrtypeNAME_EXP  (2) - наличие вхождения
    ///      подстроки, переданной через параметр Text, в поле ИМЯ объекта
    int GetObjectFilterType ();
    /// @brief метод GetObjectFilterText считывает текст, используемый для фильтрации по объекту
    /// @return значение типа QString. В зависимости от типа фильтра (см. GetObjectFilterType),
    ///         текст фильтра используется либо как идентификатор объекта, либо как часть имени
    QString GetObjectFilterText ();


    /// @}

    /*------------------------------------------------------------------*/
    /// @name методы формирования новых записей для добавления в базу
    ///       данных и древовидную модель.
    /// @{

    /// @brief NewVoidRecordObject, NewVoidRecordSkvazhina, NewVoidRecordProba, NewVoidRecordObrazec
    ///        Готовит данные для нового пустого
    ///        элемента, являющегося дочерним для элемента с указанным
    ///        модельным индексом
    /// @param ParentNodeIndex - модельный индекс Родительского объекта в
    ///        основной (не Proxy) древовидной модели.
    ///        Если параметр равен 0 или некорректен или указывает на
    ///        элемент несоответствующего типа, возвращается false
    /// @param Data - данные элемента
    /// @return true если нет ошибок, false в противном случае
//  bool NewVoidRecord          (QModelIndex ParentNodeIndex, QVariant &Data);
    bool NewVoidRecordObject    (                             TDBTableRecordObject    &Data);
    bool NewVoidRecordSkvazhina (QModelIndex ParentNodeIndex, TDBTableRecordSkvazhina &Data);
    bool NewVoidRecordProba     (QModelIndex ParentNodeIndex, TDBTableRecordProba     &Data);
    bool NewVoidRecordObrazec   (QModelIndex ParentNodeIndex, TDBTableRecordObrazec   &Data);

    /// @}

    /// \brief SendDataChangedSignal приводит к тому, что модель данных
    ///        формирует сигнал о том, что её данные изменились (может
    ///        потребоваться для перерисовки использующих эту модель
    ///        widget-ов)
    void SendDataChangedSignal () {emit SignalDataOpened ();}

    /*------------------------------------------------------------------*/
  signals:

    SignalDataOpened (); ///< Сигнал о том, что произошло полное открытие данных (открытие базы данных и подключение моделей)
    SignalDataClosed (); ///< Сигнал о том, что произошло полное закрытие данных (отключение  моделей и закрытие базы данных)

    SignalDBOpened (); ///< Сигнал о том, что произошло открытие базы данных
    SignalDBClosed (); ///< Сигнал о том, что произошло закрытие базы данных

    SignalAddedRecObject      ();
    SignalAddedRecSkvazhina   ();
    SignalAddedRecProba       ();
    SignalAddedRecObrazec     ();

    SignalDeletedRecObject    ();
    SignalDeletedRecSkvazhini ();
    SignalDeletedRecProba     ();
    SignalDeletedRecObrazec   ();

    SignalUpdatedRecObject    ();
    SignalUpdatedRecSkvazhini ();
    SignalUpdatedRecProba     ();
    SignalUpdatedRecObrazec   ();

    SignalReadedRecObject     ();
    SignalReadedRecSkvazhini  ();
    SignalReadedRecProba      ();
    SignalReadedRecObrazec    ();

    SignalTreeModelOpened (); ///< Сигнал о том, что была открыта (переоткрыта) древовидная модель
    SignalTreeModelClosed (); ///< Сигнал о том, что была закрыта               древовидная модель

    SignalDataChangedObject    ();
    SignalDataChangedSkvazhini ();
    SignalDataChangedProba     ();
    SignalDataChangedObrazec   ();

  private:

    TDataBase DB;

    TDataBaseTreeNode   *pTreeRootNode  ;
    TDataBaseTreeModel  *pTreeModel     ;
    TTreeSortFiltrModel *pTreeProxyModel;

    // считывание данных из БД в древовидную модель (начиная с корневого элемента)
    bool TreeReadAllObjects   (TDataBaseTreeNode *pParent);
    bool TreeReadAllSkvazhina (TDataBaseTreeNode *pParent);
    bool TreeReadAllProba     (TDataBaseTreeNode *pParent);
    bool TreeReadAllObrazec   (TDataBaseTreeNode *pParent);
};

#endif // TDATAMANAGER_H
