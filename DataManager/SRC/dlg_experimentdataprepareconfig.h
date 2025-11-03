#ifndef DLG_EXPERIMENTDATAPREPARECONFIG_H
#define DLG_EXPERIMENTDATAPREPARECONFIG_H

#include <QDialog>

#include <QAbstractButton>

namespace Ui {
class DialogExperimentDataPrepareConfig;
}

class DialogExperimentDataPrepareConfig : public QDialog
{
    Q_OBJECT

public:
    explicit DialogExperimentDataPrepareConfig(QWidget *parent = 0);
    ~DialogExperimentDataPrepareConfig();

private:
    Ui::DialogExperimentDataPrepareConfig *ui;

    QString Permissions;

private slots:
    void ShowCurrentSettings ();
    void SaveAndExit ();
    void Exit ();
    void on_pushButton_clicked();
    void on_btnDefaultValues_clicked();

    void SlotAdjustSize () {this->adjustSize ();}
    void on_buttonBox_clicked(QAbstractButton *button);
};

#endif // DLG_EXPERIMENTDATAPREPARECONFIG_H
