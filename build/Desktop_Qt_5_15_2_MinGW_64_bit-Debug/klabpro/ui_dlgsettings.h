/********************************************************************************
** Form generated from reading UI file 'dlgsettings.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DLGSETTINGS_H
#define UI_DLGSETTINGS_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QToolButton>

QT_BEGIN_NAMESPACE

class Ui_DlgSettings
{
public:
    QGridLayout *gridLayout_2;
    QGroupBox *grpSettingsDB;
    QGridLayout *gridLayout;
    QLineEdit *edtDBPathToFileArchieve;
    QLabel *lblTitleDBPathToFileArchieve;
    QToolButton *btnDBPathToFileArchieve;
    QLabel *lblDBNotOpened;
    QGroupBox *grpSettingsReports;
    QGridLayout *gridLayout_3;
    QLineEdit *edtDBPathToReports;
    QLabel *lblTitleDBPathToReports;
    QToolButton *btnDBPathToReports;
    QLabel *lblDBNotOpened_2;
    QDialogButtonBox *buttonBox;
    QLabel *label;
    QGroupBox *groupBox;
    QHBoxLayout *horizontalLayout;
    QCheckBox *chkShowButtons;
    QSpacerItem *horizontalSpacer;

    void setupUi(QDialog *DlgSettings)
    {
        if (DlgSettings->objectName().isEmpty())
            DlgSettings->setObjectName(QString::fromUtf8("DlgSettings"));
        DlgSettings->resize(640, 398);
        gridLayout_2 = new QGridLayout(DlgSettings);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        grpSettingsDB = new QGroupBox(DlgSettings);
        grpSettingsDB->setObjectName(QString::fromUtf8("grpSettingsDB"));
        gridLayout = new QGridLayout(grpSettingsDB);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        edtDBPathToFileArchieve = new QLineEdit(grpSettingsDB);
        edtDBPathToFileArchieve->setObjectName(QString::fromUtf8("edtDBPathToFileArchieve"));

        gridLayout->addWidget(edtDBPathToFileArchieve, 1, 1, 1, 1, Qt::AlignVCenter);

        lblTitleDBPathToFileArchieve = new QLabel(grpSettingsDB);
        lblTitleDBPathToFileArchieve->setObjectName(QString::fromUtf8("lblTitleDBPathToFileArchieve"));

        gridLayout->addWidget(lblTitleDBPathToFileArchieve, 1, 0, 1, 1);

        btnDBPathToFileArchieve = new QToolButton(grpSettingsDB);
        btnDBPathToFileArchieve->setObjectName(QString::fromUtf8("btnDBPathToFileArchieve"));

        gridLayout->addWidget(btnDBPathToFileArchieve, 1, 2, 1, 1);

        lblDBNotOpened = new QLabel(grpSettingsDB);
        lblDBNotOpened->setObjectName(QString::fromUtf8("lblDBNotOpened"));
        QFont font;
        font.setPointSize(10);
        lblDBNotOpened->setFont(font);
        lblDBNotOpened->setStyleSheet(QString::fromUtf8("color: rgb(170, 0, 0);"));

        gridLayout->addWidget(lblDBNotOpened, 0, 0, 1, 3);


        gridLayout_2->addWidget(grpSettingsDB, 1, 0, 1, 1);

        grpSettingsReports = new QGroupBox(DlgSettings);
        grpSettingsReports->setObjectName(QString::fromUtf8("grpSettingsReports"));
        gridLayout_3 = new QGridLayout(grpSettingsReports);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        edtDBPathToReports = new QLineEdit(grpSettingsReports);
        edtDBPathToReports->setObjectName(QString::fromUtf8("edtDBPathToReports"));

        gridLayout_3->addWidget(edtDBPathToReports, 1, 1, 1, 1, Qt::AlignVCenter);

        lblTitleDBPathToReports = new QLabel(grpSettingsReports);
        lblTitleDBPathToReports->setObjectName(QString::fromUtf8("lblTitleDBPathToReports"));

        gridLayout_3->addWidget(lblTitleDBPathToReports, 1, 0, 1, 1);

        btnDBPathToReports = new QToolButton(grpSettingsReports);
        btnDBPathToReports->setObjectName(QString::fromUtf8("btnDBPathToReports"));

        gridLayout_3->addWidget(btnDBPathToReports, 1, 2, 1, 1);

        lblDBNotOpened_2 = new QLabel(grpSettingsReports);
        lblDBNotOpened_2->setObjectName(QString::fromUtf8("lblDBNotOpened_2"));
        lblDBNotOpened_2->setFont(font);
        lblDBNotOpened_2->setStyleSheet(QString::fromUtf8("color: rgb(170, 0, 0);"));

        gridLayout_3->addWidget(lblDBNotOpened_2, 0, 0, 1, 3);


        gridLayout_2->addWidget(grpSettingsReports, 2, 0, 1, 1);

        buttonBox = new QDialogButtonBox(DlgSettings);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);

        gridLayout_2->addWidget(buttonBox, 4, 0, 1, 1);

        label = new QLabel(DlgSettings);
        label->setObjectName(QString::fromUtf8("label"));
        QFont font1;
        font1.setPointSize(12);
        label->setFont(font1);
        label->setAlignment(Qt::AlignCenter);

        gridLayout_2->addWidget(label, 0, 0, 1, 1);

        groupBox = new QGroupBox(DlgSettings);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        horizontalLayout = new QHBoxLayout(groupBox);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        chkShowButtons = new QCheckBox(groupBox);
        chkShowButtons->setObjectName(QString::fromUtf8("chkShowButtons"));
        chkShowButtons->setLayoutDirection(Qt::RightToLeft);
        chkShowButtons->setTristate(false);

        horizontalLayout->addWidget(chkShowButtons);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);


        gridLayout_2->addWidget(groupBox, 3, 0, 1, 1);


        retranslateUi(DlgSettings);
        QObject::connect(buttonBox, SIGNAL(accepted()), DlgSettings, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), DlgSettings, SLOT(reject()));

        QMetaObject::connectSlotsByName(DlgSettings);
    } // setupUi

    void retranslateUi(QDialog *DlgSettings)
    {
        DlgSettings->setWindowTitle(QCoreApplication::translate("DlgSettings", "Dialog", nullptr));
        grpSettingsDB->setTitle(QCoreApplication::translate("DlgSettings", "\320\235\320\260\321\201\321\202\321\200\320\276\320\271\320\272\320\270 \321\202\320\265\320\272\321\203\321\211\320\265\320\271 \320\261\320\260\320\267\321\213 \320\264\320\260\320\275\320\275\321\213\321\205", nullptr));
        lblTitleDBPathToFileArchieve->setText(QCoreApplication::translate("DlgSettings", "\320\232\320\260\321\202\320\260\320\273\320\276\320\263 \321\205\321\200\320\260\320\275\320\265\320\275\320\270\321\217 \321\204\320\260\320\271\320\273\320\276\320\262\320\276\320\263\320\276 \320\260\321\200\321\205\320\270\320\262\320\260", nullptr));
        btnDBPathToFileArchieve->setText(QCoreApplication::translate("DlgSettings", "\320\222\321\213\320\261\321\200\320\260\321\202\321\214 \320\277\320\260\320\277\320\272\321\203", nullptr));
        lblDBNotOpened->setText(QCoreApplication::translate("DlgSettings", "\320\221\320\220\320\227\320\220 \320\224\320\220\320\235\320\235\320\253\320\245 \320\235\320\225 \320\236\320\242\320\232\320\240\320\253\320\242\320\220", nullptr));
        grpSettingsReports->setTitle(QCoreApplication::translate("DlgSettings", "\320\235\320\260\321\201\321\202\321\200\320\276\320\271\320\272\320\270 \321\205\321\200\320\260\320\275\320\270\320\273\320\270\321\211\320\260 \320\276\321\202\321\207\321\221\321\202\320\276\320\262", nullptr));
        lblTitleDBPathToReports->setText(QCoreApplication::translate("DlgSettings", "\320\232\320\260\321\202\320\260\320\273\320\276\320\263 \321\205\321\200\320\260\320\275\320\265\320\275\320\270\321\217 \320\276\321\202\321\207\321\221\321\202\320\276\320\262", nullptr));
        btnDBPathToReports->setText(QCoreApplication::translate("DlgSettings", "\320\222\321\213\320\261\321\200\320\260\321\202\321\214 \320\277\320\260\320\277\320\272\321\203", nullptr));
        lblDBNotOpened_2->setText(QCoreApplication::translate("DlgSettings", "\320\221\320\220\320\227\320\220 \320\224\320\220\320\235\320\235\320\253\320\245 \320\235\320\225 \320\236\320\242\320\232\320\240\320\253\320\242\320\220", nullptr));
        label->setText(QCoreApplication::translate("DlgSettings", "\320\235\320\260\321\201\321\202\321\200\320\276\320\271\320\272\320\270 \320\277\321\200\320\276\320\263\321\200\320\260\320\274\320\274\321\213", nullptr));
        groupBox->setTitle(QCoreApplication::translate("DlgSettings", "\320\235\320\260\321\201\321\202\321\200\320\276\320\271\320\272\320\270 \320\264\320\260\320\275\320\275\321\213\321\205 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202\320\260", nullptr));
        chkShowButtons->setText(QCoreApplication::translate("DlgSettings", "\320\224\320\276\320\277\320\276\320\273\320\275\320\270\321\202\320\265\320\273\321\214\320\275\321\213\320\271 \321\204\321\203\320\275\321\206\320\270\320\276\320\275\320\260\320\273", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DlgSettings: public Ui_DlgSettings {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DLGSETTINGS_H
