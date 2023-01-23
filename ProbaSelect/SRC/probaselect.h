#ifndef PROBASELECT_H
#define PROBASELECT_H

#define PLUGIN_VERSION_NO       0
#define PLUGIN_SUBVERSION_NO    1

#include "probaselect_interface.h"
#include <QWidget>

#include "dm.h"
/*
#include "widgettreeview.h"
#include "widgettreebuttons.h"
*/
class WidgetTreeView   ;
class WidgetTreeButtons;

class ProbaSelect : public QObject, public ProbaSelectPluginInterface
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID "ProgressGeo.LigaSoft.ProbaSelectPluginInterface" FILE "probaselectplugin.json")
    Q_INTERFACES ( ProbaSelectPluginInterface )

public:
    /*------------------------------------------------------------------*/
    /// @name служебные и вспомогательные методы
    /// @{

    /// @brief - конструктор
    ProbaSelect ();
//  ProbaSelect (QWidget *pParent);

    /// @brief - деструктор
   ~ProbaSelect ();

    /// @brief About - Get text message about this plugin
    QString About ();

    /// @}

    /*------------------------------------------------------------------*/
    /// @name методы для работы с базою данных
    /// @{

    /// @brief SetDBFileName - Задание имени файла базы данных
    /// @param s - имя файла базы данных
    void    SetDBFileName (QString s) {DM.SetDBFileName (s);}
    /// @brief GetDBFileName - Считывание имени файла базы данных
    /// @return имя файла базы данных
    QString GetDBFileName () {return DM.GetDBFileName ();}
    /// @brief ConnectDB - Соединение с базою данных c использованием ранее
    ///                    введённого имени файла (см. SetDBFileName).
    /// @return true если подключение произошло, false в противоположном случае
    bool ConnectDB     () {return DM.ConnectDB ();}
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
    bool ConnectDBWithDialog () {return DM.ConnectDBWithDialog ();}
    /// @brief DisconnectDB - Отcоединение от базы данных
    void DisconnectDB  () {DM.DisconnectDB ();}
    /// @brief IsConnectedDB - Проверка наличия соединения с базою данных
    /// @return true если в данный момент есть подключение к базе данных, false в противоположном случае
    bool IsConnectedDB () {return DM.IsConnectedDB ();}
    /// @brief GetDB - Получение элемента, позволяющего использовать базу данных
    /// @warning
    /// !!!ATT!!! данная функция скорее всего не потребуется
//  QSqlDatabase GetDB ();

    /// @brief GetDBSignals - доступ к объекту типа TDBSignals, предназначенному
    ///        для передачи из Plugin сигналов о различных событиях базы данных
    TDBSignals * GetDBSignals () {return &Signals;}

    /// @}


    /*------------------------------------------------------------------*/
    /// @name методы работы с древовидною моделью представления данных
    /// @{

#ifdef __DELETED_FRAGMENT__
    /// @brief OpenTreeModel - открытие древовидной модели представления данных
    /// @return true если модель открылась, false в противоположном случае
    bool OpenTreeModel  () {return DB.OpenTreeModel();}
    /// @brief CloseTreeModel - закрытие древовидной модели представления данных
    /// @return true если модель закрылась, false в противоположном случае
    bool CloseTreeModel () {return DB.CloseTreeModel ();}
#endif /*__DELETED_FRAGMENT__*/
    /// @brief GetpTreeModel - получение ссылки на древовидную модель данных
    /// @return ссылка на древовидную модель данных
    QAbstractItemModel * GetpTreeModel      () {return DM.GetTreeModel ();}
    /// @brief GetpTreeProxyModel - получение ссылки на proxy-модель - обёртку
    ///        над древовидной моделью данных, которая обеспечивает необходимую
    ///        фильтрацию и сортировку
    /// @return ссылка proxy-модель
    QSortFilterProxyModel * GetpTreeProxyModel () {return DM.GetTreeProxyModel ();}

    /// @brief ResetFiltrForTreeModel - сброс фильтра над древовидной моделью
    ///        (работает через proxy-модель)
    void ResetFiltrForTreeModel  () {DM.ResetFiltrForTreeModel ();}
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
    void SetFiltrForTreeModel    (int Type, QString Text) {DM.SetFiltrForTreeModel (Type, Text);}
    /// @brief метод GetObjectFilterType считывает код типа фильтрации
    ///        по объекту (работает через proxy-модель)
    /// @return значение типа int (TTreeSortFiltrModel::TFilterType), определяющее способ использования фильтра по объекту
    /// <br> TTreeSortFiltrModel::fltrtypeNONE      (0) - отсутствие фильтрации
    /// <br> TTreeSortFiltrModel::fltrtypeID_EQ     (1) - жёсткое равенство ИДЕНТИФИКАТОРА
    ///      объекта в текстовом представлении значению, переданному через параметр Text
    /// <br> TTreeSortFiltrModel::fltrtypeNAME_EXP  (2) - наличие вхождения
    ///      подстроки, переданной через параметр Text, в поле ИМЯ объекта
    int GetObjectFilterType () {return DM.GetObjectFilterType ();}
    /// @brief метод GetObjectFilterText считывает текст, используемый для фильтрации по объекту
    /// @return значение типа QString. В зависимости от типа фильтра (см. GetObjectFilterType),
    ///         текст фильтра используется либо как идентификатор объекта, либо как часть имени
    QString GetObjectFilterText () {return DM.GetObjectFilterText ();}


    /// @}
    /*------------------------------------------------------------------*/

#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/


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
    bool NewVoidRecordObject    (                             TDBTableRecordObject    &Data) {return DM.NewVoidRecordObject    (                 Data);}
    bool NewVoidRecordSkvazhina (QModelIndex ParentNodeIndex, TDBTableRecordSkvazhina &Data) {return DM.NewVoidRecordSkvazhina (ParentNodeIndex, Data);}
    bool NewVoidRecordProba     (QModelIndex ParentNodeIndex, TDBTableRecordProba     &Data) {return DM.NewVoidRecordProba     (ParentNodeIndex, Data);}
    bool NewVoidRecordObrazec   (QModelIndex ParentNodeIndex, TDBTableRecordObrazec   &Data) {return DM.NewVoidRecordObrazec   (ParentNodeIndex, Data);}


//  QWidget * MakeTestWidget (QWidget *pParent);
    QWidget * MakeWidgetTreeView    (QWidget *pParent);
    QWidget * MakeWidgetTreeButtons (QWidget *pParent, QWidget *pTreeView);
    QWidget * MakeWidgetTreeFilter  (QWidget *pParent);


    void      WidgetTreeButtonsSetVertical   (QWidget *pTreeButtons);
    void      WidgetTreeButtonsSetHorizontal (QWidget *pTreeButtons);
    void      WidgetTreeButtonsSetType01     (QWidget *pTreeButtons);
    void      WidgetTreeButtonsSetType02     (QWidget *pTreeButtons);

    void      WidgetsSendRepaintSignal ();

private:

    TDBSignals   Signals;
    TDataManager DM;

//  QWidget        *pParent;
//  WidgetTreeView    *pWidgetTreeView   ;
//  WidgetTreeButtons *pWidgetTreeButtons;
};




#endif // PROBASELECT_H
