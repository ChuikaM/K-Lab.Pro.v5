#ifndef PROBASELECT_INTERFACE_H
#define PROBASELECT_INTERFACE_H

/**
 * @version 0.1
 */

#include <QtCore>
#include <QString>
#include <QtPlugin>
#include <QWidget>

#include "dbtablestruct.h"
#include "dbsignals.h"




/*------------------------------------------------------------------*/
/** @class класс ProbaSelectPluginInterface используется для вызова
 *         всех методов, предоставляемых данным plugin-ом
 */
class ProbaSelectPluginInterface
{

  public:

    /*------------------------------------------------------------------*/
    /// @name служебные и вспомогательные методы
    /// @{

    /// @brief - деструктор
    virtual ~ProbaSelectPluginInterface () {}

    /// @brief About - Get text message about this plugin
    virtual QString About () = 0;

    /// @}

    /*------------------------------------------------------------------*/
    /// @name методы для работы с базою данных
    /// @{

    /// @brief SetDBFileName - Задание имени файла базы данных
    /// @param s - имя файла базы данных
    virtual void    SetDBFileName (QString s) = 0;
    /// @brief GetDBFileName - Считывание имени файла базы данных
    /// @return имя файла базы данных
    virtual QString GetDBFileName () = 0;
    /// @brief ConnectDB - Соединение с базою данных c использованием ранее
    ///                    введённого имени файла (см. SetDBFileName).
    /// @return true если подключение произошло, false в противоположном случае
    virtual bool ConnectDB     () = 0;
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
    virtual bool ConnectDBWithDialog () = 0;
    /// @brief DisconnectDB - Отcоединение от базы данных
    virtual void DisconnectDB  () = 0;
    /// @brief IsConnectedDB - Проверка наличия соединения с базою данных
    /// @return true если в данный момент есть подключение к базе данных, false в противоположном случае
    virtual bool IsConnectedDB () = 0;
    /// @brief GetDB - Получение элемента, позволяющего использовать базу данных
    /// @warning
    /// !!!ATT!!! данная функция скорее всего не потребуется
//  virtual QSqlDatabase GetDB () = 0;

    /// @brief GetDBSignals - доступ к объекту типа TDBSignals, предназначенному
    ///        для передачи из Plugin сигналов о различных событиях базы данных
    virtual TDBSignals * GetDBSignals () = 0;

    /// @}

#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/

    /*------------------------------------------------------------------*/
    /// @name методы работы с древовидною моделью представления данных
    /// @{

#ifdef __DELETED_FRAGMENT__
    /// @brief OpenTreeModel - открытие древовидной модели представления данных
    /// @return true если модель открылась, false в противоположном случае
    virtual bool OpenTreeModel  () = 0;
    /// @brief CloseTreeModel - закрытие древовидной модели представления данных
    /// @return true если модель закрылась, false в противоположном случае
    virtual bool CloseTreeModel () = 0;
#endif /*__DELETED_FRAGMENT__*/
    /// @brief GetpTreeModel - получение ссылки на древовидную модель данных
    /// @return ссылка на древовидную модель данных
    virtual QAbstractItemModel * GetpTreeModel      () = 0;
    /// @brief GetpTreeProxyModel - получение ссылки на proxy-модель - обёртку
    ///        над древовидной моделью данных, которая обеспечивает необходимую
    ///        фильтрацию и сортировку
    /// @return ссылка proxy-модель
    virtual QSortFilterProxyModel * GetpTreeProxyModel () = 0;

    /// @brief ResetFiltrForTreeModel - сброс фильтра над древовидной моделью
    ///        (работает через proxy-модель)
    virtual void ResetFiltrForTreeModel  () = 0;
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
    virtual void SetFiltrForTreeModel    (int Type, QString Text) = 0;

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
//  virtual bool NewVoidRecord          (QModelIndex ParentNodeIndex, QVariant &Data) = 0;
    virtual bool NewVoidRecordObject    (                             TDBTableRecordObject    &Data) = 0;
    virtual bool NewVoidRecordSkvazhina (QModelIndex ParentNodeIndex, TDBTableRecordSkvazhina &Data) = 0;
    virtual bool NewVoidRecordProba     (QModelIndex ParentNodeIndex, TDBTableRecordProba     &Data) = 0;
    virtual bool NewVoidRecordObrazec   (QModelIndex ParentNodeIndex, TDBTableRecordObrazec   &Data) = 0;
#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/

    /// @}
    /*------------------------------------------------------------------*/

//  virtual QWidget * MakeTestWidget (QWidget *pParent) = 0;
//  virtual QWidget * MakeTestWidget (QWidget *pParent) = 0;

    virtual QWidget * MakeWidgetTreeView    (QWidget *pParent) = 0;
    virtual QWidget * MakeWidgetTreeButtons (QWidget *pParent, QWidget *pTreeView) = 0;
    virtual QWidget * MakeWidgetTreeFilter  (QWidget *pParent) = 0;

    virtual void      WidgetTreeButtonsSetVertical   (QWidget *pTreeButtons) = 0;
    virtual void      WidgetTreeButtonsSetHorizontal (QWidget *pTreeButtons) = 0;
    virtual void      WidgetTreeButtonsSetType01     (QWidget *pTreeButtons) = 0;
    virtual void      WidgetTreeButtonsSetType02     (QWidget *pTreeButtons) = 0;

    virtual void      WidgetsSendRepaintSignal () = 0;
};
/*------------------------------------------------------------------*/

// QT_BEGIN_NAMESPACE
Q_DECLARE_INTERFACE(ProbaSelectPluginInterface,
                    "com.ProgressGeo.Plugin.ProbaSelectPluginInterface/0.1")
// QT_END_NAMESPACE



#endif // PROBASELECT_INTERFACE_H
