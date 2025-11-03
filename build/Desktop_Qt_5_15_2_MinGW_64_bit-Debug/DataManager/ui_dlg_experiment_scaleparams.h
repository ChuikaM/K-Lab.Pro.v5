/********************************************************************************
** Form generated from reading UI file 'dlg_experiment_scaleparams.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DLG_EXPERIMENT_SCALEPARAMS_H
#define UI_DLG_EXPERIMENT_SCALEPARAMS_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>

QT_BEGIN_NAMESPACE

class Ui_DialogExperiment_ScaleParams
{
public:
    QGridLayout *gridLayout_3;
    QLabel *label;
    QGroupBox *grpY;
    QGridLayout *gridLayout;
    QLabel *label_6;
    QLabel *label_8;
    QLabel *label_7;
    QLabel *label_2;
    QLabel *lblCurMin_Y;
    QCheckBox *chkChangeMin_Y;
    QDoubleSpinBox *spnNewMin_Y;
    QLabel *label_3;
    QLabel *lblCurMax_Y;
    QCheckBox *chkChangeMax_Y;
    QDoubleSpinBox *spnNewMax_Y;
    QGroupBox *grpX;
    QGridLayout *gridLayout_2;
    QLabel *label_9;
    QLabel *label_12;
    QLabel *label_10;
    QLabel *label_14;
    QLabel *label_11;
    QCheckBox *chkChangeMin_X;
    QCheckBox *chkChangeMax_X;
    QDoubleSpinBox *spnNewMin_X;
    QLabel *lblCurMin_X;
    QDoubleSpinBox *spnNewMax_X;
    QLabel *lblCurMax_X;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *DialogExperiment_ScaleParams)
    {
        if (DialogExperiment_ScaleParams->objectName().isEmpty())
            DialogExperiment_ScaleParams->setObjectName(QString::fromUtf8("DialogExperiment_ScaleParams"));
        DialogExperiment_ScaleParams->resize(355, 277);
        gridLayout_3 = new QGridLayout(DialogExperiment_ScaleParams);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        label = new QLabel(DialogExperiment_ScaleParams);
        label->setObjectName(QString::fromUtf8("label"));
        QFont font;
        font.setPointSize(10);
        label->setFont(font);
        label->setAlignment(Qt::AlignCenter);

        gridLayout_3->addWidget(label, 0, 0, 1, 1);

        grpY = new QGroupBox(DialogExperiment_ScaleParams);
        grpY->setObjectName(QString::fromUtf8("grpY"));
        gridLayout = new QGridLayout(grpY);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        label_6 = new QLabel(grpY);
        label_6->setObjectName(QString::fromUtf8("label_6"));

        gridLayout->addWidget(label_6, 0, 1, 1, 1);

        label_8 = new QLabel(grpY);
        label_8->setObjectName(QString::fromUtf8("label_8"));

        gridLayout->addWidget(label_8, 0, 2, 1, 1);

        label_7 = new QLabel(grpY);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        gridLayout->addWidget(label_7, 0, 3, 1, 1);

        label_2 = new QLabel(grpY);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        gridLayout->addWidget(label_2, 1, 0, 1, 1);

        lblCurMin_Y = new QLabel(grpY);
        lblCurMin_Y->setObjectName(QString::fromUtf8("lblCurMin_Y"));

        gridLayout->addWidget(lblCurMin_Y, 1, 1, 1, 1);

        chkChangeMin_Y = new QCheckBox(grpY);
        chkChangeMin_Y->setObjectName(QString::fromUtf8("chkChangeMin_Y"));

        gridLayout->addWidget(chkChangeMin_Y, 1, 2, 1, 1);

        spnNewMin_Y = new QDoubleSpinBox(grpY);
        spnNewMin_Y->setObjectName(QString::fromUtf8("spnNewMin_Y"));
        spnNewMin_Y->setDecimals(4);
        spnNewMin_Y->setMinimum(-1.000000000000000);
        spnNewMin_Y->setMaximum(1.000000000000000);
        spnNewMin_Y->setSingleStep(0.001000000000000);

        gridLayout->addWidget(spnNewMin_Y, 1, 3, 1, 1);

        label_3 = new QLabel(grpY);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        gridLayout->addWidget(label_3, 2, 0, 1, 1);

        lblCurMax_Y = new QLabel(grpY);
        lblCurMax_Y->setObjectName(QString::fromUtf8("lblCurMax_Y"));

        gridLayout->addWidget(lblCurMax_Y, 2, 1, 1, 1);

        chkChangeMax_Y = new QCheckBox(grpY);
        chkChangeMax_Y->setObjectName(QString::fromUtf8("chkChangeMax_Y"));

        gridLayout->addWidget(chkChangeMax_Y, 2, 2, 1, 1);

        spnNewMax_Y = new QDoubleSpinBox(grpY);
        spnNewMax_Y->setObjectName(QString::fromUtf8("spnNewMax_Y"));
        spnNewMax_Y->setDecimals(4);
        spnNewMax_Y->setMinimum(-1.000000000000000);
        spnNewMax_Y->setMaximum(1.000000000000000);
        spnNewMax_Y->setSingleStep(0.001000000000000);

        gridLayout->addWidget(spnNewMax_Y, 2, 3, 1, 1);


        gridLayout_3->addWidget(grpY, 1, 0, 1, 1);

        grpX = new QGroupBox(DialogExperiment_ScaleParams);
        grpX->setObjectName(QString::fromUtf8("grpX"));
        gridLayout_2 = new QGridLayout(grpX);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        label_9 = new QLabel(grpX);
        label_9->setObjectName(QString::fromUtf8("label_9"));

        gridLayout_2->addWidget(label_9, 0, 2, 1, 1);

        label_12 = new QLabel(grpX);
        label_12->setObjectName(QString::fromUtf8("label_12"));

        gridLayout_2->addWidget(label_12, 1, 0, 1, 1);

        label_10 = new QLabel(grpX);
        label_10->setObjectName(QString::fromUtf8("label_10"));

        gridLayout_2->addWidget(label_10, 0, 3, 1, 1);

        label_14 = new QLabel(grpX);
        label_14->setObjectName(QString::fromUtf8("label_14"));

        gridLayout_2->addWidget(label_14, 2, 0, 1, 1);

        label_11 = new QLabel(grpX);
        label_11->setObjectName(QString::fromUtf8("label_11"));

        gridLayout_2->addWidget(label_11, 0, 4, 1, 1);

        chkChangeMin_X = new QCheckBox(grpX);
        chkChangeMin_X->setObjectName(QString::fromUtf8("chkChangeMin_X"));

        gridLayout_2->addWidget(chkChangeMin_X, 1, 3, 1, 1);

        chkChangeMax_X = new QCheckBox(grpX);
        chkChangeMax_X->setObjectName(QString::fromUtf8("chkChangeMax_X"));

        gridLayout_2->addWidget(chkChangeMax_X, 2, 3, 1, 1);

        spnNewMin_X = new QDoubleSpinBox(grpX);
        spnNewMin_X->setObjectName(QString::fromUtf8("spnNewMin_X"));
        spnNewMin_X->setDecimals(1);
        spnNewMin_X->setMinimum(-999.000000000000000);
        spnNewMin_X->setMaximum(9999999.000000000000000);

        gridLayout_2->addWidget(spnNewMin_X, 1, 4, 1, 1);

        lblCurMin_X = new QLabel(grpX);
        lblCurMin_X->setObjectName(QString::fromUtf8("lblCurMin_X"));

        gridLayout_2->addWidget(lblCurMin_X, 1, 2, 1, 1);

        spnNewMax_X = new QDoubleSpinBox(grpX);
        spnNewMax_X->setObjectName(QString::fromUtf8("spnNewMax_X"));
        spnNewMax_X->setDecimals(1);
        spnNewMax_X->setMinimum(-999.000000000000000);
        spnNewMax_X->setMaximum(9999999.000000000000000);

        gridLayout_2->addWidget(spnNewMax_X, 2, 4, 1, 1);

        lblCurMax_X = new QLabel(grpX);
        lblCurMax_X->setObjectName(QString::fromUtf8("lblCurMax_X"));

        gridLayout_2->addWidget(lblCurMax_X, 2, 2, 1, 1);


        gridLayout_3->addWidget(grpX, 2, 0, 1, 1);

        buttonBox = new QDialogButtonBox(DialogExperiment_ScaleParams);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);

        gridLayout_3->addWidget(buttonBox, 3, 0, 1, 1);

        gridLayout_3->setRowStretch(0, 1);
        gridLayout_3->setRowStretch(1, 2);
        gridLayout_3->setRowStretch(2, 2);

        retranslateUi(DialogExperiment_ScaleParams);
        QObject::connect(buttonBox, SIGNAL(accepted()), DialogExperiment_ScaleParams, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), DialogExperiment_ScaleParams, SLOT(reject()));

        QMetaObject::connectSlotsByName(DialogExperiment_ScaleParams);
    } // setupUi

    void retranslateUi(QDialog *DialogExperiment_ScaleParams)
    {
        DialogExperiment_ScaleParams->setWindowTitle(QCoreApplication::translate("DialogExperiment_ScaleParams", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("DialogExperiment_ScaleParams", "\320\234\320\260\321\201\321\210\321\202\320\260\320\261\320\270\321\200\320\276\320\262\320\260\320\275\320\270\320\265 \320\263\321\200\320\260\320\275\320\270\321\206 \320\263\321\200\320\260\321\204\320\270\320\272\320\260", nullptr));
        grpY->setTitle(QCoreApplication::translate("DialogExperiment_ScaleParams", "\320\223\321\200\320\260\320\275\320\270\321\206\321\213 \320\276\321\200\320\264\320\270\320\275\320\260\321\202\321\213 (\320\265\320\264. \320\270\320\267\320\274.)", nullptr));
        label_6->setText(QCoreApplication::translate("DialogExperiment_ScaleParams", "\320\242\320\265\320\272\321\203\321\211\320\265\320\265 \320\267\320\275\320\260\321\207\320\265\320\275\320\270\320\265", nullptr));
        label_8->setText(QCoreApplication::translate("DialogExperiment_ScaleParams", "\320\230\320\267\320\274\320\265\320\275\320\270\321\202\321\214", nullptr));
        label_7->setText(QCoreApplication::translate("DialogExperiment_ScaleParams", "\320\235\320\276\320\262\320\276e \320\267\320\275\320\260\321\207\320\265\320\275\320\270\320\265", nullptr));
        label_2->setText(QCoreApplication::translate("DialogExperiment_ScaleParams", "\320\234\320\270\320\275. \320\263\321\200\320\260\320\275\320\270\321\206\320\260", nullptr));
        lblCurMin_Y->setText(QCoreApplication::translate("DialogExperiment_ScaleParams", "#.###", nullptr));
        chkChangeMin_Y->setText(QString());
        label_3->setText(QCoreApplication::translate("DialogExperiment_ScaleParams", "\320\234\320\260\320\272\321\201. \320\263\321\200\320\260\320\275\320\270\321\206\320\260", nullptr));
        lblCurMax_Y->setText(QCoreApplication::translate("DialogExperiment_ScaleParams", "#.###", nullptr));
        chkChangeMax_Y->setText(QString());
        grpX->setTitle(QCoreApplication::translate("DialogExperiment_ScaleParams", "\320\223\321\200\320\260\320\275\320\270\321\206\321\213 \320\260\320\261\321\201\321\206\320\270\321\201\321\201\321\213 (\320\265\320\264. \320\270\320\267\320\274.)", nullptr));
        label_9->setText(QCoreApplication::translate("DialogExperiment_ScaleParams", "\320\242\320\265\320\272\321\203\321\211\320\265\320\265 \320\267\320\275\320\260\321\207\320\265\320\275\320\270\320\265", nullptr));
        label_12->setText(QCoreApplication::translate("DialogExperiment_ScaleParams", "\320\234\320\270\320\275. \320\263\321\200\320\260\320\275\320\270\321\206\320\260", nullptr));
        label_10->setText(QCoreApplication::translate("DialogExperiment_ScaleParams", "\320\230\320\267\320\274\320\265\320\275\320\270\321\202\321\214", nullptr));
        label_14->setText(QCoreApplication::translate("DialogExperiment_ScaleParams", "\320\234\320\260\320\272\321\201. \320\263\321\200\320\260\320\275\320\270\321\206\320\260", nullptr));
        label_11->setText(QCoreApplication::translate("DialogExperiment_ScaleParams", "\320\235\320\276\320\262\320\276e \320\267\320\275\320\260\321\207\320\265\320\275\320\270\320\265", nullptr));
        chkChangeMin_X->setText(QString());
        chkChangeMax_X->setText(QString());
        lblCurMin_X->setText(QCoreApplication::translate("DialogExperiment_ScaleParams", "#.###", nullptr));
        lblCurMax_X->setText(QCoreApplication::translate("DialogExperiment_ScaleParams", "#.###", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DialogExperiment_ScaleParams: public Ui_DialogExperiment_ScaleParams {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DLG_EXPERIMENT_SCALEPARAMS_H
