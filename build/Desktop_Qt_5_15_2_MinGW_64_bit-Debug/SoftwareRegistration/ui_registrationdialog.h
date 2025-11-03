/********************************************************************************
** Form generated from reading UI file 'registrationdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_REGISTRATIONDIALOG_H
#define UI_REGISTRATIONDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_RegistrationDialog
{
public:
    QGridLayout *gridLayout;
    QGroupBox *groupBox;
    QGridLayout *gridLayout_2;
    QLabel *label;
    QVBoxLayout *verticalLayout;
    QLabel *label_2;
    QLineEdit *edtActivationCode;
    QLabel *label_3;
    QVBoxLayout *verticalLayout_2;
    QLabel *label_4;
    QLineEdit *edtCompCode;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *RegistrationDialog)
    {
        if (RegistrationDialog->objectName().isEmpty())
            RegistrationDialog->setObjectName(QString::fromUtf8("RegistrationDialog"));
        RegistrationDialog->resize(500, 324);
        gridLayout = new QGridLayout(RegistrationDialog);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        groupBox = new QGroupBox(RegistrationDialog);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        gridLayout_2 = new QGridLayout(groupBox);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        label = new QLabel(groupBox);
        label->setObjectName(QString::fromUtf8("label"));
        label->setAlignment(Qt::AlignCenter);

        gridLayout_2->addWidget(label, 0, 0, 1, 1);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        label_2 = new QLabel(groupBox);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        verticalLayout->addWidget(label_2);

        edtActivationCode = new QLineEdit(groupBox);
        edtActivationCode->setObjectName(QString::fromUtf8("edtActivationCode"));

        verticalLayout->addWidget(edtActivationCode);


        gridLayout_2->addLayout(verticalLayout, 1, 0, 1, 1);

        label_3 = new QLabel(groupBox);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setAlignment(Qt::AlignCenter);

        gridLayout_2->addWidget(label_3, 2, 0, 1, 1);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        label_4 = new QLabel(groupBox);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        verticalLayout_2->addWidget(label_4);

        edtCompCode = new QLineEdit(groupBox);
        edtCompCode->setObjectName(QString::fromUtf8("edtCompCode"));
        edtCompCode->setEnabled(true);
        edtCompCode->setReadOnly(true);

        verticalLayout_2->addWidget(edtCompCode);


        gridLayout_2->addLayout(verticalLayout_2, 3, 0, 1, 1);

        buttonBox = new QDialogButtonBox(groupBox);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);

        gridLayout_2->addWidget(buttonBox, 4, 0, 1, 1);


        gridLayout->addWidget(groupBox, 0, 0, 1, 1);


        retranslateUi(RegistrationDialog);
        QObject::connect(buttonBox, SIGNAL(accepted()), RegistrationDialog, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), RegistrationDialog, SLOT(reject()));

        QMetaObject::connectSlotsByName(RegistrationDialog);
    } // setupUi

    void retranslateUi(QDialog *RegistrationDialog)
    {
        RegistrationDialog->setWindowTitle(QCoreApplication::translate("RegistrationDialog", "Dialog", nullptr));
        groupBox->setTitle(QString());
        label->setText(QCoreApplication::translate("RegistrationDialog", "<html><head/><body><p><span style=\" font-weight:600;\">\320\222\320\275\320\270\320\274\320\260\320\275\320\270\320\265!</span><br/>\320\237\321\200\320\276\320\263\321\200\320\260\320\274\320\274\320\260 \320\275\320\265 \320\260\320\272\321\202\320\270\320\262\320\270\321\200\320\276\320\262\320\260\320\275\320\260 \320\264\320\273\321\217 \321\200\320\260\320\261\320\276\321\202\321\213 \320\275\320\260 \320\264\320\260\320\275\320\275\320\276\320\274 \320\272\320\276\320\274\320\277\321\214\321\216\321\202\320\265\321\200\320\265<br/>\320\224\320\273\321\217 \320\277\321\200\320\276\320\264\320\276\320\273\320\266\320\265\320\275\320\270\321\217 \321\200\320\260\320\261\320\276\321\202\321\213 \321\202\321\200\320\265\320\261\321\203\320\265\321\202\321\201\321\217 \320\262\320\262\320\265\321\201\321\202\320\270 \320\272\320\276\320\264 \320\260\320\272\321\202\320\270\320\262\320\260\321\206\320\270\320\270.<br/></p><p>\320\220\320\262\321\202\320\276\321\200\321\201\320\272\320\270\320\265 \320\277\321"
                        "\200\320\260\320\262\320\260 \320\267\320\260\321\211\320\270\321\211\320\265\320\275\321\213</p><p>\320\232\320\276\320\277\320\270\321\200\320\276\320\262\320\260\320\275\320\270\320\265 \320\270 \321\200\320\260\321\201\320\277\321\200\320\276\321\201\321\202\321\200\320\260\320\275\320\265\320\275\320\270\320\265 \320\264\320\260\320\275\320\275\320\276\320\263\320\276 \320\277\321\200\320\276\320\263\321\200\320\260\320\274\320\274\320\275\320\276\320\263\320\276 \320\276\320\261\320\265\321\201\320\277\320\265\321\207\320\265\320\275\320\270\321\217 \320\267\320\260\320\277\321\200\320\265\321\211\320\265\320\275\320\276</p><p><br/></p></body></html>", nullptr));
        label_2->setText(QCoreApplication::translate("RegistrationDialog", "\320\232\320\276\320\264 \320\260\320\272\321\202\320\270\320\262\320\260\321\206\320\270\320\270:", nullptr));
        label_3->setText(QCoreApplication::translate("RegistrationDialog", "<html><head/><body><p align=\"center\">\320\247\321\202\320\276\320\261\321\213 \320\277\320\276\320\273\321\203\321\207\320\270\321\202\321\214 \320\272\320\276\320\264 \320\260\320\272\321\202\320\270\320\262\320\260\321\206\320\270\320\270, \320\276\321\202\320\277\321\200\320\260\320\262\321\214\321\202\320\265 \320\277\321\200\320\276\320\270\320\267\320\262\320\276\320\264\320\270\321\202\320\265\320\273\321\216 \320\272\320\276\320\264 \320\277\321\200\320\270\320\262\321\217\320\267\320\272\320\270</p></body></html>", nullptr));
        label_4->setText(QCoreApplication::translate("RegistrationDialog", "\320\232\320\276\320\264 \320\277\321\200\320\270\320\262\321\217\320\267\320\272\320\270:", nullptr));
    } // retranslateUi

};

namespace Ui {
    class RegistrationDialog: public Ui_RegistrationDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_REGISTRATIONDIALOG_H
