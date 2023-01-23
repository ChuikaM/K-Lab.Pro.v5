#include <QIcon>

#include <QMessageBox>
#include "datatreemodel.h"

/*==================================================================*/
/*   методы для представления данных в виде древовидной структуры   */
/*==================================================================*/



/*------------------------------------------------------------------*/
/*       структура, представляющая один узел дерева данных          */
/*------------------------------------------------------------------*/

/* ----- constructor ----- */

TDataBaseTreeNode :: TDataBaseTreeNode (int argID, TDataBaseTreeNodeType argType)
{
    ID   = argID  ;
    Type = argType;

    pParentNode = (TDataBaseTreeNode *) NULL;

    pChildNodes.clear ();

//  Data  = QVariant ();
    Data = QString ("");
}

/* ----- destructor ----- */

TDataBaseTreeNode :: ~TDataBaseTreeNode ()
{
    // удаление всех подчинённых узлов
    for (int i=0; i<pChildNodes.size(); i++)
    {
        if (pChildNodes.at (i) != NULL) delete pChildNodes.at (i);
    }
    pChildNodes.clear ();

    // очистка данных самого узла
    Data = QVariant ();
}

/* ----- GetValByCol ----- */

QVariant TDataBaseTreeNode :: GetValByCol (int ColIdx)
{
    QVariant var;

    if (Type == trndtypeROOT)
    {
/*
        if      (ColIdx == 0) return QVariant ();
        else if (ColIdx == 1) return this->ID;
        else if (ColIdx == 2) return this->Type;
        else if (ColIdx == 3) {return Data;}
        else                  return QVariant (); // пустой результат для других столбцов
*/
        if      (ColIdx == 0) return this->ID;
        else if (ColIdx == 1) return QVariant ();
        else if (ColIdx == 2) return this->Type;
        else if (ColIdx == 3) {return Data;}
        else                  return QVariant (); // пустой результат для других столбцов
    }
    else if (Type == trndtypeOBJECT)
    {
        TDBTableRecordObject rec = Data.value <TDBTableRecordObject> ();

        if      (ColIdx == 0) return QString::number (rec.ID) + ": " + rec.NAME + "  \t" + rec.DESCRIPTION;
        else if (ColIdx == 1) return this->ID;
        else if (ColIdx == 2) return this->Type;
        else if (ColIdx == 3) {return Data;}
        else                  return QVariant (); // пустой результат для других столбцов
/*
        if      (ColIdx == 0) return this->ID;
        else if (ColIdx == 1) return rec.NAME + "    " + rec.DESCRIPTION;
        else if (ColIdx == 2) return this->Type;
        else if (ColIdx == 3) {return Data;}
        else                  return QVariant (); // пустой результат для других столбцов

        if      (ColIdx == 0) return QString::number (rec.ID) + ": " + rec.NAME;
        else if (ColIdx == 1) return rec.DESCRIPTION;
        else if (ColIdx == 2) return this->Type;
        else if (ColIdx == 3) {return Data;}
        else                  return QVariant (); // пустой результат для других столбцов
*/
    }
    else if (Type == trndtypeSKVAZHINA)
    {
        TDBTableRecordSkvazhina rec = Data.value <TDBTableRecordSkvazhina> ();

        if      (ColIdx == 0) return QString::number (rec.ID) + ": " + rec.NAME + "  \t" + rec.DESCRIPTION;
        else if (ColIdx == 1) return this->ID;
        else if (ColIdx == 2) return this->Type;
        else if (ColIdx == 3) {return Data;}
        else                  return QVariant (); // пустой результат для других столбцов
/*
        if      (ColIdx == 0) return this->ID;
        else if (ColIdx == 1) return rec.NAME + "    " + rec.DESCRIPTION;
        else if (ColIdx == 2) return this->Type;
        else if (ColIdx == 3) {return Data;}
        else                  return QVariant (); // пустой результат для других столбцов

        if      (ColIdx == 0) return QString::number (rec.ID) + ": " + rec.NAME;
        else if (ColIdx == 1) return rec.DESCRIPTION;
        else if (ColIdx == 2) return this->Type;
        else if (ColIdx == 3) {return Data;}
        else                  return QVariant (); // пустой результат для других столбцов
*/
    }
    else if (Type == trndtypePROBA)
    {
        TDBTableRecordProba rec = Data.value <TDBTableRecordProba> ();

        if      (ColIdx == 0) return QString::number (rec.ID) + ": " + rec.PROBA_NAME + " (" + QString::number(rec.DEEP) + " м)  \t" + rec.GRUNT_NAME;
        else if (ColIdx == 1) return this->ID;
        else if (ColIdx == 2) return this->Type;
        else if (ColIdx == 3) {return Data;}
        else                  return QVariant (); // пустой результат для других столбцов
/*
        if      (ColIdx == 0) return this->ID;
        else if (ColIdx == 1) return rec.PROBA_NAME + " (" + QString::number(rec.DEEP) + " м)    " + rec.GRUNT_NAME;
        else if (ColIdx == 2) return this->Type;
        else if (ColIdx == 3) {return Data;}
        else                  return QVariant (); // пустой результат для других столбцов

        if      (ColIdx == 0) return QString::number (rec.ID) + ": " + rec.PROBA_NAME;
        else if (ColIdx == 1) return rec.PROBA_NAME + " (" + QString::number(rec.DEEP) + " м)    " + rec.GRUNT_NAME;
        else if (ColIdx == 2) return this->Type;
        else if (ColIdx == 3) {return Data;}
        else                  return QVariant (); // пустой результат для других столбцов
*/
    }
    else if (Type == trndtypeOBRAZEC)
    {
        TDBTableRecordObrazec rec = Data.value <TDBTableRecordObrazec> ();

        if      (ColIdx == 0) return QString::number (rec.ID) + ": " + "Образец №" + QString::number(rec.OBRAZEC_NO) + "  \t" + rec.DESCRIPTION;
        else if (ColIdx == 1) return this->ID;
        else if (ColIdx == 2) return this->Type;
        else if (ColIdx == 3) {return Data;}
        else                  return QVariant (); // пустой результат для других столбцов
/*
        if      (ColIdx == 0) return this->ID;
        else if (ColIdx == 1) return "Образец №" + QString::number(rec.OBRAZEC_NO) + "    " + rec.DESCRIPTION;
        else if (ColIdx == 2) return this->Type;
        else if (ColIdx == 3) {return Data;}
        else                  return QVariant (); // пустой результат для других столбцов

        if      (ColIdx == 0) return QString::number (rec.ID) + ": " + "Образец №" + QString::number(rec.OBRAZEC_NO);
        else if (ColIdx == 1) return rec.DESCRIPTION;
        else if (ColIdx == 2) return this->Type;
        else if (ColIdx == 3) {return Data;}
        else                  return QVariant (); // пустой результат для других столбцов
*/
    }
#ifdef __DELETED_FRAGMENT__
    else if (Type == trndtypeEXPERIMENT_META_DATA)
    {
        TDBTableRecordExperimentMetaData rec = Data.value <TDBTableRecordExperimentMetaData> ();

        if      (ColIdx == 0) return QString::number (rec.ID) + ": " + rec.NAME + "  \t" + rec.DESCRIPTION;
        else if (ColIdx == 1) return this->ID;
        else if (ColIdx == 2) return this->Type;
        else if (ColIdx == 3) {return Data;}
        else                  return QVariant (); // пустой результат для других столбцов
/*
        if      (ColIdx == 0) return this->ID;
        else if (ColIdx == 1) return rec.NAME + "    " + rec.DESCRIPTION;
        else if (ColIdx == 2) return this->Type;
        else if (ColIdx == 3) {return Data;}
        else                  return QVariant (); // пустой результат для других столбцов

        if      (ColIdx == 0) return QString::number (rec.ID) + ": " + rec.NAME;
        else if (ColIdx == 1) return rec.DESCRIPTION;
        else if (ColIdx == 2) return this->Type;
        else if (ColIdx == 3) {return Data;}
        else                  return QVariant (); // пустой результат для других столбцов
*/
    }
#endif /*__DELETED_FRAGMENT__*/
    else
    {
        if      (ColIdx == 0) return QVariant ();
        else if (ColIdx == 1) return this->ID;
        else if (ColIdx == 2) return this->Type;
        else if (ColIdx == 3) {return Data;}
        else                  return QVariant (); // пустой результат для других столбцов
/*
        if      (ColIdx == 0) return this->ID;
        else if (ColIdx == 1) return QVariant ();
        else if (ColIdx == 2) return this->Type;
        else if (ColIdx == 3) {return Data;}
        else                  return QVariant (); // пустой результат для других столбцов
*/
    }
}

/* ----- GetPicByCol ----- */

QVariant TDataBaseTreeNode :: GetPicByCol (int ColIdx)
{
    if (Type == trndtypeROOT)
    {
        return QVariant (); // пустой результат для корневого столбца
    }
    else if (Type == trndtypeOBJECT)
    {
        QIcon pic_object (":/PICS/objects_m.png");
        if      (ColIdx == 0) return pic_object;
        else                  return QVariant ();
    }
    else if (Type == trndtypeSKVAZHINA)
    {
        QIcon pic_skvazhina (":/PICS/skvazhina_m.png");
        if      (ColIdx == 0) return pic_skvazhina;
        else                  return QVariant ();
    }
    else if (Type == trndtypePROBA)
    {
        QIcon pic_proba (":/PICS/proba_m.png");
        if      (ColIdx == 0) return pic_proba;
        else                  return QVariant ();
    }
    else if (Type == trndtypeOBRAZEC)
    {
        QIcon pic_obrazec (":/PICS/Close.png");
        if      (ColIdx == 0) return pic_obrazec;
        else                  return QVariant ();
    }
    else if (Type == trndtypeEXPERIMENT_META_DATA)
    {
        QIcon pic_obrazec (":/PICS/experiment_data.png");
        if      (ColIdx == 0) return pic_obrazec;
        else                  return QVariant ();
    }
    else
    {
        return QVariant (); // пустой результат для других столбцов
    }
}

void TDataBaseTreeNode :: SetData (QVariant argData)
{
    if (Type == trndtypeSKVAZHINA)
    {
        // считывание данных Родительского элемента и сохранение их в элементе - потомке
        TDBTableRecordObject    parent_data = this->pParentNode->Data.value <TDBTableRecordObject   > ();
        TDBTableRecordSkvazhina curr_data   = argData.value                 <TDBTableRecordSkvazhina> ();
        curr_data.OBJECT_DATA = parent_data;
        this->Data.setValue (curr_data);
    }
    else if (Type == trndtypePROBA)
    {
        // считывание данных Родительского элемента и сохранение их в элементе - потомке
        TDBTableRecordSkvazhina parent_data = this->pParentNode->Data.value <TDBTableRecordSkvazhina> ();
        TDBTableRecordProba     curr_data   = argData.value                 <TDBTableRecordProba    > ();
        curr_data.SKVAZHINA_DATA = parent_data;
        this->Data.setValue (curr_data);
    }
    else if (Type == trndtypeOBRAZEC)
    {
        // считывание данных Родительского элемента и сохранение их в элементе - потомке
        TDBTableRecordProba     parent_data = this->pParentNode->Data.value <TDBTableRecordProba    > ();
        TDBTableRecordObrazec   curr_data   = argData.value                 <TDBTableRecordObrazec  > ();
        curr_data.PROBA_DATA = parent_data;
        this->Data.setValue (curr_data);
    }
#ifdef __DELETED_FRAGMENT__
    else if (Type == trndtypeEXPERIMENT_META_DATA)
    {
        // считывание данных Родительского элемента и сохранение их в элементе - потомке
        TDBTableRecordProba              parent_data = this->pParentNode->Data.value <TDBTableRecordProba             > ();
        TDBTableRecordExperimentMetaData curr_data   = argData.value                 <TDBTableRecordExperimentMetaData> ();
        curr_data.PROBA_DATA = parent_data;
        this->Data.setValue (curr_data);
    }
#endif /*__DELETED_FRAGMENT__*/
    else
    {
        this->Data.setValue (argData);
    }
}

/* ----- columnCount ----- */

int TDataBaseTreeNode :: columnCount ()
/*int TDataBaseTreeNode :: ColumnCount ()*/
{
    /*
     * 0 - текст, отображаемый в view
     * 1 - ID
     * 2 - TYPE
     * 3 - pData в виде QVariant
     */
    return 4;
}
/*------------------------------------------------------------------*/




/*==================================================================*/
/*        собственно древовидная модель представления данных        */
/*==================================================================*/


/*------------------------------------------------------------------*/
/*                           constructor                            */
/*------------------------------------------------------------------*/
TDataBaseTreeModel :: TDataBaseTreeModel (QObject *parent) : QAbstractItemModel (parent)
{
    this->pRootNode = 0;
    this->pDB       = 0;
    this->AskBeforeDeleteChilds = true;

    this->NextAddChildTypeForProba = trndtypeStub; // по умолчанию

    // !!!ATT!!! в настоящий момент показ образцов и данных экспериментов
    //           древовидном представлении может быть включен или отключен
    //           По умолчанию, показ этих элементов убран
    ShowInTree_Obrazec            = false;
    ShowInTree_ExperimentMetaData = false;
/*
    ShowInTree_Obrazec            = true ;
    ShowInTree_ExperimentMetaData = true ;
*/
}
/*------------------------------------------------------------------*/
/*                           destructor                             */
/*------------------------------------------------------------------*/
TDataBaseTreeModel :: ~TDataBaseTreeModel ()
{
    this->AskBeforeDeleteChilds = false;
//  if (pRootNode != 0) {delete pRootNode; pRootNode = 0;}
//  if (pDB       != 0) delete pDB      ;
    pDB = 0;
}
/*------------------------------------------------------------------*/
/* @brief SetDataBase - задание указателя на используемую моделью   */
/*                      базу данных                                 */
/* @param argPDB - указатель на базу данных (должна быть уже        */
/*                      создана)                                    */
/*------------------------------------------------------------------*/
void TDataBaseTreeModel :: SetDataBase (TDataBase *argPDB) {pDB = argPDB;}

/*------------------------------------------------------------------*/
/*                           setRootNode                            */
/*------------------------------------------------------------------*/
void TDataBaseTreeModel :: SetRootNode (TDataBaseTreeNode *node)
{
    beginResetModel ();
//  if (pRootNode != 0) delete pRootNode;
    pRootNode = node;
    endResetModel   ();
}
/*------------------------------------------------------------------*/
/*                               index                              */
/*------------------------------------------------------------------*/
QModelIndex TDataBaseTreeModel :: index (int row, int column, const QModelIndex &parent)
                                   const
{
    if (parent.isValid() && parent.column() != 0)
        return QModelIndex();

    if ((!pRootNode) || (row < 0) || (column < 0))
        return QModelIndex();

    if (parent == QModelIndex())
    {
        // если индекс Родительского элемента QModelIndex(), то
        // значит это дочерний элемент для корневого (то есть,
        // это запись типа "объект").
        TDataBaseTreeNode *childItem = pRootNode->GetChildNode (row);
        if (childItem)
            return createIndex (row, column, childItem);
        else
            return QModelIndex();
    }

    if (!hasIndex(row, column, parent))
        return QModelIndex();

    TDataBaseTreeNode *parentItem = nodeFromIndex (parent);
/*  TreeNode *parentItem;
    if (!parent.isValid())
        parentItem = pRootNode;
    else
        parentItem = static_cast <TreeNode*> (parent.internalPointer());
*/
    TDataBaseTreeNode *childItem = parentItem->GetChildNode (row);
//  TreeNode *childNode = parentNode->children.value(row);
    if (childItem)
        return createIndex (row, column, childItem);
    else
        return QModelIndex();
}
/*------------------------------------------------------------------*/
/*                             parent                               */
/*------------------------------------------------------------------*/
QModelIndex TDataBaseTreeModel :: parent (const QModelIndex &child) const
{
/*
    if (!index.isValid())
        return QModelIndex();

    TreeNode *childItem = static_cast <TreeNode*> (index.internalPointer());
//  TreeNode *parentItem = childItem->parent ();
    TreeNode *parentItem = childItem->GetParentNode ();

    if (parentItem == pRootItem)
        return QModelIndex();

    return createIndex (parentItem->row(), 0, parentItem);
*/
    TDataBaseTreeNode *node = nodeFromIndex (child);
    if (!node)
        return QModelIndex();
    TDataBaseTreeNode *parentNode = node->GetParentNode ();
    if (!parentNode)
        return QModelIndex();
    if (parentNode == pRootNode) return QModelIndex(); // createIndex (0, 0, (TDataBaseTreeNode *) NULL);

    TDataBaseTreeNode *grandparentNode = parentNode->GetParentNode ();
    if (!grandparentNode)
        return QModelIndex();

//  int row = grandparentNode->children.indexOf(parentNode);
    int row = grandparentNode->GetIdxOfChild (parentNode);
    return createIndex (row, 0, parentNode);
}
/*------------------------------------------------------------------*/
/*                            rowCount                              */
/*------------------------------------------------------------------*/
int TDataBaseTreeModel :: rowCount (const QModelIndex &parent) const
{

    if (parent.column() > 0)
        return 0;

    TDataBaseTreeNode *parentItem = nodeFromIndex (parent);
/*  TreeNode *parentItem;
    if (!parent.isValid())
        parentItem = pRootNode;
    else
        parentItem = static_cast <TreeNode*> (parent.internalPointer());
*/
    if (!parentItem)
        return 0;
//  return parentItem->childCount();
//  return parentItem->node().childNodes().count(); // dommodel
    return parentItem->GetChildNodesCount ();
}
/*------------------------------------------------------------------*/
/*                            columnCount                           */
/*------------------------------------------------------------------*/
int TDataBaseTreeModel :: columnCount (const QModelIndex &parent) const
{
/*  return COLUMN_COUNT; */

    if (parent.isValid ())
        return static_cast <TDataBaseTreeNode*> (parent.internalPointer())->columnCount ();
    else
        return pRootNode->columnCount ();
}
/*------------------------------------------------------------------*/
/*                               data                               */
/*------------------------------------------------------------------*/
QVariant TDataBaseTreeModel :: data (const QModelIndex &index, int role) const
{
//  if (role == trrltypeINDEX_BY_ID_PROBA) return ModelIndexByID_Proba (index.row());

    if (!index.isValid())
        return QVariant();

    TDataBaseTreeNode *item = nodeFromIndex (index);
//  TreeNode *item = static_cast <TreeNode*> (index.internalPointer());
    if (!item)
        return QVariant();


    if ((role == Qt::DisplayRole) || (role == Qt::EditRole))
    {
        if (index.column () > 1) return QVariant ();
        return item->GetValByCol (index.column ());
    }

    if (role == Qt::DecorationRole)
    {
        if (index.column () >= 1) return QVariant ();
        return item->GetPicByCol (index.column ());
    }

    if (role == trrltypeID) // получение значения ID происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    {
        QVariant v = item->GetID ();
        return v;
    }

    if (role == trrltypeTYPE) // получение типа элемента происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    {
        QVariant v = (int) item->GetType ();
        return v;
    }

    if (role == trrltypePDATA) // получение данных элемента происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    {
        QVariant v = item->GetValByCol (3); // column #3 in treeitem returns a pointer to Data
        return v;
    }

    if (role != Qt::DisplayRole)
        return QVariant();

//  return item->data(index.column());
    return item->GetValByCol (index.column ());
}
/*------------------------------------------------------------------*/
/*                              flags                               */
/*------------------------------------------------------------------*/
Qt::ItemFlags TDataBaseTreeModel :: flags (const QModelIndex &index) const
{/*
    if (!index.isValid())
        return 0;

    return QAbstractItemModel::flags (index);
*/
/* вариант для редактируемой модели
 */
    if (!index.isValid())
        return Qt::ItemIsEnabled;

    return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
}
/*------------------------------------------------------------------*/
/*                            setData                               */
/*------------------------------------------------------------------*/
bool TDataBaseTreeModel :: setData (const QModelIndex &index, const QVariant &value, int role)
{   /*
VAR: */

    bool result;
    bool db_result;

    TDBTableRecordObject    data_object   ;
    TDBTableRecordSkvazhina data_skvazhina;
    TDBTableRecordProba     data_proba    ;
    TDBTableRecordObrazec   data_obrazec  ;
#ifdef __DELETED_FRAGMENT__
    TDBTableRecordExperimentMetaData data_experiment_meta_data;
#endif /*__DELETED_FRAGMENT__*/
    TDataBaseTreeNodeType    node_type       ;

    QModelIndex        child_index;
    QVariant           child_data ;
    int                child_count;
    int                i;
//BEGIN:
    /* так как данный метод работает с базою данных (используемой как хранилище), */
    /* в начале производим проверку, что доступ к базе данных имеется             */
    if (pDB == (TDataBase *) 0) {result = false; goto END;}
    if (!pDB->IsConnected ()  ) {result = false; goto END;}

    result = false;

    /* ----- Блок особого способа применения метода setData ----- */

    /// для тех узлов, у которых дочерние узлы могут быть различного типа,
    /// при их создании необходимо каким-то образом указывать, какой дочерний
    /// тип будет создаваться. Для этого используется метод setData со
    /// специальными ролями trrltypeNEW_CHILD_XXX.
    /// После применения setData с такой ролью следующий вызов insertRows
    /// дочерний элемент соответствующего типа. Дальнейшие вызовы insertRows
    /// будут создавать элементы с типами по умолчанию до следующего
    /// применения setData с ролью trrltypeNEW_CHILD_XXX.
    if (role == trrltypeNEW_CHILD_PROBA)
    {
        NextAddChildTypeForProba = (TDataBaseTreeNodeType) value.toInt ();
        result = true ;
        goto END;
    }

    /* ----- Блок стандартного использования метода setData ----- */

    if (index.isValid() && role == Qt::EditRole)
    {
//      stringList.replace(index.row(), value.toString());

        /* находим редактируемый элемент, на который ссылается индекс */
        TDataBaseTreeNode *node = nodeFromIndex (index);
        node_type = node->GetType ();


//      beginResetModel ();

        /* записываем в этот элемент новые данные с учётом того, что */
        /* это за тип: объект, скважина, проба или образец           */
        /* сначала производится попытка записи в базу данных, потом, */
        /* если она удалась, производится запись в модель            */
        switch (node_type)
        {
          case trndtypeOBJECT:
            // запись структуры объекта в базу данных
            data_object = value.value <TDBTableRecordObject> ();
            db_result = pDB->UpdRecObject (&data_object);
            if (!db_result) goto END;
            // запись данных в узел модели
            node->SetData (value);
            emit SignalDataChangedObject    ();
            break;
          case trndtypeSKVAZHINA:
            // запись структуры объекта в базу данных
            data_skvazhina = value.value <TDBTableRecordSkvazhina> ();
            db_result = pDB->UpdRecSkvazhina (&data_skvazhina);
            if (!db_result) goto END;
            // запись данных в узел модели
/*
            // считывание данных Родительского элемента и сохранение их в элементе - потомке
            QVariant v_parent_data = data (index.parent(), trrltypePDATA);
            TDBTableRecordObject *parent_data = &(p_data_skvazhina->OBJECT_DATA);
            *parent_data = *(v_parent_data.value<TDBTableRecordObject *>());
*/
            node->SetData (value);
            emit SignalDataChangedSkvazhini ();
            break;
          case trndtypePROBA:
            // запись структуры пробы в базу данных
            data_proba = value.value <TDBTableRecordProba> ();
            db_result = pDB->UpdRecProba (&data_proba);
            if (!db_result) goto END;
            // запись данных в узел модели
/*
            p_data_proba = value.value <TDBTableRecordProba *> ();

            // считывание данных Родительского элемента и сохранение их в элементе - потомке
            QVariant v_parent_data = data (index.parent(), trrltypePDATA);
            TDBTableRecordSkvazhina *parent_data = &(p_data_proba->SKVAZHINA_DATA);
            *parent_data = *(v_parent_data.value<TDBTableRecordSkvazhina *>());

            node->SetData ((void *) p_data_proba);
*/
            node->SetData (value);
            emit SignalDataChangedProba     ();
            break;
          case trndtypeOBRAZEC:
            // запись структуры образца в базу данных
            data_obrazec = value.value <TDBTableRecordObrazec> ();
            db_result = pDB->UpdRecObrazec (&data_obrazec);
            if (!db_result) goto END;
            // запись данных в узел модели
/*
            p_data_obrazec = value.value <TDBTableRecordObrazec *> ();

            // считывание данных Родительского элемента и сохранение их в элементе - потомке
            QVariant v_parent_data = data (index.parent(), trrltypePDATA);
            TDBTableRecordProba *parent_data = &(p_data_obrazec->PROBA_DATA);
            *parent_data = *(v_parent_data.value<TDBTableRecordProba *>());

            node->SetData ((void *) p_data_obrazec);
*/
            node->SetData (value);
            emit SignalDataChangedObrazec   ();
            break;
#ifdef __DELETED_FRAGMENT__
          case trndtypeEXPERIMENT_META_DATA:
            // запись структуры образца в базу данных
            data_experiment_meta_data = value.value <TDBTableRecordExperimentMetaData> ();
            db_result = pDB->UpdRecExperimentMetaData (&data_experiment_meta_data);
            if (!db_result) goto END;
            // запись данных в узел модели
            node->SetData (value);
            emit SignalDataChangedExperimentMetaData ();
            break;
#endif /*__DELETED_FRAGMENT__*/
          default:
            break;
        }

//      emit dataChanged (index, index);

        // проход по всем дочерним элементам и обновление данных в них
        // чтобы их данные о Родительском элементе  стали актуальными
        if ((node_type == trndtypeOBJECT) || (node_type == trndtypeSKVAZHINA) || (node_type == trndtypePROBA))
        {
            child_count = node->GetChildNodesCount ();
            for (i=0; i<child_count; i++)
            {
                child_index  = this->index (i, 0, index);
                child_data   = this->data  (child_index, trrltypePDATA);
                setData (child_index, child_data, Qt::EditRole);
            }
        }

//      endResetModel ();

        emit dataChanged (index, index);

//      QModelIndex value_index = this->index (index.row(), 1, index.parent());
//      emit dataChanged (index, value_index);

//      QModelIndex index_changed_from = this->index (0, 0, index.parent());
//      QModelIndex index_changed_to   = this->index (rowCount (index.parent()), columnCount(index.parent()), index.parent());
//      emit dataChanged (index_changed_from, index_changed_to  );

        result = true;
    }

END:

    return result;
}
/*------------------------------------------------------------------*/
/*                           insertRows                             */
/*------------------------------------------------------------------*/
bool TDataBaseTreeModel :: insertRows (int position, int rows, const QModelIndex &parent)
{   /*
VAR: */
    bool result = false;
    bool db_result;

    TDBTableRecordObject    data_object   ;
    TDBTableRecordSkvazhina data_skvazhina;
    TDBTableRecordProba     data_proba    ;
    TDBTableRecordObrazec   data_obrazec  ;
#ifdef __DELETED_FRAGMENT__
    TDBTableRecordExperimentMetaData data_experiment_meta_data;
#endif /*__DELETED_FRAGMENT__*/

    QVariant new_value;
    QVariant parent_value;

    TDataBaseTreeNode *p_tree_node = 0;
    TDataBaseTreeNode *parentItem  = 0;
    TDataBaseTreeNodeType parentType;
    TDataBaseTreeNodeType childType ;

    int new_rec_index;
    int row;
    QModelIndex i0, ik;

    bool emit_data_changed_object   = false;
    bool emit_data_changed_skvahini = false;
    bool emit_data_changed_proba    = false;
    bool emit_data_changed_obrazec  = false;
    bool emit_data_changed_experiment_meta_data = false;
//BEGIN:
    result = false;

    /* так как данный метод работает с базою данных (используемой как хранилище), */
    /* в начале производим проверку, что доступ к базе данных имеется             */
    if (pDB == (TDataBase *) 0) goto END;
    if (!pDB->IsConnected ()  ) goto END;

    // определяем тип вставляемой записи по типу Родительского элемента
    if (! parent.isValid ())
    {
        // если ссылка на родительский узел неверная, то это признак того,
        // что Родительский узел - корневой. Соответственно, добавляться
        // будет элемент типа "объект", то есть, следующий после корневого
        // в иерархии модели (тот, для которого Родительским будет корневой)
        parentType = trndtypeROOT;
    }
    else
    {
        // в остальных случаях вставляется элемент такого типа, который
        // является дочерним для заданного Родительского элемента
        parentItem = nodeFromIndex (parent);
        parentType = parentItem->GetType ();
    }

    switch (parentType)
    {
      case trndtypeROOT     : childType = trndtypeOBJECT   ; break;
      case trndtypeOBJECT   : childType = trndtypeSKVAZHINA; break;
      case trndtypeSKVAZHINA: childType = trndtypePROBA    ; break;
//    case trndtypePROBA    : childType = trndtypeOBRAZEC  ; break;
//    case trndtypePROBA    : childType = trndtypeEXPERIMENT_META_DATA; break;
      case trndtypePROBA    :
                              if      (NextAddChildTypeForProba == trndtypeEXPERIMENT_META_DATA) childType = trndtypeEXPERIMENT_META_DATA;
                              else if (NextAddChildTypeForProba == trndtypeOBRAZEC             ) childType = trndtypeOBRAZEC             ;
                              else                                                               childType = trndtypeOBRAZEC             ; // по умолчанию
                              NextAddChildTypeForProba = trndtypeStub; // следующий раз уже будет создаваться элемент с типом по умолчанию
                              break;
      default               : childType = trndtypeStub     ; break;
    }
    if (childType == trndtypeStub) goto END;

    // вставка новой записи в модель и в базу данных с учётом
    // типа этой записи
    // сначала производится попытка записи в базу данных, потом,
    // если она удалась, производится запись в модель
    beginInsertRows (parent, position, position + rows - 1);

    if (childType == trndtypeOBJECT)
    {
        for (row = 0; row < rows; row++)
        {
            // получаем из базы данных индекс для новой записи
            new_rec_index = pDB->GetIdxForNewObject ();
            if (new_rec_index <= 0) goto END;

            // формируем новую пустую структуру данных
            data_object.ID = new_rec_index;
            data_object.NAME = "пустая запись";

            // создаём новую запись в базе данных
            db_result = pDB->AddRecObject (&data_object);
            if (!db_result) goto END;

            // создаём новый элемент в древовидной модели и заносим в него инициализирующие данные
            p_tree_node = new TDataBaseTreeNode (data_object.ID, trndtypeOBJECT);
            pRootNode->AddChild (p_tree_node);
            new_value.setValue (data_object);
            p_tree_node->SetData (new_value);
            emit_data_changed_object   = true;
        }
    }

    else if (childType == trndtypeSKVAZHINA)
    {
        for (row = 0; row < rows; row++)
        {

            // получаем из базы данных индекс для новой записи
            new_rec_index = pDB->GetIdxForNewSkvazhina ();
            if (new_rec_index <= 0) goto END;

            // формируем новую пустую структуру данных
            data_skvazhina.ID = new_rec_index;
            data_skvazhina.NAME = "пустая запись";

            // считываем данные Родительского элемента
            parent_value = parentItem->GetData ();
            if (parent_value == QVariant()) goto END;
            data_object = parent_value.value <TDBTableRecordObject> ();
            // сохраняем данные о Родительском элементе в новую запись
            data_skvazhina.OBJECT_DATA = data_object;

            // создаём новую запись в базе данных
            db_result = pDB->AddRecSkvazhina (&data_skvazhina);
            if (!db_result) goto END;

            // создаём новый элемент в древовидной модели и заносим в него инициализирующие данные
            p_tree_node = new TDataBaseTreeNode (data_skvazhina.ID, trndtypeSKVAZHINA);
            parentItem->AddChild (p_tree_node);
            new_value.setValue (data_skvazhina);
            p_tree_node->SetData (new_value);
            emit_data_changed_skvahini = true;
        }

    }

    else if (childType == trndtypePROBA)
    {
        for (row = 0; row < rows; row++)
        {
            // получаем из базы данных индекс для новой записи
            new_rec_index = pDB->GetIdxForNewProba ();
            if (new_rec_index <= 0) goto END;

            // формируем новую пустую структуру данных
            data_proba.ID = new_rec_index;
            data_proba.PROBA_NAME = "пустая запись";

            // считываем данные Родительского элемента
            parent_value = parentItem->GetData ();
            if (parent_value == QVariant()) goto END;
            data_skvazhina = parent_value.value <TDBTableRecordSkvazhina> ();
            // сохраняем данные о Родительском элементе в новую запись
            data_proba.SKVAZHINA_DATA = data_skvazhina;

            // создаём новую запись в базе данных
            db_result = pDB->AddRecProba (&data_proba);
            if (!db_result) goto END;

            // создаём новый элемент в древовидной модели и заносим в него инициализирующие данные
            p_tree_node = new TDataBaseTreeNode (data_proba.ID, trndtypePROBA);
            parentItem->AddChild (p_tree_node);
            new_value.setValue (data_proba);
            p_tree_node->SetData (new_value);
            emit_data_changed_proba    = true;
        }

    }

    else if (childType == trndtypeOBRAZEC)
    {
        for (row = 0; row < rows; row++)
        {
            // получаем из базы данных индекс для новой записи
            new_rec_index = pDB->GetIdxForNewObrazec ();
            if (new_rec_index <= 0) goto END;

            // формируем новую пустую структуру данных
            data_obrazec.ID = new_rec_index;
//          data_obrazec.NAME = "пустая запись";

            // считываем данные Родительского элемента
            parent_value = parentItem->GetData ();
            if (parent_value == QVariant()) goto END;
            data_proba = parent_value.value <TDBTableRecordProba> ();
            // сохраняем данные о Родительском элементе в новую запись
            data_obrazec.PROBA_DATA = data_proba;

            // создаём новую запись в базе данных
            db_result = pDB->AddRecObrazec (&data_obrazec);
            if (!db_result) goto END;

            // создаём новый элемент в древовидной модели и заносим в него инициализирующие данные

            // !!!ATT!!! в настоящий момент показ образцов и данных экспериментов
            //           древовидном представлении может быть включен или отключен

//          if (ShowInTree_Obrazec)
            {
                p_tree_node = new TDataBaseTreeNode (data_obrazec.ID, trndtypeOBRAZEC);
                parentItem->AddChild (p_tree_node);
                new_value.setValue (data_obrazec);
                p_tree_node->SetData (new_value);
            }
            emit_data_changed_obrazec  = true;

        }

    }

#ifdef __DELETED_FRAGMENT__
    else if (childType == trndtypeEXPERIMENT_META_DATA)
    {
        for (row = 0; row < rows; row++)
        {
            // получаем из базы данных индекс для новой записи
            new_rec_index = pDB->GetIdxForNewExperimentMetaData ();
            if (new_rec_index <= 0) goto END;

            // формируем новую пустую структуру данных
            data_experiment_meta_data.ID = new_rec_index;
            data_experiment_meta_data.NAME = "пустая запись";

            // считываем данные Родительского элемента
            parent_value = parentItem->GetData ();
            if (parent_value == QVariant()) goto END;
            data_proba = parent_value.value <TDBTableRecordProba> ();
            // сохраняем данные о Родительском элементе в новую запись
            data_experiment_meta_data.PROBA_DATA = data_proba;

            // создаём новую запись в базе данных
            db_result = pDB->AddRecExperimentMetaData (&data_experiment_meta_data);
            if (!db_result) goto END;

            // создаём новый элемент в древовидной модели и заносим в него инициализирующие данные

            // !!!ATT!!! в настоящий момент показ образцов и данных экспериментов
            //           древовидном представлении может быть включен или отключен

//          if (ShowInTree_ExperimentMetaData)
            {
                p_tree_node = new TDataBaseTreeNode (data_experiment_meta_data.ID, trndtypeEXPERIMENT_META_DATA);
                parentItem->AddChild (p_tree_node);
                new_value.setValue (data_experiment_meta_data);
                p_tree_node->SetData (new_value);
            }
            emit_data_changed_experiment_meta_data = true;
        }

    }
#endif /*__DELETED_FRAGMENT__*/

    endInsertRows ();

    i0 = index (position           , 0, parent);
    ik = index (position + rows - 1, 0, parent);
    emit dataChanged (i0, ik);

    if (emit_data_changed_object  ) emit SignalDataChangedObject    ();
    if (emit_data_changed_skvahini) emit SignalDataChangedSkvazhini ();
    if (emit_data_changed_proba   ) emit SignalDataChangedProba     ();
    if (emit_data_changed_obrazec ) emit SignalDataChangedObrazec   ();
    if (emit_data_changed_experiment_meta_data) emit SignalDataChangedExperimentMetaData ();

    result = true;

END:
    return result;
}
/*------------------------------------------------------------------*/
/*                           removeRows                             */
/*------------------------------------------------------------------*/
bool TDataBaseTreeModel :: removeRows (int position, int rows, const QModelIndex &parent)
{   /*
VAR: */
    bool result = false;
    bool db_result;

    TDBTableRecordObject    data_object   ;
    TDBTableRecordSkvazhina data_skvazhina;
    TDBTableRecordProba     data_proba    ;
    TDBTableRecordObrazec   data_obrazec  ;
#ifdef __DELETED_FRAGMENT__
    TDBTableRecordExperimentMetaData data_experiment_meta_data;
#endif /*__DELETED_FRAGMENT__*/

    TDataBaseTreeNode *p_parent_item  ;
    TDataBaseTreeNode *p_deleted_item ;
    TDataBaseTreeNodeType parent_type ;
    TDataBaseTreeNodeType deleted_type;
    QModelIndex deleted_index;

    int row;
    QModelIndex i0, ik;

    bool child_result;

//BEGIN:

    result = false;

    Q_UNUSED (parent_type)

    /* так как данный метод работает с базою данных (используемой как хранилище), */
    /* в начале производим проверку, что доступ к базе данных имеется             */
    if (pDB == (TDataBase *) 0) goto END;
    if (!pDB->IsConnected ()  ) goto END;

    // определяем тип удаляемой записи по типу Родительского элемента
    if (! parent.isValid ())
    {
        // если ссылка на родительский узел неверная, то это признак того,
        // что Родительский узел - корневой. Соответственно удаляться
        // будет элемент типа "объект", то есть, следующий после корневого
        // в иерархии модели (тот, для которого Родительским будет корневой)
        p_parent_item = pRootNode;
        parent_type = trndtypeROOT;
    }
    else
    {
        // в остальных случаях удаляется элемент такого типа, который
        // является дочерним для заданного Родительского элемента
        p_parent_item = nodeFromIndex (parent);
        parent_type   = p_parent_item->GetType ();
    }
/* !!!ATT!!! - предыдущий вариант определения типа удаляемой записи через
               обращение к Родительскому элементу
    switch (parent_type)
    {
      case trndtypeROOT     : deleted_type = trndtypeOBJECT   ; break;
      case trndtypeOBJECT   : deleted_type = trndtypeSKVAZHINA; break;
      case trndtypeSKVAZHINA: deleted_type = trndtypePROBA    ; break;
      case trndtypePROBA    : deleted_type = trndtypeOBRAZEC  ; break;
      default               : deleted_type = trndtypeStub     ; break;
    }
*/
/*  !!!ATT!!! - текущий вариант определения типа удаляемой записи через
                считывание значения непосредственно из этой записи с
                использованием роли trrltypeTYPE
*/
    deleted_index = this->index (position, 0, parent);
    deleted_type  = (TDataBaseTreeNodeType) this->data  (deleted_index, trrltypeTYPE).toInt ();

    if (deleted_type == trndtypeStub) goto END;

    // удаление записи из модели и из базы данных с учётом
    // типа этой записи
    // сначала производится попытка удаления из базы данных,
    // если она удалась, производится удаление из модели
//  beginRemoveRows (parent, position, position+rows-1);
//  beginRemoveRows (QModelIndex(), position, position+rows-1);

    if (deleted_type == trndtypeOBJECT)
    {
        for (row = 0; row < rows; row++)
        {
            // получаем удаляемый элемент
            p_deleted_item = p_parent_item->pChildNodes.at (position + row);
            deleted_index  = this->index (position, 0, parent);

            // удаление подчинённых узлов
            child_result = DeleteChilds (deleted_index);
            if (!child_result) goto END;

            // считываем данные удаляемого элемента
//          p_deleted_item = pRootNode->pChildNodes.at (position + row);
            data_object = p_deleted_item->GetValByCol(3).value <TDBTableRecordObject> ();

            // используя считанные данные, удаляем его из базы данных
            db_result = pDB->DelRecObject (&data_object);
            if (!db_result) goto END;

//  beginRemoveRows (QModelIndex(), position, position+rows-1);
    beginRemoveRows (parent, position, position+rows-1);
//emit layoutAboutToBeChanged();
            // если удаление из базы данных прошло успешно, то
            // удаляем элемент и из древовидной моделю
//i0 = index (position           , 0, parent);
            delete p_deleted_item;
            pRootNode->pChildNodes.removeAt (position + row);
//this->changePersistentIndex (i0, QModelIndex());
//emit layoutChanged();
    endRemoveRows ();
            emit SignalDataChangedObject    ();
        }
    }

    else if (deleted_type == trndtypeSKVAZHINA)
    {
        for (row = 0; row < rows; row++)
        {
            // получаем удаляемый элемент
            p_deleted_item = p_parent_item->pChildNodes.at (position + row);
            deleted_index  = this->index (position, 0, parent);

            // удаление подчинённых узлов
            child_result = DeleteChilds (deleted_index);
            if (!child_result) goto END;

            // считываем данные удаляемого элемента
//          p_deleted_item = p_parent_item->pChildNodes.at (position + row);
            data_skvazhina = p_deleted_item->GetValByCol(3).value <TDBTableRecordSkvazhina> ();

            // используя считанные данные, удаляем его из базы данных
            db_result = pDB->DelRecSkvazhina (&data_skvazhina);
            if (!db_result) goto END;

    beginRemoveRows (parent, position, position+rows-1);
            // если удаление из базы данных прошло успешно, то
            // удаляем элемент и из древовидной моделю
            delete p_deleted_item;
            p_parent_item->pChildNodes.removeAt (position + row);
    endRemoveRows ();
            emit SignalDataChangedSkvazhini ();
        }
    }

    else if (deleted_type == trndtypePROBA)
    {
        for (row = 0; row < rows; row++)
        {
            // получаем удаляемый элемент
            p_deleted_item = p_parent_item->pChildNodes.at (position + row);
            deleted_index  = this->index (position, 0, parent);

            // удаление подчинённых узлов
            child_result = DeleteChilds (deleted_index);
            if (!child_result) goto END;

            // считываем данные удаляемого элемента
//          p_deleted_item = p_parent_item->pChildNodes.at (position + row);
            data_proba = p_deleted_item->GetValByCol(3).value <TDBTableRecordProba> ();

            // проверка на наличие у пробы образцов и удаление
            // самих образцов и всех их подчинённых элементов
            QString tmp_str = "";
            QList <int> childs_id_list;
            pDB->GetChildsIDList_Proba (data_proba, childs_id_list);
            for (int i = 0; i<childs_id_list.count(); i++)
            {
                TDBTableRecordObrazec obrazec;
                obrazec.ID = childs_id_list.at (i);
                pDB->GetRecObrazec (&obrazec);
                pDB->ForcedDelDataSinceObrazec (obrazec);
            }

            // используя считанные данные, удаляем его из базы данных
            db_result = pDB->DelRecProba (&data_proba);
            if (!db_result) goto END;

    beginRemoveRows (parent, position, position+rows-1);
            // если удаление из базы данных прошло успешно, то
            // удаляем элемент и из древовидной моделю
            delete p_deleted_item;
            p_parent_item->pChildNodes.removeAt (position + row);
    endRemoveRows ();
            emit SignalDataChangedProba     ();
        }
    }

    else if (deleted_type == trndtypeOBRAZEC)
    {
        for (row = 0; row < rows; row++)
        {
            // получаем удаляемый элемент
            p_deleted_item = p_parent_item->pChildNodes.at (position + row);
            deleted_index  = this->index (position, 0, parent);

            // удаление подчинённых узлов
            child_result = DeleteChilds (deleted_index);
            if (!child_result) goto END;

            // считываем данные удаляемого элемента
//          p_deleted_item = p_parent_item->pChildNodes.at (position + row);
            data_obrazec = p_deleted_item->GetValByCol(3).value <TDBTableRecordObrazec> ();

            // используя считанные данные, удаляем его из базы данных
            db_result = pDB->DelRecObrazec (&data_obrazec);
            if (!db_result) goto END;

    beginRemoveRows (parent, position, position+rows-1);
            // если удаление из базы данных прошло успешно, то
            // удаляем элемент и из древовидной моделю
            delete p_deleted_item;
            p_parent_item->pChildNodes.removeAt (position + row);
    endRemoveRows ();
            emit SignalDataChangedObrazec   ();
        }
    }

#ifdef __DELETED_FRAGMENT__
    else if (deleted_type == trndtypeEXPERIMENT_META_DATA)
    {
        for (row = 0; row < rows; row++)
        {
            // получаем удаляемый элемент
            p_deleted_item = p_parent_item->pChildNodes.at (position + row);
            deleted_index  = this->index (position, 0, parent);

            // удаление подчинённых узлов
            child_result = DeleteChilds (deleted_index);
            if (!child_result) goto END;

            // считываем данные удаляемого элемента
//          p_deleted_item = p_parent_item->pChildNodes.at (position + row);
            data_experiment_meta_data = p_deleted_item->GetValByCol(3).value <TDBTableRecordExperimentMetaData> ();

            // используя считанные данные, удаляем его из базы данных
            db_result = pDB->DelRecExperimentMetaData (&data_experiment_meta_data);
            if (!db_result) goto END;

    beginRemoveRows (parent, position, position+rows-1);
            // если удаление из базы данных прошло успешно, то
            // удаляем элемент и из древовидной моделю
            delete p_deleted_item;
            p_parent_item->pChildNodes.removeAt (position + row);
    endRemoveRows ();
            emit SignalDataChangedExperimentMetaData ();
        }
    }
#endif /*__DELETED_FRAGMENT__*/

//  endRemoveRows ();

//  i0 = index (position           , 0, parent);
//  ik = index (position + rows - 1, 0, parent);
//  emit dataChanged (i0, ik);
//  emit rowsRemoved (parent, position, (position + rows - 1));
//  emit layoutChanged ();

    result = true;

END:
    return result;
}
/*------------------------------------------------------------------*/
/*                           DeleteChilds                           */
/*------------------------------------------------------------------*/
/* удаляет все подчинённые узлы для заданного текущего узла */
/* возвращает false если пользователь отказался от удаления */
/* подчинённых узлов или если возникла какая-то ошибка.     */
/* В остальных случаях возвращается true.                   */
bool TDataBaseTreeModel :: DeleteChilds (QModelIndex CurrIdx)
{
    int  child_count;
    bool saved_ask_flag;
    bool tmp_result;

    TDataBaseTreeNode *p_curr_item ;
    TDataBaseTreeNodeType curr_type;

    p_curr_item = nodeFromIndex (CurrIdx);
    curr_type   = p_curr_item->GetType ();

    // если элемент данного типа может иметь подчинённые (дочерние) элементы,
    // то проверяем, есть ли они в данном случае.
    if ((curr_type == trndtypeOBJECT) || (curr_type == trndtypeSKVAZHINA) || (curr_type == trndtypePROBA))
    {
        child_count = p_curr_item->GetChildNodesCount ();
        if (child_count <= 0) return true;
    }
    else return true;

    // если имеются подчинённые элементы, то определяем, какой
    // принять вариант дальнейших действий: следует ли сначала удалить
    // все подчинённые уэлы, а потом удалить выбранный, либо же
    // отказаться от процедуры удаления сосвсем
    // Если выбран первый вариант, то производится удаление всех
    // подчинённых узлов, а уже потом совершается переход к удалению
    // собственно выбранного элемента
    if (AskBeforeDeleteChilds)
    {
/*      !!!ATT!!! внимание! теперь запрос на удаление всех подчинённых узлов
                            формируется до вызова removeRows и, соответственно,
                            до вызова DeleteChilds, поэтому здесь производится
                            только удаление, без доп. запроса

        // запрос пользователю на удаление дочерних элементов
        QMessageBox msgBox;
        QString     wrn;
        wrn = QString ("Внимание!\n") +
              QString ("Данный элемент содержит подчинённые элементы.\n") +
              QString ("При удалении выбранного элемента, все подчинённые элементы также будут удалены.\n") +
              QString ("Вы уверены, что хотите удалить все эти данные?");
        msgBox.setText (wrn);
//      msgBox.setInformativeText ("Ок - удалить всё\nCancel - отказаться от удаления");
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Question);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) return false;
*/
    }

    // перед удалением подчинённых записей, убираем признак "спрашивать пользователя"
    // чтобы не задавать лишние вопросы перед удалением подчинённых, имеющих своих
    // подчинённых
    saved_ask_flag = AskBeforeDeleteChilds;
    AskBeforeDeleteChilds = false;

    for (int i=0; i<child_count; i++)
    {
//      tmp_result = this->removeRows (i, 1, CurrIdx);
        tmp_result = this->removeRows (0, 1, CurrIdx); // 0 вместо i - так как после удаления 0-ой записи, индексы всех последующих
                                                       // уменьшатся на 1 и первая из них получит индекс 0. Таким образом, мы
                                                       // всё время будем удалять запись с индексом 0 (пока они не закончатся)

        if (!tmp_result) break;
    }

    // восстанавливаем признак "спрашивать пользователя"
    // когда удаление завершено
    AskBeforeDeleteChilds = saved_ask_flag;

    if (!tmp_result) return false;
    else             return true ;
}

/*------------------------------------------------------------------*/
/*                            headerData                            */
/*------------------------------------------------------------------*/
QVariant TDataBaseTreeModel :: headerData (int section, Qt::Orientation orientation,
                                     int role) const
{
/*
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole)
        return rootItem->data(section);
*/
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole)
    {
        switch (section)
        {
/*
            case 0:
                return tr(COLUMN_NAME_1);
            case 1:
                return tr(COLUMN_NAME_2);
            case 2:
                return tr(COLUMN_NAME_3);
            default:
                return QVariant();
*/
            case 0 :    return QString  ("Структура");
            default:    return QVariant ();
        }
    }

    return QVariant();
}
/*------------------------------------------------------------------*/
/*                           nodeFromIndex                          */
/*------------------------------------------------------------------*/
TDataBaseTreeNode *TDataBaseTreeModel :: nodeFromIndex (const QModelIndex &index) const
{
    if (index.isValid()) {return static_cast <TDataBaseTreeNode *> (index.internalPointer());}
    else                 {return pRootNode;                                                  }
}


/*------------------------------------------------------------------*/
/*                         GetRootRowCount                          */
/*------------------------------------------------------------------*/
int         TDataBaseTreeModel :: GetRootRowCount ()
{
    return pRootNode->GetChildNodesCount ();
}
/*------------------------------------------------------------------*/
/*                           GetRootIndex                           */
/*------------------------------------------------------------------*/
QModelIndex TDataBaseTreeModel :: GetRootIndex    ()
{
    return QModelIndex ();
}

/*------------------------------------------------------------------*/
/*                     ModelIndexByID_Proba                         */
/*------------------------------------------------------------------*/
QModelIndex TDataBaseTreeModel :: ModelIndexByID_Proba (int ID)
{
    QModelIndex result = QModelIndex();
    bool tmp_result = false;
    TDataBaseTreeNode *p_top_node;
    QModelIndex top_index;
    int row;

    // Определение ID элементов, стоящих в иерархии выше, чем проба - объекта и скважины
    TDBTableRecordObject    object   ;
    TDBTableRecordSkvazhina skvazhina;
    TDBTableRecordProba     proba    ;

    proba.ID = ID;
    tmp_result = pDB->GetRecProba (&proba);
    if (!tmp_result) return QModelIndex ();
    skvazhina.ID = proba.SKVAZHINA_DATA.ID;
    tmp_result = pDB->GetRecSkvazhina (&skvazhina);
    if (!tmp_result) return QModelIndex ();
    object.ID = skvazhina.OBJECT_DATA.ID;
    tmp_result = pDB->GetRecObject (&object);
    if (!tmp_result) return QModelIndex ();

    // поиск среди элементов верхнего уровня того, который имеет нужный ID объекта
    p_top_node = pRootNode; // Родительский элемент - корневой
    top_index  = GetRootIndex ();
    tmp_result = false;
    for (int i=0; i<p_top_node->GetChildNodesCount(); i++)
    {
        TDataBaseTreeNode   *p_cur_node = p_top_node->GetChildNode (i);
        TDBTableRecordObject cur_object = p_cur_node->GetData().value<TDBTableRecordObject>();
        if (cur_object.ID == object.ID) // ID объекта совпал с искомым
        {
            p_top_node = p_cur_node;    // переходим к найденному элементу
            tmp_result = true;
            row = i;
            break;
        }
    }
    if (!tmp_result) return QModelIndex ();
    top_index = index (row, 0, top_index);

    // поиск среди элементов, подчинённых объекту, того, который имеет нужный ID скважины
    tmp_result = false;
    for (int i=0; i<p_top_node->GetChildNodesCount(); i++)
    {
        TDataBaseTreeNode      *p_cur_node    = p_top_node->GetChildNode (i);
        TDBTableRecordSkvazhina cur_skvazhina = p_cur_node->GetData().value<TDBTableRecordSkvazhina>();
        if (cur_skvazhina.ID == skvazhina.ID) // ID скважины совпал с искомым
        {
            p_top_node = p_cur_node;    // переходим к найденному элементу
            tmp_result = true;
            row = i;
            break;
        }
    }
    if (!tmp_result) return QModelIndex ();
    top_index = index (row, 0, top_index);

    // поиск среди элементов, подчинённых скважине, того, который имеет нужный ID пробы
    tmp_result = false;
    for (int i=0; i<p_top_node->GetChildNodesCount(); i++)
    {
        TDataBaseTreeNode  *p_cur_node    = p_top_node->GetChildNode (i);
        TDBTableRecordProba cur_proba = p_cur_node->GetData().value<TDBTableRecordProba>();
        if (cur_proba.ID == proba.ID) // ID пробы совпал с искомым
        {
            p_top_node = p_cur_node;    // переходим к найденному элементу
            tmp_result = true;
            row = i;
            break;
        }
    }
    if (!tmp_result) return QModelIndex ();
    result = index (row, 0, top_index);

    return result;
}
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

/*------------------------------------------------------------------*/
/// конструктор
TTreeSortFiltrModel :: TTreeSortFiltrModel (QObject *parent)
    : QSortFilterProxyModel(parent)
{
    ObjectFilterType = fltrtypeNONE;
    ObjectFilterText = "";
}

#ifdef __DELETED_FRAGMENT__
int TTreeSortFiltrModel :: columnCount (const QModelIndex &parent) const
{
    return 2;
}
QModelIndex TTreeSortFiltrModel :: parent (const QModelIndex &child) const
{
    return QModelIndex();
}
QModelIndex TTreeSortFiltrModel :: index (int row, int column, const QModelIndex &parent) const
{
    if ( row < rowCount() )
    {
/*
        switch ( column )
        {
        case extraCol1:
        case extraCol2:
        return createIndex(row, column);
        }
*/
        if (column == 1) return createIndex (row, column);
        else             return QSortFilterProxyModel :: index (row, column, parent);
    }
}
#endif /* __DELETED_FRAGMENT__ */
/*------------------------------------------------------------------*/
/// метод фильтрации, заменяющий стандартный
bool TTreeSortFiltrModel :: filterAcceptsRow (int sourceRow, const QModelIndex &sourceParent) const
{   /*
VAR: */
    bool result = true;

    QModelIndex          index;
    int                  object_id_fldidx = 1;
//  TDBTableRecordObject *pRec;
    TDBTableRecordObject   rec;
    QString              object_id_str;
    QString              object_name;

//BEGIN:

//return true;

    Q_UNUSED (object_id_fldidx)

    /* если фильтрации нет, то возвращаем true - отображать объект */
    if (ObjectFilterType == fltrtypeNONE) return true;

    /* если фильтрации есть, то сначала считываем данные по текущей записи */
//  index = sourceModel()->index (sourceRow, object_id_fldidx, sourceParent);
    index = sourceModel()->index (sourceRow, 0               , sourceParent);
    if (!index.isValid ()) return true;

//  TDataBaseTreeNode *item = nodeFromIndex (index);
    TDataBaseTreeNode *item = static_cast <TDataBaseTreeNode *> (index.internalPointer());
    if (!item) return true;

    /* если данный элемент древовидной структуры является объектом, то производим фильтрацию по нему */
    if (item->GetType () == trndtypeOBJECT)
    {
        /* считываем данные объекта */
//      pRec = (TDBTableRecordObject *) item->GetData ();
        rec  = item->GetData ().value <TDBTableRecordObject> ();

        /* и проводим собственно фильтрацию по объекту */
        switch (ObjectFilterType)
        {
          case fltrtypeNONE:
               break;

          case fltrtypeID_EQ:

//             object_id_str = QString::number (pRec->ID);
               object_id_str = QString::number (rec.ID);
               if (object_id_str != ObjectFilterText) result = false;
               break;

          case fltrtypeNAME_EXP:

//             object_name = pRec->NAME;
               object_name = rec.NAME;
               {
               QRegExp reg_exp (ObjectFilterText, Qt::CaseInsensitive, QRegExp::FixedString);
               if (!object_name.contains (reg_exp)) result = false;
               }
               break;

          default:
               break;
        }
    } /* end if Type == trndtypeOBJECT */

//END:
    return result;
}

/*------------------------------------------------------------------*/
/// метод сортировки, заменяющий стандартный

bool TTreeSortFiltrModel :: lessThan (const QModelIndex &left,
                                      const QModelIndex &right) const
{   /*
VAR: */
    bool result = true;
    TDataBaseTreeNode     *p_item_left ;
    TDataBaseTreeNode     *p_item_right;
//  TDBTableRecordObject  *p_rec_left  ;
//  TDBTableRecordObject  *p_rec_right ;
    TDBTableRecordObject     rec_left  ;
    TDBTableRecordObject     rec_right ;
    QString                string_left ;
    QString                string_right;
//BEGIN:

//return true;

    /* проверка допустимости входных данных */
    if (!left .isValid ()) return true;
    if (!right.isValid ()) return true;

    /* сначала считываем данные по текущей записи */
    p_item_left  = static_cast <TDataBaseTreeNode *> (left.internalPointer  ());
    p_item_right = static_cast <TDataBaseTreeNode *> (right.internalPointer ());

    /* если оба элемента древовидной структуры являются объектами, то производим сортировку по ним */
    if ((p_item_left->GetType () == trndtypeOBJECT) && (p_item_right->GetType () == trndtypeOBJECT))
    {
        /* считываем данные объектов */
//      p_rec_left  = (TDBTableRecordObject *) p_item_left ->GetData ();
//      p_rec_right = (TDBTableRecordObject *) p_item_right->GetData ();
          rec_left  = p_item_left ->GetData ().value <TDBTableRecordObject> ();
          rec_right = p_item_right->GetData ().value <TDBTableRecordObject> ();

//      string_left  = p_rec_left ->NAME.toUpper ();
//      string_right = p_rec_right->NAME.toUpper ();
        string_left  =   rec_left  .NAME.toUpper ();
        string_right =   rec_right .NAME.toUpper ();

        return QString::localeAwareCompare(string_left, string_right) < 0;
/*
    QVariant leftData  = sourceModel()->data (left );
    QVariant rightData = sourceModel()->data (right);

    if (leftData.type() == QVariant::DateTime)
    {
        return leftData.toDateTime() < rightData.toDateTime();
    }
    else
    {
        QRegExp *emailPattern = new QRegExp("([\\w\\.]*@[\\w\\.]*)");

        QString leftString = leftData.toString();
        if(left.column() == 1 && emailPattern->indexIn(leftString) != -1)
            leftString = emailPattern->cap(1);

        QString rightString = rightData.toString();
        if(right.column() == 1 && emailPattern->indexIn(rightString) != -1)
            rightString = emailPattern->cap(1);

        return QString::localeAwareCompare(leftString, rightString) < 0;
    }
*/
    }
//END:
    return result;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
