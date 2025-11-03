#ifndef DBTREEMODEL_H
#define DBTREEMODEL_H

#include <QSortFilterProxyModel>

#include "datatablestruct.h"
#include "database.h"

#define COLUMN_COUNT 3 /* число столбцов в модели 3 - структура, атрибуты, данные */
#define COLUMN_NAME_1  "ID"
#define COLUMN_NAME_2  "Объект"
#define COLUMN_NAME_3  "Описание"

/*==================================================================*/
/*    типы для представления данных в виде древовидной структуры    */
/*==================================================================*/


/*------------------------------------------------------------------*/
/*            перечисление возможных типов узлов дерева             */
/*------------------------------------------------------------------*/
typedef enum TDataBaseTreeNodeType
{
    trndtypeROOT      = 0,
    trndtypeOBJECT    = 1,
    trndtypeSKVAZHINA = 2,
    trndtypePROBA     = 3,
    trndtypeOBRAZEC   = 4,
    trndtypeEXPERIMENT_META_DATA = 5,

    trndtypeStub = 0
}
TDataBaseTreeNodeType;

/*------------------------------------------------------------------*/
/*       структура, представляющая один узел дерева данных          */
/*------------------------------------------------------------------*/
class TDataBaseTreeNode
{
  public:

//  TDataBaseTreeNode ();
    TDataBaseTreeNode (int argID, TDataBaseTreeNodeType argType);
   ~TDataBaseTreeNode ();

    // чтение и запись информации, относящейся непосредственно к данному узлу
//  void  SetData (void *pData);
//  void *GetData (           ) {return pData;}
    void     SetData (QVariant Data);
    QVariant GetData (             ) {return Data;}

    TDataBaseTreeNodeType GetType () {return Type;}

//  QString GetData      () {return Data     ;}

    QVariant GetValByCol (int ColIdx);
    QVariant GetPicByCol (int ColIdx);

    // чтение и запись информации о взаимосвязи с другими узлами в структуре
    TDataBaseTreeNode * GetParentNode (       ) {return pParentNode        ;}
    TDataBaseTreeNode * GetChildNode  (int col) {return pChildNodes.value (col, 0);}
    int                 GetChildNodesCount   () {return pChildNodes.count();}
    int                 GetIdxOfChild (TDataBaseTreeNode *node) {return pChildNodes.indexOf (node);}
    void                AddChild      (TDataBaseTreeNode *node) {pChildNodes.append (node); node->pParentNode = this;}

    int columnCount ();
/*  int ColumnCount (); */
    int GetID () {return ID;}

  private:

    // информация, относящаяся непосредственно к данному узлу
    int ID;
    TDataBaseTreeNodeType Type;
//  void *pData;
    QVariant Data;

  public:
    // информация о взаимосвязи с другими узлами в структуре
    TDataBaseTreeNode          *pParentNode;
    QList <TDataBaseTreeNode *> pChildNodes;
};
/*------------------------------------------------------------------*/
/* перечисление возможных ролей для получения данных из древовидной */
/*                               модели                             */
/*------------------------------------------------------------------*/
typedef enum TDataBaseTreeRoleType
{
    trrltypeID      = Qt::UserRole + 1,
    trrltypeTYPE    = Qt::UserRole + 2,
    trrltypePDATA   = Qt::UserRole + 3,

    trrltypeNEW_CHILD_PROBA = Qt::UserRole + 11,
/*
    trrltypeINDEX_BY_ID_OBJECT    = Qt::UserRole + 21,
    trrltypeINDEX_BY_ID_SKVAZHINA = Qt::UserRole + 22,
    trrltypeINDEX_BY_ID_PROBA     = Qt::UserRole + 23,
    trrltypeINDEX_BY_ID_OBRAZEC   = Qt::UserRole + 24,
*/
    trrltypeStub = Qt::UserRole
}
TDataBaseTreeRoleType;
/*------------------------------------------------------------------*/


/*==================================================================*/
/*        собственно древовидная модель представления данных        */
/*==================================================================*/


/*------------------------------------------------------------------*/
/*          структура модели, представляющая дерево данных          */
/*------------------------------------------------------------------*/
class TDataBaseTreeModel : public QAbstractItemModel
{
    Q_OBJECT

  public:

    TDataBaseTreeModel (QObject *parent = 0);
   ~TDataBaseTreeModel ();

    /// @brief SetDataBase - задание указателя на используемую моделью
    ///                      базу данных (должна быть уже создана)
    /// @param argPDB - указатель на базу данных
    void SetDataBase (TDataBase *argPDB);

    void SetRootNode (TDataBaseTreeNode *node);

    virtual QModelIndex index (int row, int column,
                       const QModelIndex &parent = QModelIndex()) const;
    virtual QModelIndex parent (const QModelIndex &index) const;

    virtual int rowCount    (const QModelIndex &parent = QModelIndex()) const;
    virtual int columnCount (const QModelIndex &parent = QModelIndex()) const;

    virtual QVariant      data       (const QModelIndex &index, int role) const;
    virtual QVariant      headerData (int section, Qt::Orientation orientation,
                                      int role = Qt::DisplayRole) const;
    virtual Qt::ItemFlags flags      (const QModelIndex &index) const;
    virtual bool          setData    (const QModelIndex &index, const QVariant &value, int role = Qt::EditRole);
    virtual bool          insertRows (int position, int rows, const QModelIndex &index = QModelIndex());
    virtual bool          removeRows (int position, int rows, const QModelIndex &index = QModelIndex());

    void EmitDataChanged () {emit dataChanged (QModelIndex(), QModelIndex());}

    int         GetRootRowCount ();
    QModelIndex GetRootIndex    ();

    void SetInTreeFlag_Obrazec            (bool Flag) {ShowInTree_Obrazec            = Flag;}
    void SetInTreeFlag_ExperimentMetaData (bool Flag) {ShowInTree_ExperimentMetaData = Flag;}

    QModelIndex ModelIndexByID_Proba (int ID);

  signals:

    void dataChanged (QModelIndex, QModelIndex);
//  void rowsRemoved (QModelIndex, int, int   );

    void SignalDataChangedObject    ();
    void SignalDataChangedSkvazhini ();
    void SignalDataChangedProba     ();
    void SignalDataChangedObrazec   ();
    void SignalDataChangedExperimentMetaData ();


  private:

    TDataBaseTreeNode * pRootNode;

//  void setupModelData (const QStringList &lines, TreeItem *parent);
    TDataBaseTreeNode *nodeFromIndex (const QModelIndex &index) const;

    // элемент для доступа к базе данных DataBase
    TDataBase *pDB;

    // признак того, спрашивать ли пользователя перед удалением
    // подчинённых узлов при удалении выбранного элемента
    bool AskBeforeDeleteChilds;
    bool DeleteChilds (QModelIndex Current);

    // типы создаваемых дочерних элементов (для случая, когда
    // у Родительского элемента могут быть дочерние элементы
    // разного типа
    TDataBaseTreeNodeType NextAddChildTypeForProba;

    bool ShowInTree_Obrazec           ;
    bool ShowInTree_ExperimentMetaData;
};
/*------------------------------------------------------------------*/





/*==================================================================*/
/*    Proxy-модель фильтрации/сортировки для модели древовидной     */
/*                            структуры                             */
/*==================================================================*/


/*------------------------------------------------------------------*/
/**
 * @class TTreeSortFiltrModel
 * @brief proxy-модель для сортировки и фильтрации древовидной
 * модели данных.
 * в отличии от стандартной proxy модели QSortFilterProxyModel,
 * позволяет фильтровать таблицу по элементам главной ветки
 * дерева данных (то есть, только по объектам - не по скважинам и
 * не по пробам). Предполагается добавление возможности фильтрации
 * по различным полям структуры данных объектов.
 *
 * @detailed
 * Сортировка и фильтрация - производятся только по элементам
 * главной ветки дерева данных (по объектам)
 * по скважине. Фильтрация может быть использована в трёх вариантах:
 * 0 - отсутствие фильтрации, 1 - жёсткое равенство идентификатора
 * (объекта), 2 - наличие вхождения
 * подстроки в имя (объекта).
 */
class TTreeSortFiltrModel : public QSortFilterProxyModel
{
    Q_OBJECT

public:

    /// перечисление типов использования фильтров
    enum
    {
        fltrtypeNONE       = 0,
        fltrtypeID_EQ      = 1,
        fltrtypeNAME_EXP   = 2,

        fltrtypeStub = -1
    }
    TFilterType;

    /// конструктор
    TTreeSortFiltrModel (QObject *parent = 0);

    /// @name методы для работы с фильтрацией по объектам в древовидной модели данных
    /// @{

    /// метод SetObjectFilter устанавливает фильтрацию по объекту
    /// @param Type типа int (TTreeSortFiltrModel::TFilterType) определяет способ использования фильтра
    /// <br> TTreeSortFiltrModel::fltrtypeNONE      (0) - отсутствие фильтрации
    /// <br> TTreeSortFiltrModel::fltrtypeID_EQ     (1) - жёсткое равенство ИДЕНТИФИКАТОРА
    ///      объекта в текстовом представлении значению, переданному через параметр Text
    /// <br> TTreeSortFiltrModel::fltrtypeNAME_EXP  (2) - наличие вхождения
    ///      подстроки, переданной через параметр Text, в поле ИМЯ объекта
    /// @param Text типа QString - текст, используемый для фильтрации по объекту.
    ///        В зависимости от типа фильтра (см. параметр Type), текст фильтра используется
    ///        либо как идентификатор объекта, либо как часть имени
    void SetObjectFilter (int Type, QString Text) {ObjectFilterType = Type; ObjectFilterText = Text;}

    /// метод GetObjectFilterType считывает код типа фильтрации по объекту
    /// @return значение типа int (TTreeSortFiltrModel::TFilterType), определяющее способ использования фильтра по объекту
    /// <br> TTreeSortFiltrModel::fltrtypeNONE      (0) - отсутствие фильтрации
    /// <br> TTreeSortFiltrModel::fltrtypeID_EQ     (1) - жёсткое равенство ИДЕНТИФИКАТОРА
    ///      объекта в текстовом представлении значению, переданному через параметр Text
    /// <br> TTreeSortFiltrModel::fltrtypeNAME_EXP  (2) - наличие вхождения
    ///      подстроки, переданной через параметр Text, в поле ИМЯ объекта
    int GetObjectFilterType () const {return ObjectFilterType;}

    /// метод GetObjectFilterText считывает текст, используемый для фильтрации по объекту
    /// @return значение типа QString. В зависимости от типа фильтра (см. GetObjectFilterType),
    ///         текст фильтра используется либо как идентификатор объекта, либо как часть имени
    QString GetObjectFilterText () const {return ObjectFilterText;}

    /// @}

protected:
    bool filterAcceptsRow (int sourceRow, const QModelIndex &sourceParent   ) const; ///< метод фильтрации, заменяющий стандартный
    bool lessThan         (const QModelIndex &left, const QModelIndex &right) const; ///< метод сортировки, заменяющий стандартный

private:
    int     ObjectFilterType;
    QString ObjectFilterText;
};

/*------------------------------------------------------------------*/

#endif // DBTREEMODEL_H
