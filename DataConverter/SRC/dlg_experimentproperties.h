#ifndef DLG_EXPERIMENTPROPERTIES_H
#define DLG_EXPERIMENTPROPERTIES_H

#include <QDialog>

namespace Ui {
class DialogExperimentProperties;
}

class DialogExperimentProperties : public QDialog
{
    Q_OBJECT

public:
    explicit DialogExperimentProperties(QWidget *parent = 0);
    ~DialogExperimentProperties();

    void SetSpecimenSizes (double  argHeight, double  argDiameter);
    void GetSpecimenSizes (double &argHeight, double &argDiameter);

    void SetPRS3Properties (double  Sigma3);
    void GetPRS3Properties (double &Sigma3);

    void SetCMPRSProperties (int  FiltrationType);
    void GetCMPRSProperties (int &FiltrationType);

private:
    Ui::DialogExperimentProperties *ui;

private slots:

    void SlotAdjustSize () {this->adjustSize ();}
};

#endif // DLG_EXPERIMENTPROPERTIES_H
