/********************************************************************************
** Form generated from reading UI file 'reportparamsgruntparamnamedialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_REPORTPARAMSGRUNTPARAMNAMEDIALOG_H
#define UI_REPORTPARAMSGRUNTPARAMNAMEDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>

QT_BEGIN_NAMESPACE

class Ui_ReportParamsGruntParamNameDialog
{
public:
    QGridLayout *gridLayout_3;
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QLabel *lblParamName;
    QGroupBox *groupBox_2;
    QGridLayout *gridLayout_2;
    QLineEdit *edtParamName;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *ReportParamsGruntParamNameDialog)
    {
        if (ReportParamsGruntParamNameDialog->objectName().isEmpty())
            ReportParamsGruntParamNameDialog->setObjectName(QString::fromUtf8("ReportParamsGruntParamNameDialog"));
        ReportParamsGruntParamNameDialog->resize(400, 196);
        gridLayout_3 = new QGridLayout(ReportParamsGruntParamNameDialog);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        groupBox = new QGroupBox(ReportParamsGruntParamNameDialog);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        lblParamName = new QLabel(groupBox);
        lblParamName->setObjectName(QString::fromUtf8("lblParamName"));
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(lblParamName->sizePolicy().hasHeightForWidth());
        lblParamName->setSizePolicy(sizePolicy);
        lblParamName->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(lblParamName, 0, 0, 1, 1);


        gridLayout_3->addWidget(groupBox, 0, 0, 1, 1);

        groupBox_2 = new QGroupBox(ReportParamsGruntParamNameDialog);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        gridLayout_2 = new QGridLayout(groupBox_2);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        edtParamName = new QLineEdit(groupBox_2);
        edtParamName->setObjectName(QString::fromUtf8("edtParamName"));

        gridLayout_2->addWidget(edtParamName, 0, 0, 1, 1);


        gridLayout_3->addWidget(groupBox_2, 1, 0, 1, 1);

        buttonBox = new QDialogButtonBox(ReportParamsGruntParamNameDialog);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);

        gridLayout_3->addWidget(buttonBox, 2, 0, 1, 1);


        retranslateUi(ReportParamsGruntParamNameDialog);
        QObject::connect(buttonBox, SIGNAL(accepted()), ReportParamsGruntParamNameDialog, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), ReportParamsGruntParamNameDialog, SLOT(reject()));

        QMetaObject::connectSlotsByName(ReportParamsGruntParamNameDialog);
    } // setupUi

    void retranslateUi(QDialog *ReportParamsGruntParamNameDialog)
    {
        ReportParamsGruntParamNameDialog->setWindowTitle(QCoreApplication::translate("ReportParamsGruntParamNameDialog", "Dialog", nullptr));
        groupBox->setTitle(QCoreApplication::translate("ReportParamsGruntParamNameDialog", "\320\222\320\270\320\264 \320\275\320\260\320\267\320\262\320\260\320\275\320\270\321\217 \320\277\320\260\321\200\320\260\320\274\320\265\321\202\321\200\320\260 \320\262 \320\276\321\202\321\207\321\221\321\202\320\265", nullptr));
        lblParamName->setText(QCoreApplication::translate("ReportParamsGruntParamNameDialog", "TextLabel", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("ReportParamsGruntParamNameDialog", "\321\202\320\265\320\272\321\201\321\202 \320\275\320\260\320\267\320\262\320\260\320\275\320\270\321\217 \320\277\320\260\321\200\320\260\320\274\320\265\321\202\321\200\320\260 (\320\262 \321\204\320\276\321\200\320\274\320\260\321\202\320\265 HTML)", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ReportParamsGruntParamNameDialog: public Ui_ReportParamsGruntParamNameDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_REPORTPARAMSGRUNTPARAMNAMEDIALOG_H
