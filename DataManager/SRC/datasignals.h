#ifndef DBSIGNALS_H
#define DBSIGNALS_H

#ifndef PREP_FOR_DOC

#include <QtCore>
#include <QWidget>

#endif /* PREP_FOR_DOC */

#include "datatablestruct.h"

/*------------------------------------------------------------------*/
/** @class Класс DBSignals предназначен для передачи из Plugin
 *         сигналов о различных событиях базы данных
 */
class TDBSignals : public QObject
{
Q_OBJECT
public:
    explicit TDBSignals (               ) : QObject(0     ) {}
    explicit TDBSignals (QWidget *parent) : QObject(parent) {}
            ~TDBSignals (               )                   {}
signals:
/*
    void SignalDBOpened (); ///< Сигнал о том, что произошло открытие базы данных
    void SignalDBClosed (); ///< Сигнал о том, что произошло закрытие базы данных
*/
    void SignalDataOpened ();
    void SignalDataClosed ();

    void SignalAddedRecObject      ();
    void SignalAddedRecSkvazhina   ();
    void SignalAddedRecProba       ();
    void SignalAddedRecObrazec     ();
    void SignalAddedRecExperimentMetaData ();

    void SignalDeletedRecObject    ();
    void SignalDeletedRecSkvazhini ();
    void SignalDeletedRecProba     ();
    void SignalDeletedRecObrazec   ();
    void SignalDeletedRecExperimentMetaData ();

    void SignalUpdatedRecObject    ();
    void SignalUpdatedRecSkvazhini ();
    void SignalUpdatedRecProba     ();
    void SignalUpdatedRecObrazec   ();
    void SignalUpdatedRecExperimentMetaData ();

    void SignalReadedRecObject     ();
    void SignalReadedRecSkvazhini  ();
    void SignalReadedRecProba      ();
    void SignalReadedRecObrazec    ();
    void SignalReadedRecExperimentMetaData ();
/*
    void SignalTreeModelOpened (); ///< Сигнал о том, что была открыта (переоткрыта) древовидная модель
    void SignalTreeModelClosed (); ///< Сигнал о том, что была закрыта               древовидная модель
*/
    void SignalDataChangedObject    ();
    void SignalDataChangedSkvazhini ();
    void SignalDataChangedProba     ();
    void SignalDataChangedObrazec   ();
    void SignalDataChangedExperimentMetaData ();

    void SignalItemSelected ();
    void SignalItemSelectedObject    (const TDBTableRecordObject    &);
    void SignalItemSelectedSkvazhina (const TDBTableRecordSkvazhina &);
    void SignalItemSelectedProba     (const TDBTableRecordProba     &);
    void SignalItemSelectedObrazec   (const TDBTableRecordObrazec   &);
/*
    void SignalItemSelectedObject   (const TBaseRecordObject   &);
    void SignalItemSelectedBorehole (const TBaseRecordBorehole &);
    void SignalItemSelectedMonolith (const TBaseRecordMonolith &);
    void SignalItemSelectedSpecimen (const TBaseRecordSpecimen &);
*/
    // сигнал образец выбран с помощью кнопки "выбрать образец"
    void SignalObrazecSelectedByButton (const TDBTableRecordObrazec   &);

#ifdef __DELETED_FRAGMENT__
    void SignalItemSelectedExperimentMetaData (const TDBTableRecordExperimentMetaData &);
#endif /*__DELETED_FRAGMENT__*/

private:
    int tmp;
};


#endif // DBSIGNALS_H
