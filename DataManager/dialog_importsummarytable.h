#ifndef DIALOG_IMPORTSUMMARYTABLE_H
#define DIALOG_IMPORTSUMMARYTABLE_H

#include <QDialog>
#include <QFrame>
#include <QLabel>
#include <QEvent>
#include <QClipboard>

namespace Ui {
class Dialog_importSummaryTable;
}

class Dialog_importSummaryTable : public QDialog
{
    Q_OBJECT

public:
    explicit Dialog_importSummaryTable(QWidget *parent = nullptr);
    ~Dialog_importSummaryTable();

    //bool GetResult (QVector <DataPoint_OedometricCompression> &PointsList);

public slots:
    virtual void keyPressEvent (QKeyEvent *event);

protected:
    //virtual void resizeEvent (QResizeEvent *);

private:
    //void ClearTable ();
    void PasteFromBuffer();

    //QList <TExperimentParamNames::TParamID> HeadersType;
    //void SetHeaderType (int ColNo, TExperimentParamNames::TParamID ParamID);
    //TExperimentParamNames::TParamID GetHeaderType (int ColNo);

    //QFrame *pFrameHint;
    //QLabel *pLabelHint;

private slots:
    //void SlotOnRowSelection ();
    //void on_btnDelRows_clicked();
    //void SlotColumnTypeSelect (int ColIdx);
    //void SlotCenterTheHintText ();

private:
    Ui::Dialog_importSummaryTable *ui;
};

#endif // DIALOG_IMPORTSUMMARYTABLE_H
