#ifndef DLGUSERAGREEMENT_H
#define DLGUSERAGREEMENT_H

#include <QDialog>

namespace Ui {
class DlgUserAgreement;
}

class DlgUserAgreement : public QDialog
{
    Q_OBJECT

public:
    explicit DlgUserAgreement(QWidget *parent = nullptr);
    ~DlgUserAgreement();

private slots:
    void on_btnAgree_clicked();

    void on_btnCancel_clicked();

private:
    Ui::DlgUserAgreement *ui;
};

#endif // DLGUSERAGREEMENT_H
