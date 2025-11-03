#ifndef DIALOGMETADATAPRS3_SIGMA3QUESTION_H
#define DIALOGMETADATAPRS3_SIGMA3QUESTION_H

#include <QDialog>

namespace Ui {
class DialogMetaDataPrs3_Sigma3Question;
}

class DialogMetaDataPrs3_Sigma3Question : public QDialog
{
    Q_OBJECT

public:
    explicit DialogMetaDataPrs3_Sigma3Question(QWidget *parent = 0);
    ~DialogMetaDataPrs3_Sigma3Question();

    typedef enum TChoice
    {
        choiceRECALC_DEVIATOR = 1,
        choiceRECALC_SIGMA1   = 2,
        choiceCANCEL          = 3,
        choiceStub = 0
    }
    TChoice;

    TChoice GetChoice () {return Choice;}

private slots:
    void on_rbtRecalcDeviator_toggled(bool checked);

    void on_rbtRecalcSigma1_toggled(bool checked);

    void on_rbtCancel_toggled(bool checked);

    void SlotAdjustSize () {this->adjustSize ();}

private:
    Ui::DialogMetaDataPrs3_Sigma3Question *ui;

    TChoice Choice;

    void SetChoiceRecalcDeviator ();
    void SetChoiceRecalcSigma1   ();
    void SetChoiceCancel         ();
};

#endif // DIALOGMETADATAPRS3_SIGMA3QUESTION_H
