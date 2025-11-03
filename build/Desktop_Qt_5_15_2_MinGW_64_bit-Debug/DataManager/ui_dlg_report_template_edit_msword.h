/********************************************************************************
** Form generated from reading UI file 'dlg_report_template_edit_msword.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DLG_REPORT_TEMPLATE_EDIT_MSWORD_H
#define UI_DLG_REPORT_TEMPLATE_EDIT_MSWORD_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QListWidget>

QT_BEGIN_NAMESPACE

class Ui_TDialog_ReportTemplateEdit
{
public:
    QGridLayout *gridLayout_2;
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QListWidget *listWidget;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *TDialog_ReportTemplateEdit)
    {
        if (TDialog_ReportTemplateEdit->objectName().isEmpty())
            TDialog_ReportTemplateEdit->setObjectName(QString::fromUtf8("TDialog_ReportTemplateEdit"));
        TDialog_ReportTemplateEdit->resize(434, 339);
        gridLayout_2 = new QGridLayout(TDialog_ReportTemplateEdit);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        groupBox = new QGroupBox(TDialog_ReportTemplateEdit);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        listWidget = new QListWidget(groupBox);
        listWidget->setObjectName(QString::fromUtf8("listWidget"));

        gridLayout->addWidget(listWidget, 0, 0, 1, 1);


        gridLayout_2->addWidget(groupBox, 0, 0, 1, 1);

        buttonBox = new QDialogButtonBox(TDialog_ReportTemplateEdit);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);

        gridLayout_2->addWidget(buttonBox, 1, 0, 1, 1);


        retranslateUi(TDialog_ReportTemplateEdit);
        QObject::connect(buttonBox, SIGNAL(accepted()), TDialog_ReportTemplateEdit, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), TDialog_ReportTemplateEdit, SLOT(reject()));

        QMetaObject::connectSlotsByName(TDialog_ReportTemplateEdit);
    } // setupUi

    void retranslateUi(QDialog *TDialog_ReportTemplateEdit)
    {
        TDialog_ReportTemplateEdit->setWindowTitle(QCoreApplication::translate("TDialog_ReportTemplateEdit", "Dialog", nullptr));
        groupBox->setTitle(QCoreApplication::translate("TDialog_ReportTemplateEdit", "\320\241\320\277\320\270\321\201\320\276\320\272 \320\276\321\202\321\207\321\221\321\202\320\275\321\213\321\205 \320\277\320\260\321\200\320\260\320\274\320\265\321\202\321\200\320\276\320\262", nullptr));
    } // retranslateUi

};

namespace Ui {
    class TDialog_ReportTemplateEdit: public Ui_TDialog_ReportTemplateEdit {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DLG_REPORT_TEMPLATE_EDIT_MSWORD_H
