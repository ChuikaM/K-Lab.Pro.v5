/********************************************************************************
** Form generated from reading UI file 'dlg_experimentproperties.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DLG_EXPERIMENTPROPERTIES_H
#define UI_DLG_EXPERIMENTPROPERTIES_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>

QT_BEGIN_NAMESPACE

class Ui_DialogExperimentProperties
{
public:
    QGridLayout *gridLayout_3;
    QGroupBox *grpSpeciimenSizes;
    QGridLayout *gridLayout;
    QLabel *label_2;
    QDoubleSpinBox *spnSpecimenHeight;
    QLabel *label_3;
    QDoubleSpinBox *spnSpecimenDiameter;
    QGroupBox *grpPRS3;
    QGridLayout *gridLayout_2;
    QLabel *label_4;
    QDoubleSpinBox *spnPRS3Sigma3;
    QDialogButtonBox *buttonBox;
    QLabel *label;
    QGroupBox *grpCMPRS;
    QGridLayout *gridLayout_4;
    QSpinBox *spnCMPRSFiltrType;
    QLabel *label_5;

    void setupUi(QDialog *DialogExperimentProperties)
    {
        if (DialogExperimentProperties->objectName().isEmpty())
            DialogExperimentProperties->setObjectName(QString::fromUtf8("DialogExperimentProperties"));
        DialogExperimentProperties->resize(370, 274);
        gridLayout_3 = new QGridLayout(DialogExperimentProperties);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        grpSpeciimenSizes = new QGroupBox(DialogExperimentProperties);
        grpSpeciimenSizes->setObjectName(QString::fromUtf8("grpSpeciimenSizes"));
        gridLayout = new QGridLayout(grpSpeciimenSizes);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        label_2 = new QLabel(grpSpeciimenSizes);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        gridLayout->addWidget(label_2, 0, 0, 1, 1);

        spnSpecimenHeight = new QDoubleSpinBox(grpSpeciimenSizes);
        spnSpecimenHeight->setObjectName(QString::fromUtf8("spnSpecimenHeight"));
        spnSpecimenHeight->setMaximum(10000.000000000000000);

        gridLayout->addWidget(spnSpecimenHeight, 0, 1, 1, 1);

        label_3 = new QLabel(grpSpeciimenSizes);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        gridLayout->addWidget(label_3, 1, 0, 1, 1);

        spnSpecimenDiameter = new QDoubleSpinBox(grpSpeciimenSizes);
        spnSpecimenDiameter->setObjectName(QString::fromUtf8("spnSpecimenDiameter"));
        spnSpecimenDiameter->setMaximum(10000.000000000000000);

        gridLayout->addWidget(spnSpecimenDiameter, 1, 1, 1, 1);


        gridLayout_3->addWidget(grpSpeciimenSizes, 1, 0, 1, 1);

        grpPRS3 = new QGroupBox(DialogExperimentProperties);
        grpPRS3->setObjectName(QString::fromUtf8("grpPRS3"));
        gridLayout_2 = new QGridLayout(grpPRS3);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        label_4 = new QLabel(grpPRS3);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        gridLayout_2->addWidget(label_4, 0, 0, 1, 1);

        spnPRS3Sigma3 = new QDoubleSpinBox(grpPRS3);
        spnPRS3Sigma3->setObjectName(QString::fromUtf8("spnPRS3Sigma3"));
        spnPRS3Sigma3->setMaximum(100000000.000000000000000);

        gridLayout_2->addWidget(spnPRS3Sigma3, 0, 1, 1, 1);


        gridLayout_3->addWidget(grpPRS3, 2, 0, 1, 1);

        buttonBox = new QDialogButtonBox(DialogExperimentProperties);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);

        gridLayout_3->addWidget(buttonBox, 4, 0, 1, 1);

        label = new QLabel(DialogExperimentProperties);
        label->setObjectName(QString::fromUtf8("label"));
        QFont font;
        font.setPointSize(10);
        label->setFont(font);
        label->setAlignment(Qt::AlignCenter);

        gridLayout_3->addWidget(label, 0, 0, 1, 1);

        grpCMPRS = new QGroupBox(DialogExperimentProperties);
        grpCMPRS->setObjectName(QString::fromUtf8("grpCMPRS"));
        gridLayout_4 = new QGridLayout(grpCMPRS);
        gridLayout_4->setObjectName(QString::fromUtf8("gridLayout_4"));
        spnCMPRSFiltrType = new QSpinBox(grpCMPRS);
        spnCMPRSFiltrType->setObjectName(QString::fromUtf8("spnCMPRSFiltrType"));

        gridLayout_4->addWidget(spnCMPRSFiltrType, 0, 1, 1, 1);

        label_5 = new QLabel(grpCMPRS);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        gridLayout_4->addWidget(label_5, 0, 0, 1, 1);


        gridLayout_3->addWidget(grpCMPRS, 3, 0, 1, 1);

        gridLayout_3->setRowStretch(1, 1);
        gridLayout_3->setRowStretch(2, 1);
        QWidget::setTabOrder(spnSpecimenHeight, spnSpecimenDiameter);
        QWidget::setTabOrder(spnSpecimenDiameter, spnPRS3Sigma3);
        QWidget::setTabOrder(spnPRS3Sigma3, spnCMPRSFiltrType);

        retranslateUi(DialogExperimentProperties);
        QObject::connect(buttonBox, SIGNAL(accepted()), DialogExperimentProperties, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), DialogExperimentProperties, SLOT(reject()));

        QMetaObject::connectSlotsByName(DialogExperimentProperties);
    } // setupUi

    void retranslateUi(QDialog *DialogExperimentProperties)
    {
        DialogExperimentProperties->setWindowTitle(QCoreApplication::translate("DialogExperimentProperties", "Dialog", nullptr));
        grpSpeciimenSizes->setTitle(QCoreApplication::translate("DialogExperimentProperties", "\320\240\320\260\320\267\320\274\320\265\321\200\321\213 \320\276\320\261\321\200\320\260\320\267\321\206\320\260", nullptr));
        label_2->setText(QCoreApplication::translate("DialogExperimentProperties", "\320\222\321\213\321\201\320\276\321\202\320\260 \320\276\320\261\321\200\320\260\320\267\321\206\320\260 (\320\274\320\274)", nullptr));
        label_3->setText(QCoreApplication::translate("DialogExperimentProperties", "\320\224\320\270\320\260\320\274\320\265\321\202\321\200 \320\276\320\261\321\200\320\260\320\267\321\206\320\260 (\320\274\320\274)", nullptr));
        grpPRS3->setTitle(QCoreApplication::translate("DialogExperimentProperties", "\320\241\320\262\320\276\320\271\321\201\321\202\320\262\320\260 \321\202\321\200\321\221\321\205\320\276\321\201\320\275\320\276\320\263\320\276 \321\201\320\266\320\260\321\202\320\270\321\217", nullptr));
        label_4->setText(QCoreApplication::translate("DialogExperimentProperties", "\320\222\321\201\320\265\321\201\321\202\320\276\321\200\320\276\320\275\320\275\320\265\320\265 \320\264\320\260\320\262\320\273\320\265\320\275\320\270\320\265 (\320\272\320\237\320\260)", nullptr));
        label->setText(QCoreApplication::translate("DialogExperimentProperties", "\320\241\320\262\320\276\320\271\321\201\321\202\320\262\320\260 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202\320\260", nullptr));
        grpCMPRS->setTitle(QCoreApplication::translate("DialogExperimentProperties", "\320\241\320\262\320\276\320\271\321\201\321\202\320\262\320\260 \320\272\320\276\320\274\320\277\321\200\320\265\321\201\321\201\320\270\320\276\320\275\320\275\320\276\320\263\320\276 \321\201\320\266\320\260\321\202\320\270\321\217", nullptr));
        label_5->setText(QCoreApplication::translate("DialogExperimentProperties", "\320\242\320\270\320\277 \321\204\320\270\320\273\321\214\321\202\321\200\320\260\321\206\320\270\320\270 (1 - \320\276\320\264\320\275\320\276\321\201\321\202\320\276\321\200\320\276\320\275\320\275\321\217\321\217, 2 - \320\264\320\262\321\203\321\201\321\202\320\276\321\200\320\276\320\275\320\275\321\217\321\217)", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DialogExperimentProperties: public Ui_DialogExperimentProperties {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DLG_EXPERIMENTPROPERTIES_H
