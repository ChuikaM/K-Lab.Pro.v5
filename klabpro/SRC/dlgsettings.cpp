#include "dlgsettings.h"
#include "ui_dlgsettings.h"
#include <QFileDialog>
#include <QInputDialog>
#include <QMessageBox>
//#include "treportwidget.h"

DlgSettings :: DlgSettings (QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DlgSettings)
{
    ui->setupUi(this);

    setWindowTitle ("Настройки");

    pDM = 0;

    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    QString UserAgreementKeyname = "UserAgreement";
    QString ChkShowButtonsStatusKeyname = "ChkShowButtonsStatus";
    bool hasData = settings.contains(UserAgreementKeyname) &&
                   settings.contains(ChkShowButtonsStatusKeyname);
    if(hasData)
    {
        bool hasUserAgreement = settings.value(UserAgreementKeyname).toBool();
        bool chkShowButtonsStatus = settings.value(ChkShowButtonsStatusKeyname).toBool();
        bool state = hasUserAgreement && chkShowButtonsStatus;
        ui->chkShowButtons->setChecked(state);
    }

    QObject :: connect (ui->buttonBox, SIGNAL(clicked(QAbstractButton*)), this, SLOT(SlotOkCancelPressed(QAbstractButton*)));
/*
    TReportWidget *tst_wgt = new TReportWidget (this);
    ui->grpSettingsReports->layout()->addWidget (tst_wgt);
*/
}

DlgSettings :: ~DlgSettings ()
{
    delete ui;
}


void DlgSettings :: SetDataManager (DataManagerPluginInterface *pDataManager)
{
    pDM = pDataManager;
    if (pDM == 0) return;

    // для открытой базы данных считываются и отображаются настройки
    // если ни одна база данных не открыта, выводится соответствующее сообщение
    // а настройки, относящиеся к БД скрываются
    bool db_opened = false;
    if (pDM->IsConnectedDB())
    {
        db_opened = true;
        ui->edtDBPathToFileArchieve->setText (pDM->GetFileArchieveDirPath());
        ui->edtDBPathToReports     ->setText (pDM->GetReportsDirPath     ());
    }
    ui->lblDBNotOpened              ->setVisible (!db_opened);
    ui->lblTitleDBPathToFileArchieve->setVisible ( db_opened);
    ui->edtDBPathToFileArchieve     ->setVisible ( db_opened);
    ui->btnDBPathToFileArchieve     ->setVisible ( db_opened);

    ui->lblDBNotOpened_2            ->setVisible (!db_opened);
    ui->lblTitleDBPathToReports     ->setVisible ( db_opened);
    ui->edtDBPathToReports          ->setVisible ( db_opened);
    ui->btnDBPathToReports          ->setVisible ( db_opened);
}

void DlgSettings :: on_btnDBPathToFileArchieve_clicked ()
{
    ui->edtDBPathToFileArchieve->setText (QFileDialog :: getExistingDirectory ());
}

void DlgSettings :: on_btnDBPathToReports_clicked      ()
{
    ui->edtDBPathToReports    ->setText (QFileDialog :: getExistingDirectory ());
}

void DlgSettings :: SlotOkCancelPressed (QAbstractButton *argBut)
{
    if (ui->buttonBox->standardButton(argBut) == QDialogButtonBox::Ok)
    {
        SaveData ();
    }
    accept ();
}

void DlgSettings :: SaveData ()
{
    if (!pDM) return;
    if (pDM->IsConnectedDB()) pDM->SetFileArchieveDirPath (ui->edtDBPathToFileArchieve->text());
    if (pDM->IsConnectedDB()) pDM->SetReportsDirPath      (ui->edtDBPathToReports     ->text());
}


void DlgSettings::on_chkShowButtons_clicked()
{
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    QString UserAgreementKeyname = "UserAgreement";
    QString ChkShowButtonsStatusKeyname = "ChkShowButtonsStatus";

    settings.setValue(ChkShowButtonsStatusKeyname, ui->chkShowButtons->isChecked());
    bool AgreeWithUserAgreement = false;
    if(settings.contains(UserAgreementKeyname))
    {
        AgreeWithUserAgreement = settings.value(UserAgreementKeyname).toBool();
    }
    if(AgreeWithUserAgreement) return;

    ui->chkShowButtons->setChecked(false);
    bool ok = false;
    QString password = QInputDialog::getText(this,  tr("Разблокировка доступа на показ кнопок"),
                                             tr("Введите полученный пароль:"), QLineEdit::Password,
                                             tr(""), &ok);
    if (ok)
    {
        if (password == "eXkKVNndYTQyNz6t") ok = true;
        else ok = false;

        settings.setValue(UserAgreementKeyname, ok);
        settings.setValue(ChkShowButtonsStatusKeyname, ok);
        ui->chkShowButtons->setChecked(ok);
        if (!ok) QMessageBox::warning(this, "Неверный пароль", "Вы ввели неверный пароль!");
    }
}

