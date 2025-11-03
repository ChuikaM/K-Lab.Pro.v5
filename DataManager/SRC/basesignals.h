/**
  ******************************************************************
  * @file    basesignals.h
  * @author  Kamenika-Lab
  * @version 0.2
  * @date    first commit: 02.02.2022
  * @date    last update : 02.02.2022
  * @brief   K-Lab.Pro
  * @details main signals definitions for interface use
  ******************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2017-2022 ProgressGeo</center></h2>
  * All rights reserved
  *
  ******************************************************************
  */

#ifndef BASESIGNALS_H
#define BASESIGNALS_H

#include <QtCore>
#include <QWidget>

#include "basestruct.h"


/*------------------------------------------------------------------*/
/** @class Класс TBaseSignals предназначен для передачи из Plugin
 *         сигналов о различных событиях
 */
class TBaseSignals : public QObject
{
Q_OBJECT
public:
    explicit TBaseSignals (               ) : QObject(0     ) {}
    explicit TBaseSignals (QWidget *parent) : QObject(parent) {}
            ~TBaseSignals (               )                   {}
signals:

    void SignalDataOpened ();
    void SignalDataClosed ();
/*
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

    void SignalItemSelectedObject   (const TBaseRecordObject   &);
    void SignalItemSelectedBorehole (const TBaseRecordBorehole &);
    void SignalItemSelectedMonolith (const TBaseRecordMonolith &);
    void SignalItemSelectedSpecimen (const TBaseRecordSpecimen &);
*/
    // сигнал образец выбран с помощью кнопки "выбрать образец"
//  void SignalObrazecSelectedByButton (const TDBTableRecordObrazec   &);
    void SignalObrazecSelectedByButton (const TBaseRecordSpecimen  &);

public:

    void EmitSignalObrazecSelectedByButton (const TBaseRecordSpecimen &aSpecimen)
    {
        emit SignalObrazecSelectedByButton (aSpecimen);
    }

private:
    int tmp;
};



#endif /* BASESIGNALS_H */
