/********************************************************************************
** Form generated from reading UI file 'dlg_experimentcmprs.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DLG_EXPERIMENTCMPRS_H
#define UI_DLG_EXPERIMENTCMPRS_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "qcustomplot.h"
#include "qnumpadspinbox.h"

QT_BEGIN_NAMESPACE

class Ui_DialogExperimentCmprs
{
public:
    QGridLayout *gridLayout_9;
    QVBoxLayout *verticalLayout;
    QGroupBox *grpCommonData;
    QGridLayout *gridLayout_8;
    QHBoxLayout *horizontalLayout_16;
    QLabel *lblTitleProbaDeep;
    QLabel *lblProbaDeep;
    QSpacerItem *horizontalSpacer_16;
    QLabel *lblTitleProbaDeep_2;
    QLabel *lblProbaNaturalPress;
    QHBoxLayout *horizontalLayout;
    QLabel *lblTitleID;
    QLabel *lblID;
    QSpacerItem *horizontalSpacer;
    QHBoxLayout *horizontalLayout_5;
    QLabel *lblTitleObjectDescription;
    QLabel *lblObjectDescription;
    QSpacerItem *horizontalSpacer_3;
    QHBoxLayout *horizontalLayout_3;
    QLabel *lblTitleExperimentDate;
    QDateEdit *edtExperimentDate;
    QSpacerItem *horizontalSpacer_10;
    QHBoxLayout *horizontalLayout_10;
    QLabel *lblTitleDescription_2;
    QLineEdit *edtGruntState;
    QSpacerItem *horizontalSpacer_9;
    QHBoxLayout *horizontalLayout_11;
    QLabel *lblTitleDescription_3;
    QLineEdit *edtEquipment;
    QHBoxLayout *horizontalLayout_12;
    QLabel *lblTitleDescription;
    QLineEdit *edtDescription;
    QHBoxLayout *lytFileInDB;
    QLabel *lblTitleFileInDB;
    QLabel *lblFileInDB;
    QSpacerItem *spcFileInDB;
    QHBoxLayout *horizontalLayout_4;
    QLabel *lblTitleObjectID;
    QLabel *lblObjectID;
    QSpacerItem *horizontalSpacer_2;
    QLabel *lblTitleObjectName;
    QLabel *lblObjectName;
    QSpacerItem *horizontalSpacer_4;
    QHBoxLayout *horizontalLayout_9;
    QLabel *lblTitleSkvazhinaID;
    QLabel *lblSkvazhinaID;
    QSpacerItem *horizontalSpacer_7;
    QLabel *lblSkvazhinaName;
    QLabel *lblTitleSkvazhinaName;
    QSpacerItem *horizontalSpacer_8;
    QHBoxLayout *horizontalLayout_8;
    QLabel *lblTitleProbaID;
    QLabel *lblProbaID;
    QSpacerItem *horizontalSpacer_6;
    QLabel *lblTitleProbaName;
    QLabel *lblProbaName;
    QSpacerItem *horizontalSpacer_15;
    QGroupBox *grpExperimentData;
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout_14;
    QLabel *label_12;
    QNumpadSpinBox *spnBeta;
    QSpacerItem *horizontalSpacer_13;
    QHBoxLayout *horizontalLayout_13;
    QLabel *label_13;
    QComboBox *cmbDREN_TYPE;
    QSpacerItem *horizontalSpacer_12;
    QHBoxLayout *horizontalLayout_17;
    QLabel *label_14;
    QComboBox *cmbPRESS_TYPE;
    QSpacerItem *horizontalSpacer_17;
    QHBoxLayout *horizontalLayout_2;
    QGroupBox *grpDataSource;
    QGridLayout *gridLayout_3;
    QLabel *label_2;
    QStackedWidget *stkDataSource;
    QWidget *pgLiga;
    QGridLayout *gridLayout_6;
    QToolButton *btnLiga_SourceFile;
    QLineEdit *edtLiga_SourceFile;
    QLabel *lblLiga_Title1SourceFile;
    QLabel *lblLiga_Title2SourceFile;
    QLineEdit *edtLiga_SourceFile_2;
    QWidget *pgCopyFromTable;
    QPushButton *pushButton;
    QWidget *pgGeoTek;
    QGridLayout *gridLayout_2;
    QToolButton *btnGeoTek_SourceFile;
    QLabel *lblGeoTek_Title2SourceFile;
    QLineEdit *edtGeoTek_SourceFile_2;
    QLineEdit *edtGeoTek_SourceFile;
    QLabel *lblGeoTek_Title1SourceFile;
    QWidget *pgIncorrect;
    QGridLayout *gridLayout_5;
    QLabel *label_4;
    QLabel *label_3;
    QSpacerItem *horizontalSpacer_11;
    QComboBox *cmbSourceType;
    QSpacerItem *verticalSpacer;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label;
    QLabel *lblMainTitle;
    QLabel *lblDEBUGMODEWARNING;
    QHBoxLayout *horizontalLayout_7;
    QPushButton *btnExperimentDataPanel;
    QSpacerItem *horizontalSpacer_5;
    QPushButton *btnClose;
    QPushButton *btnOk;
    QPushButton *btnCancel;
    QGroupBox *grpExperimentDataPanel;
    QGridLayout *gridLayout_7;
    QVBoxLayout *verticalLayout_2;
    QTableWidget *tableWidget;
    QLabel *lblPrepareToolsTitle;
    QHBoxLayout *horizontalLayout_15;
    QToolButton *btnPrepareCombo;
    QToolButton *btnPrepareCutLeft;
    QToolButton *btnPrepareCutRight;
    QToolButton *btnPrepareDelInterval;
    QToolButton *btnPrepareMoveZero;
    QToolButton *btnPrepareSmooth;
    QToolButton *btnPrepareScale;
    QToolButton *btnPrepareAutoCalc;
    QSpacerItem *horizontalSpacer_14;
    QToolButton *btnPrepareUndoAll;
    QTabWidget *tabWidget;
    QWidget *tab_5;
    QGridLayout *gridLayout_10;
    QCustomPlot *wgtPlot_e_t;
    QWidget *tab_6;
    QGridLayout *gridLayout_4;
    QCustomPlot *wgtPlot_p_t;
    QWidget *tab;
    QGridLayout *gridLayout_11;
    QCustomPlot *wgtPlot_e_p;

    void setupUi(QDialog *DialogExperimentCmprs)
    {
        if (DialogExperimentCmprs->objectName().isEmpty())
            DialogExperimentCmprs->setObjectName(QString::fromUtf8("DialogExperimentCmprs"));
        DialogExperimentCmprs->resize(1305, 784);
        gridLayout_9 = new QGridLayout(DialogExperimentCmprs);
        gridLayout_9->setObjectName(QString::fromUtf8("gridLayout_9"));
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        grpCommonData = new QGroupBox(DialogExperimentCmprs);
        grpCommonData->setObjectName(QString::fromUtf8("grpCommonData"));
        gridLayout_8 = new QGridLayout(grpCommonData);
        gridLayout_8->setObjectName(QString::fromUtf8("gridLayout_8"));
        horizontalLayout_16 = new QHBoxLayout();
        horizontalLayout_16->setObjectName(QString::fromUtf8("horizontalLayout_16"));
        lblTitleProbaDeep = new QLabel(grpCommonData);
        lblTitleProbaDeep->setObjectName(QString::fromUtf8("lblTitleProbaDeep"));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(lblTitleProbaDeep->sizePolicy().hasHeightForWidth());
        lblTitleProbaDeep->setSizePolicy(sizePolicy);

        horizontalLayout_16->addWidget(lblTitleProbaDeep);

        lblProbaDeep = new QLabel(grpCommonData);
        lblProbaDeep->setObjectName(QString::fromUtf8("lblProbaDeep"));
        sizePolicy.setHeightForWidth(lblProbaDeep->sizePolicy().hasHeightForWidth());
        lblProbaDeep->setSizePolicy(sizePolicy);

        horizontalLayout_16->addWidget(lblProbaDeep);

        horizontalSpacer_16 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_16->addItem(horizontalSpacer_16);

        lblTitleProbaDeep_2 = new QLabel(grpCommonData);
        lblTitleProbaDeep_2->setObjectName(QString::fromUtf8("lblTitleProbaDeep_2"));
        sizePolicy.setHeightForWidth(lblTitleProbaDeep_2->sizePolicy().hasHeightForWidth());
        lblTitleProbaDeep_2->setSizePolicy(sizePolicy);

        horizontalLayout_16->addWidget(lblTitleProbaDeep_2);

        lblProbaNaturalPress = new QLabel(grpCommonData);
        lblProbaNaturalPress->setObjectName(QString::fromUtf8("lblProbaNaturalPress"));
        sizePolicy.setHeightForWidth(lblProbaNaturalPress->sizePolicy().hasHeightForWidth());
        lblProbaNaturalPress->setSizePolicy(sizePolicy);

        horizontalLayout_16->addWidget(lblProbaNaturalPress);


        gridLayout_8->addLayout(horizontalLayout_16, 8, 0, 1, 1);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout->setContentsMargins(-1, 0, -1, 0);
        lblTitleID = new QLabel(grpCommonData);
        lblTitleID->setObjectName(QString::fromUtf8("lblTitleID"));
        sizePolicy.setHeightForWidth(lblTitleID->sizePolicy().hasHeightForWidth());
        lblTitleID->setSizePolicy(sizePolicy);

        horizontalLayout->addWidget(lblTitleID);

        lblID = new QLabel(grpCommonData);
        lblID->setObjectName(QString::fromUtf8("lblID"));
        sizePolicy.setHeightForWidth(lblID->sizePolicy().hasHeightForWidth());
        lblID->setSizePolicy(sizePolicy);

        horizontalLayout->addWidget(lblID);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);


        gridLayout_8->addLayout(horizontalLayout, 2, 0, 1, 1);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setSpacing(6);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        horizontalLayout_5->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout_5->setContentsMargins(-1, 0, -1, 0);
        lblTitleObjectDescription = new QLabel(grpCommonData);
        lblTitleObjectDescription->setObjectName(QString::fromUtf8("lblTitleObjectDescription"));

        horizontalLayout_5->addWidget(lblTitleObjectDescription);

        lblObjectDescription = new QLabel(grpCommonData);
        lblObjectDescription->setObjectName(QString::fromUtf8("lblObjectDescription"));

        horizontalLayout_5->addWidget(lblObjectDescription);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_3);


        gridLayout_8->addLayout(horizontalLayout_5, 4, 0, 1, 1);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        lblTitleExperimentDate = new QLabel(grpCommonData);
        lblTitleExperimentDate->setObjectName(QString::fromUtf8("lblTitleExperimentDate"));

        horizontalLayout_3->addWidget(lblTitleExperimentDate);

        edtExperimentDate = new QDateEdit(grpCommonData);
        edtExperimentDate->setObjectName(QString::fromUtf8("edtExperimentDate"));

        horizontalLayout_3->addWidget(edtExperimentDate);

        horizontalSpacer_10 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_10);


        gridLayout_8->addLayout(horizontalLayout_3, 12, 0, 1, 1);

        horizontalLayout_10 = new QHBoxLayout();
        horizontalLayout_10->setObjectName(QString::fromUtf8("horizontalLayout_10"));
        lblTitleDescription_2 = new QLabel(grpCommonData);
        lblTitleDescription_2->setObjectName(QString::fromUtf8("lblTitleDescription_2"));

        horizontalLayout_10->addWidget(lblTitleDescription_2);

        edtGruntState = new QLineEdit(grpCommonData);
        edtGruntState->setObjectName(QString::fromUtf8("edtGruntState"));

        horizontalLayout_10->addWidget(edtGruntState);

        horizontalSpacer_9 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_10->addItem(horizontalSpacer_9);


        gridLayout_8->addLayout(horizontalLayout_10, 13, 0, 1, 1);

        horizontalLayout_11 = new QHBoxLayout();
        horizontalLayout_11->setObjectName(QString::fromUtf8("horizontalLayout_11"));
        lblTitleDescription_3 = new QLabel(grpCommonData);
        lblTitleDescription_3->setObjectName(QString::fromUtf8("lblTitleDescription_3"));

        horizontalLayout_11->addWidget(lblTitleDescription_3);

        edtEquipment = new QLineEdit(grpCommonData);
        edtEquipment->setObjectName(QString::fromUtf8("edtEquipment"));

        horizontalLayout_11->addWidget(edtEquipment);


        gridLayout_8->addLayout(horizontalLayout_11, 14, 0, 1, 1);

        horizontalLayout_12 = new QHBoxLayout();
        horizontalLayout_12->setObjectName(QString::fromUtf8("horizontalLayout_12"));
        lblTitleDescription = new QLabel(grpCommonData);
        lblTitleDescription->setObjectName(QString::fromUtf8("lblTitleDescription"));

        horizontalLayout_12->addWidget(lblTitleDescription);

        edtDescription = new QLineEdit(grpCommonData);
        edtDescription->setObjectName(QString::fromUtf8("edtDescription"));

        horizontalLayout_12->addWidget(edtDescription);


        gridLayout_8->addLayout(horizontalLayout_12, 15, 0, 1, 1);

        lytFileInDB = new QHBoxLayout();
        lytFileInDB->setObjectName(QString::fromUtf8("lytFileInDB"));
        lblTitleFileInDB = new QLabel(grpCommonData);
        lblTitleFileInDB->setObjectName(QString::fromUtf8("lblTitleFileInDB"));

        lytFileInDB->addWidget(lblTitleFileInDB);

        lblFileInDB = new QLabel(grpCommonData);
        lblFileInDB->setObjectName(QString::fromUtf8("lblFileInDB"));

        lytFileInDB->addWidget(lblFileInDB);

        spcFileInDB = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        lytFileInDB->addItem(spcFileInDB);


        gridLayout_8->addLayout(lytFileInDB, 11, 0, 1, 1);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        horizontalLayout_4->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout_4->setContentsMargins(-1, 0, -1, 0);
        lblTitleObjectID = new QLabel(grpCommonData);
        lblTitleObjectID->setObjectName(QString::fromUtf8("lblTitleObjectID"));
        sizePolicy.setHeightForWidth(lblTitleObjectID->sizePolicy().hasHeightForWidth());
        lblTitleObjectID->setSizePolicy(sizePolicy);

        horizontalLayout_4->addWidget(lblTitleObjectID);

        lblObjectID = new QLabel(grpCommonData);
        lblObjectID->setObjectName(QString::fromUtf8("lblObjectID"));
        sizePolicy.setHeightForWidth(lblObjectID->sizePolicy().hasHeightForWidth());
        lblObjectID->setSizePolicy(sizePolicy);

        horizontalLayout_4->addWidget(lblObjectID);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_2);

        lblTitleObjectName = new QLabel(grpCommonData);
        lblTitleObjectName->setObjectName(QString::fromUtf8("lblTitleObjectName"));
        sizePolicy.setHeightForWidth(lblTitleObjectName->sizePolicy().hasHeightForWidth());
        lblTitleObjectName->setSizePolicy(sizePolicy);

        horizontalLayout_4->addWidget(lblTitleObjectName);

        lblObjectName = new QLabel(grpCommonData);
        lblObjectName->setObjectName(QString::fromUtf8("lblObjectName"));
        sizePolicy.setHeightForWidth(lblObjectName->sizePolicy().hasHeightForWidth());
        lblObjectName->setSizePolicy(sizePolicy);

        horizontalLayout_4->addWidget(lblObjectName);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_4);


        gridLayout_8->addLayout(horizontalLayout_4, 3, 0, 1, 1);

        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setSpacing(6);
        horizontalLayout_9->setObjectName(QString::fromUtf8("horizontalLayout_9"));
        horizontalLayout_9->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout_9->setContentsMargins(-1, 0, -1, 0);
        lblTitleSkvazhinaID = new QLabel(grpCommonData);
        lblTitleSkvazhinaID->setObjectName(QString::fromUtf8("lblTitleSkvazhinaID"));
        sizePolicy.setHeightForWidth(lblTitleSkvazhinaID->sizePolicy().hasHeightForWidth());
        lblTitleSkvazhinaID->setSizePolicy(sizePolicy);

        horizontalLayout_9->addWidget(lblTitleSkvazhinaID);

        lblSkvazhinaID = new QLabel(grpCommonData);
        lblSkvazhinaID->setObjectName(QString::fromUtf8("lblSkvazhinaID"));
        sizePolicy.setHeightForWidth(lblSkvazhinaID->sizePolicy().hasHeightForWidth());
        lblSkvazhinaID->setSizePolicy(sizePolicy);

        horizontalLayout_9->addWidget(lblSkvazhinaID);

        horizontalSpacer_7 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_9->addItem(horizontalSpacer_7);

        lblSkvazhinaName = new QLabel(grpCommonData);
        lblSkvazhinaName->setObjectName(QString::fromUtf8("lblSkvazhinaName"));
        sizePolicy.setHeightForWidth(lblSkvazhinaName->sizePolicy().hasHeightForWidth());
        lblSkvazhinaName->setSizePolicy(sizePolicy);

        horizontalLayout_9->addWidget(lblSkvazhinaName);

        lblTitleSkvazhinaName = new QLabel(grpCommonData);
        lblTitleSkvazhinaName->setObjectName(QString::fromUtf8("lblTitleSkvazhinaName"));
        sizePolicy.setHeightForWidth(lblTitleSkvazhinaName->sizePolicy().hasHeightForWidth());
        lblTitleSkvazhinaName->setSizePolicy(sizePolicy);

        horizontalLayout_9->addWidget(lblTitleSkvazhinaName);

        horizontalSpacer_8 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_9->addItem(horizontalSpacer_8);


        gridLayout_8->addLayout(horizontalLayout_9, 5, 0, 1, 1);

        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setSpacing(6);
        horizontalLayout_8->setObjectName(QString::fromUtf8("horizontalLayout_8"));
        horizontalLayout_8->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout_8->setContentsMargins(-1, 0, -1, 0);
        lblTitleProbaID = new QLabel(grpCommonData);
        lblTitleProbaID->setObjectName(QString::fromUtf8("lblTitleProbaID"));
        sizePolicy.setHeightForWidth(lblTitleProbaID->sizePolicy().hasHeightForWidth());
        lblTitleProbaID->setSizePolicy(sizePolicy);

        horizontalLayout_8->addWidget(lblTitleProbaID);

        lblProbaID = new QLabel(grpCommonData);
        lblProbaID->setObjectName(QString::fromUtf8("lblProbaID"));
        sizePolicy.setHeightForWidth(lblProbaID->sizePolicy().hasHeightForWidth());
        lblProbaID->setSizePolicy(sizePolicy);

        horizontalLayout_8->addWidget(lblProbaID);

        horizontalSpacer_6 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_8->addItem(horizontalSpacer_6);

        lblTitleProbaName = new QLabel(grpCommonData);
        lblTitleProbaName->setObjectName(QString::fromUtf8("lblTitleProbaName"));
        sizePolicy.setHeightForWidth(lblTitleProbaName->sizePolicy().hasHeightForWidth());
        lblTitleProbaName->setSizePolicy(sizePolicy);

        horizontalLayout_8->addWidget(lblTitleProbaName);

        lblProbaName = new QLabel(grpCommonData);
        lblProbaName->setObjectName(QString::fromUtf8("lblProbaName"));
        sizePolicy.setHeightForWidth(lblProbaName->sizePolicy().hasHeightForWidth());
        lblProbaName->setSizePolicy(sizePolicy);

        horizontalLayout_8->addWidget(lblProbaName);

        horizontalSpacer_15 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_8->addItem(horizontalSpacer_15);


        gridLayout_8->addLayout(horizontalLayout_8, 6, 0, 1, 1);


        verticalLayout->addWidget(grpCommonData);

        grpExperimentData = new QGroupBox(DialogExperimentCmprs);
        grpExperimentData->setObjectName(QString::fromUtf8("grpExperimentData"));
        gridLayout = new QGridLayout(grpExperimentData);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        horizontalLayout_14 = new QHBoxLayout();
        horizontalLayout_14->setObjectName(QString::fromUtf8("horizontalLayout_14"));
        label_12 = new QLabel(grpExperimentData);
        label_12->setObjectName(QString::fromUtf8("label_12"));

        horizontalLayout_14->addWidget(label_12);

        spnBeta = new QNumpadSpinBox(grpExperimentData);
        spnBeta->setObjectName(QString::fromUtf8("spnBeta"));
        spnBeta->setDecimals(2);
        spnBeta->setMaximum(99999.990000000005239);

        horizontalLayout_14->addWidget(spnBeta);

        horizontalSpacer_13 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_14->addItem(horizontalSpacer_13);


        gridLayout->addLayout(horizontalLayout_14, 2, 1, 1, 2);

        horizontalLayout_13 = new QHBoxLayout();
        horizontalLayout_13->setObjectName(QString::fromUtf8("horizontalLayout_13"));
        label_13 = new QLabel(grpExperimentData);
        label_13->setObjectName(QString::fromUtf8("label_13"));

        horizontalLayout_13->addWidget(label_13);

        cmbDREN_TYPE = new QComboBox(grpExperimentData);
        cmbDREN_TYPE->addItem(QString());
        cmbDREN_TYPE->addItem(QString());
        cmbDREN_TYPE->addItem(QString());
        cmbDREN_TYPE->setObjectName(QString::fromUtf8("cmbDREN_TYPE"));

        horizontalLayout_13->addWidget(cmbDREN_TYPE);

        horizontalSpacer_12 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_13->addItem(horizontalSpacer_12);


        gridLayout->addLayout(horizontalLayout_13, 1, 1, 1, 2);

        horizontalLayout_17 = new QHBoxLayout();
        horizontalLayout_17->setObjectName(QString::fromUtf8("horizontalLayout_17"));
        label_14 = new QLabel(grpExperimentData);
        label_14->setObjectName(QString::fromUtf8("label_14"));

        horizontalLayout_17->addWidget(label_14);

        cmbPRESS_TYPE = new QComboBox(grpExperimentData);
        cmbPRESS_TYPE->addItem(QString());
        cmbPRESS_TYPE->addItem(QString());
        cmbPRESS_TYPE->setObjectName(QString::fromUtf8("cmbPRESS_TYPE"));

        horizontalLayout_17->addWidget(cmbPRESS_TYPE);

        horizontalSpacer_17 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_17->addItem(horizontalSpacer_17);


        gridLayout->addLayout(horizontalLayout_17, 0, 1, 1, 1);


        verticalLayout->addWidget(grpExperimentData);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));

        verticalLayout->addLayout(horizontalLayout_2);

        grpDataSource = new QGroupBox(DialogExperimentCmprs);
        grpDataSource->setObjectName(QString::fromUtf8("grpDataSource"));
        gridLayout_3 = new QGridLayout(grpDataSource);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        label_2 = new QLabel(grpDataSource);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        QSizePolicy sizePolicy1(QSizePolicy::Fixed, QSizePolicy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(label_2->sizePolicy().hasHeightForWidth());
        label_2->setSizePolicy(sizePolicy1);

        gridLayout_3->addWidget(label_2, 1, 0, 1, 1);

        stkDataSource = new QStackedWidget(grpDataSource);
        stkDataSource->setObjectName(QString::fromUtf8("stkDataSource"));
        pgLiga = new QWidget();
        pgLiga->setObjectName(QString::fromUtf8("pgLiga"));
        gridLayout_6 = new QGridLayout(pgLiga);
        gridLayout_6->setObjectName(QString::fromUtf8("gridLayout_6"));
        btnLiga_SourceFile = new QToolButton(pgLiga);
        btnLiga_SourceFile->setObjectName(QString::fromUtf8("btnLiga_SourceFile"));

        gridLayout_6->addWidget(btnLiga_SourceFile, 0, 2, 1, 1);

        edtLiga_SourceFile = new QLineEdit(pgLiga);
        edtLiga_SourceFile->setObjectName(QString::fromUtf8("edtLiga_SourceFile"));

        gridLayout_6->addWidget(edtLiga_SourceFile, 0, 1, 1, 1);

        lblLiga_Title1SourceFile = new QLabel(pgLiga);
        lblLiga_Title1SourceFile->setObjectName(QString::fromUtf8("lblLiga_Title1SourceFile"));

        gridLayout_6->addWidget(lblLiga_Title1SourceFile, 0, 0, 1, 1);

        lblLiga_Title2SourceFile = new QLabel(pgLiga);
        lblLiga_Title2SourceFile->setObjectName(QString::fromUtf8("lblLiga_Title2SourceFile"));

        gridLayout_6->addWidget(lblLiga_Title2SourceFile, 1, 0, 1, 1);

        edtLiga_SourceFile_2 = new QLineEdit(pgLiga);
        edtLiga_SourceFile_2->setObjectName(QString::fromUtf8("edtLiga_SourceFile_2"));

        gridLayout_6->addWidget(edtLiga_SourceFile_2, 2, 0, 1, 3);

        stkDataSource->addWidget(pgLiga);
        pgCopyFromTable = new QWidget();
        pgCopyFromTable->setObjectName(QString::fromUtf8("pgCopyFromTable"));
        pushButton = new QPushButton(pgCopyFromTable);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setGeometry(QRect(60, 70, 241, 23));
        stkDataSource->addWidget(pgCopyFromTable);
        pgGeoTek = new QWidget();
        pgGeoTek->setObjectName(QString::fromUtf8("pgGeoTek"));
        gridLayout_2 = new QGridLayout(pgGeoTek);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        btnGeoTek_SourceFile = new QToolButton(pgGeoTek);
        btnGeoTek_SourceFile->setObjectName(QString::fromUtf8("btnGeoTek_SourceFile"));

        gridLayout_2->addWidget(btnGeoTek_SourceFile, 1, 2, 1, 1);

        lblGeoTek_Title2SourceFile = new QLabel(pgGeoTek);
        lblGeoTek_Title2SourceFile->setObjectName(QString::fromUtf8("lblGeoTek_Title2SourceFile"));

        gridLayout_2->addWidget(lblGeoTek_Title2SourceFile, 3, 0, 1, 1);

        edtGeoTek_SourceFile_2 = new QLineEdit(pgGeoTek);
        edtGeoTek_SourceFile_2->setObjectName(QString::fromUtf8("edtGeoTek_SourceFile_2"));

        gridLayout_2->addWidget(edtGeoTek_SourceFile_2, 4, 0, 1, 3);

        edtGeoTek_SourceFile = new QLineEdit(pgGeoTek);
        edtGeoTek_SourceFile->setObjectName(QString::fromUtf8("edtGeoTek_SourceFile"));

        gridLayout_2->addWidget(edtGeoTek_SourceFile, 1, 1, 1, 1);

        lblGeoTek_Title1SourceFile = new QLabel(pgGeoTek);
        lblGeoTek_Title1SourceFile->setObjectName(QString::fromUtf8("lblGeoTek_Title1SourceFile"));

        gridLayout_2->addWidget(lblGeoTek_Title1SourceFile, 1, 0, 1, 1);

        stkDataSource->addWidget(pgGeoTek);
        pgIncorrect = new QWidget();
        pgIncorrect->setObjectName(QString::fromUtf8("pgIncorrect"));
        gridLayout_5 = new QGridLayout(pgIncorrect);
        gridLayout_5->setObjectName(QString::fromUtf8("gridLayout_5"));
        label_4 = new QLabel(pgIncorrect);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setPixmap(QPixmap(QString::fromUtf8(":/PICS/Warning_m.png")));
        label_4->setScaledContents(false);

        gridLayout_5->addWidget(label_4, 0, 0, 1, 1);

        label_3 = new QLabel(pgIncorrect);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        QFont font;
        font.setPointSize(12);
        label_3->setFont(font);
        label_3->setScaledContents(false);

        gridLayout_5->addWidget(label_3, 0, 1, 1, 1);

        horizontalSpacer_11 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_5->addItem(horizontalSpacer_11, 0, 2, 1, 1);

        stkDataSource->addWidget(pgIncorrect);

        gridLayout_3->addWidget(stkDataSource, 3, 0, 1, 3);

        cmbSourceType = new QComboBox(grpDataSource);
        cmbSourceType->addItem(QString());
        cmbSourceType->addItem(QString());
        cmbSourceType->addItem(QString());
        cmbSourceType->setObjectName(QString::fromUtf8("cmbSourceType"));

        gridLayout_3->addWidget(cmbSourceType, 1, 1, 1, 2);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        gridLayout_3->addItem(verticalSpacer, 4, 0, 1, 1);


        verticalLayout->addWidget(grpDataSource);

        verticalLayout->setStretch(3, 1);

        gridLayout_9->addLayout(verticalLayout, 2, 0, 1, 1);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        label = new QLabel(DialogExperimentCmprs);
        label->setObjectName(QString::fromUtf8("label"));
        sizePolicy1.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy1);
        label->setMaximumSize(QSize(40, 40));
        label->setPixmap(QPixmap(QString::fromUtf8(":/PICS/experiment_data_m.png")));
        label->setScaledContents(true);

        horizontalLayout_6->addWidget(label);

        lblMainTitle = new QLabel(DialogExperimentCmprs);
        lblMainTitle->setObjectName(QString::fromUtf8("lblMainTitle"));
        sizePolicy.setHeightForWidth(lblMainTitle->sizePolicy().hasHeightForWidth());
        lblMainTitle->setSizePolicy(sizePolicy);
        lblMainTitle->setLayoutDirection(Qt::LeftToRight);
        lblMainTitle->setAlignment(Qt::AlignCenter);

        horizontalLayout_6->addWidget(lblMainTitle);

        lblDEBUGMODEWARNING = new QLabel(DialogExperimentCmprs);
        lblDEBUGMODEWARNING->setObjectName(QString::fromUtf8("lblDEBUGMODEWARNING"));
        lblDEBUGMODEWARNING->setFont(font);
        lblDEBUGMODEWARNING->setStyleSheet(QString::fromUtf8("color: rgb(255, 0, 0);"));

        horizontalLayout_6->addWidget(lblDEBUGMODEWARNING);


        gridLayout_9->addLayout(horizontalLayout_6, 0, 0, 2, 2);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        btnExperimentDataPanel = new QPushButton(DialogExperimentCmprs);
        btnExperimentDataPanel->setObjectName(QString::fromUtf8("btnExperimentDataPanel"));

        horizontalLayout_7->addWidget(btnExperimentDataPanel);

        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_7->addItem(horizontalSpacer_5);

        btnClose = new QPushButton(DialogExperimentCmprs);
        btnClose->setObjectName(QString::fromUtf8("btnClose"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/PICS/exit_5.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnClose->setIcon(icon);

        horizontalLayout_7->addWidget(btnClose);

        btnOk = new QPushButton(DialogExperimentCmprs);
        btnOk->setObjectName(QString::fromUtf8("btnOk"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/PICS/Ok_2.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnOk->setIcon(icon1);

        horizontalLayout_7->addWidget(btnOk);

        btnCancel = new QPushButton(DialogExperimentCmprs);
        btnCancel->setObjectName(QString::fromUtf8("btnCancel"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/PICS/Cancel.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnCancel->setIcon(icon2);

        horizontalLayout_7->addWidget(btnCancel);


        gridLayout_9->addLayout(horizontalLayout_7, 3, 0, 1, 2);

        grpExperimentDataPanel = new QGroupBox(DialogExperimentCmprs);
        grpExperimentDataPanel->setObjectName(QString::fromUtf8("grpExperimentDataPanel"));
        gridLayout_7 = new QGridLayout(grpExperimentDataPanel);
        gridLayout_7->setObjectName(QString::fromUtf8("gridLayout_7"));
        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        tableWidget = new QTableWidget(grpExperimentDataPanel);
        tableWidget->setObjectName(QString::fromUtf8("tableWidget"));
        tableWidget->setSelectionMode(QAbstractItemView::ExtendedSelection);
        tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);

        verticalLayout_2->addWidget(tableWidget);

        lblPrepareToolsTitle = new QLabel(grpExperimentDataPanel);
        lblPrepareToolsTitle->setObjectName(QString::fromUtf8("lblPrepareToolsTitle"));
        lblPrepareToolsTitle->setAlignment(Qt::AlignCenter);

        verticalLayout_2->addWidget(lblPrepareToolsTitle);

        horizontalLayout_15 = new QHBoxLayout();
        horizontalLayout_15->setObjectName(QString::fromUtf8("horizontalLayout_15"));
        btnPrepareCombo = new QToolButton(grpExperimentDataPanel);
        btnPrepareCombo->setObjectName(QString::fromUtf8("btnPrepareCombo"));
        btnPrepareCombo->setToolTipDuration(0);
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/PICS/graph_prepare_08.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnPrepareCombo->setIcon(icon3);
        btnPrepareCombo->setIconSize(QSize(50, 50));
        btnPrepareCombo->setToolButtonStyle(Qt::ToolButtonIconOnly);

        horizontalLayout_15->addWidget(btnPrepareCombo);

        btnPrepareCutLeft = new QToolButton(grpExperimentDataPanel);
        btnPrepareCutLeft->setObjectName(QString::fromUtf8("btnPrepareCutLeft"));
        btnPrepareCutLeft->setToolTipDuration(0);
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/PICS/graph_prepare_01.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnPrepareCutLeft->setIcon(icon4);
        btnPrepareCutLeft->setIconSize(QSize(50, 50));
        btnPrepareCutLeft->setToolButtonStyle(Qt::ToolButtonIconOnly);

        horizontalLayout_15->addWidget(btnPrepareCutLeft);

        btnPrepareCutRight = new QToolButton(grpExperimentDataPanel);
        btnPrepareCutRight->setObjectName(QString::fromUtf8("btnPrepareCutRight"));
        btnPrepareCutRight->setToolTipDuration(0);
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/PICS/graph_prepare_02.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnPrepareCutRight->setIcon(icon5);
        btnPrepareCutRight->setIconSize(QSize(50, 50));
        btnPrepareCutRight->setToolButtonStyle(Qt::ToolButtonIconOnly);

        horizontalLayout_15->addWidget(btnPrepareCutRight);

        btnPrepareDelInterval = new QToolButton(grpExperimentDataPanel);
        btnPrepareDelInterval->setObjectName(QString::fromUtf8("btnPrepareDelInterval"));
        btnPrepareDelInterval->setToolTipDuration(0);
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/PICS/graph_prepare_06.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnPrepareDelInterval->setIcon(icon6);
        btnPrepareDelInterval->setIconSize(QSize(50, 50));
        btnPrepareDelInterval->setToolButtonStyle(Qt::ToolButtonIconOnly);

        horizontalLayout_15->addWidget(btnPrepareDelInterval);

        btnPrepareMoveZero = new QToolButton(grpExperimentDataPanel);
        btnPrepareMoveZero->setObjectName(QString::fromUtf8("btnPrepareMoveZero"));
        btnPrepareMoveZero->setToolTipDuration(0);
        QIcon icon7;
        icon7.addFile(QString::fromUtf8(":/PICS/graph_prepare_03.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnPrepareMoveZero->setIcon(icon7);
        btnPrepareMoveZero->setIconSize(QSize(50, 50));
        btnPrepareMoveZero->setToolButtonStyle(Qt::ToolButtonIconOnly);

        horizontalLayout_15->addWidget(btnPrepareMoveZero);

        btnPrepareSmooth = new QToolButton(grpExperimentDataPanel);
        btnPrepareSmooth->setObjectName(QString::fromUtf8("btnPrepareSmooth"));
        btnPrepareSmooth->setToolTipDuration(0);
        QIcon icon8;
        icon8.addFile(QString::fromUtf8(":/PICS/graph_prepare_04.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnPrepareSmooth->setIcon(icon8);
        btnPrepareSmooth->setIconSize(QSize(50, 50));
        btnPrepareSmooth->setToolButtonStyle(Qt::ToolButtonIconOnly);

        horizontalLayout_15->addWidget(btnPrepareSmooth);

        btnPrepareScale = new QToolButton(grpExperimentDataPanel);
        btnPrepareScale->setObjectName(QString::fromUtf8("btnPrepareScale"));
        btnPrepareScale->setToolTipDuration(0);
        QIcon icon9;
        icon9.addFile(QString::fromUtf8(":/PICS/graph_prepare_09.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnPrepareScale->setIcon(icon9);
        btnPrepareScale->setIconSize(QSize(50, 50));
        btnPrepareScale->setToolButtonStyle(Qt::ToolButtonIconOnly);

        horizontalLayout_15->addWidget(btnPrepareScale);

        btnPrepareAutoCalc = new QToolButton(grpExperimentDataPanel);
        btnPrepareAutoCalc->setObjectName(QString::fromUtf8("btnPrepareAutoCalc"));
        btnPrepareAutoCalc->setToolTipDuration(0);
        QIcon icon10;
        icon10.addFile(QString::fromUtf8(":/PICS/AddSub.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnPrepareAutoCalc->setIcon(icon10);
        btnPrepareAutoCalc->setIconSize(QSize(50, 50));
        btnPrepareAutoCalc->setToolButtonStyle(Qt::ToolButtonIconOnly);

        horizontalLayout_15->addWidget(btnPrepareAutoCalc);

        horizontalSpacer_14 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_15->addItem(horizontalSpacer_14);

        btnPrepareUndoAll = new QToolButton(grpExperimentDataPanel);
        btnPrepareUndoAll->setObjectName(QString::fromUtf8("btnPrepareUndoAll"));
        btnPrepareUndoAll->setToolTipDuration(0);
        QIcon icon11;
        icon11.addFile(QString::fromUtf8(":/PICS/graph_prepare_05.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnPrepareUndoAll->setIcon(icon11);
        btnPrepareUndoAll->setIconSize(QSize(50, 50));
        btnPrepareUndoAll->setToolButtonStyle(Qt::ToolButtonIconOnly);

        horizontalLayout_15->addWidget(btnPrepareUndoAll);


        verticalLayout_2->addLayout(horizontalLayout_15);


        gridLayout_7->addLayout(verticalLayout_2, 0, 0, 1, 2);

        tabWidget = new QTabWidget(grpExperimentDataPanel);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tab_5 = new QWidget();
        tab_5->setObjectName(QString::fromUtf8("tab_5"));
        gridLayout_10 = new QGridLayout(tab_5);
        gridLayout_10->setObjectName(QString::fromUtf8("gridLayout_10"));
        wgtPlot_e_t = new QCustomPlot(tab_5);
        wgtPlot_e_t->setObjectName(QString::fromUtf8("wgtPlot_e_t"));
        wgtPlot_e_t->setMinimumSize(QSize(0, 300));
        wgtPlot_e_t->setSizeIncrement(QSize(0, 0));

        gridLayout_10->addWidget(wgtPlot_e_t, 0, 0, 1, 1);

        tabWidget->addTab(tab_5, QString());
        tab_6 = new QWidget();
        tab_6->setObjectName(QString::fromUtf8("tab_6"));
        gridLayout_4 = new QGridLayout(tab_6);
        gridLayout_4->setObjectName(QString::fromUtf8("gridLayout_4"));
        wgtPlot_p_t = new QCustomPlot(tab_6);
        wgtPlot_p_t->setObjectName(QString::fromUtf8("wgtPlot_p_t"));
        wgtPlot_p_t->setMinimumSize(QSize(0, 300));
        wgtPlot_p_t->setSizeIncrement(QSize(0, 0));

        gridLayout_4->addWidget(wgtPlot_p_t, 0, 0, 1, 1);

        tabWidget->addTab(tab_6, QString());
        tab = new QWidget();
        tab->setObjectName(QString::fromUtf8("tab"));
        gridLayout_11 = new QGridLayout(tab);
        gridLayout_11->setObjectName(QString::fromUtf8("gridLayout_11"));
        wgtPlot_e_p = new QCustomPlot(tab);
        wgtPlot_e_p->setObjectName(QString::fromUtf8("wgtPlot_e_p"));
        wgtPlot_e_p->setMinimumSize(QSize(0, 300));
        wgtPlot_e_p->setSizeIncrement(QSize(0, 0));

        gridLayout_11->addWidget(wgtPlot_e_p, 0, 0, 1, 1);

        tabWidget->addTab(tab, QString());

        gridLayout_7->addWidget(tabWidget, 1, 0, 1, 2);


        gridLayout_9->addWidget(grpExperimentDataPanel, 2, 1, 1, 1);

        gridLayout_9->setColumnStretch(1, 1);

        retranslateUi(DialogExperimentCmprs);

        stkDataSource->setCurrentIndex(2);
        btnClose->setDefault(false);
        btnOk->setDefault(false);
        btnCancel->setDefault(false);
        tabWidget->setCurrentIndex(2);


        QMetaObject::connectSlotsByName(DialogExperimentCmprs);
    } // setupUi

    void retranslateUi(QDialog *DialogExperimentCmprs)
    {
        DialogExperimentCmprs->setWindowTitle(QCoreApplication::translate("DialogExperimentCmprs", "Dialog", nullptr));
        grpCommonData->setTitle(QCoreApplication::translate("DialogExperimentCmprs", "\320\236\320\261\321\211\320\265\320\265 \320\276\320\277\320\270\321\201\320\260\320\275\320\270\320\265 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202\320\260", nullptr));
        lblTitleProbaDeep->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\223\320\273\321\203\320\261\320\270\320\275\320\260 \320\276\321\202\320\261\320\276\321\200\320\260 (\320\274)", nullptr));
        lblProbaDeep->setText(QCoreApplication::translate("DialogExperimentCmprs", "TextLabel", nullptr));
        lblTitleProbaDeep_2->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\221\321\213\321\202. \320\264\320\260\320\262\320\273. (\320\272\320\237\320\260)", nullptr));
        lblProbaNaturalPress->setText(QCoreApplication::translate("DialogExperimentCmprs", "TextLabel", nullptr));
        lblTitleID->setText(QCoreApplication::translate("DialogExperimentCmprs", "ID", nullptr));
        lblID->setText(QCoreApplication::translate("DialogExperimentCmprs", "TextLabel", nullptr));
        lblTitleObjectDescription->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\236\320\277\320\270\321\201\320\260\320\275\320\270\320\265 \320\276\320\261\321\212\320\265\320\272\321\202\320\260", nullptr));
        lblObjectDescription->setText(QCoreApplication::translate("DialogExperimentCmprs", "TextLabel", nullptr));
        lblTitleExperimentDate->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\224\320\260\321\202\320\260 \320\277\321\200\320\276\320\262\320\265\320\264\320\265\320\275\320\270\321\217 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202\320\260", nullptr));
        lblTitleDescription_2->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\241\320\276\321\201\321\202\320\276\321\217\320\275\320\270\320\265 \320\263\321\200\321\203\320\275\321\202\320\260", nullptr));
        lblTitleDescription_3->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\236\320\261\320\276\321\200\321\203\320\264\320\276\320\262\320\260\320\275\320\270\320\265, \320\275\320\260\n"
"\320\272\320\276\321\202\320\276\321\200\320\276\320\274 \320\277\321\200\320\276\320\262\320\276\320\264\320\270\320\273\321\201\321\217 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202", nullptr));
        lblTitleDescription->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\224\320\276\320\277. \321\201\320\262\320\265\320\264\320\265\320\275\320\270\321\217", nullptr));
        lblTitleFileInDB->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\230\320\274\321\217 \321\204\320\260\320\271\320\273\320\260 \320\262 \320\261\320\260\320\267\320\265 \320\264\320\260\320\275\320\275\321\213\321\205 \320\277\321\200\320\276\320\263\321\200\320\260\320\274\320\274\321\213", nullptr));
        lblFileInDB->setText(QCoreApplication::translate("DialogExperimentCmprs", "TextLabel", nullptr));
        lblTitleObjectID->setText(QCoreApplication::translate("DialogExperimentCmprs", "ID \320\236\320\261\321\212\320\265\320\272\321\202\320\260", nullptr));
        lblObjectID->setText(QCoreApplication::translate("DialogExperimentCmprs", "TextLabel", nullptr));
        lblTitleObjectName->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\236\320\261\321\212\320\265\320\272\321\202", nullptr));
        lblObjectName->setText(QCoreApplication::translate("DialogExperimentCmprs", "TextLabel", nullptr));
        lblTitleSkvazhinaID->setText(QCoreApplication::translate("DialogExperimentCmprs", "ID \320\241\320\272\320\262\320\260\320\266\320\270\320\275\321\213", nullptr));
        lblSkvazhinaID->setText(QCoreApplication::translate("DialogExperimentCmprs", "TextLabel", nullptr));
        lblSkvazhinaName->setText(QCoreApplication::translate("DialogExperimentCmprs", "TextLabel", nullptr));
        lblTitleSkvazhinaName->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\241\320\272\320\262\320\260\320\266\320\270\320\275\320\260", nullptr));
        lblTitleProbaID->setText(QCoreApplication::translate("DialogExperimentCmprs", "ID \320\234\320\276\320\275\320\276\320\273\320\270\321\202\320\260", nullptr));
        lblProbaID->setText(QCoreApplication::translate("DialogExperimentCmprs", "TextLabel", nullptr));
        lblTitleProbaName->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\233\320\260\320\261\320\276\321\200\320\260\321\202\320\276\321\200\320\275\321\213\320\271 \342\204\226 \320\274\320\276\320\275\320\276\320\273\320\270\321\202\320\260", nullptr));
        lblProbaName->setText(QCoreApplication::translate("DialogExperimentCmprs", "TextLabel", nullptr));
        grpExperimentData->setTitle(QCoreApplication::translate("DialogExperimentCmprs", "\320\237\320\260\321\200\320\260\320\274\320\265\321\202\321\200\321\213 \320\272\320\276\320\274\320\277\321\200\320\265\321\201\321\201\320\270\320\276\320\275\320\275\320\276\320\263\320\276 \321\201\320\266\320\260\321\202\320\270\321\217", nullptr));
        label_12->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\227\320\275\320\260\321\207\320\265\320\275\320\270\320\265 \316\262 (\320\264.\320\265.)", nullptr));
        label_13->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\242\320\270\320\277 \320\264\321\200\320\265\320\275\320\270\321\200\320\276\320\262\320\260\320\275\320\270\321\217", nullptr));
        cmbDREN_TYPE->setItemText(0, QCoreApplication::translate("DialogExperimentCmprs", "\320\236\321\202\321\201\321\203\321\202\321\201\321\202\320\262\320\270\320\265 \320\264\321\200\320\265\320\275\320\270\321\200\320\276\320\262\320\260\320\275\320\270\321\217", nullptr));
        cmbDREN_TYPE->setItemText(1, QCoreApplication::translate("DialogExperimentCmprs", "\320\236\320\264\320\275\320\276\321\201\321\202\320\276\321\200\320\276\320\275\320\275\320\265\320\265 \320\264\321\200\320\265\320\275\320\270\321\200\320\276\320\262\320\260\320\275\320\270\320\265", nullptr));
        cmbDREN_TYPE->setItemText(2, QCoreApplication::translate("DialogExperimentCmprs", "\320\224\320\262\321\203\321\201\321\202\320\276\321\200\320\276\320\275\320\275\320\265\320\265 \320\264\321\200\320\265\320\275\320\270\321\200\320\276\320\262\320\260\320\275\320\270\320\265", nullptr));

        label_14->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\242\320\270\320\277 \320\275\320\260\320\263\321\200\321\203\320\266\320\265\320\275\320\270\321\217", nullptr));
        cmbPRESS_TYPE->setItemText(0, QCoreApplication::translate("DialogExperimentCmprs", "\320\241\321\202\320\260\321\202\320\270\321\207\320\265\321\201\320\272\320\276\320\265 \320\275\320\260\320\263\321\200\321\203\320\266\320\265\320\275\320\270\320\265", nullptr));
        cmbPRESS_TYPE->setItemText(1, QCoreApplication::translate("DialogExperimentCmprs", "\320\232\320\270\320\275\320\265\320\274\320\260\321\202\320\270\321\207\320\265\321\201\320\272\320\276\320\265 \320\275\320\260\320\263\321\200\321\203\320\266\320\265\320\275\320\270\320\265", nullptr));

        grpDataSource->setTitle(QCoreApplication::translate("DialogExperimentCmprs", "\320\236\320\277\320\270\321\201\320\260\320\275\320\270\320\265 \320\270\321\201\321\202\320\276\321\207\320\275\320\270\320\272\320\260 \320\264\320\260\320\275\320\275\321\213\321\205 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202\320\260", nullptr));
        label_2->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\242\320\270\320\277 \320\270\321\201\321\202\320\276\321\207\320\275\320\270\320\272\320\260", nullptr));
        btnLiga_SourceFile->setText(QCoreApplication::translate("DialogExperimentCmprs", "...", nullptr));
        lblLiga_Title1SourceFile->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\244\320\260\320\271\320\273 \321\201 \320\264\320\260\320\275\320\275\321\213\320\274\320\270 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202\320\260 \n"
"\320\262 \321\204\320\276\321\200\320\274\320\260\321\202\320\265 \320\237\320\222\320\235", nullptr));
        lblLiga_Title2SourceFile->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\230\320\274\321\217 \320\270\321\201\321\205\320\276\320\264\320\275\320\276\320\263\320\276 \321\204\320\260\320\271\320\273\320\260 \321\201 \320\264\320\260\320\275\320\275\321\213\320\274\320\270", nullptr));
        pushButton->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\222\320\262\320\276\320\264 \321\201\320\272\320\276\320\277\320\270\321\200\320\276\320\262\320\260\320\275\320\275\321\213\321\205 \320\264\320\260\320\275\320\275\321\213\321\205", nullptr));
        btnGeoTek_SourceFile->setText(QCoreApplication::translate("DialogExperimentCmprs", "...", nullptr));
        lblGeoTek_Title2SourceFile->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\230\320\274\321\217 \320\270\321\201\321\205\320\276\320\264\320\275\320\276\320\263\320\276 \321\204\320\260\320\271\320\273\320\260 \321\201 \320\264\320\260\320\275\320\275\321\213\320\274\320\270", nullptr));
        lblGeoTek_Title1SourceFile->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\244\320\260\320\271\320\273 \321\201 \320\264\320\260\320\275\320\275\321\213\320\274\320\270 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202\320\260\n"
"\320\262 \321\204\320\276\321\200\320\274\320\260\321\202\320\265 \320\223\320\265\320\276\320\242\320\265\320\272", nullptr));
        label_4->setText(QString());
        label_3->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\230\320\274\320\277\320\276\321\200\321\202 \320\264\320\260\320\275\320\275\321\213\321\205 \320\262 \321\203\320\272\320\260\320\267\320\260\320\275\320\275\320\276\320\274\n"
"\321\204\320\276\321\200\320\274\320\260\321\202\320\265 \320\275\320\265 \320\277\320\276\320\264\320\264\320\265\321\200\320\266\320\270\320\262\320\260\320\265\321\202\321\201\321\217!", nullptr));
        cmbSourceType->setItemText(0, QCoreApplication::translate("DialogExperimentCmprs", "\320\243\320\277\321\200. \320\277\321\200\320\276\320\263\321\200\320\260\320\274\320\274\320\260 \320\272\320\276\320\274\320\277\320\273\320\265\320\272\321\201\320\260 \320\237\320\222\320\235", nullptr));
        cmbSourceType->setItemText(1, QCoreApplication::translate("DialogExperimentCmprs", "\320\222\321\213\320\263\321\200\321\203\320\267\320\272\320\260 \321\201 \320\277\321\200\320\270\320\261\320\276\321\200\320\260 \320\223\320\265\320\276\320\242\320\265\320\272", nullptr));
        cmbSourceType->setItemText(2, QCoreApplication::translate("DialogExperimentCmprs", "\320\232\320\276\320\277\320\270\321\200\320\276\320\262\320\260\320\275\320\270\320\265 \320\270\320\267 \321\202\320\260\320\261\320\273\320\270\321\206\321\213", nullptr));

        label->setText(QString());
        lblMainTitle->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\236\320\277\320\270\321\201\320\260\321\202\320\265\320\273\321\214 \320\264\320\260\320\275\320\275\321\213\321\205 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202\320\260", nullptr));
        lblDEBUGMODEWARNING->setText(QCoreApplication::translate("DialogExperimentCmprs", "!!! \320\222\320\235\320\230\320\234\320\220\320\235\320\230\320\225!!! \320\237\321\200\320\276\320\263\321\200\320\260\320\274\320\274\320\260 \321\200\320\260\320\261\320\276\321\202\320\260\320\265\321\202 \320\262 \320\276\321\202\320\273\320\260\320\264\320\276\321\207\320\275\320\276\320\274 \321\200\320\265\320\266\320\270\320\274\320\265!\n"
"\320\236\321\202\320\273\320\260\320\264\320\276\321\207\320\275\321\213\320\271 \321\200\320\265\320\266\320\270\320\274 \320\275\320\265 \320\277\321\200\320\265\320\264\320\275\320\260\320\267\320\275\320\260\321\207\320\265\320\275 \320\264\320\273\321\217 \321\204\320\276\321\200\320\274\320\270\321\200\320\276\320\262\320\260\320\275\320\270\321\217 \320\276\321\202\321\207\321\221\321\202\320\276\320\262 \320\277\320\276 \320\270\321\201\320\277\321\213\321\202\320\260\320\275\320\270\321\217\320\274!", nullptr));
        btnExperimentDataPanel->setText(QCoreApplication::translate("DialogExperimentCmprs", "Experiment Data", nullptr));
        btnClose->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\227\320\260\320\272\321\200\321\213\321\202\321\214", nullptr));
        btnOk->setText(QCoreApplication::translate("DialogExperimentCmprs", "Ok", nullptr));
        btnCancel->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\236\321\202\320\274\320\265\320\275\320\260", nullptr));
        grpExperimentDataPanel->setTitle(QCoreApplication::translate("DialogExperimentCmprs", "\320\224\320\260\320\275\320\275\321\213\320\265 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202\320\260", nullptr));
        lblPrepareToolsTitle->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\222\321\213\320\261\320\276\321\200 \320\276\320\261\320\273\320\260\321\201\321\202\320\270 \320\264\320\260\320\275\320\275\321\213\321\205 \320\264\320\273\321\217 \320\276\320\261\321\200\320\260\320\261\320\276\321\202\320\272\320\270", nullptr));
#if QT_CONFIG(tooltip)
        btnPrepareCombo->setToolTip(QString());
#endif // QT_CONFIG(tooltip)
        btnPrepareCombo->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\241\320\264\320\262\320\270\320\275\321\203\321\202\321\214\n"
"\320\275\320\260\321\207\320\260\320\273\320\276 \320\262 0", nullptr));
#if QT_CONFIG(tooltip)
        btnPrepareCutLeft->setToolTip(QString());
#endif // QT_CONFIG(tooltip)
        btnPrepareCutLeft->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\243\320\261\321\200\320\260\321\202\321\214\n"
"\321\201\320\273\320\265\320\262\320\260", nullptr));
#if QT_CONFIG(tooltip)
        btnPrepareCutRight->setToolTip(QString());
#endif // QT_CONFIG(tooltip)
        btnPrepareCutRight->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\243\320\261\321\200\320\260\321\202\321\214\n"
"\321\201\320\277\321\200\320\260\320\262\320\260", nullptr));
#if QT_CONFIG(tooltip)
        btnPrepareDelInterval->setToolTip(QString());
#endif // QT_CONFIG(tooltip)
        btnPrepareDelInterval->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\230\321\201\320\272\320\273\321\216\321\207\320\270\321\202\321\214\n"
"\321\204\321\200\320\260\320\263\320\274\320\265\320\275\321\202", nullptr));
#if QT_CONFIG(tooltip)
        btnPrepareMoveZero->setToolTip(QString());
#endif // QT_CONFIG(tooltip)
        btnPrepareMoveZero->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\241\320\264\320\262\320\270\320\275\321\203\321\202\321\214\n"
"\320\275\320\260\321\207\320\260\320\273\320\276 \320\262 0", nullptr));
#if QT_CONFIG(tooltip)
        btnPrepareSmooth->setToolTip(QString());
#endif // QT_CONFIG(tooltip)
        btnPrepareSmooth->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\241\320\263\320\273\320\260\320\264\320\270\321\202\321\214\n"
"\320\262\321\213\320\261\321\200\320\276\321\201", nullptr));
#if QT_CONFIG(tooltip)
        btnPrepareScale->setToolTip(QString());
#endif // QT_CONFIG(tooltip)
        btnPrepareScale->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\234\320\260\321\201\321\210\321\202\320\260\320\261\320\270\321\200\320\276\320\262\320\260\320\275\320\270\320\265", nullptr));
#if QT_CONFIG(tooltip)
        btnPrepareAutoCalc->setToolTip(QString());
#endif // QT_CONFIG(tooltip)
        btnPrepareAutoCalc->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\240\320\260\321\201\321\207\321\221\321\202 \320\276\321\202\321\201\321\203\321\202\321\201\321\202\320\262\321\203\321\216\n"
"\321\211\320\270\321\205 \320\277\320\260\321\200\320\260\320\274\320\265\321\202\321\200\320\276\320\262", nullptr));
#if QT_CONFIG(tooltip)
        btnPrepareUndoAll->setToolTip(QString());
#endif // QT_CONFIG(tooltip)
        btnPrepareUndoAll->setText(QCoreApplication::translate("DialogExperimentCmprs", "\320\222\320\265\321\200\320\275\321\203\321\202\321\214\n"
"\320\270\321\201\321\205\320\276\320\264\320\275\321\213\320\271", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_5), QCoreApplication::translate("DialogExperimentCmprs", "\316\265(t)", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_6), QCoreApplication::translate("DialogExperimentCmprs", "p(t)", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QCoreApplication::translate("DialogExperimentCmprs", "\316\265(p)", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DialogExperimentCmprs: public Ui_DialogExperimentCmprs {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DLG_EXPERIMENTCMPRS_H
