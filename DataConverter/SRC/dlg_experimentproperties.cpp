#include "dlg_experimentproperties.h"
#include "ui_dlg_experimentproperties.h"


DialogExperimentProperties :: DialogExperimentProperties (QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogExperimentProperties)
{
    ui->setupUi(this);

    setWindowTitle ("Свойства эксперимента");

    //  Настройки трёхосного сжатия скрыты, потому что сейчас единственный
    //  настраиваемый параметр - sigma3 читаются прямо из файла,
    //  но, может быть, ещё возникнут случаи, когда это понадобится
    ui->grpPRS3->hide ();

    QMetaObject :: invokeMethod (this, "SlotAdjustSize"    , Qt::QueuedConnection);
}

DialogExperimentProperties ::~DialogExperimentProperties ()
{
    delete ui;
}


void DialogExperimentProperties :: SetSpecimenSizes (double  argHeight, double  argDiameter)
{
    ui->spnSpecimenHeight  ->setValue (argHeight  );
    ui->spnSpecimenDiameter->setValue (argDiameter);
}
void DialogExperimentProperties :: GetSpecimenSizes (double &argHeight, double &argDiameter)
{
    argHeight   = ui->spnSpecimenHeight  ->value ();
    argDiameter = ui->spnSpecimenDiameter->value ();
}

void DialogExperimentProperties :: SetPRS3Properties (double  Sigma3)
{
    ui->spnPRS3Sigma3->setValue (Sigma3);
}
void DialogExperimentProperties :: GetPRS3Properties (double &Sigma3)
{
    Sigma3 = ui->spnPRS3Sigma3->value ();
}


void DialogExperimentProperties :: SetCMPRSProperties (int  FiltrationType)
{
    ui->spnCMPRSFiltrType->setValue (FiltrationType);
}
void DialogExperimentProperties :: GetCMPRSProperties (int &FiltrationType)
{
    FiltrationType = ui->spnCMPRSFiltrType->value ();
}
