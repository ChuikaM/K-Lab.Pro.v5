#ifndef DLG_REPORT_TEMPLATE_EDIT_MSWORD_H
#define DLG_REPORT_TEMPLATE_EDIT_MSWORD_H

#include <QDialog>

namespace Ui {
class TDialog_ReportTemplateEdit;
}

class TDialog_ReportTemplateEdit : public QDialog
{
    Q_OBJECT

public:
    explicit TDialog_ReportTemplateEdit(QWidget *parent = 0);
    ~TDialog_ReportTemplateEdit();

private:
    Ui::TDialog_ReportTemplateEdit *ui;
};

#endif // DLG_REPORT_TEMPLATE_EDIT_MSWORD_H
