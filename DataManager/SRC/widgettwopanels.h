#ifndef WIDGETTWOPANELS_H
#define WIDGETTWOPANELS_H

#include <QWidget>
#include <QmodelIndex>
#include <QStandardItemModel>
#include "qgebcomplextableview.h"

#include "datamanager.h"
#include "widgettreeview.h"
#include "debug_cfg.h"

#define TABLE_HEADER_SETTINGS_PROBA_OF_OBJECT    "TableViewSettingsProbaOfObject.xml"
#define TABLE_HEADER_SETTINGS_PROBA_OF_SKVAZHINA "TableViewSettingsProbaOfSkvazhina.xml"
#define TABLE_HEADER_SETTINGS_PROBA_DATA         "TableViewSettingsProbaData.xml"

#include "softwareregistration.h"

namespace Ui {
class WidgetTwoPanels;
}


/*------------------------------------------------------------------*/
// !!!ATT!!! пока что не используется
class TProbaDataTableView : public QgebComplexTableView
{
    Q_OBJECT

public:
    explicit TProbaDataTableView (QWidget *parent) : QgebComplexTableView (parent) {}
protected:
    virtual void edit (const QModelIndex &Index);
};

/*------------------------------------------------------------------*/
/* пример работы с контекстным меню взят из                         */
/* http://qt-doc.ru/kontekstnoe-menu.html                           */
/*------------------------------------------------------------------*/
class TExtraContextMenu : public QLabel
{
Q_OBJECT
private:
    QMenu* m_pmnu;

protected:
    virtual void contextMenuEvent(QContextMenuEvent* pe)
    {
        m_pmnu->exec(pe->globalPos());
    }

public:
    TExtraContextMenu (QWidget* pwgt = 0)
       : QLabel (pwgt)
    {
        setText (".");
        m_pmnu = new QMenu(this);
        m_pmnu->addAction("&Режим отладки");
        m_pmnu->addAction("&Режим нормальной эксплуатации");
        m_pmnu->addAction("&Отображать отдельные обработки трёхосного сжатия FCE, FC, E и Cu");
        m_pmnu->addAction("&Скрыть отдельные обработки трёхосного сжатия FCE, FC, E и Cu");
        m_pmnu->addAction("&Запретить обработку данных экспериментов");
        m_pmnu->addAction("&Разрешить обработку данных экспериментов");
        m_pmnu->addAction("&Задать (глубину) отладочной печати");
        connect(m_pmnu,
                SIGNAL(triggered(QAction*)),
                SLOT(slotActivated(QAction*))
               );
        setMaximumWidth (45);
        pMainObject = 0;
    }

    void SetMainObject (TDataManager *argpDataManager) {pMainObject = argpDataManager;}

signals:
    void Signal_PRS3_NonCombined_Hide ();
    void Signal_PRS3_NonCombined_Show ();

private:
    TDataManager *pMainObject;

public slots:
    void slotActivated(QAction* pAction)
    {
        TSoftwareRegistration sr;
        QString strMenuText = pAction->text().remove("&");

        if (0);
        else if (strMenuText == "Режим отладки")
        {
            // пример работы со стандартным диалогом взят из
            // http://smhfa.blogspot.com/2014/03/qt.html
            QMessageBox msgBox(QMessageBox::Warning,
                               QString::fromUtf8("Предупреждение"),
                               QString::fromUtf8("Внимание!!!\n"
                                                 "Отладочный режим не предназначен для нормальной работы!\n"
                                                 "Отладочный режим не предназначен для формирования отчётов по испытаниям!\n"
                                                 "Для включения отладочного режима потребуется ввести специальный код активации!\n"
                                                 "Ранее проведённая активация программы будет сброшена!"),
                               0, this);
            QPushButton *btn_ok  = msgBox.addButton (QString::fromUtf8("&Всё равно продолжить"),
                                                     QMessageBox::AcceptRole);
            QPushButton *btn_esc = msgBox.addButton (QString::fromUtf8("&Отмена"),
                                                     QMessageBox::RejectRole);
            btn_esc->setDefault (true );
            int dlg_result = msgBox.exec ();

            Q_UNUSED (btn_ok);

            if (dlg_result == QMessageBox::AcceptRole)
            {
                sr.Clear ();
                sr.Check ();
                if (pMainObject != 0)
                {
                    pMainObject->SetInstallParams (sr.GetExtraParams ());
                }
            }
        }
        else if (strMenuText == "Режим нормальной эксплуатации")
        {
            pMainObject->SetInstallParams (" ");
        }
        else if (strMenuText == "Отображать отдельные обработки трёхосного сжатия FCE, FC, E и Cu")
        {
            emit Signal_PRS3_NonCombined_Show ();
        }
        else if (strMenuText == "Скрыть отдельные обработки трёхосного сжатия FCE, FC, E и Cu")
        {
            emit Signal_PRS3_NonCombined_Hide ();
        }
        else if (strMenuText == "Запретить обработку данных экспериментов")
        {
            pMainObject->SetProcessingEnabled (false);
        }
        else if (strMenuText == "Разрешить обработку данных экспериментов")
        {
            pMainObject->SetProcessingEnabled (true );
        }
        else if (strMenuText == "Задать (глубину) отладочной печати")
        {
            bool ok;
            int  debug_level = DebugCfg::GetLevel ();
            int i = QInputDialog::getInt (pMainObject->GetpCommonParentWidget(), QString::fromUtf8("Введите уровень (глубину) отладочной печати"),
                                     QString::fromUtf8("Уровень:"), debug_level, 0, 32000, 1, &ok);
            if (ok)
            {
                DebugCfg::SetLevel (i);
            }
        }

    } // end slotActivated

};
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/* class WidgetTwoPanels                                            */
/*------------------------------------------------------------------*/
class WidgetTwoPanels : public QSplitter
//class WidgetTwoPanels : public QWidget
{
    Q_OBJECT

public:
    explicit WidgetTwoPanels (QWidget *parent = 0);
    ~WidgetTwoPanels ();

    void SetMainObject (TDataManager *pMainObject);

    QModelIndex SelectedElementIndex ();
    void        SelectElementByIndex (QModelIndex TreeModel);

    // признак того, что включена кнопка выбора образца
    void ObrazecSelectButton_SetVisible (bool val);
    bool ObrazecSelectButton_IsVisible  (        );

signals:
    void SignalCurrentChanged ();
    void SignalCurrChangedToObject    (const TDBTableRecordObject    &);
    void SignalCurrChangedToSkvazhina (const TDBTableRecordSkvazhina &);
    void SignalCurrChangedToProba     (const TDBTableRecordProba     &);
    void SignalCurrChangedToObrazec   (const TDBTableRecordObrazec   &);

    void SignalObrazecSelectedByButton (const TDBTableRecordObrazec   &);

private:
    Ui::WidgetTwoPanels *ui;

    TDataManager *pMainObject;

    QWidget *pMainTreeView;

    TDBTableRecordObject    OpenedObject   ;
    TDBTableRecordSkvazhina OpenedSkvazhina;
    TDBTableRecordProba     OpenedProba    ;

    // элементы для создания таблиц с иерархическим заголовком (HierarchicalHeaderView)
    QStandardItemModel   *pProbaOfObjectHeaderModel;
    QgebComplexTableView *pProbaOfObjectTableView  ;
//  QSqlQueryModel       *pProbaOfObjectModel      ;
    QAbstractItemModel   *pProbaOfObjectModel      ;
    void TableViewProbaOfObjectMake ();
//  void BuildIerarchialHeaderForModelProbaOfObject    (QStandardItemModel& headerModel); /* Подготовка модели иерархического заголовка для таблицы проб */
    QStandardItemModel   *pProbaOfSkvazhinaHeaderModel;
    QgebComplexTableView *pProbaOfSkvazhinaTableView  ;
//  QSqlQueryModel       *pProbaOfSkvazhinaModel      ;
    QAbstractItemModel   *pProbaOfSkvazhinaModel      ;
    void TableViewProbaOfSkvazhinaMake ();
//  void BuildIerarchialHeaderForModelProbaOfSkvazhina (QStandardItemModel& headerModel); /* Подготовка модели иерархического заголовка для таблицы проб */

    // элементы для создания таблицы совмещённых данных по пробе и образцам
    QAbstractItemModel   *pProbaDataModel;
    QStandardItemModel   *pProbaDataHeaderModel;
    QgebComplexTableView *pProbaDataTableView  ;
//  TProbaDataTableView  *pProbaDataTableView  ;
    void TableViewProbaDataMake ();
//  void BuildIerarchialHeaderForModelProbaData    (QStandardItemModel& headerModel); /* Подготовка модели иерархического заголовка для таблицы проб */

    bool GetSelectedInTreeIdxMainAndType (QModelIndex &IdxMain, TDataBaseTreeNodeType &Type);

    void ProbaOfObjectModelSetObjectID       (QAbstractItemModel *pModel, int ObjectID   );
    void ProbaOfSkvazhinaModelSetSkvazhinaID (QAbstractItemModel *pModel, int SkvazhinaID);
    void ProbaDataModelSetProbaID            (QAbstractItemModel *pModel, int ProbaID    );

#ifdef __DELETED_FRAGMENT__
    QModelIndex ProbaDataPrevSelectedIdx;
    QTimer      ProbaDataPrevSelectTimer;
#endif /*__DELETED_FRAGMENT__*/

    QMenu *TestconsoleMenu;

    bool HideFlag_PRS3_NonCombined; ///< флаг, позволяющий срыть в ведомостях столбцы трёхосного сжатия, не относящиеся к единому объединённому представлению
    bool HideFlag_CMPRS; ///< флаг, позволяющий скрыть в ведомостях столбцы, относящиеся к компрессионному сжатию

    TExtraContextMenu *pExtraContextMenu;

private slots:

    void SlotOnDataBaseStatusChanged ();
    void SlotOnMainTreeSelectChanged ();

    void SlotObjectAdd  ();
    void SlotObjectDel  ();
    void SlotObjectEdit ();
    void SlotObjectView ();

    void SlotSkvazhinaAdd  ();
    void SlotSkvazhinaDel  ();
    void SlotSkvazhinaEdit ();
    void SlotSkvazhinaView ();

    void SlotProbaAdd  ();
    void SlotProbaDel  ();
    void SlotProbaEdit ();
    void SlotProbaView ();

    void SlotTableViewObjectsSelectionChanged   ();
    void SlotTableViewSkvazhinaSelectionChanged ();
    void SlotTableViewProbaSelectionChanged     ();
//  void SlotTableViewObrazecSelectionChanged   ();

    void SlotProbaOfObjectCurrentChanged ();
    void ProbaOfObjectButtonsShowHide ();

    void SlotProbaOfSkvazhinaCurrentChanged ();
    void ProbaOfSkvazhinaButtonsShowHide ();

    void SlotProbaDataCurrentChanged ();
    void SlotProbaDataCurrentChanged (const QModelIndex & current, const QModelIndex & previous);
    void ProbaDataButtonsShowHide ();
    void SetColumnUnionsInProbaDataTable ();

    void SlotPRS3_NonCombined_Hide ();
    void SlotPRS3_NonCombined_Show ();

#ifdef __DELETED_FRAGMENT__
    void SlotProbaDataCurrentControl (QModelIndex const &CurrIdx, QModelIndex const &PrevIdx);
    void SlotProbaDataPrevSelectTimer ();
#endif /*__DELETED_FRAGMENT__*/

    void SlotProbaDataContextMenu ();
    void SlotProbaDataDoubleClickAction ();

    void SlotImportDataOfExperiment_Prs3  ();
    void SlotDeleteDataOfExperiment_Prs3  ();
    void SlotViewDataOfExperiment_Prs3    ();
    void SlotCorrectDataOfExperiment_Prs3 ();

    void SlotImportDataOfExperiment_Cmprs  ();
    void SlotDeleteDataOfExperiment_Cmprs  ();
    void SlotViewDataOfExperiment_Cmprs    ();
    void SlotCorrectDataOfExperiment_Cmprs ();

    void SlotImportDataOfExperiment_Shear  ();
    void SlotDeleteDataOfExperiment_Shear  ();
    void SlotViewDataOfExperiment_Shear    ();
    void SlotCorrectDataOfExperiment_Shear ();

    void SlotImportDataOfExperiment_FrozenCmprs  ();
    void SlotDeleteDataOfExperiment_FrozenCmprs  ();
    void SlotViewDataOfExperiment_FrozenCmprs    ();
    void SlotCorrectDataOfExperiment_FrozenCmprs ();

    void SlotImportDataOfExperiment_Slump  ();
    void SlotDeleteDataOfExperiment_Slump  ();
    void SlotViewDataOfExperiment_Slump    ();
    void SlotCorrectDataOfExperiment_Slump ();
/*
    void SlotMakeProcessOfExperiment_Prs3_FC_E    ();
    void SlotViewProcessOfExperiment_Prs3_FC_E    ();
    void SlotCorrectProcessOfExperiment_Prs3_FC_E ();
    void SlotDeleteProcessOfExperiment_Prs3_FC_E  ();
*/
    void SlotMakeProcessOfExperiment_Prs3_All    ();
    void SlotViewProcessOfExperiment_Prs3_All    ();
    void SlotCorrectProcessOfExperiment_Prs3_All ();
    void SlotDeleteProcessOfExperiment_Prs3_All  ();

    void SlotMakeProcessOfExperiment_Cmprs    ();
    void SlotViewProcessOfExperiment_Cmprs    ();
    void SlotCorrectProcessOfExperiment_Cmprs ();
    void SlotDeleteProcessOfExperiment_Cmprs  ();

    void SlotMakeProcessOfExperiment_Shear ();
    void SlotViewProcessOfExperiment_Shear    ();
    void SlotCorrectProcessOfExperiment_Shear ();
    void SlotDeleteProcessOfExperiment_Shear  ();

    void SlotMakeProcessOfExperiment_FrozenCmprs    ();
    void SlotViewProcessOfExperiment_FrozenCmprs    ();
    void SlotCorrectProcessOfExperiment_FrozenCmprs ();
    void SlotDeleteProcessOfExperiment_FrozenCmprs  ();

    void SlotMakeProcessOfExperiment_Slump    ();
    void SlotViewProcessOfExperiment_Slump    ();
    void SlotCorrectProcessOfExperiment_Slump ();
    void SlotDeleteProcessOfExperiment_Slump  ();
/*
    void SlotDeleteReportOfProcess_Prs3_FCE_FC_FC_E ();
    void SlotMakeReportOfProcess_Prs3_FCE_FC_FC_E   ();
*/
    void SlotDeleteReportOfProcess_Prs3_All ();
    void SlotMakeReportOfProcess_Prs3_All   ();
    void SlotEditReportOfProcess_Prs3_All   ();
    void SlotViewReportOfProcess_Prs3_All   ();

    void SlotDeleteReportOfProcess_Cmprs ();
    void SlotMakeReportOfProcess_Cmprs   ();
    void SlotEditReportOfProcess_Cmprs   ();
    void SlotViewReportOfProcess_Cmprs   ();

    void SlotDeleteReportOfProcess_Shear ();
    void SlotMakeReportOfProcess_Shear   ();
    void SlotEditReportOfProcess_Shear   ();
    void SlotViewReportOfProcess_Shear   ();

    void SlotDeleteReportOfProcess_FrozenCmprs ();
    void SlotMakeReportOfProcess_FrozenCmprs   ();
    void SlotEditReportOfProcess_FrozenCmprs   ();
    void SlotViewReportOfProcess_FrozenCmprs   ();

    void SlotDeleteReportOfProcess_Slump ();
    void SlotMakeReportOfProcess_Slump   ();
    void SlotEditReportOfProcess_Slump   ();
    void SlotViewReportOfProcess_Slump   ();

    void on_btnObrazecAdd_3_clicked();
    void on_btnObrazecEdit_3_clicked();
    void on_btnObrazecDel_3_clicked();
    void on_btnProbaDataSave_clicked();
    void on_btnProbaDataCancel_clicked();
    void on_btnProbaOfObjectSave_clicked();
    void on_btnProbaOfObjectCancel_clicked();
    void on_btnProbaOfSkvazhinaSave_clicked();
    void on_btnProbaOfSkvazhinaCancel_clicked();
    void on_btnTest01_clicked();
    void on_btnTest02_clicked();
    void on_btnTest03_clicked();
    void on_btnTest04_clicked();
    void on_btnTest05_clicked();
    void on_btnTest06_clicked();
    void on_pushButton_clicked();
    void on_btnSelectObrazec_clicked();
};

/*------------------------------------------------------------------*/
/* делегат Combobox для выбора типа грунта в пробах (монолитах)     */
/*------------------------------------------------------------------*/
//class GruntChoiceDelegate : public QItemDelegate
class GruntChoiceDelegate : public QStyledItemDelegate
{
public:
    GruntChoiceDelegate (QObject *parent = 0);

    QWidget *createEditor  (QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const; // создаем редактор делегата - это наш combobox
    void     setEditorData (QWidget *editor, const QModelIndex &index) const;                                     // устанавливаем данные в редакторе
    void     setModelData  (QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const;          // а здесь данные из редактора передаем уже обратно в модель
//  void     updateEditorGeometry (QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const;
    void     paint         (QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const;
private:
//  ViewButton *pViewButton;
//  QLabel     *pLabel     ;
//  QComboBox * pComboBox;
    void FillGruntsComboBox (QComboBox *pComboBox) const;
    void SelectGruntsInComboBoxByID (QComboBox *pComboBox, int TypeID) const;
/*
private:
    QPen GridPen;
    QPalette Pallete;
*/
};
/*------------------------------------------------------------------*/
/* делегат Label для отображения номеров столбцов в таблицах        */
/*------------------------------------------------------------------*/
class ColNumberDelegate : public QStyledItemDelegate
{
public:
    ColNumberDelegate (QTableView *pTableView);

//  QWidget *createEditor  (QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const; // создаем редактор делегата - это наш combobox
//  void     setEditorData (QWidget *editor, const QModelIndex &index) const;                                     // устанавливаем данные в редакторе
//  void     setModelData  (QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const;          // а здесь данные из редактора передаем уже обратно в модель
//  void     updateEditorGeometry (QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const;
    void     paint         (QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const;
private:
    QPen GridPen;
    QPalette Pallete;
};
/*------------------------------------------------------------------*/
/* делегат NumpadSpinBox для ввода числовых значений параметров     */
/* грунта в пробах (монолитах)                                      */
/*------------------------------------------------------------------*/
class NumpadSpinBoxDelegate : public QStyledItemDelegate
{
public:
    NumpadSpinBoxDelegate (QObject *parent = 0);

    QWidget *createEditor  (QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const; // создаем редактор делегата - это наш spinbox
    void     setEditorData (QWidget *editor, const QModelIndex &index) const;                                     // устанавливаем данные в редакторе
    void     setModelData  (QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const;          // а здесь данные из редактора передаем уже обратно в модель
//  void     updateEditorGeometry (QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const;
    void     paint         (QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const;
};
/*------------------------------------------------------------------*/
/* делегат DeepEditSpinBox для ввода значений глубины взятия пробы  */
/* Нужен только для того, чтобы перед началом редактирования        */
/* проверить, а можно ли редактировать данную пробу?                */
/*------------------------------------------------------------------*/
class DeepEditSpinBoxDelegate : public QStyledItemDelegate
{
public:
    DeepEditSpinBoxDelegate (QObject *parent = 0);

    QWidget *createEditor  (QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const; // создаем редактор делегата - это наш spinbox
    void     setEditorData (QWidget *editor, const QModelIndex &index) const;                                     // устанавливаем данные в редакторе
    void     setModelData  (QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const;          // а здесь данные из редактора передаем уже обратно в модель
    void     paint         (QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const;
};
/*------------------------------------------------------------------*/
/* делегат ProbaNameSpinBox для ввода названия пробы                */
/* Нужен только для того, чтобы перед началом редактирования        */
/* проверить, а можно ли редактировать данную пробу?                */
/*------------------------------------------------------------------*/
class ProbaNameEditDelegate : public QStyledItemDelegate
{
public:
    ProbaNameEditDelegate (QObject *parent = 0);

    QWidget *createEditor  (QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const; // создаем редактор делегата - это наш spinbox
    void     setEditorData (QWidget *editor, const QModelIndex &index) const;                                     // устанавливаем данные в редакторе
    void     setModelData  (QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const;          // а здесь данные из редактора передаем уже обратно в модель
    void     paint         (QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const;
};
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/


#endif // WIDGETTWOPANELS_H
