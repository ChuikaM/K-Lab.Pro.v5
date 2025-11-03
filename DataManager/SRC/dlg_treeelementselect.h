#ifndef DIALOGTREEELEMENTSELECT_H
#define DIALOGTREEELEMENTSELECT_H

#include <QDialog>
#include "datamanager.h"
#include "datatreemodel.h"

namespace Ui {
class DialogTreeElementSelect;
}

class DialogTreeElementSelect : public QDialog
{
    Q_OBJECT

public:
    explicit DialogTreeElementSelect(QWidget *parent = 0);
    ~DialogTreeElementSelect();

    void SetDataManager (TDataManager *pDM);
    void SetModeObject    ();
    void SetModeSkvazhina ();
    void SetModeProba     ();
    void SetModeObrazec   ();

    QModelIndex GetModelIndexObject    () {return ModelIndexObject   ;}
    QModelIndex GetModelIndexSkvazhina () {return ModelIndexSkvazhina;}
    QModelIndex GetModelIndexProba     () {return ModelIndexProba    ;}
    QModelIndex GetModelIndexObrazec   () {return ModelIndexObrazec  ;}

private slots:
    void SlotSelectChanged ();
    void SlotOnObjectSelect    (const TDBTableRecordObject    &);
    void SlotOnSkvazhinaSelect (const TDBTableRecordSkvazhina &);
    void SlotOnProbaSelect     (const TDBTableRecordProba     &);
    void SlotOnObrazecSelect   (const TDBTableRecordObrazec   &);

    void on_btnOk_clicked();

    void on_btnCancel_clicked();

    void SlotAdjustSize () {this->adjustSize ();}

private:
    Ui::DialogTreeElementSelect *ui;

    TDataManager *pDM;

    TDataBaseTreeNodeType WantedNodeType;

    QModelIndex ModelIndexObject   ;
    QModelIndex ModelIndexSkvazhina;
    QModelIndex ModelIndexProba    ;
    QModelIndex ModelIndexObrazec  ;

    QWidget *pWidgetFilter ;
    QWidget *pWidgetView   ;
    QWidget *pWidgetButtons;

    QModelIndex GetSelectedIndex ();
    void FillSelectedIndexes ();
};

#endif // DIALOGTREEELEMENTSELECT_H
