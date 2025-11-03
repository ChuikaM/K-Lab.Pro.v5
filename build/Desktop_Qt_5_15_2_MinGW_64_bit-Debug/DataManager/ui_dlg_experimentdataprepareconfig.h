/********************************************************************************
** Form generated from reading UI file 'dlg_experimentdataprepareconfig.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DLG_EXPERIMENTDATAPREPARECONFIG_H
#define UI_DLG_EXPERIMENTDATAPREPARECONFIG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_DialogExperimentDataPrepareConfig
{
public:
    QGridLayout *gridLayout_4;
    QLabel *label;
    QGroupBox *grpCombo1;
    QGridLayout *gridLayout_3;
    QTabWidget *tabWidget;
    QWidget *tab;
    QGridLayout *gridLayout_5;
    QLabel *lblPrs3Combo_FirstIntervalsCount;
    QSpinBox *spnPrs3Combo_FirstIntervalsCount;
    QLabel *lblPrs3Combo_MinimalIntervalsCount;
    QSpinBox *spnPrs3Combo_MinimalIntervalsCount;
    QLabel *lblPrs3Combo_IntervalTune_K1_Limit;
    QDoubleSpinBox *spnPrs3Combo_IntervalTune_K1_Limit;
    QLabel *lblPrs3Combo_IntervalTune_K2_Quant;
    QDoubleSpinBox *spnPrs3Combo_IntervalTune_K2_Quant;
    QLabel *lblPrs3Combo_IntervalTune_MinPoints;
    QSpinBox *spnPrs3Combo_IntervalTune_MinPoints;
    QLabel *lblPrs3Combo_SignedInterval_DiapazonRatio;
    QDoubleSpinBox *spnPrs3Combo_SignedInterval_DiapazonRatio;
    QSpacerItem *horizontalSpacer_3;
    QWidget *tab_2;
    QGridLayout *gridLayout_7;
    QGroupBox *groupBox;
    QGridLayout *gridLayout_6;
    QSpinBox *spnShearCombo_ArgMaxWrongPointsCount;
    QDoubleSpinBox *spnShearCombo_ArgDeviationDetectCoef;
    QSpinBox *spnShearCombo_ArgPolynomPower;
    QSpinBox *spnShearCombo_ArgMinimalPointsForLocalApprox;
    QLabel *lblShearCombo_ArgMinimalPointsForLocalApprox;
    QLabel *lblShearCombo_ArgDeviationDetectCoef;
    QLabel *lblShearCombo_ArgPolynomPower;
    QLabel *lblShearCombo_ArgMaxWrongPointsCount;
    QGroupBox *groupBox_2;
    QGridLayout *gridLayout_8;
    QLabel *lblShearCombo_ValPolynomPower;
    QSpinBox *spnShearCombo_ValPolynomPower;
    QLabel *lblShearCombo_ValMinimalPointsForLocalApprox;
    QSpinBox *spnShearCombo_ValMinimalPointsForLocalApprox;
    QLabel *lblShearCombo_ValDeviationDetectCoef;
    QDoubleSpinBox *spnShearCombo_ValDeviationDetectCoef;
    QLabel *lblShearCombo_ValMaxWrongPointsCount;
    QSpinBox *spnShearCombo_ValMaxWrongPointsCount;
    QGroupBox *grpSmooth;
    QGridLayout *gridLayout_2;
    QSpacerItem *horizontalSpacer_2;
    QLabel *lblSmooth_PointsAsBase;
    QSpinBox *spnSmooth_PointsAsBase;
    QGroupBox *grpCommon;
    QGridLayout *gridLayout;
    QLabel *lblCommon_PolynomPower;
    QSpinBox *spnCommon_PolynomPower;
    QLabel *lblCommon_PolynomPowerMax;
    QLabel *lblCommon_MinimalPointsForPrepare;
    QSpinBox *spnCommon_MinimalPointsForPrepare;
    QLabel *lblCommon_MinimalPointsForLocalApproximation;
    QSpinBox *spnCommon_MinimalPointsForLocalApproximation;
    QSpacerItem *horizontalSpacer;
    QHBoxLayout *horizontalLayout;
    QPushButton *btnDefaultValues;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *DialogExperimentDataPrepareConfig)
    {
        if (DialogExperimentDataPrepareConfig->objectName().isEmpty())
            DialogExperimentDataPrepareConfig->setObjectName(QString::fromUtf8("DialogExperimentDataPrepareConfig"));
        DialogExperimentDataPrepareConfig->resize(443, 618);
        gridLayout_4 = new QGridLayout(DialogExperimentDataPrepareConfig);
        gridLayout_4->setObjectName(QString::fromUtf8("gridLayout_4"));
        label = new QLabel(DialogExperimentDataPrepareConfig);
        label->setObjectName(QString::fromUtf8("label"));
        label->setAlignment(Qt::AlignCenter);

        gridLayout_4->addWidget(label, 0, 0, 1, 1);

        grpCombo1 = new QGroupBox(DialogExperimentDataPrepareConfig);
        grpCombo1->setObjectName(QString::fromUtf8("grpCombo1"));
        gridLayout_3 = new QGridLayout(grpCombo1);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        tabWidget = new QTabWidget(grpCombo1);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tab = new QWidget();
        tab->setObjectName(QString::fromUtf8("tab"));
        gridLayout_5 = new QGridLayout(tab);
        gridLayout_5->setObjectName(QString::fromUtf8("gridLayout_5"));
        lblPrs3Combo_FirstIntervalsCount = new QLabel(tab);
        lblPrs3Combo_FirstIntervalsCount->setObjectName(QString::fromUtf8("lblPrs3Combo_FirstIntervalsCount"));

        gridLayout_5->addWidget(lblPrs3Combo_FirstIntervalsCount, 0, 0, 1, 1);

        spnPrs3Combo_FirstIntervalsCount = new QSpinBox(tab);
        spnPrs3Combo_FirstIntervalsCount->setObjectName(QString::fromUtf8("spnPrs3Combo_FirstIntervalsCount"));
        spnPrs3Combo_FirstIntervalsCount->setMaximum(10000);

        gridLayout_5->addWidget(spnPrs3Combo_FirstIntervalsCount, 0, 1, 1, 1);

        lblPrs3Combo_MinimalIntervalsCount = new QLabel(tab);
        lblPrs3Combo_MinimalIntervalsCount->setObjectName(QString::fromUtf8("lblPrs3Combo_MinimalIntervalsCount"));

        gridLayout_5->addWidget(lblPrs3Combo_MinimalIntervalsCount, 1, 0, 1, 1);

        spnPrs3Combo_MinimalIntervalsCount = new QSpinBox(tab);
        spnPrs3Combo_MinimalIntervalsCount->setObjectName(QString::fromUtf8("spnPrs3Combo_MinimalIntervalsCount"));
        spnPrs3Combo_MinimalIntervalsCount->setMaximum(10000);

        gridLayout_5->addWidget(spnPrs3Combo_MinimalIntervalsCount, 1, 1, 1, 1);

        lblPrs3Combo_IntervalTune_K1_Limit = new QLabel(tab);
        lblPrs3Combo_IntervalTune_K1_Limit->setObjectName(QString::fromUtf8("lblPrs3Combo_IntervalTune_K1_Limit"));

        gridLayout_5->addWidget(lblPrs3Combo_IntervalTune_K1_Limit, 2, 0, 1, 1);

        spnPrs3Combo_IntervalTune_K1_Limit = new QDoubleSpinBox(tab);
        spnPrs3Combo_IntervalTune_K1_Limit->setObjectName(QString::fromUtf8("spnPrs3Combo_IntervalTune_K1_Limit"));
        spnPrs3Combo_IntervalTune_K1_Limit->setMaximum(100.000000000000000);

        gridLayout_5->addWidget(spnPrs3Combo_IntervalTune_K1_Limit, 2, 1, 1, 1);

        lblPrs3Combo_IntervalTune_K2_Quant = new QLabel(tab);
        lblPrs3Combo_IntervalTune_K2_Quant->setObjectName(QString::fromUtf8("lblPrs3Combo_IntervalTune_K2_Quant"));

        gridLayout_5->addWidget(lblPrs3Combo_IntervalTune_K2_Quant, 3, 0, 1, 1);

        spnPrs3Combo_IntervalTune_K2_Quant = new QDoubleSpinBox(tab);
        spnPrs3Combo_IntervalTune_K2_Quant->setObjectName(QString::fromUtf8("spnPrs3Combo_IntervalTune_K2_Quant"));
        spnPrs3Combo_IntervalTune_K2_Quant->setMaximum(1.000000000000000);

        gridLayout_5->addWidget(spnPrs3Combo_IntervalTune_K2_Quant, 3, 1, 1, 1);

        lblPrs3Combo_IntervalTune_MinPoints = new QLabel(tab);
        lblPrs3Combo_IntervalTune_MinPoints->setObjectName(QString::fromUtf8("lblPrs3Combo_IntervalTune_MinPoints"));

        gridLayout_5->addWidget(lblPrs3Combo_IntervalTune_MinPoints, 4, 0, 1, 1);

        spnPrs3Combo_IntervalTune_MinPoints = new QSpinBox(tab);
        spnPrs3Combo_IntervalTune_MinPoints->setObjectName(QString::fromUtf8("spnPrs3Combo_IntervalTune_MinPoints"));
        spnPrs3Combo_IntervalTune_MinPoints->setMaximum(10000);

        gridLayout_5->addWidget(spnPrs3Combo_IntervalTune_MinPoints, 4, 1, 1, 1);

        lblPrs3Combo_SignedInterval_DiapazonRatio = new QLabel(tab);
        lblPrs3Combo_SignedInterval_DiapazonRatio->setObjectName(QString::fromUtf8("lblPrs3Combo_SignedInterval_DiapazonRatio"));

        gridLayout_5->addWidget(lblPrs3Combo_SignedInterval_DiapazonRatio, 5, 0, 1, 1);

        spnPrs3Combo_SignedInterval_DiapazonRatio = new QDoubleSpinBox(tab);
        spnPrs3Combo_SignedInterval_DiapazonRatio->setObjectName(QString::fromUtf8("spnPrs3Combo_SignedInterval_DiapazonRatio"));
        spnPrs3Combo_SignedInterval_DiapazonRatio->setMaximum(0.500000000000000);

        gridLayout_5->addWidget(spnPrs3Combo_SignedInterval_DiapazonRatio, 5, 1, 1, 1);

        horizontalSpacer_3 = new QSpacerItem(38, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_5->addItem(horizontalSpacer_3, 5, 2, 1, 1);

        tabWidget->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName(QString::fromUtf8("tab_2"));
        gridLayout_7 = new QGridLayout(tab_2);
        gridLayout_7->setObjectName(QString::fromUtf8("gridLayout_7"));
        groupBox = new QGroupBox(tab_2);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        gridLayout_6 = new QGridLayout(groupBox);
        gridLayout_6->setObjectName(QString::fromUtf8("gridLayout_6"));
        spnShearCombo_ArgMaxWrongPointsCount = new QSpinBox(groupBox);
        spnShearCombo_ArgMaxWrongPointsCount->setObjectName(QString::fromUtf8("spnShearCombo_ArgMaxWrongPointsCount"));
        spnShearCombo_ArgMaxWrongPointsCount->setMaximum(10000);

        gridLayout_6->addWidget(spnShearCombo_ArgMaxWrongPointsCount, 5, 2, 1, 1);

        spnShearCombo_ArgDeviationDetectCoef = new QDoubleSpinBox(groupBox);
        spnShearCombo_ArgDeviationDetectCoef->setObjectName(QString::fromUtf8("spnShearCombo_ArgDeviationDetectCoef"));
        spnShearCombo_ArgDeviationDetectCoef->setMaximum(100.000000000000000);

        gridLayout_6->addWidget(spnShearCombo_ArgDeviationDetectCoef, 3, 2, 1, 1);

        spnShearCombo_ArgPolynomPower = new QSpinBox(groupBox);
        spnShearCombo_ArgPolynomPower->setObjectName(QString::fromUtf8("spnShearCombo_ArgPolynomPower"));
        spnShearCombo_ArgPolynomPower->setMaximum(10000);

        gridLayout_6->addWidget(spnShearCombo_ArgPolynomPower, 0, 2, 1, 1);

        spnShearCombo_ArgMinimalPointsForLocalApprox = new QSpinBox(groupBox);
        spnShearCombo_ArgMinimalPointsForLocalApprox->setObjectName(QString::fromUtf8("spnShearCombo_ArgMinimalPointsForLocalApprox"));
        spnShearCombo_ArgMinimalPointsForLocalApprox->setMaximum(10000);

        gridLayout_6->addWidget(spnShearCombo_ArgMinimalPointsForLocalApprox, 2, 2, 1, 1);

        lblShearCombo_ArgMinimalPointsForLocalApprox = new QLabel(groupBox);
        lblShearCombo_ArgMinimalPointsForLocalApprox->setObjectName(QString::fromUtf8("lblShearCombo_ArgMinimalPointsForLocalApprox"));

        gridLayout_6->addWidget(lblShearCombo_ArgMinimalPointsForLocalApprox, 2, 1, 1, 1);

        lblShearCombo_ArgDeviationDetectCoef = new QLabel(groupBox);
        lblShearCombo_ArgDeviationDetectCoef->setObjectName(QString::fromUtf8("lblShearCombo_ArgDeviationDetectCoef"));

        gridLayout_6->addWidget(lblShearCombo_ArgDeviationDetectCoef, 3, 1, 1, 1);

        lblShearCombo_ArgPolynomPower = new QLabel(groupBox);
        lblShearCombo_ArgPolynomPower->setObjectName(QString::fromUtf8("lblShearCombo_ArgPolynomPower"));

        gridLayout_6->addWidget(lblShearCombo_ArgPolynomPower, 0, 1, 1, 1);

        lblShearCombo_ArgMaxWrongPointsCount = new QLabel(groupBox);
        lblShearCombo_ArgMaxWrongPointsCount->setObjectName(QString::fromUtf8("lblShearCombo_ArgMaxWrongPointsCount"));

        gridLayout_6->addWidget(lblShearCombo_ArgMaxWrongPointsCount, 5, 1, 1, 1);


        gridLayout_7->addWidget(groupBox, 0, 0, 1, 1);

        groupBox_2 = new QGroupBox(tab_2);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        gridLayout_8 = new QGridLayout(groupBox_2);
        gridLayout_8->setObjectName(QString::fromUtf8("gridLayout_8"));
        lblShearCombo_ValPolynomPower = new QLabel(groupBox_2);
        lblShearCombo_ValPolynomPower->setObjectName(QString::fromUtf8("lblShearCombo_ValPolynomPower"));

        gridLayout_8->addWidget(lblShearCombo_ValPolynomPower, 0, 0, 1, 1);

        spnShearCombo_ValPolynomPower = new QSpinBox(groupBox_2);
        spnShearCombo_ValPolynomPower->setObjectName(QString::fromUtf8("spnShearCombo_ValPolynomPower"));
        spnShearCombo_ValPolynomPower->setMaximum(10000);

        gridLayout_8->addWidget(spnShearCombo_ValPolynomPower, 0, 1, 1, 1);

        lblShearCombo_ValMinimalPointsForLocalApprox = new QLabel(groupBox_2);
        lblShearCombo_ValMinimalPointsForLocalApprox->setObjectName(QString::fromUtf8("lblShearCombo_ValMinimalPointsForLocalApprox"));

        gridLayout_8->addWidget(lblShearCombo_ValMinimalPointsForLocalApprox, 1, 0, 1, 1);

        spnShearCombo_ValMinimalPointsForLocalApprox = new QSpinBox(groupBox_2);
        spnShearCombo_ValMinimalPointsForLocalApprox->setObjectName(QString::fromUtf8("spnShearCombo_ValMinimalPointsForLocalApprox"));
        spnShearCombo_ValMinimalPointsForLocalApprox->setMaximum(10000);

        gridLayout_8->addWidget(spnShearCombo_ValMinimalPointsForLocalApprox, 1, 1, 1, 1);

        lblShearCombo_ValDeviationDetectCoef = new QLabel(groupBox_2);
        lblShearCombo_ValDeviationDetectCoef->setObjectName(QString::fromUtf8("lblShearCombo_ValDeviationDetectCoef"));

        gridLayout_8->addWidget(lblShearCombo_ValDeviationDetectCoef, 2, 0, 1, 1);

        spnShearCombo_ValDeviationDetectCoef = new QDoubleSpinBox(groupBox_2);
        spnShearCombo_ValDeviationDetectCoef->setObjectName(QString::fromUtf8("spnShearCombo_ValDeviationDetectCoef"));
        spnShearCombo_ValDeviationDetectCoef->setMaximum(100.000000000000000);

        gridLayout_8->addWidget(spnShearCombo_ValDeviationDetectCoef, 2, 1, 1, 1);

        lblShearCombo_ValMaxWrongPointsCount = new QLabel(groupBox_2);
        lblShearCombo_ValMaxWrongPointsCount->setObjectName(QString::fromUtf8("lblShearCombo_ValMaxWrongPointsCount"));

        gridLayout_8->addWidget(lblShearCombo_ValMaxWrongPointsCount, 3, 0, 1, 1);

        spnShearCombo_ValMaxWrongPointsCount = new QSpinBox(groupBox_2);
        spnShearCombo_ValMaxWrongPointsCount->setObjectName(QString::fromUtf8("spnShearCombo_ValMaxWrongPointsCount"));
        spnShearCombo_ValMaxWrongPointsCount->setMaximum(10000);

        gridLayout_8->addWidget(spnShearCombo_ValMaxWrongPointsCount, 3, 1, 1, 1);


        gridLayout_7->addWidget(groupBox_2, 1, 0, 1, 1);

        tabWidget->addTab(tab_2, QString());

        gridLayout_3->addWidget(tabWidget, 0, 0, 1, 1);


        gridLayout_4->addWidget(grpCombo1, 3, 0, 1, 1);

        grpSmooth = new QGroupBox(DialogExperimentDataPrepareConfig);
        grpSmooth->setObjectName(QString::fromUtf8("grpSmooth"));
        gridLayout_2 = new QGridLayout(grpSmooth);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_2->addItem(horizontalSpacer_2, 0, 2, 1, 1);

        lblSmooth_PointsAsBase = new QLabel(grpSmooth);
        lblSmooth_PointsAsBase->setObjectName(QString::fromUtf8("lblSmooth_PointsAsBase"));

        gridLayout_2->addWidget(lblSmooth_PointsAsBase, 0, 0, 1, 1);

        spnSmooth_PointsAsBase = new QSpinBox(grpSmooth);
        spnSmooth_PointsAsBase->setObjectName(QString::fromUtf8("spnSmooth_PointsAsBase"));
        spnSmooth_PointsAsBase->setMaximum(10000);

        gridLayout_2->addWidget(spnSmooth_PointsAsBase, 0, 1, 1, 1);


        gridLayout_4->addWidget(grpSmooth, 2, 0, 1, 1);

        grpCommon = new QGroupBox(DialogExperimentDataPrepareConfig);
        grpCommon->setObjectName(QString::fromUtf8("grpCommon"));
        gridLayout = new QGridLayout(grpCommon);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        lblCommon_PolynomPower = new QLabel(grpCommon);
        lblCommon_PolynomPower->setObjectName(QString::fromUtf8("lblCommon_PolynomPower"));

        gridLayout->addWidget(lblCommon_PolynomPower, 0, 0, 1, 1);

        spnCommon_PolynomPower = new QSpinBox(grpCommon);
        spnCommon_PolynomPower->setObjectName(QString::fromUtf8("spnCommon_PolynomPower"));
        spnCommon_PolynomPower->setMaximum(10000);

        gridLayout->addWidget(spnCommon_PolynomPower, 0, 1, 1, 1);

        lblCommon_PolynomPowerMax = new QLabel(grpCommon);
        lblCommon_PolynomPowerMax->setObjectName(QString::fromUtf8("lblCommon_PolynomPowerMax"));

        gridLayout->addWidget(lblCommon_PolynomPowerMax, 0, 2, 1, 1);

        lblCommon_MinimalPointsForPrepare = new QLabel(grpCommon);
        lblCommon_MinimalPointsForPrepare->setObjectName(QString::fromUtf8("lblCommon_MinimalPointsForPrepare"));

        gridLayout->addWidget(lblCommon_MinimalPointsForPrepare, 1, 0, 1, 1);

        spnCommon_MinimalPointsForPrepare = new QSpinBox(grpCommon);
        spnCommon_MinimalPointsForPrepare->setObjectName(QString::fromUtf8("spnCommon_MinimalPointsForPrepare"));
        spnCommon_MinimalPointsForPrepare->setMaximum(10000);

        gridLayout->addWidget(spnCommon_MinimalPointsForPrepare, 1, 1, 1, 1);

        lblCommon_MinimalPointsForLocalApproximation = new QLabel(grpCommon);
        lblCommon_MinimalPointsForLocalApproximation->setObjectName(QString::fromUtf8("lblCommon_MinimalPointsForLocalApproximation"));

        gridLayout->addWidget(lblCommon_MinimalPointsForLocalApproximation, 2, 0, 1, 1);

        spnCommon_MinimalPointsForLocalApproximation = new QSpinBox(grpCommon);
        spnCommon_MinimalPointsForLocalApproximation->setObjectName(QString::fromUtf8("spnCommon_MinimalPointsForLocalApproximation"));
        spnCommon_MinimalPointsForLocalApproximation->setMaximum(10000);

        gridLayout->addWidget(spnCommon_MinimalPointsForLocalApproximation, 2, 1, 1, 1);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout->addItem(horizontalSpacer, 2, 2, 1, 1);


        gridLayout_4->addWidget(grpCommon, 1, 0, 1, 1);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        btnDefaultValues = new QPushButton(DialogExperimentDataPrepareConfig);
        btnDefaultValues->setObjectName(QString::fromUtf8("btnDefaultValues"));

        horizontalLayout->addWidget(btnDefaultValues);

        buttonBox = new QDialogButtonBox(DialogExperimentDataPrepareConfig);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);

        horizontalLayout->addWidget(buttonBox);


        gridLayout_4->addLayout(horizontalLayout, 7, 0, 1, 1);


        retranslateUi(DialogExperimentDataPrepareConfig);

        tabWidget->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(DialogExperimentDataPrepareConfig);
    } // setupUi

    void retranslateUi(QDialog *DialogExperimentDataPrepareConfig)
    {
        DialogExperimentDataPrepareConfig->setWindowTitle(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\235\320\260\321\201\321\202\321\200\320\276\320\271\320\272\320\270 \320\260\320\273\320\263\320\276\321\200\320\270\321\202\320\274\320\276\320\262 \320\277\321\200\320\265\320\264\320\262\320\260\321\200\320\270\321\202\320\265\320\273\321\214\320\275\320\276\320\271 \320\277\320\276\320\264\320\263\320\276\321\202\320\276\320\262\320\272\320\270 \320\264\320\260\320\275\320\275\321\213\321\205 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202\320\260", nullptr));
        grpCombo1->setTitle(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\235\320\260\321\201\321\202\321\200\320\276\320\271\320\272\320\270 \320\260\320\262\321\202\320\276\320\274\320\260\321\202\320\270\321\207\320\265\321\201\320\272\320\276\320\263\320\276 \320\272\320\276\320\274\320\261\320\270\320\275\320\270\321\200\320\276\320\262\320\260\320\275\320\275\320\276\320\263\320\276 \320\260\320\273\320\263\320\276\321\200\320\270\321\202\320\274\320\260", nullptr));
        lblPrs3Combo_FirstIntervalsCount->setText(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\237\320\265\321\200\320\262\320\276\320\275\320\260\321\207\320\260\320\273\321\214\320\275\320\276\320\265 \321\207\320\270\321\201\320\273\320\276 \320\270\320\275\321\202\320\265\321\200\320\262\320\260\320\273\320\276\320\262", nullptr));
        lblPrs3Combo_MinimalIntervalsCount->setText(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\234\320\270\320\275\320\270\320\274\320\260\320\273\321\214\320\275\320\276\320\265 \321\207\320\270\321\201\320\273\320\276 \320\270\320\275\321\202\320\265\321\200\320\262\320\260\320\273\320\276\320\262", nullptr));
        lblPrs3Combo_IntervalTune_K1_Limit->setText(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\232\320\276\321\215\321\204\321\204\320\270\321\206\320\270\320\265\320\275\321\202 \320\277\321\200\320\265\320\262\321\213\321\210\320\265\320\275\320\270\321\217 \320\276\321\202\320\272\320\273\320\276\320\275\320\265\320\275\320\270\321\217 \320\270\320\275\321\202\320\265\321\200\320\262\320\260\320\273\320\260 \321\201\n"
"\320\262\321\213\320\261\321\200\320\276\321\201\320\276\320\274 \320\275\320\260\320\264 \320\275\320\276\321\200\320\274\320\260\320\273\321\214\320\275\321\213\320\274 \320\276\321\202\320\272\320\273\320\276\320\275\320\265\320\275\320\270\320\265\320\274", nullptr));
        lblPrs3Combo_IntervalTune_K2_Quant->setText(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\232\320\262\320\260\320\275\321\202\320\270\320\273\321\214 \320\270\320\275\321\202\320\265\321\200\320\262\320\260\320\273\320\276\320\262 \321\201 \320\275\320\276\320\274\320\260\320\273\321\214\320\275\321\213\320\274 \320\276\321\202\320\272\320\273\320\276\320\275\320\265\320\275\320\270\320\265\320\274", nullptr));
        lblPrs3Combo_IntervalTune_MinPoints->setText(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\234\320\270\320\275\320\270\320\274\320\260\320\273\321\214\320\275\320\276\320\265 \321\207\320\270\321\201\320\273\320\276 \321\202\320\276\321\207\320\265\320\272 \320\275\320\260 \320\270\320\275\321\202\321\200\320\265\320\262\320\260\320\273\320\265", nullptr));
        lblPrs3Combo_SignedInterval_DiapazonRatio->setText(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\236\321\202\320\275\320\276\321\210\320\265\320\275\320\270\320\265 \320\262\321\213\321\201\320\276\321\202\321\213 \320\267\320\275\320\260\321\207\320\270\320\274\320\276\320\263\320\276 \320\270\320\275\321\202\320\265\321\200\320\262\320\260\320\273\320\260 \320\272\n"
"\320\276\320\261\321\211\320\265\320\271 \320\262\321\213\321\201\320\276\321\202\320\265 \320\263\321\200\320\260\321\204\320\270\320\272\320\260", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\242\321\200\321\221\321\205\320\276\321\201\320\275\320\276\320\265 \321\201\320\266\320\260\321\202\320\270\320\265", nullptr));
        groupBox->setTitle(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\243\320\264\320\260\320\273\320\265\320\275\320\270\320\265 \320\262\321\213\320\261\321\200\320\276\321\201\320\276\320\262 \320\277\320\276 \320\264\320\265\321\204\320\276\321\200\320\274\320\260\321\206\320\270\320\270", nullptr));
        lblShearCombo_ArgMinimalPointsForLocalApprox->setText(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\234\320\270\320\275\320\270\320\274\320\260\320\273\321\214\320\275\320\276\320\265 \321\207\320\270\321\201\320\273\320\276 \321\202\320\276\321\207\320\265\320\272\n"
"\320\264\320\273\321\217 \320\260\320\277\320\277\321\200\320\276\320\272\321\201\320\270\320\274\320\260\321\206\320\270\320\270 \320\275\320\260 \321\203\321\207\320\260\321\201\321\202\320\272\320\265", nullptr));
        lblShearCombo_ArgDeviationDetectCoef->setText(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\232\320\276\321\215\321\204\321\204\320\270\321\206\320\270\320\265\320\275\321\202 \320\264\320\276\320\277\321\203\321\201\321\202\320\270\320\274\320\276\321\201\321\202\320\270 \320\276\321\202\320\272\320\273\320\276\320\275\320\265\320\275\320\270\320\271", nullptr));
        lblShearCombo_ArgPolynomPower->setText(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\241\321\202\320\265\320\277\320\265\320\275\321\214 \320\277\320\276\320\273\320\270\320\275\320\276\320\274\320\260 \320\260\320\277\320\277\321\200\320\276\320\272\321\201\320\270\320\274\320\260\321\206\320\270\320\270", nullptr));
        lblShearCombo_ArgMaxWrongPointsCount->setText(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\234\320\260\320\272\321\201. \321\207\320\270\321\201\320\273\320\276 \321\202\320\276\321\207\320\265\320\272, \321\201\321\207\320\270\321\202\320\260\321\216\321\211\320\270\321\205\321\201\321\217 \320\262\321\213\320\261\321\200\320\276\321\201\320\276\320\274", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\243\320\264\320\260\320\273\320\265\320\275\320\270\320\265 \320\262\321\213\320\261\321\200\320\276\321\201\320\276\320\262 \320\277\320\276 \320\275\320\260\320\277\321\200\321\217\320\266\320\265\320\275\320\270\321\216", nullptr));
        lblShearCombo_ValPolynomPower->setText(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\241\321\202\320\265\320\277\320\265\320\275\321\214 \320\277\320\276\320\273\320\270\320\275\320\276\320\274\320\260 \320\260\320\277\320\277\321\200\320\276\320\272\321\201\320\270\320\274\320\260\321\206\320\270\320\270", nullptr));
        lblShearCombo_ValMinimalPointsForLocalApprox->setText(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\234\320\270\320\275\320\270\320\274\320\260\320\273\321\214\320\275\320\276\320\265 \321\207\320\270\321\201\320\273\320\276 \321\202\320\276\321\207\320\265\320\272\n"
"\320\264\320\273\321\217 \320\260\320\277\320\277\321\200\320\276\320\272\321\201\320\270\320\274\320\260\321\206\320\270\320\270 \320\275\320\260 \321\203\321\207\320\260\321\201\321\202\320\272\320\265", nullptr));
        lblShearCombo_ValDeviationDetectCoef->setText(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\232\320\276\321\215\321\204\321\204\320\270\321\206\320\270\320\265\320\275\321\202 \320\264\320\276\320\277\321\203\321\201\321\202\320\270\320\274\320\276\321\201\321\202\320\270 \320\276\321\202\320\272\320\273\320\276\320\275\320\265\320\275\320\270\320\271", nullptr));
        lblShearCombo_ValMaxWrongPointsCount->setText(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\234\320\260\320\272\321\201. \321\207\320\270\321\201\320\273\320\276 \321\202\320\276\321\207\320\265\320\272, \321\201\321\207\320\270\321\202\320\260\321\216\321\211\320\270\321\205\321\201\321\217 \320\262\321\213\320\261\321\200\320\276\321\201\320\276\320\274", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\236\320\264\320\275\320\276\320\277\320\273\320\276\321\201\320\272\320\276\321\201\321\202\320\275\320\276\320\271 \321\201\321\200\320\265\320\267", nullptr));
        grpSmooth->setTitle(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\235\320\260\321\201\321\202\321\200\320\276\320\271\320\272\320\270 \320\260\320\273\320\263\320\276\321\200\320\270\321\202\320\274\320\260 \321\201\320\263\320\273\320\260\320\266\320\270\320\262\320\260\320\275\320\270\321\217 \320\262\321\213\320\261\321\200\320\276\321\201\320\276\320\262", nullptr));
        lblSmooth_PointsAsBase->setText(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\247\320\270\321\201\320\273\320\276 \320\261\320\260\320\267\320\276\320\262\321\213\321\205 \321\202\320\276\321\207\320\265\320\272 \320\264\320\273\321\217 \321\201\320\263\320\273\320\260\320\266\320\270\320\262\320\260\320\275\320\270\321\217 \320\263\321\200\320\260\321\204\320\270\320\272\320\260", nullptr));
        grpCommon->setTitle(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\236\320\261\321\211\320\270\320\265 \320\275\320\260\321\201\321\202\321\200\320\276\320\271\320\272\320\270", nullptr));
        lblCommon_PolynomPower->setText(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\241\321\202\320\265\320\277\320\265\320\275\321\214 \320\277\320\276\320\273\320\270\320\275\320\276\320\274\320\260 \320\260\320\277\320\277\321\200\320\276\320\272\321\201\320\270\320\274\320\260\321\206\320\270\320\270", nullptr));
        lblCommon_PolynomPowerMax->setText(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "(\320\275\320\265 \320\261\320\276\320\273\320\265\320\265 ###)", nullptr));
        lblCommon_MinimalPointsForPrepare->setText(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\234\320\270\320\275\320\270\320\274\320\260\320\273\321\214\320\275\320\276\320\265 \321\207\320\270\321\201\320\273\320\276 \321\202\320\276\321\207\320\265\320\272 \320\264\320\260\320\275\320\275\321\213\321\205 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202\320\260,\n"
"\320\274\320\265\320\275\321\214\321\210\320\265 \320\272\320\276\321\202\320\276\321\200\320\276\320\263\320\276 \320\277\320\276\320\264\320\263\320\276\321\202\320\276\320\262\320\272\320\260 \320\275\320\265 \320\277\321\200\320\276\320\270\320\267\320\262\320\276\320\264\320\270\321\202\321\201\321\217", nullptr));
        lblCommon_MinimalPointsForLocalApproximation->setText(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\234\320\270\320\275\320\270\320\274\320\260\320\273\321\214\320\275\320\276\320\265 \321\207\320\270\321\201\320\273\320\276 \321\202\320\276\321\207\320\265\320\272\n"
"\320\264\320\273\321\217 \320\260\320\277\320\277\321\200\320\276\320\272\321\201\320\270\320\274\320\260\321\206\320\270\320\270 \320\275\320\260 \321\203\321\207\320\260\321\201\321\202\320\272\320\265", nullptr));
        btnDefaultValues->setText(QCoreApplication::translate("DialogExperimentDataPrepareConfig", "\320\227\320\275\320\260\321\207\320\265\320\275\320\270\321\217 \320\277\320\276 \321\203\320\274\320\276\320\273\321\207\320\260\320\275\320\270\321\216", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DialogExperimentDataPrepareConfig: public Ui_DialogExperimentDataPrepareConfig {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DLG_EXPERIMENTDATAPREPARECONFIG_H
