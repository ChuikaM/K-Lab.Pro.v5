#include "dlg_report_template_edit_msword.h"
#include "ui_dlg_report_template_edit_msword.h"
#include <QListWidgetItem>
#include <QClipboard>
#include "datamanager.h"

TDialog_ReportTemplateEdit::TDialog_ReportTemplateEdit(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::TDialog_ReportTemplateEdit)
{
    ui->setupUi(this);
    setWindowTitle ("Правка файла шаблона");

    // сделать окно находящимся поверх всех других окон
//  this->setWindowFlags(Qt::WindowStaysOnTopHint);

    // Заполнение списка доступных тегов
    for (int i=0; i<TDataManager::ReportTemplateFileTags.count(); i++)
    {
        QListWidgetItem* listItem1 = new QListWidgetItem (TDataManager::ReportTemplateFileTags[i].Description);

        listItem1->setData (Qt::UserRole, QVariant(TDataManager::ReportTemplateFileTags[i].Code));

        ui->listWidget->addItem (listItem1);
    }

    this->setWindowFlags (Qt::WindowStaysOnTopHint);
}

TDialog_ReportTemplateEdit::~TDialog_ReportTemplateEdit()
{
    delete ui;
}
