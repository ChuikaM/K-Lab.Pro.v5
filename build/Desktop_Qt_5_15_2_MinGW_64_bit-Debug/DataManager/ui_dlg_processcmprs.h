/********************************************************************************
** Form generated from reading UI file 'dlg_processcmprs.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DLG_PROCESSCMPRS_H
#define UI_DLG_PROCESSCMPRS_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "qcustomplot.h"

QT_BEGIN_NAMESPACE

class Ui_DialogProcessCmprs
{
public:
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout_7;
    QPushButton *btnTest1;
    QPushButton *btnHelp;
    QSpacerItem *horizontalSpacer_5;
    QPushButton *btnClose;
    QPushButton *btnOk;
    QPushButton *btnCancel;
    QHBoxLayout *horizontalLayout_6;
    QToolButton *btnDiagramm0;
    QLabel *label;
    QLabel *lblMainTitle;
    QPushButton *btnIntervals;
    QToolButton *btnProcessConfig;
    QSplitter *splitter;
    QFrame *horizontalFrame;
    QHBoxLayout *horizontalLayout_13;
    QVBoxLayout *verticalLayout;
    QGroupBox *grpCommonData;
    QGridLayout *gridLayout_8;
    QHBoxLayout *horizontalLayout_9;
    QLabel *lblTitleSkvazhinaID;
    QLabel *lblSkvazhinaID;
    QSpacerItem *horizontalSpacer_7;
    QLabel *lblSkvazhinaName;
    QLabel *lblTitleSkvazhinaName;
    QSpacerItem *horizontalSpacer_8;
    QHBoxLayout *horizontalLayout_12;
    QLabel *lblTitleDescription;
    QLabel *lblDescription;
    QHBoxLayout *horizontalLayout_5;
    QLabel *lblTitleObjectDescription;
    QLabel *lblObjectDescription;
    QSpacerItem *horizontalSpacer_3;
    QHBoxLayout *horizontalLayout_4;
    QLabel *lblTitleObjectID;
    QLabel *lblObjectID;
    QSpacerItem *horizontalSpacer_2;
    QLabel *lblTitleObjectName;
    QLabel *lblObjectName;
    QSpacerItem *horizontalSpacer_4;
    QHBoxLayout *horizontalLayout;
    QLabel *lblTitleID;
    QLabel *lblID;
    QSpacerItem *horizontalSpacer;
    QHBoxLayout *horizontalLayout_8;
    QLabel *lblTitleProbaID;
    QLabel *lblProbaID;
    QSpacerItem *horizontalSpacer_6;
    QLabel *lblTitleProbaName;
    QLabel *lblProbaName;
    QSpacerItem *horizontalSpacer_15;
    QHBoxLayout *horizontalLayout_10;
    QLabel *lblTitleProbaDeep;
    QLabel *lblProbaDeep;
    QSpacerItem *horizontalSpacer_9;
    QLabel *lblTitleProbaNaturalPress;
    QLabel *lblProbaNaturalPress;
    QSpacerItem *horizontalSpacer_16;
    QGroupBox *groupBox;
    QGridLayout *gridLayout_6;
    QGroupBox *groupBox_4;
    QGridLayout *gridLayout_21;
    QLabel *lblUnitsFi_10;
    QHBoxLayout *horizontalLayout_34;
    QLabel *lblTitleFi_14;
    QLabel *lblValPref;
    QSpacerItem *horizontalSpacer_31;
    QLabel *lblUnitsFi_8;
    QHBoxLayout *horizontalLayout_35;
    QLabel *lblTitleFi_18;
    QLabel *lblValM;
    QHBoxLayout *horizontalLayout_36;
    QLabel *lblTitleE_3;
    QLabel *lblValEoed_ref;
    QGroupBox *groupBox_3;
    QGridLayout *gridLayout_19;
    QLabel *lblValBeta;
    QLabel *lblValPoristE0;
    QLabel *lblUnitsBeta;
    QLabel *lblUnitsPoristE0;
    QHBoxLayout *horizontalLayout_26;
    QLabel *lblTitleM0;
    QLabel *lblValM0;
    QLabel *lblUnitsEk;
    QLabel *lblTitlePoristE0;
    QLabel *lblTitleBeta;
    QLabel *lblUnitsM0;
    QHBoxLayout *horizontalLayout_27;
    QLabel *lblTitleFi_6;
    QLabel *lblTitleFi_3;
    QLabel *lblValPi_1;
    QLabel *lblUnitsFi_3;
    QLabel *lblValPi;
    QSpacerItem *horizontalSpacer_29;
    QLabel *lblUnitsEoed;
    QHBoxLayout *horizontalLayout_28;
    QLabel *lblTitleEk;
    QLabel *lblValEk;
    QHBoxLayout *horizontalLayout_25;
    QLabel *lblTitleEoed;
    QLabel *lblValEoed;
    QGroupBox *groupBox_11;
    QGridLayout *gridLayout_24;
    QHBoxLayout *horizontalLayout_32;
    QLabel *lblTitleEoedK;
    QLabel *lblValEoedK;
    QLabel *lblUnitsEoedK;
    QLabel *lblTitleSigmaZG;
    QLabel *lblValSigmaZG;
    QLabel *lblUnitsSigmaZG;
    QGroupBox *groupBox_2;
    QGridLayout *gridLayout_7;
    QTableWidget *tableWidget;
    QGroupBox *grpReport;
    QGridLayout *gridLayout_18;
    QHBoxLayout *horizontalLayout_23;
    QPushButton *btnReportView;
    QPushButton *btnReportDelete;
    QPushButton *btnReportNew;
    QLabel *lbNolReportMsg;
    QLabel *lblTitleReportFileName;
    QLabel *lblReportFileName;
    QPushButton *btnReportCreate;
    QSpacerItem *horizontalSpacer_23;
    QSpacerItem *horizontalSpacer_24;
    QFrame *frame;
    QGridLayout *gridLayout_3;
    QGridLayout *gridLayout_2;
    QStackedWidget *stkDiagramms;
    QWidget *pageSigmaEpsylon;
    QGridLayout *gridLayout_4;
    QCustomPlot *pltReport_KPoristSigma;
    QWidget *pageCoulombMohr;
    QVBoxLayout *verticalLayout_3;
    QCustomPlot *pltReport_dHSigma;
    QWidget *pageCalcE;
    QGridLayout *gridLayout_12;
    QGroupBox *grpSigmaEpsylon_2;
    QGridLayout *gridLayout_11;
    QTabWidget *tabWidget;
    QWidget *tab;
    QGridLayout *gridLayout_13;
    QSplitter *splitter_2;
    QFrame *horizontalFrame_2;
    QHBoxLayout *horizontalLayout_16;
    QCustomPlot *pltCalc_EpsylonEoed;
    QFrame *frame_2;
    QGridLayout *gridLayout_26;
    QTableWidget *tblCalc;
    QGroupBox *groupBox_7;
    QHBoxLayout *horizontalLayout_15;
    QLabel *lblCalcPref;
    QDoubleSpinBox *spnCalcPref;
    QPushButton *btnCalcPref;
    QSpacerItem *spcCalcPref;
    QCheckBox *chkShowEpsylonApproxPref;
    QHBoxLayout *horizontalLayout_2;
    QGroupBox *groupBox_5;
    QHBoxLayout *horizontalLayout_14;
    QLabel *lblBeta;
    QDoubleSpinBox *spnBeta;
    QGroupBox *groupBox_6;
    QHBoxLayout *horizontalLayout_3;
    QLabel *lblE50_3;
    QDoubleSpinBox *spnCalcIntervalFrom;
    QLabel *label_3;
    QDoubleSpinBox *spnCalcIntervalTo;
    QLabel *label_2;
    QWidget *tab_2;
    QGridLayout *gridLayout_23;
    QGridLayout *gridLayout_20;
    QCustomPlot *pltCalc_EpsylonEoedK;
    QGroupBox *grpCalcParamsE;
    QFormLayout *formLayout;
    QRadioButton *rbtCalcParamsE_Auto;
    QRadioButton *rbtCalcParamsE_Manual;
    QFrame *line;
    QLabel *label_7;
    QLabel *label_8;
    QLabel *lblCalcParamsE_Point1_x;
    QLabel *label_13;
    QLabel *lblCalcParamsE_Point1_y;
    QPushButton *btnCalcParamsE_Point1;
    QFrame *line_2;
    QLabel *label_15;
    QLabel *label_16;
    QLabel *lblCalcParamsE_Point2_x;
    QLabel *label_17;
    QLabel *lblCalcParamsE_Point2_y;
    QPushButton *btnCalcParamsE_Point2;
    QFrame *line_7;
    QLabel *label_9;
    QLabel *lblCalcParamsE_Point1_ev;
    QLabel *label_18;
    QLabel *lblCalcParamsE_Point2_ev;
    QRadioButton *rbtCalcParamsE_GOST;
    QGroupBox *groupBox_10;
    QGridLayout *gridLayout_22;
    QHBoxLayout *horizontalLayout_11;
    QLabel *label_6;
    QLabel *lblEoedKCalcVal_SigmaZG;
    QHBoxLayout *horizontalLayout_18;
    QLabel *label_11;
    QLabel *lblEoedKCalcVal_EpsylonA;
    QHBoxLayout *horizontalLayout_19;
    QLabel *label_12;
    QLabel *lblEoedKCalcVal_EpsylonZG;
    QHBoxLayout *horizontalLayout_24;
    QLabel *label_14;
    QLabel *lblEoedKCalcVal_EoedK;
    QPushButton *btnCalcParamEoedK;
    QSpacerItem *horizontalSpacer_10;
    QHBoxLayout *horizontalLayout_17;
    QGroupBox *groupBox_8;
    QGridLayout *gridLayout_5;
    QLabel *lblTitleCalcEoed;
    QLabel *lblTitleCalcM0;
    QLabel *lblCalcEoed;
    QLabel *lblTitleCalcInterval;
    QLabel *lblTitleCalcEk;
    QLabel *lblCalcEk;
    QLabel *lblCalcM0;
    QLabel *lblCalcInterval;
    QGroupBox *groupBox_9;
    QGridLayout *gridLayout_9;
    QLabel *lblTitleCalcEoed_ref;
    QLabel *lblCalcEoed_ref;
    QLabel *lblTitleCalcPref_2;
    QLabel *lblCalcPref_2;
    QLabel *lblTitleCalcM;
    QLabel *lblCalcM;
    QGroupBox *groupBox_12;
    QGridLayout *gridLayout_25;
    QLabel *lblTitleCalcSigmaZG;
    QLabel *lblCalcEoedK;
    QLabel *lblCalcSigmaZG;
    QLabel *lblTitleCalcEoedK;
    QSpacerItem *horizontalSpacer_18;
    QToolButton *btnCalcAllOk;
    QToolButton *btnCalcAllCancel;
    QToolButton *btnCalcAllClose;
    QWidget *pageCalcFiC;
    QGridLayout *gridLayout_10;
    QVBoxLayout *verticalLayout_4;
    QLabel *label_5;
    QCustomPlot *pltReport_ExperimentSourceData;
    QVBoxLayout *verticalLayout_5;
    QLabel *label_19;
    QCustomPlot *pltReport_EoedK;
    QWidget *pageCommonView;
    QGridLayout *gridLayout_15;
    QGroupBox *grpSigmaEpsylon_3;
    QGridLayout *gridLayout_14;
    QHBoxLayout *horizontalLayout_20;
    QToolButton *btnDiagramm3;
    QSpacerItem *horizontalSpacer_21;
    QToolButton *btnDiagramm1;
    QLabel *label_10;
    QCustomPlot *pltEpsylonEoed;
    QWidget *page;
    QGridLayout *gridLayout_17;
    QGroupBox *grpSigmaEpsylon_4;
    QGridLayout *gridLayout_16;
    QHBoxLayout *horizontalLayout_22;
    QCustomPlot *pltReport_EpsylonEoed;
    QPushButton *pushButton;
    QHBoxLayout *horizontalLayout_21;
    QLabel *label_4;
    QSpacerItem *horizontalSpacer_22;
    QCustomPlot *pltReport_EpsylonEoed_v2;

    void setupUi(QDialog *DialogProcessCmprs)
    {
        if (DialogProcessCmprs->objectName().isEmpty())
            DialogProcessCmprs->setObjectName(QString::fromUtf8("DialogProcessCmprs"));
        DialogProcessCmprs->resize(1209, 975);
        gridLayout = new QGridLayout(DialogProcessCmprs);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        btnTest1 = new QPushButton(DialogProcessCmprs);
        btnTest1->setObjectName(QString::fromUtf8("btnTest1"));

        horizontalLayout_7->addWidget(btnTest1);

        btnHelp = new QPushButton(DialogProcessCmprs);
        btnHelp->setObjectName(QString::fromUtf8("btnHelp"));

        horizontalLayout_7->addWidget(btnHelp);

        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_7->addItem(horizontalSpacer_5);

        btnClose = new QPushButton(DialogProcessCmprs);
        btnClose->setObjectName(QString::fromUtf8("btnClose"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/PICS/exit_5.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnClose->setIcon(icon);

        horizontalLayout_7->addWidget(btnClose);

        btnOk = new QPushButton(DialogProcessCmprs);
        btnOk->setObjectName(QString::fromUtf8("btnOk"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/PICS/Ok_2.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnOk->setIcon(icon1);

        horizontalLayout_7->addWidget(btnOk);

        btnCancel = new QPushButton(DialogProcessCmprs);
        btnCancel->setObjectName(QString::fromUtf8("btnCancel"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/PICS/Cancel.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnCancel->setIcon(icon2);

        horizontalLayout_7->addWidget(btnCancel);


        gridLayout->addLayout(horizontalLayout_7, 3, 0, 1, 1);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        btnDiagramm0 = new QToolButton(DialogProcessCmprs);
        btnDiagramm0->setObjectName(QString::fromUtf8("btnDiagramm0"));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/PICS/proc_prs3_fce2_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnDiagramm0->setIcon(icon3);
        btnDiagramm0->setIconSize(QSize(40, 40));

        horizontalLayout_6->addWidget(btnDiagramm0);

        label = new QLabel(DialogProcessCmprs);
        label->setObjectName(QString::fromUtf8("label"));
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy);
        label->setMaximumSize(QSize(40, 40));
        label->setPixmap(QPixmap(QString::fromUtf8(":/PICS/proc_prs3_fce2_m.png")));
        label->setScaledContents(true);

        horizontalLayout_6->addWidget(label);

        lblMainTitle = new QLabel(DialogProcessCmprs);
        lblMainTitle->setObjectName(QString::fromUtf8("lblMainTitle"));
        QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(lblMainTitle->sizePolicy().hasHeightForWidth());
        lblMainTitle->setSizePolicy(sizePolicy1);
        lblMainTitle->setLayoutDirection(Qt::LeftToRight);
        lblMainTitle->setAlignment(Qt::AlignCenter);

        horizontalLayout_6->addWidget(lblMainTitle);

        btnIntervals = new QPushButton(DialogProcessCmprs);
        btnIntervals->setObjectName(QString::fromUtf8("btnIntervals"));
        btnIntervals->setMaximumSize(QSize(150, 16777215));

        horizontalLayout_6->addWidget(btnIntervals);

        btnProcessConfig = new QToolButton(DialogProcessCmprs);
        btnProcessConfig->setObjectName(QString::fromUtf8("btnProcessConfig"));

        horizontalLayout_6->addWidget(btnProcessConfig);


        gridLayout->addLayout(horizontalLayout_6, 0, 0, 1, 1);

        splitter = new QSplitter(DialogProcessCmprs);
        splitter->setObjectName(QString::fromUtf8("splitter"));
        splitter->setOrientation(Qt::Horizontal);
        splitter->setHandleWidth(15);
        splitter->setChildrenCollapsible(true);
        horizontalFrame = new QFrame(splitter);
        horizontalFrame->setObjectName(QString::fromUtf8("horizontalFrame"));
        QSizePolicy sizePolicy2(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(horizontalFrame->sizePolicy().hasHeightForWidth());
        horizontalFrame->setSizePolicy(sizePolicy2);
        horizontalFrame->setMinimumSize(QSize(0, 0));
        horizontalFrame->setMaximumSize(QSize(16777215, 16777215));
        horizontalLayout_13 = new QHBoxLayout(horizontalFrame);
        horizontalLayout_13->setObjectName(QString::fromUtf8("horizontalLayout_13"));
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        grpCommonData = new QGroupBox(horizontalFrame);
        grpCommonData->setObjectName(QString::fromUtf8("grpCommonData"));
        gridLayout_8 = new QGridLayout(grpCommonData);
        gridLayout_8->setObjectName(QString::fromUtf8("gridLayout_8"));
        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setSpacing(6);
        horizontalLayout_9->setObjectName(QString::fromUtf8("horizontalLayout_9"));
        horizontalLayout_9->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout_9->setContentsMargins(-1, 0, -1, 0);
        lblTitleSkvazhinaID = new QLabel(grpCommonData);
        lblTitleSkvazhinaID->setObjectName(QString::fromUtf8("lblTitleSkvazhinaID"));
        sizePolicy1.setHeightForWidth(lblTitleSkvazhinaID->sizePolicy().hasHeightForWidth());
        lblTitleSkvazhinaID->setSizePolicy(sizePolicy1);

        horizontalLayout_9->addWidget(lblTitleSkvazhinaID);

        lblSkvazhinaID = new QLabel(grpCommonData);
        lblSkvazhinaID->setObjectName(QString::fromUtf8("lblSkvazhinaID"));
        sizePolicy1.setHeightForWidth(lblSkvazhinaID->sizePolicy().hasHeightForWidth());
        lblSkvazhinaID->setSizePolicy(sizePolicy1);

        horizontalLayout_9->addWidget(lblSkvazhinaID);

        horizontalSpacer_7 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_9->addItem(horizontalSpacer_7);

        lblSkvazhinaName = new QLabel(grpCommonData);
        lblSkvazhinaName->setObjectName(QString::fromUtf8("lblSkvazhinaName"));
        sizePolicy1.setHeightForWidth(lblSkvazhinaName->sizePolicy().hasHeightForWidth());
        lblSkvazhinaName->setSizePolicy(sizePolicy1);

        horizontalLayout_9->addWidget(lblSkvazhinaName);

        lblTitleSkvazhinaName = new QLabel(grpCommonData);
        lblTitleSkvazhinaName->setObjectName(QString::fromUtf8("lblTitleSkvazhinaName"));
        sizePolicy1.setHeightForWidth(lblTitleSkvazhinaName->sizePolicy().hasHeightForWidth());
        lblTitleSkvazhinaName->setSizePolicy(sizePolicy1);

        horizontalLayout_9->addWidget(lblTitleSkvazhinaName);

        horizontalSpacer_8 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_9->addItem(horizontalSpacer_8);


        gridLayout_8->addLayout(horizontalLayout_9, 5, 0, 1, 1);

        horizontalLayout_12 = new QHBoxLayout();
        horizontalLayout_12->setObjectName(QString::fromUtf8("horizontalLayout_12"));
        lblTitleDescription = new QLabel(grpCommonData);
        lblTitleDescription->setObjectName(QString::fromUtf8("lblTitleDescription"));

        horizontalLayout_12->addWidget(lblTitleDescription);

        lblDescription = new QLabel(grpCommonData);
        lblDescription->setObjectName(QString::fromUtf8("lblDescription"));

        horizontalLayout_12->addWidget(lblDescription);

        horizontalLayout_12->setStretch(1, 1);

        gridLayout_8->addLayout(horizontalLayout_12, 8, 0, 1, 1);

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

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        horizontalLayout_4->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout_4->setContentsMargins(-1, 0, -1, 0);
        lblTitleObjectID = new QLabel(grpCommonData);
        lblTitleObjectID->setObjectName(QString::fromUtf8("lblTitleObjectID"));
        sizePolicy1.setHeightForWidth(lblTitleObjectID->sizePolicy().hasHeightForWidth());
        lblTitleObjectID->setSizePolicy(sizePolicy1);

        horizontalLayout_4->addWidget(lblTitleObjectID);

        lblObjectID = new QLabel(grpCommonData);
        lblObjectID->setObjectName(QString::fromUtf8("lblObjectID"));
        sizePolicy1.setHeightForWidth(lblObjectID->sizePolicy().hasHeightForWidth());
        lblObjectID->setSizePolicy(sizePolicy1);

        horizontalLayout_4->addWidget(lblObjectID);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_2);

        lblTitleObjectName = new QLabel(grpCommonData);
        lblTitleObjectName->setObjectName(QString::fromUtf8("lblTitleObjectName"));
        sizePolicy1.setHeightForWidth(lblTitleObjectName->sizePolicy().hasHeightForWidth());
        lblTitleObjectName->setSizePolicy(sizePolicy1);

        horizontalLayout_4->addWidget(lblTitleObjectName);

        lblObjectName = new QLabel(grpCommonData);
        lblObjectName->setObjectName(QString::fromUtf8("lblObjectName"));
        sizePolicy1.setHeightForWidth(lblObjectName->sizePolicy().hasHeightForWidth());
        lblObjectName->setSizePolicy(sizePolicy1);

        horizontalLayout_4->addWidget(lblObjectName);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_4);


        gridLayout_8->addLayout(horizontalLayout_4, 3, 0, 1, 1);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout->setContentsMargins(-1, 0, -1, 0);
        lblTitleID = new QLabel(grpCommonData);
        lblTitleID->setObjectName(QString::fromUtf8("lblTitleID"));
        sizePolicy1.setHeightForWidth(lblTitleID->sizePolicy().hasHeightForWidth());
        lblTitleID->setSizePolicy(sizePolicy1);

        horizontalLayout->addWidget(lblTitleID);

        lblID = new QLabel(grpCommonData);
        lblID->setObjectName(QString::fromUtf8("lblID"));
        sizePolicy1.setHeightForWidth(lblID->sizePolicy().hasHeightForWidth());
        lblID->setSizePolicy(sizePolicy1);

        horizontalLayout->addWidget(lblID);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);


        gridLayout_8->addLayout(horizontalLayout, 2, 0, 1, 1);

        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setSpacing(6);
        horizontalLayout_8->setObjectName(QString::fromUtf8("horizontalLayout_8"));
        horizontalLayout_8->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout_8->setContentsMargins(-1, 0, -1, 0);
        lblTitleProbaID = new QLabel(grpCommonData);
        lblTitleProbaID->setObjectName(QString::fromUtf8("lblTitleProbaID"));
        sizePolicy1.setHeightForWidth(lblTitleProbaID->sizePolicy().hasHeightForWidth());
        lblTitleProbaID->setSizePolicy(sizePolicy1);

        horizontalLayout_8->addWidget(lblTitleProbaID);

        lblProbaID = new QLabel(grpCommonData);
        lblProbaID->setObjectName(QString::fromUtf8("lblProbaID"));
        sizePolicy1.setHeightForWidth(lblProbaID->sizePolicy().hasHeightForWidth());
        lblProbaID->setSizePolicy(sizePolicy1);

        horizontalLayout_8->addWidget(lblProbaID);

        horizontalSpacer_6 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_8->addItem(horizontalSpacer_6);

        lblTitleProbaName = new QLabel(grpCommonData);
        lblTitleProbaName->setObjectName(QString::fromUtf8("lblTitleProbaName"));
        sizePolicy1.setHeightForWidth(lblTitleProbaName->sizePolicy().hasHeightForWidth());
        lblTitleProbaName->setSizePolicy(sizePolicy1);

        horizontalLayout_8->addWidget(lblTitleProbaName);

        lblProbaName = new QLabel(grpCommonData);
        lblProbaName->setObjectName(QString::fromUtf8("lblProbaName"));
        sizePolicy1.setHeightForWidth(lblProbaName->sizePolicy().hasHeightForWidth());
        lblProbaName->setSizePolicy(sizePolicy1);

        horizontalLayout_8->addWidget(lblProbaName);

        horizontalSpacer_15 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_8->addItem(horizontalSpacer_15);


        gridLayout_8->addLayout(horizontalLayout_8, 6, 0, 1, 1);

        horizontalLayout_10 = new QHBoxLayout();
        horizontalLayout_10->setSpacing(6);
        horizontalLayout_10->setObjectName(QString::fromUtf8("horizontalLayout_10"));
        horizontalLayout_10->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout_10->setContentsMargins(-1, 0, -1, 0);
        lblTitleProbaDeep = new QLabel(grpCommonData);
        lblTitleProbaDeep->setObjectName(QString::fromUtf8("lblTitleProbaDeep"));
        sizePolicy1.setHeightForWidth(lblTitleProbaDeep->sizePolicy().hasHeightForWidth());
        lblTitleProbaDeep->setSizePolicy(sizePolicy1);

        horizontalLayout_10->addWidget(lblTitleProbaDeep);

        lblProbaDeep = new QLabel(grpCommonData);
        lblProbaDeep->setObjectName(QString::fromUtf8("lblProbaDeep"));
        sizePolicy1.setHeightForWidth(lblProbaDeep->sizePolicy().hasHeightForWidth());
        lblProbaDeep->setSizePolicy(sizePolicy1);

        horizontalLayout_10->addWidget(lblProbaDeep);

        horizontalSpacer_9 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_10->addItem(horizontalSpacer_9);

        lblTitleProbaNaturalPress = new QLabel(grpCommonData);
        lblTitleProbaNaturalPress->setObjectName(QString::fromUtf8("lblTitleProbaNaturalPress"));
        sizePolicy1.setHeightForWidth(lblTitleProbaNaturalPress->sizePolicy().hasHeightForWidth());
        lblTitleProbaNaturalPress->setSizePolicy(sizePolicy1);

        horizontalLayout_10->addWidget(lblTitleProbaNaturalPress);

        lblProbaNaturalPress = new QLabel(grpCommonData);
        lblProbaNaturalPress->setObjectName(QString::fromUtf8("lblProbaNaturalPress"));
        sizePolicy1.setHeightForWidth(lblProbaNaturalPress->sizePolicy().hasHeightForWidth());
        lblProbaNaturalPress->setSizePolicy(sizePolicy1);

        horizontalLayout_10->addWidget(lblProbaNaturalPress);

        horizontalSpacer_16 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_10->addItem(horizontalSpacer_16);


        gridLayout_8->addLayout(horizontalLayout_10, 7, 0, 1, 1);


        verticalLayout->addWidget(grpCommonData);

        groupBox = new QGroupBox(horizontalFrame);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        gridLayout_6 = new QGridLayout(groupBox);
        gridLayout_6->setObjectName(QString::fromUtf8("gridLayout_6"));
        groupBox_4 = new QGroupBox(groupBox);
        groupBox_4->setObjectName(QString::fromUtf8("groupBox_4"));
        gridLayout_21 = new QGridLayout(groupBox_4);
        gridLayout_21->setObjectName(QString::fromUtf8("gridLayout_21"));
        lblUnitsFi_10 = new QLabel(groupBox_4);
        lblUnitsFi_10->setObjectName(QString::fromUtf8("lblUnitsFi_10"));
        QFont font;
        font.setPointSize(14);
        font.setBold(false);
        font.setWeight(50);
        lblUnitsFi_10->setFont(font);
        lblUnitsFi_10->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        gridLayout_21->addWidget(lblUnitsFi_10, 4, 1, 1, 1);

        horizontalLayout_34 = new QHBoxLayout();
        horizontalLayout_34->setObjectName(QString::fromUtf8("horizontalLayout_34"));
        lblTitleFi_14 = new QLabel(groupBox_4);
        lblTitleFi_14->setObjectName(QString::fromUtf8("lblTitleFi_14"));
        QFont font1;
        font1.setPointSize(10);
        font1.setBold(true);
        font1.setWeight(75);
        lblTitleFi_14->setFont(font1);
        lblTitleFi_14->setAlignment(Qt::AlignCenter);

        horizontalLayout_34->addWidget(lblTitleFi_14);

        lblValPref = new QLabel(groupBox_4);
        lblValPref->setObjectName(QString::fromUtf8("lblValPref"));
        lblValPref->setFont(font1);
        lblValPref->setAlignment(Qt::AlignCenter);

        horizontalLayout_34->addWidget(lblValPref);

        horizontalSpacer_31 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_34->addItem(horizontalSpacer_31);


        gridLayout_21->addLayout(horizontalLayout_34, 1, 0, 1, 5);

        lblUnitsFi_8 = new QLabel(groupBox_4);
        lblUnitsFi_8->setObjectName(QString::fromUtf8("lblUnitsFi_8"));
        lblUnitsFi_8->setFont(font);
        lblUnitsFi_8->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        gridLayout_21->addWidget(lblUnitsFi_8, 2, 1, 1, 1);

        horizontalLayout_35 = new QHBoxLayout();
        horizontalLayout_35->setObjectName(QString::fromUtf8("horizontalLayout_35"));
        lblTitleFi_18 = new QLabel(groupBox_4);
        lblTitleFi_18->setObjectName(QString::fromUtf8("lblTitleFi_18"));
        QFont font2;
        font2.setPointSize(14);
        font2.setBold(true);
        font2.setWeight(75);
        lblTitleFi_18->setFont(font2);
        lblTitleFi_18->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        horizontalLayout_35->addWidget(lblTitleFi_18);

        lblValM = new QLabel(groupBox_4);
        lblValM->setObjectName(QString::fromUtf8("lblValM"));
        lblValM->setFont(font2);
        lblValM->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        horizontalLayout_35->addWidget(lblValM);


        gridLayout_21->addLayout(horizontalLayout_35, 4, 0, 1, 1);

        horizontalLayout_36 = new QHBoxLayout();
        horizontalLayout_36->setObjectName(QString::fromUtf8("horizontalLayout_36"));
        lblTitleE_3 = new QLabel(groupBox_4);
        lblTitleE_3->setObjectName(QString::fromUtf8("lblTitleE_3"));
        lblTitleE_3->setFont(font2);
        lblTitleE_3->setAlignment(Qt::AlignCenter);

        horizontalLayout_36->addWidget(lblTitleE_3);

        lblValEoed_ref = new QLabel(groupBox_4);
        lblValEoed_ref->setObjectName(QString::fromUtf8("lblValEoed_ref"));
        lblValEoed_ref->setFont(font2);
        lblValEoed_ref->setAlignment(Qt::AlignCenter);

        horizontalLayout_36->addWidget(lblValEoed_ref);


        gridLayout_21->addLayout(horizontalLayout_36, 2, 0, 1, 1);


        gridLayout_6->addWidget(groupBox_4, 2, 0, 1, 1);

        groupBox_3 = new QGroupBox(groupBox);
        groupBox_3->setObjectName(QString::fromUtf8("groupBox_3"));
        gridLayout_19 = new QGridLayout(groupBox_3);
        gridLayout_19->setObjectName(QString::fromUtf8("gridLayout_19"));
        lblValBeta = new QLabel(groupBox_3);
        lblValBeta->setObjectName(QString::fromUtf8("lblValBeta"));
        lblValBeta->setFont(font1);
        lblValBeta->setAlignment(Qt::AlignCenter);

        gridLayout_19->addWidget(lblValBeta, 5, 3, 1, 1);

        lblValPoristE0 = new QLabel(groupBox_3);
        lblValPoristE0->setObjectName(QString::fromUtf8("lblValPoristE0"));
        lblValPoristE0->setFont(font1);
        lblValPoristE0->setAlignment(Qt::AlignCenter);

        gridLayout_19->addWidget(lblValPoristE0, 4, 3, 1, 1);

        lblUnitsBeta = new QLabel(groupBox_3);
        lblUnitsBeta->setObjectName(QString::fromUtf8("lblUnitsBeta"));
        lblUnitsBeta->setFont(font1);
        lblUnitsBeta->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        gridLayout_19->addWidget(lblUnitsBeta, 5, 4, 1, 1);

        lblUnitsPoristE0 = new QLabel(groupBox_3);
        lblUnitsPoristE0->setObjectName(QString::fromUtf8("lblUnitsPoristE0"));
        lblUnitsPoristE0->setFont(font1);
        lblUnitsPoristE0->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        gridLayout_19->addWidget(lblUnitsPoristE0, 4, 4, 1, 1);

        horizontalLayout_26 = new QHBoxLayout();
        horizontalLayout_26->setObjectName(QString::fromUtf8("horizontalLayout_26"));
        lblTitleM0 = new QLabel(groupBox_3);
        lblTitleM0->setObjectName(QString::fromUtf8("lblTitleM0"));
        lblTitleM0->setFont(font2);
        lblTitleM0->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        horizontalLayout_26->addWidget(lblTitleM0);

        lblValM0 = new QLabel(groupBox_3);
        lblValM0->setObjectName(QString::fromUtf8("lblValM0"));
        lblValM0->setFont(font2);
        lblValM0->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        horizontalLayout_26->addWidget(lblValM0);


        gridLayout_19->addLayout(horizontalLayout_26, 4, 0, 1, 1);

        lblUnitsEk = new QLabel(groupBox_3);
        lblUnitsEk->setObjectName(QString::fromUtf8("lblUnitsEk"));
        lblUnitsEk->setFont(font);
        lblUnitsEk->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        gridLayout_19->addWidget(lblUnitsEk, 5, 1, 1, 1);

        lblTitlePoristE0 = new QLabel(groupBox_3);
        lblTitlePoristE0->setObjectName(QString::fromUtf8("lblTitlePoristE0"));
        lblTitlePoristE0->setFont(font1);
        lblTitlePoristE0->setAlignment(Qt::AlignCenter);

        gridLayout_19->addWidget(lblTitlePoristE0, 4, 2, 1, 1);

        lblTitleBeta = new QLabel(groupBox_3);
        lblTitleBeta->setObjectName(QString::fromUtf8("lblTitleBeta"));
        lblTitleBeta->setFont(font1);
        lblTitleBeta->setAlignment(Qt::AlignCenter);

        gridLayout_19->addWidget(lblTitleBeta, 5, 2, 1, 1);

        lblUnitsM0 = new QLabel(groupBox_3);
        lblUnitsM0->setObjectName(QString::fromUtf8("lblUnitsM0"));
        lblUnitsM0->setFont(font);
        lblUnitsM0->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        gridLayout_19->addWidget(lblUnitsM0, 4, 1, 1, 1);

        horizontalLayout_27 = new QHBoxLayout();
        horizontalLayout_27->setObjectName(QString::fromUtf8("horizontalLayout_27"));
        lblTitleFi_6 = new QLabel(groupBox_3);
        lblTitleFi_6->setObjectName(QString::fromUtf8("lblTitleFi_6"));
        lblTitleFi_6->setFont(font1);
        lblTitleFi_6->setAlignment(Qt::AlignCenter);

        horizontalLayout_27->addWidget(lblTitleFi_6);

        lblTitleFi_3 = new QLabel(groupBox_3);
        lblTitleFi_3->setObjectName(QString::fromUtf8("lblTitleFi_3"));
        lblTitleFi_3->setFont(font1);
        lblTitleFi_3->setAlignment(Qt::AlignCenter);

        horizontalLayout_27->addWidget(lblTitleFi_3);

        lblValPi_1 = new QLabel(groupBox_3);
        lblValPi_1->setObjectName(QString::fromUtf8("lblValPi_1"));
        lblValPi_1->setFont(font1);
        lblValPi_1->setAlignment(Qt::AlignCenter);

        horizontalLayout_27->addWidget(lblValPi_1);

        lblUnitsFi_3 = new QLabel(groupBox_3);
        lblUnitsFi_3->setObjectName(QString::fromUtf8("lblUnitsFi_3"));
        QFont font3;
        font3.setPointSize(10);
        font3.setBold(false);
        font3.setWeight(50);
        lblUnitsFi_3->setFont(font3);
        lblUnitsFi_3->setAlignment(Qt::AlignCenter);

        horizontalLayout_27->addWidget(lblUnitsFi_3);

        lblValPi = new QLabel(groupBox_3);
        lblValPi->setObjectName(QString::fromUtf8("lblValPi"));
        lblValPi->setFont(font1);
        lblValPi->setAlignment(Qt::AlignCenter);

        horizontalLayout_27->addWidget(lblValPi);

        horizontalSpacer_29 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_27->addItem(horizontalSpacer_29);


        gridLayout_19->addLayout(horizontalLayout_27, 1, 0, 1, 7);

        lblUnitsEoed = new QLabel(groupBox_3);
        lblUnitsEoed->setObjectName(QString::fromUtf8("lblUnitsEoed"));
        lblUnitsEoed->setFont(font);
        lblUnitsEoed->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        gridLayout_19->addWidget(lblUnitsEoed, 2, 1, 1, 1);

        horizontalLayout_28 = new QHBoxLayout();
        horizontalLayout_28->setObjectName(QString::fromUtf8("horizontalLayout_28"));
        lblTitleEk = new QLabel(groupBox_3);
        lblTitleEk->setObjectName(QString::fromUtf8("lblTitleEk"));
        lblTitleEk->setFont(font2);
        lblTitleEk->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        horizontalLayout_28->addWidget(lblTitleEk);

        lblValEk = new QLabel(groupBox_3);
        lblValEk->setObjectName(QString::fromUtf8("lblValEk"));
        lblValEk->setFont(font2);
        lblValEk->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        horizontalLayout_28->addWidget(lblValEk);


        gridLayout_19->addLayout(horizontalLayout_28, 5, 0, 1, 1);

        horizontalLayout_25 = new QHBoxLayout();
        horizontalLayout_25->setObjectName(QString::fromUtf8("horizontalLayout_25"));
        lblTitleEoed = new QLabel(groupBox_3);
        lblTitleEoed->setObjectName(QString::fromUtf8("lblTitleEoed"));
        lblTitleEoed->setFont(font2);
        lblTitleEoed->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        horizontalLayout_25->addWidget(lblTitleEoed);

        lblValEoed = new QLabel(groupBox_3);
        lblValEoed->setObjectName(QString::fromUtf8("lblValEoed"));
        lblValEoed->setFont(font2);
        lblValEoed->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        horizontalLayout_25->addWidget(lblValEoed);


        gridLayout_19->addLayout(horizontalLayout_25, 2, 0, 1, 1);


        gridLayout_6->addWidget(groupBox_3, 1, 0, 1, 1);

        groupBox_11 = new QGroupBox(groupBox);
        groupBox_11->setObjectName(QString::fromUtf8("groupBox_11"));
        gridLayout_24 = new QGridLayout(groupBox_11);
        gridLayout_24->setObjectName(QString::fromUtf8("gridLayout_24"));
        horizontalLayout_32 = new QHBoxLayout();
        horizontalLayout_32->setObjectName(QString::fromUtf8("horizontalLayout_32"));
        lblTitleEoedK = new QLabel(groupBox_11);
        lblTitleEoedK->setObjectName(QString::fromUtf8("lblTitleEoedK"));
        lblTitleEoedK->setFont(font2);
        lblTitleEoedK->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        horizontalLayout_32->addWidget(lblTitleEoedK);

        lblValEoedK = new QLabel(groupBox_11);
        lblValEoedK->setObjectName(QString::fromUtf8("lblValEoedK"));
        lblValEoedK->setFont(font2);
        lblValEoedK->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        horizontalLayout_32->addWidget(lblValEoedK);


        gridLayout_24->addLayout(horizontalLayout_32, 1, 0, 1, 1);

        lblUnitsEoedK = new QLabel(groupBox_11);
        lblUnitsEoedK->setObjectName(QString::fromUtf8("lblUnitsEoedK"));
        lblUnitsEoedK->setFont(font);
        lblUnitsEoedK->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        gridLayout_24->addWidget(lblUnitsEoedK, 1, 1, 1, 1);

        lblTitleSigmaZG = new QLabel(groupBox_11);
        lblTitleSigmaZG->setObjectName(QString::fromUtf8("lblTitleSigmaZG"));
        lblTitleSigmaZG->setFont(font1);
        lblTitleSigmaZG->setAlignment(Qt::AlignCenter);

        gridLayout_24->addWidget(lblTitleSigmaZG, 1, 2, 1, 1);

        lblValSigmaZG = new QLabel(groupBox_11);
        lblValSigmaZG->setObjectName(QString::fromUtf8("lblValSigmaZG"));
        lblValSigmaZG->setFont(font1);
        lblValSigmaZG->setAlignment(Qt::AlignCenter);

        gridLayout_24->addWidget(lblValSigmaZG, 1, 3, 1, 1);

        lblUnitsSigmaZG = new QLabel(groupBox_11);
        lblUnitsSigmaZG->setObjectName(QString::fromUtf8("lblUnitsSigmaZG"));
        lblUnitsSigmaZG->setFont(font1);
        lblUnitsSigmaZG->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        gridLayout_24->addWidget(lblUnitsSigmaZG, 1, 4, 1, 1);


        gridLayout_6->addWidget(groupBox_11, 0, 0, 1, 1);


        verticalLayout->addWidget(groupBox);

        groupBox_2 = new QGroupBox(horizontalFrame);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        gridLayout_7 = new QGridLayout(groupBox_2);
        gridLayout_7->setObjectName(QString::fromUtf8("gridLayout_7"));
        tableWidget = new QTableWidget(groupBox_2);
        tableWidget->setObjectName(QString::fromUtf8("tableWidget"));
        tableWidget->setSelectionBehavior(QAbstractItemView::SelectItems);

        gridLayout_7->addWidget(tableWidget, 0, 0, 1, 1);


        verticalLayout->addWidget(groupBox_2);

        grpReport = new QGroupBox(horizontalFrame);
        grpReport->setObjectName(QString::fromUtf8("grpReport"));
        gridLayout_18 = new QGridLayout(grpReport);
        gridLayout_18->setObjectName(QString::fromUtf8("gridLayout_18"));
        horizontalLayout_23 = new QHBoxLayout();
        horizontalLayout_23->setObjectName(QString::fromUtf8("horizontalLayout_23"));
        btnReportView = new QPushButton(grpReport);
        btnReportView->setObjectName(QString::fromUtf8("btnReportView"));
        btnReportView->setMinimumSize(QSize(129, 0));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/PICS/View_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnReportView->setIcon(icon4);

        horizontalLayout_23->addWidget(btnReportView);

        btnReportDelete = new QPushButton(grpReport);
        btnReportDelete->setObjectName(QString::fromUtf8("btnReportDelete"));
        btnReportDelete->setMinimumSize(QSize(129, 0));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/PICS/Del_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnReportDelete->setIcon(icon5);

        horizontalLayout_23->addWidget(btnReportDelete);

        btnReportNew = new QPushButton(grpReport);
        btnReportNew->setObjectName(QString::fromUtf8("btnReportNew"));
        btnReportNew->setMinimumSize(QSize(129, 0));
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/PICS/Edit_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnReportNew->setIcon(icon6);

        horizontalLayout_23->addWidget(btnReportNew);


        gridLayout_18->addLayout(horizontalLayout_23, 4, 0, 1, 3);

        lbNolReportMsg = new QLabel(grpReport);
        lbNolReportMsg->setObjectName(QString::fromUtf8("lbNolReportMsg"));

        gridLayout_18->addWidget(lbNolReportMsg, 0, 0, 1, 1);

        lblTitleReportFileName = new QLabel(grpReport);
        lblTitleReportFileName->setObjectName(QString::fromUtf8("lblTitleReportFileName"));

        gridLayout_18->addWidget(lblTitleReportFileName, 2, 0, 1, 1);

        lblReportFileName = new QLabel(grpReport);
        lblReportFileName->setObjectName(QString::fromUtf8("lblReportFileName"));

        gridLayout_18->addWidget(lblReportFileName, 2, 1, 1, 4);

        btnReportCreate = new QPushButton(grpReport);
        btnReportCreate->setObjectName(QString::fromUtf8("btnReportCreate"));
        btnReportCreate->setMinimumSize(QSize(129, 0));
        QIcon icon7;
        icon7.addFile(QString::fromUtf8(":/PICS/report_01_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnReportCreate->setIcon(icon7);

        gridLayout_18->addWidget(btnReportCreate, 0, 1, 1, 1);

        horizontalSpacer_23 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_18->addItem(horizontalSpacer_23, 0, 2, 1, 3);

        horizontalSpacer_24 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_18->addItem(horizontalSpacer_24, 4, 3, 1, 2);


        verticalLayout->addWidget(grpReport);

        verticalLayout->setStretch(2, 1);

        horizontalLayout_13->addLayout(verticalLayout);

        splitter->addWidget(horizontalFrame);
        frame = new QFrame(splitter);
        frame->setObjectName(QString::fromUtf8("frame"));
        gridLayout_3 = new QGridLayout(frame);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        gridLayout_2 = new QGridLayout();
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        stkDiagramms = new QStackedWidget(frame);
        stkDiagramms->setObjectName(QString::fromUtf8("stkDiagramms"));
        pageSigmaEpsylon = new QWidget();
        pageSigmaEpsylon->setObjectName(QString::fromUtf8("pageSigmaEpsylon"));
        gridLayout_4 = new QGridLayout(pageSigmaEpsylon);
        gridLayout_4->setObjectName(QString::fromUtf8("gridLayout_4"));
        pltReport_KPoristSigma = new QCustomPlot(pageSigmaEpsylon);
        pltReport_KPoristSigma->setObjectName(QString::fromUtf8("pltReport_KPoristSigma"));
        pltReport_KPoristSigma->setMinimumSize(QSize(0, 200));
        pltReport_KPoristSigma->setSizeIncrement(QSize(0, 0));

        gridLayout_4->addWidget(pltReport_KPoristSigma, 0, 0, 1, 1);

        stkDiagramms->addWidget(pageSigmaEpsylon);
        pageCoulombMohr = new QWidget();
        pageCoulombMohr->setObjectName(QString::fromUtf8("pageCoulombMohr"));
        verticalLayout_3 = new QVBoxLayout(pageCoulombMohr);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        pltReport_dHSigma = new QCustomPlot(pageCoulombMohr);
        pltReport_dHSigma->setObjectName(QString::fromUtf8("pltReport_dHSigma"));
        pltReport_dHSigma->setMinimumSize(QSize(0, 200));
        pltReport_dHSigma->setSizeIncrement(QSize(0, 0));

        verticalLayout_3->addWidget(pltReport_dHSigma);

        stkDiagramms->addWidget(pageCoulombMohr);
        pageCalcE = new QWidget();
        pageCalcE->setObjectName(QString::fromUtf8("pageCalcE"));
        gridLayout_12 = new QGridLayout(pageCalcE);
        gridLayout_12->setObjectName(QString::fromUtf8("gridLayout_12"));
        grpSigmaEpsylon_2 = new QGroupBox(pageCalcE);
        grpSigmaEpsylon_2->setObjectName(QString::fromUtf8("grpSigmaEpsylon_2"));
        gridLayout_11 = new QGridLayout(grpSigmaEpsylon_2);
        gridLayout_11->setObjectName(QString::fromUtf8("gridLayout_11"));
        gridLayout_11->setContentsMargins(-1, 2, -1, 2);
        tabWidget = new QTabWidget(grpSigmaEpsylon_2);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tab = new QWidget();
        tab->setObjectName(QString::fromUtf8("tab"));
        gridLayout_13 = new QGridLayout(tab);
        gridLayout_13->setObjectName(QString::fromUtf8("gridLayout_13"));
        splitter_2 = new QSplitter(tab);
        splitter_2->setObjectName(QString::fromUtf8("splitter_2"));
        splitter_2->setOrientation(Qt::Vertical);
        splitter_2->setHandleWidth(15);
        splitter_2->setChildrenCollapsible(true);
        horizontalFrame_2 = new QFrame(splitter_2);
        horizontalFrame_2->setObjectName(QString::fromUtf8("horizontalFrame_2"));
        sizePolicy2.setHeightForWidth(horizontalFrame_2->sizePolicy().hasHeightForWidth());
        horizontalFrame_2->setSizePolicy(sizePolicy2);
        horizontalFrame_2->setMinimumSize(QSize(0, 0));
        horizontalFrame_2->setMaximumSize(QSize(16777215, 16777215));
        horizontalFrame_2->setStyleSheet(QString::fromUtf8("QFrame {\n"
"    margin-top: 0px;\n"
"    margin-bottom: 0px;\n"
"    margin-left: 0px;\n"
"    margin-right: 0px;\n"
"\n"
"    padding-top: 0px;\n"
"    padding-bottom: 0px;\n"
"    padding-left: 0px;\n"
"    padding-right: 0px;\n"
"}\n"
""));
        horizontalLayout_16 = new QHBoxLayout(horizontalFrame_2);
        horizontalLayout_16->setSpacing(0);
        horizontalLayout_16->setObjectName(QString::fromUtf8("horizontalLayout_16"));
        horizontalLayout_16->setContentsMargins(0, 0, 0, 0);
        pltCalc_EpsylonEoed = new QCustomPlot(horizontalFrame_2);
        pltCalc_EpsylonEoed->setObjectName(QString::fromUtf8("pltCalc_EpsylonEoed"));
        pltCalc_EpsylonEoed->setMinimumSize(QSize(480, 150));
        pltCalc_EpsylonEoed->setSizeIncrement(QSize(0, 0));

        horizontalLayout_16->addWidget(pltCalc_EpsylonEoed);

        splitter_2->addWidget(horizontalFrame_2);
        frame_2 = new QFrame(splitter_2);
        frame_2->setObjectName(QString::fromUtf8("frame_2"));
        frame_2->setStyleSheet(QString::fromUtf8("QFrame {\n"
"    margin-top: 0px;\n"
"    margin-bottom: 0px;\n"
"    margin-left: 0px;\n"
"    margin-right: 0px;\n"
"\n"
"    padding-top: 0px;\n"
"    padding-bottom: 0px;\n"
"    padding-left: 0px;\n"
"    padding-right: 0px;\n"
"}\n"
""));
        gridLayout_26 = new QGridLayout(frame_2);
        gridLayout_26->setObjectName(QString::fromUtf8("gridLayout_26"));
        gridLayout_26->setContentsMargins(-1, 2, -1, 2);
        tblCalc = new QTableWidget(frame_2);
        tblCalc->setObjectName(QString::fromUtf8("tblCalc"));
        tblCalc->setSelectionMode(QAbstractItemView::SingleSelection);
        tblCalc->setSelectionBehavior(QAbstractItemView::SelectRows);

        gridLayout_26->addWidget(tblCalc, 0, 0, 1, 1);

        groupBox_7 = new QGroupBox(frame_2);
        groupBox_7->setObjectName(QString::fromUtf8("groupBox_7"));
        groupBox_7->setStyleSheet(QString::fromUtf8("QGroupBox {\n"
"    margin-top: 2px;\n"
"    margin-bottom: 2px;\n"
"}\n"
""));
        horizontalLayout_15 = new QHBoxLayout(groupBox_7);
        horizontalLayout_15->setObjectName(QString::fromUtf8("horizontalLayout_15"));
        horizontalLayout_15->setContentsMargins(-1, 2, -1, 2);
        lblCalcPref = new QLabel(groupBox_7);
        lblCalcPref->setObjectName(QString::fromUtf8("lblCalcPref"));

        horizontalLayout_15->addWidget(lblCalcPref);

        spnCalcPref = new QDoubleSpinBox(groupBox_7);
        spnCalcPref->setObjectName(QString::fromUtf8("spnCalcPref"));
        spnCalcPref->setMaximum(10000000000000000000.000000000000000);

        horizontalLayout_15->addWidget(spnCalcPref);

        btnCalcPref = new QPushButton(groupBox_7);
        btnCalcPref->setObjectName(QString::fromUtf8("btnCalcPref"));

        horizontalLayout_15->addWidget(btnCalcPref);

        spcCalcPref = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_15->addItem(spcCalcPref);

        chkShowEpsylonApproxPref = new QCheckBox(groupBox_7);
        chkShowEpsylonApproxPref->setObjectName(QString::fromUtf8("chkShowEpsylonApproxPref"));

        horizontalLayout_15->addWidget(chkShowEpsylonApproxPref);


        gridLayout_26->addWidget(groupBox_7, 2, 0, 1, 1);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setSizeConstraint(QLayout::SetDefaultConstraint);
        groupBox_5 = new QGroupBox(frame_2);
        groupBox_5->setObjectName(QString::fromUtf8("groupBox_5"));
        groupBox_5->setStyleSheet(QString::fromUtf8("QGroupBox {\n"
"    margin-top: 2px;\n"
"    margin-bottom: 2px;\n"
"}\n"
""));
        horizontalLayout_14 = new QHBoxLayout(groupBox_5);
        horizontalLayout_14->setObjectName(QString::fromUtf8("horizontalLayout_14"));
        horizontalLayout_14->setContentsMargins(6, 2, 6, 2);
        lblBeta = new QLabel(groupBox_5);
        lblBeta->setObjectName(QString::fromUtf8("lblBeta"));

        horizontalLayout_14->addWidget(lblBeta);

        spnBeta = new QDoubleSpinBox(groupBox_5);
        spnBeta->setObjectName(QString::fromUtf8("spnBeta"));
        QSizePolicy sizePolicy3(QSizePolicy::Minimum, QSizePolicy::Fixed);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(spnBeta->sizePolicy().hasHeightForWidth());
        spnBeta->setSizePolicy(sizePolicy3);
        spnBeta->setMinimumSize(QSize(80, 0));
        spnBeta->setBaseSize(QSize(0, 0));
        spnBeta->setMaximum(10.000000000000000);
        spnBeta->setSingleStep(0.010000000000000);

        horizontalLayout_14->addWidget(spnBeta);


        horizontalLayout_2->addWidget(groupBox_5);

        groupBox_6 = new QGroupBox(frame_2);
        groupBox_6->setObjectName(QString::fromUtf8("groupBox_6"));
        groupBox_6->setStyleSheet(QString::fromUtf8("QGroupBox {\n"
"    margin-top: 2px;\n"
"    margin-bottom: 2px;\n"
"}\n"
""));
        horizontalLayout_3 = new QHBoxLayout(groupBox_6);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalLayout_3->setContentsMargins(-1, 2, -1, 2);
        lblE50_3 = new QLabel(groupBox_6);
        lblE50_3->setObjectName(QString::fromUtf8("lblE50_3"));

        horizontalLayout_3->addWidget(lblE50_3);

        spnCalcIntervalFrom = new QDoubleSpinBox(groupBox_6);
        spnCalcIntervalFrom->setObjectName(QString::fromUtf8("spnCalcIntervalFrom"));
        spnCalcIntervalFrom->setMinimumSize(QSize(100, 0));
        spnCalcIntervalFrom->setMaximum(100000000000.000000000000000);

        horizontalLayout_3->addWidget(spnCalcIntervalFrom);

        label_3 = new QLabel(groupBox_6);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        horizontalLayout_3->addWidget(label_3);

        spnCalcIntervalTo = new QDoubleSpinBox(groupBox_6);
        spnCalcIntervalTo->setObjectName(QString::fromUtf8("spnCalcIntervalTo"));
        spnCalcIntervalTo->setMinimumSize(QSize(100, 0));
        spnCalcIntervalTo->setMaximum(100000000000.000000000000000);

        horizontalLayout_3->addWidget(spnCalcIntervalTo);

        label_2 = new QLabel(groupBox_6);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout_3->addWidget(label_2);

        horizontalLayout_3->setStretch(1, 1);
        horizontalLayout_3->setStretch(3, 1);

        horizontalLayout_2->addWidget(groupBox_6);

        horizontalLayout_2->setStretch(1, 1);

        gridLayout_26->addLayout(horizontalLayout_2, 1, 0, 1, 1);

        splitter_2->addWidget(frame_2);

        gridLayout_13->addWidget(splitter_2, 0, 0, 1, 1);

        tabWidget->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName(QString::fromUtf8("tab_2"));
        gridLayout_23 = new QGridLayout(tab_2);
        gridLayout_23->setObjectName(QString::fromUtf8("gridLayout_23"));
        gridLayout_20 = new QGridLayout();
        gridLayout_20->setObjectName(QString::fromUtf8("gridLayout_20"));
        pltCalc_EpsylonEoedK = new QCustomPlot(tab_2);
        pltCalc_EpsylonEoedK->setObjectName(QString::fromUtf8("pltCalc_EpsylonEoedK"));
        pltCalc_EpsylonEoedK->setMinimumSize(QSize(0, 150));
        pltCalc_EpsylonEoedK->setSizeIncrement(QSize(0, 0));

        gridLayout_20->addWidget(pltCalc_EpsylonEoedK, 0, 0, 1, 1);

        grpCalcParamsE = new QGroupBox(tab_2);
        grpCalcParamsE->setObjectName(QString::fromUtf8("grpCalcParamsE"));
        formLayout = new QFormLayout(grpCalcParamsE);
        formLayout->setObjectName(QString::fromUtf8("formLayout"));
        rbtCalcParamsE_Auto = new QRadioButton(grpCalcParamsE);
        rbtCalcParamsE_Auto->setObjectName(QString::fromUtf8("rbtCalcParamsE_Auto"));

        formLayout->setWidget(1, QFormLayout::SpanningRole, rbtCalcParamsE_Auto);

        rbtCalcParamsE_Manual = new QRadioButton(grpCalcParamsE);
        rbtCalcParamsE_Manual->setObjectName(QString::fromUtf8("rbtCalcParamsE_Manual"));

        formLayout->setWidget(2, QFormLayout::SpanningRole, rbtCalcParamsE_Manual);

        line = new QFrame(grpCalcParamsE);
        line->setObjectName(QString::fromUtf8("line"));
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);

        formLayout->setWidget(3, QFormLayout::SpanningRole, line);

        label_7 = new QLabel(grpCalcParamsE);
        label_7->setObjectName(QString::fromUtf8("label_7"));
        label_7->setAlignment(Qt::AlignCenter);

        formLayout->setWidget(4, QFormLayout::SpanningRole, label_7);

        label_8 = new QLabel(grpCalcParamsE);
        label_8->setObjectName(QString::fromUtf8("label_8"));

        formLayout->setWidget(5, QFormLayout::LabelRole, label_8);

        lblCalcParamsE_Point1_x = new QLabel(grpCalcParamsE);
        lblCalcParamsE_Point1_x->setObjectName(QString::fromUtf8("lblCalcParamsE_Point1_x"));

        formLayout->setWidget(5, QFormLayout::FieldRole, lblCalcParamsE_Point1_x);

        label_13 = new QLabel(grpCalcParamsE);
        label_13->setObjectName(QString::fromUtf8("label_13"));

        formLayout->setWidget(6, QFormLayout::LabelRole, label_13);

        lblCalcParamsE_Point1_y = new QLabel(grpCalcParamsE);
        lblCalcParamsE_Point1_y->setObjectName(QString::fromUtf8("lblCalcParamsE_Point1_y"));

        formLayout->setWidget(6, QFormLayout::FieldRole, lblCalcParamsE_Point1_y);

        btnCalcParamsE_Point1 = new QPushButton(grpCalcParamsE);
        btnCalcParamsE_Point1->setObjectName(QString::fromUtf8("btnCalcParamsE_Point1"));

        formLayout->setWidget(8, QFormLayout::SpanningRole, btnCalcParamsE_Point1);

        line_2 = new QFrame(grpCalcParamsE);
        line_2->setObjectName(QString::fromUtf8("line_2"));
        line_2->setFrameShape(QFrame::HLine);
        line_2->setFrameShadow(QFrame::Sunken);

        formLayout->setWidget(9, QFormLayout::SpanningRole, line_2);

        label_15 = new QLabel(grpCalcParamsE);
        label_15->setObjectName(QString::fromUtf8("label_15"));
        label_15->setAlignment(Qt::AlignCenter);

        formLayout->setWidget(10, QFormLayout::SpanningRole, label_15);

        label_16 = new QLabel(grpCalcParamsE);
        label_16->setObjectName(QString::fromUtf8("label_16"));

        formLayout->setWidget(11, QFormLayout::LabelRole, label_16);

        lblCalcParamsE_Point2_x = new QLabel(grpCalcParamsE);
        lblCalcParamsE_Point2_x->setObjectName(QString::fromUtf8("lblCalcParamsE_Point2_x"));

        formLayout->setWidget(11, QFormLayout::FieldRole, lblCalcParamsE_Point2_x);

        label_17 = new QLabel(grpCalcParamsE);
        label_17->setObjectName(QString::fromUtf8("label_17"));

        formLayout->setWidget(12, QFormLayout::LabelRole, label_17);

        lblCalcParamsE_Point2_y = new QLabel(grpCalcParamsE);
        lblCalcParamsE_Point2_y->setObjectName(QString::fromUtf8("lblCalcParamsE_Point2_y"));

        formLayout->setWidget(12, QFormLayout::FieldRole, lblCalcParamsE_Point2_y);

        btnCalcParamsE_Point2 = new QPushButton(grpCalcParamsE);
        btnCalcParamsE_Point2->setObjectName(QString::fromUtf8("btnCalcParamsE_Point2"));

        formLayout->setWidget(14, QFormLayout::SpanningRole, btnCalcParamsE_Point2);

        line_7 = new QFrame(grpCalcParamsE);
        line_7->setObjectName(QString::fromUtf8("line_7"));
        line_7->setFrameShape(QFrame::HLine);
        line_7->setFrameShadow(QFrame::Sunken);

        formLayout->setWidget(15, QFormLayout::LabelRole, line_7);

        label_9 = new QLabel(grpCalcParamsE);
        label_9->setObjectName(QString::fromUtf8("label_9"));

        formLayout->setWidget(7, QFormLayout::LabelRole, label_9);

        lblCalcParamsE_Point1_ev = new QLabel(grpCalcParamsE);
        lblCalcParamsE_Point1_ev->setObjectName(QString::fromUtf8("lblCalcParamsE_Point1_ev"));

        formLayout->setWidget(7, QFormLayout::FieldRole, lblCalcParamsE_Point1_ev);

        label_18 = new QLabel(grpCalcParamsE);
        label_18->setObjectName(QString::fromUtf8("label_18"));

        formLayout->setWidget(13, QFormLayout::LabelRole, label_18);

        lblCalcParamsE_Point2_ev = new QLabel(grpCalcParamsE);
        lblCalcParamsE_Point2_ev->setObjectName(QString::fromUtf8("lblCalcParamsE_Point2_ev"));

        formLayout->setWidget(13, QFormLayout::FieldRole, lblCalcParamsE_Point2_ev);

        rbtCalcParamsE_GOST = new QRadioButton(grpCalcParamsE);
        rbtCalcParamsE_GOST->setObjectName(QString::fromUtf8("rbtCalcParamsE_GOST"));

        formLayout->setWidget(0, QFormLayout::LabelRole, rbtCalcParamsE_GOST);


        gridLayout_20->addWidget(grpCalcParamsE, 0, 1, 1, 1);

        groupBox_10 = new QGroupBox(tab_2);
        groupBox_10->setObjectName(QString::fromUtf8("groupBox_10"));
        gridLayout_22 = new QGridLayout(groupBox_10);
        gridLayout_22->setObjectName(QString::fromUtf8("gridLayout_22"));
        horizontalLayout_11 = new QHBoxLayout();
        horizontalLayout_11->setObjectName(QString::fromUtf8("horizontalLayout_11"));
        label_6 = new QLabel(groupBox_10);
        label_6->setObjectName(QString::fromUtf8("label_6"));

        horizontalLayout_11->addWidget(label_6);

        lblEoedKCalcVal_SigmaZG = new QLabel(groupBox_10);
        lblEoedKCalcVal_SigmaZG->setObjectName(QString::fromUtf8("lblEoedKCalcVal_SigmaZG"));

        horizontalLayout_11->addWidget(lblEoedKCalcVal_SigmaZG);


        gridLayout_22->addLayout(horizontalLayout_11, 0, 0, 2, 1);

        horizontalLayout_18 = new QHBoxLayout();
        horizontalLayout_18->setObjectName(QString::fromUtf8("horizontalLayout_18"));
        label_11 = new QLabel(groupBox_10);
        label_11->setObjectName(QString::fromUtf8("label_11"));

        horizontalLayout_18->addWidget(label_11);

        lblEoedKCalcVal_EpsylonA = new QLabel(groupBox_10);
        lblEoedKCalcVal_EpsylonA->setObjectName(QString::fromUtf8("lblEoedKCalcVal_EpsylonA"));

        horizontalLayout_18->addWidget(lblEoedKCalcVal_EpsylonA);


        gridLayout_22->addLayout(horizontalLayout_18, 3, 0, 1, 1);

        horizontalLayout_19 = new QHBoxLayout();
        horizontalLayout_19->setObjectName(QString::fromUtf8("horizontalLayout_19"));
        label_12 = new QLabel(groupBox_10);
        label_12->setObjectName(QString::fromUtf8("label_12"));

        horizontalLayout_19->addWidget(label_12);

        lblEoedKCalcVal_EpsylonZG = new QLabel(groupBox_10);
        lblEoedKCalcVal_EpsylonZG->setObjectName(QString::fromUtf8("lblEoedKCalcVal_EpsylonZG"));

        horizontalLayout_19->addWidget(lblEoedKCalcVal_EpsylonZG);


        gridLayout_22->addLayout(horizontalLayout_19, 0, 1, 2, 1);

        horizontalLayout_24 = new QHBoxLayout();
        horizontalLayout_24->setObjectName(QString::fromUtf8("horizontalLayout_24"));
        label_14 = new QLabel(groupBox_10);
        label_14->setObjectName(QString::fromUtf8("label_14"));

        horizontalLayout_24->addWidget(label_14);

        lblEoedKCalcVal_EoedK = new QLabel(groupBox_10);
        lblEoedKCalcVal_EoedK->setObjectName(QString::fromUtf8("lblEoedKCalcVal_EoedK"));

        horizontalLayout_24->addWidget(lblEoedKCalcVal_EoedK);


        gridLayout_22->addLayout(horizontalLayout_24, 3, 1, 1, 1);

        btnCalcParamEoedK = new QPushButton(groupBox_10);
        btnCalcParamEoedK->setObjectName(QString::fromUtf8("btnCalcParamEoedK"));

        gridLayout_22->addWidget(btnCalcParamEoedK, 1, 3, 1, 1);

        horizontalSpacer_10 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_22->addItem(horizontalSpacer_10, 1, 2, 1, 1);


        gridLayout_20->addWidget(groupBox_10, 1, 0, 1, 2);

        gridLayout_20->setRowStretch(0, 1);
        gridLayout_20->setColumnStretch(0, 1);
        gridLayout_20->setRowMinimumHeight(0, 1);

        gridLayout_23->addLayout(gridLayout_20, 0, 0, 1, 1);

        tabWidget->addTab(tab_2, QString());

        gridLayout_11->addWidget(tabWidget, 0, 0, 1, 1);


        gridLayout_12->addWidget(grpSigmaEpsylon_2, 0, 0, 1, 1);

        horizontalLayout_17 = new QHBoxLayout();
        horizontalLayout_17->setObjectName(QString::fromUtf8("horizontalLayout_17"));
        groupBox_8 = new QGroupBox(pageCalcE);
        groupBox_8->setObjectName(QString::fromUtf8("groupBox_8"));
        gridLayout_5 = new QGridLayout(groupBox_8);
        gridLayout_5->setObjectName(QString::fromUtf8("gridLayout_5"));
        lblTitleCalcEoed = new QLabel(groupBox_8);
        lblTitleCalcEoed->setObjectName(QString::fromUtf8("lblTitleCalcEoed"));

        gridLayout_5->addWidget(lblTitleCalcEoed, 1, 0, 1, 1);

        lblTitleCalcM0 = new QLabel(groupBox_8);
        lblTitleCalcM0->setObjectName(QString::fromUtf8("lblTitleCalcM0"));

        gridLayout_5->addWidget(lblTitleCalcM0, 2, 0, 1, 1);

        lblCalcEoed = new QLabel(groupBox_8);
        lblCalcEoed->setObjectName(QString::fromUtf8("lblCalcEoed"));

        gridLayout_5->addWidget(lblCalcEoed, 1, 1, 1, 1);

        lblTitleCalcInterval = new QLabel(groupBox_8);
        lblTitleCalcInterval->setObjectName(QString::fromUtf8("lblTitleCalcInterval"));

        gridLayout_5->addWidget(lblTitleCalcInterval, 0, 0, 1, 1);

        lblTitleCalcEk = new QLabel(groupBox_8);
        lblTitleCalcEk->setObjectName(QString::fromUtf8("lblTitleCalcEk"));

        gridLayout_5->addWidget(lblTitleCalcEk, 3, 0, 1, 1);

        lblCalcEk = new QLabel(groupBox_8);
        lblCalcEk->setObjectName(QString::fromUtf8("lblCalcEk"));

        gridLayout_5->addWidget(lblCalcEk, 3, 1, 1, 1);

        lblCalcM0 = new QLabel(groupBox_8);
        lblCalcM0->setObjectName(QString::fromUtf8("lblCalcM0"));

        gridLayout_5->addWidget(lblCalcM0, 2, 1, 1, 1);

        lblCalcInterval = new QLabel(groupBox_8);
        lblCalcInterval->setObjectName(QString::fromUtf8("lblCalcInterval"));

        gridLayout_5->addWidget(lblCalcInterval, 0, 1, 1, 1);


        horizontalLayout_17->addWidget(groupBox_8);

        groupBox_9 = new QGroupBox(pageCalcE);
        groupBox_9->setObjectName(QString::fromUtf8("groupBox_9"));
        gridLayout_9 = new QGridLayout(groupBox_9);
        gridLayout_9->setObjectName(QString::fromUtf8("gridLayout_9"));
        lblTitleCalcEoed_ref = new QLabel(groupBox_9);
        lblTitleCalcEoed_ref->setObjectName(QString::fromUtf8("lblTitleCalcEoed_ref"));

        gridLayout_9->addWidget(lblTitleCalcEoed_ref, 1, 0, 1, 1);

        lblCalcEoed_ref = new QLabel(groupBox_9);
        lblCalcEoed_ref->setObjectName(QString::fromUtf8("lblCalcEoed_ref"));

        gridLayout_9->addWidget(lblCalcEoed_ref, 1, 1, 1, 1);

        lblTitleCalcPref_2 = new QLabel(groupBox_9);
        lblTitleCalcPref_2->setObjectName(QString::fromUtf8("lblTitleCalcPref_2"));

        gridLayout_9->addWidget(lblTitleCalcPref_2, 0, 0, 1, 1);

        lblCalcPref_2 = new QLabel(groupBox_9);
        lblCalcPref_2->setObjectName(QString::fromUtf8("lblCalcPref_2"));

        gridLayout_9->addWidget(lblCalcPref_2, 0, 1, 1, 1);

        lblTitleCalcM = new QLabel(groupBox_9);
        lblTitleCalcM->setObjectName(QString::fromUtf8("lblTitleCalcM"));

        gridLayout_9->addWidget(lblTitleCalcM, 2, 0, 1, 1);

        lblCalcM = new QLabel(groupBox_9);
        lblCalcM->setObjectName(QString::fromUtf8("lblCalcM"));

        gridLayout_9->addWidget(lblCalcM, 2, 1, 1, 1);


        horizontalLayout_17->addWidget(groupBox_9);

        groupBox_12 = new QGroupBox(pageCalcE);
        groupBox_12->setObjectName(QString::fromUtf8("groupBox_12"));
        gridLayout_25 = new QGridLayout(groupBox_12);
        gridLayout_25->setObjectName(QString::fromUtf8("gridLayout_25"));
        lblTitleCalcSigmaZG = new QLabel(groupBox_12);
        lblTitleCalcSigmaZG->setObjectName(QString::fromUtf8("lblTitleCalcSigmaZG"));

        gridLayout_25->addWidget(lblTitleCalcSigmaZG, 0, 0, 1, 1);

        lblCalcEoedK = new QLabel(groupBox_12);
        lblCalcEoedK->setObjectName(QString::fromUtf8("lblCalcEoedK"));

        gridLayout_25->addWidget(lblCalcEoedK, 1, 1, 1, 1);

        lblCalcSigmaZG = new QLabel(groupBox_12);
        lblCalcSigmaZG->setObjectName(QString::fromUtf8("lblCalcSigmaZG"));

        gridLayout_25->addWidget(lblCalcSigmaZG, 0, 1, 1, 1);

        lblTitleCalcEoedK = new QLabel(groupBox_12);
        lblTitleCalcEoedK->setObjectName(QString::fromUtf8("lblTitleCalcEoedK"));

        gridLayout_25->addWidget(lblTitleCalcEoedK, 1, 0, 1, 1);


        horizontalLayout_17->addWidget(groupBox_12);

        horizontalSpacer_18 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_17->addItem(horizontalSpacer_18);

        btnCalcAllOk = new QToolButton(pageCalcE);
        btnCalcAllOk->setObjectName(QString::fromUtf8("btnCalcAllOk"));
        btnCalcAllOk->setIcon(icon1);
        btnCalcAllOk->setIconSize(QSize(40, 40));

        horizontalLayout_17->addWidget(btnCalcAllOk);

        btnCalcAllCancel = new QToolButton(pageCalcE);
        btnCalcAllCancel->setObjectName(QString::fromUtf8("btnCalcAllCancel"));
        QIcon icon8;
        icon8.addFile(QString::fromUtf8(":/PICS/Cancel_2.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnCalcAllCancel->setIcon(icon8);
        btnCalcAllCancel->setIconSize(QSize(40, 40));

        horizontalLayout_17->addWidget(btnCalcAllCancel);

        btnCalcAllClose = new QToolButton(pageCalcE);
        btnCalcAllClose->setObjectName(QString::fromUtf8("btnCalcAllClose"));
        QIcon icon9;
        icon9.addFile(QString::fromUtf8(":/PICS/exit_51.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnCalcAllClose->setIcon(icon9);
        btnCalcAllClose->setIconSize(QSize(40, 40));

        horizontalLayout_17->addWidget(btnCalcAllClose);


        gridLayout_12->addLayout(horizontalLayout_17, 1, 0, 1, 1);

        gridLayout_12->setRowStretch(0, 1);
        stkDiagramms->addWidget(pageCalcE);
        pageCalcFiC = new QWidget();
        pageCalcFiC->setObjectName(QString::fromUtf8("pageCalcFiC"));
        gridLayout_10 = new QGridLayout(pageCalcFiC);
        gridLayout_10->setObjectName(QString::fromUtf8("gridLayout_10"));
        verticalLayout_4 = new QVBoxLayout();
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        label_5 = new QLabel(pageCalcFiC);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setAlignment(Qt::AlignCenter);

        verticalLayout_4->addWidget(label_5);

        pltReport_ExperimentSourceData = new QCustomPlot(pageCalcFiC);
        pltReport_ExperimentSourceData->setObjectName(QString::fromUtf8("pltReport_ExperimentSourceData"));
        pltReport_ExperimentSourceData->setMinimumSize(QSize(0, 300));
        pltReport_ExperimentSourceData->setSizeIncrement(QSize(0, 0));

        verticalLayout_4->addWidget(pltReport_ExperimentSourceData);

        verticalLayout_4->setStretch(1, 1);

        gridLayout_10->addLayout(verticalLayout_4, 0, 0, 1, 1);

        verticalLayout_5 = new QVBoxLayout();
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        label_19 = new QLabel(pageCalcFiC);
        label_19->setObjectName(QString::fromUtf8("label_19"));
        label_19->setAlignment(Qt::AlignCenter);

        verticalLayout_5->addWidget(label_19);

        pltReport_EoedK = new QCustomPlot(pageCalcFiC);
        pltReport_EoedK->setObjectName(QString::fromUtf8("pltReport_EoedK"));
        pltReport_EoedK->setMinimumSize(QSize(0, 300));
        pltReport_EoedK->setSizeIncrement(QSize(0, 0));

        verticalLayout_5->addWidget(pltReport_EoedK);

        verticalLayout_5->setStretch(1, 1);

        gridLayout_10->addLayout(verticalLayout_5, 1, 0, 1, 1);

        stkDiagramms->addWidget(pageCalcFiC);
        pageCommonView = new QWidget();
        pageCommonView->setObjectName(QString::fromUtf8("pageCommonView"));
        gridLayout_15 = new QGridLayout(pageCommonView);
        gridLayout_15->setObjectName(QString::fromUtf8("gridLayout_15"));
        grpSigmaEpsylon_3 = new QGroupBox(pageCommonView);
        grpSigmaEpsylon_3->setObjectName(QString::fromUtf8("grpSigmaEpsylon_3"));
        gridLayout_14 = new QGridLayout(grpSigmaEpsylon_3);
        gridLayout_14->setObjectName(QString::fromUtf8("gridLayout_14"));
        horizontalLayout_20 = new QHBoxLayout();
        horizontalLayout_20->setObjectName(QString::fromUtf8("horizontalLayout_20"));
        btnDiagramm3 = new QToolButton(grpSigmaEpsylon_3);
        btnDiagramm3->setObjectName(QString::fromUtf8("btnDiagramm3"));
        QIcon icon10;
        icon10.addFile(QString::fromUtf8(":/PICS/proc_prs3_e0_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnDiagramm3->setIcon(icon10);
        btnDiagramm3->setIconSize(QSize(40, 40));

        horizontalLayout_20->addWidget(btnDiagramm3);

        horizontalSpacer_21 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_20->addItem(horizontalSpacer_21);

        btnDiagramm1 = new QToolButton(grpSigmaEpsylon_3);
        btnDiagramm1->setObjectName(QString::fromUtf8("btnDiagramm1"));
        QIcon icon11;
        icon11.addFile(QString::fromUtf8(":/PICS/proc_prs3_e_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnDiagramm1->setIcon(icon11);
        btnDiagramm1->setIconSize(QSize(40, 40));

        horizontalLayout_20->addWidget(btnDiagramm1);

        label_10 = new QLabel(grpSigmaEpsylon_3);
        label_10->setObjectName(QString::fromUtf8("label_10"));
        sizePolicy.setHeightForWidth(label_10->sizePolicy().hasHeightForWidth());
        label_10->setSizePolicy(sizePolicy);
        label_10->setMaximumSize(QSize(40, 40));
        label_10->setPixmap(QPixmap(QString::fromUtf8(":/PICS/proc_prs3_e0_m.png")));
        label_10->setScaledContents(true);

        horizontalLayout_20->addWidget(label_10);


        gridLayout_14->addLayout(horizontalLayout_20, 0, 0, 1, 1);

        pltEpsylonEoed = new QCustomPlot(grpSigmaEpsylon_3);
        pltEpsylonEoed->setObjectName(QString::fromUtf8("pltEpsylonEoed"));
        pltEpsylonEoed->setMinimumSize(QSize(0, 300));
        pltEpsylonEoed->setSizeIncrement(QSize(0, 0));

        gridLayout_14->addWidget(pltEpsylonEoed, 1, 0, 1, 1);

        gridLayout_14->setRowStretch(1, 1);

        gridLayout_15->addWidget(grpSigmaEpsylon_3, 0, 0, 1, 1);

        stkDiagramms->addWidget(pageCommonView);
        page = new QWidget();
        page->setObjectName(QString::fromUtf8("page"));
        gridLayout_17 = new QGridLayout(page);
        gridLayout_17->setObjectName(QString::fromUtf8("gridLayout_17"));
        grpSigmaEpsylon_4 = new QGroupBox(page);
        grpSigmaEpsylon_4->setObjectName(QString::fromUtf8("grpSigmaEpsylon_4"));
        gridLayout_16 = new QGridLayout(grpSigmaEpsylon_4);
        gridLayout_16->setObjectName(QString::fromUtf8("gridLayout_16"));
        horizontalLayout_22 = new QHBoxLayout();
        horizontalLayout_22->setObjectName(QString::fromUtf8("horizontalLayout_22"));
        pltReport_EpsylonEoed = new QCustomPlot(grpSigmaEpsylon_4);
        pltReport_EpsylonEoed->setObjectName(QString::fromUtf8("pltReport_EpsylonEoed"));
        pltReport_EpsylonEoed->setMinimumSize(QSize(0, 200));
        pltReport_EpsylonEoed->setSizeIncrement(QSize(0, 0));

        horizontalLayout_22->addWidget(pltReport_EpsylonEoed);

        pushButton = new QPushButton(grpSigmaEpsylon_4);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));

        horizontalLayout_22->addWidget(pushButton);

        horizontalLayout_22->setStretch(0, 3);
        horizontalLayout_22->setStretch(1, 2);

        gridLayout_16->addLayout(horizontalLayout_22, 1, 0, 1, 1);

        horizontalLayout_21 = new QHBoxLayout();
        horizontalLayout_21->setObjectName(QString::fromUtf8("horizontalLayout_21"));
        label_4 = new QLabel(grpSigmaEpsylon_4);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        sizePolicy.setHeightForWidth(label_4->sizePolicy().hasHeightForWidth());
        label_4->setSizePolicy(sizePolicy);
        label_4->setMaximumSize(QSize(40, 40));
        label_4->setPixmap(QPixmap(QString::fromUtf8(":/PICS/proc_prs3_e_m.png")));
        label_4->setScaledContents(true);

        horizontalLayout_21->addWidget(label_4);

        horizontalSpacer_22 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_21->addItem(horizontalSpacer_22);


        gridLayout_16->addLayout(horizontalLayout_21, 0, 0, 1, 1);

        pltReport_EpsylonEoed_v2 = new QCustomPlot(grpSigmaEpsylon_4);
        pltReport_EpsylonEoed_v2->setObjectName(QString::fromUtf8("pltReport_EpsylonEoed_v2"));
        pltReport_EpsylonEoed_v2->setMinimumSize(QSize(0, 200));
        pltReport_EpsylonEoed_v2->setSizeIncrement(QSize(0, 0));

        gridLayout_16->addWidget(pltReport_EpsylonEoed_v2, 3, 0, 1, 1);

        gridLayout_16->setRowStretch(1, 2);
        gridLayout_16->setRowStretch(2, 1);

        gridLayout_17->addWidget(grpSigmaEpsylon_4, 0, 0, 1, 1);

        stkDiagramms->addWidget(page);

        gridLayout_2->addWidget(stkDiagramms, 0, 0, 1, 1);


        gridLayout_3->addLayout(gridLayout_2, 1, 0, 1, 1);

        splitter->addWidget(frame);

        gridLayout->addWidget(splitter, 1, 0, 1, 1);


        retranslateUi(DialogProcessCmprs);
        QObject::connect(btnOk, SIGNAL(clicked()), DialogProcessCmprs, SLOT(accept()));
        QObject::connect(btnClose, SIGNAL(clicked()), DialogProcessCmprs, SLOT(accept()));
        QObject::connect(btnCancel, SIGNAL(clicked()), DialogProcessCmprs, SLOT(reject()));

        btnClose->setDefault(false);
        btnOk->setDefault(false);
        btnCancel->setDefault(false);
        btnReportView->setDefault(false);
        btnReportDelete->setDefault(false);
        btnReportNew->setDefault(false);
        btnReportCreate->setDefault(false);
        stkDiagramms->setCurrentIndex(2);
        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(DialogProcessCmprs);
    } // setupUi

    void retranslateUi(QDialog *DialogProcessCmprs)
    {
        DialogProcessCmprs->setWindowTitle(QCoreApplication::translate("DialogProcessCmprs", "Dialog", nullptr));
        btnTest1->setText(QCoreApplication::translate("DialogProcessCmprs", "Test 1", nullptr));
        btnHelp->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\237\320\276\320\274\320\276\321\211\321\214", nullptr));
        btnClose->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\227\320\260\320\272\321\200\321\213\321\202\321\214", nullptr));
        btnOk->setText(QCoreApplication::translate("DialogProcessCmprs", "Ok", nullptr));
        btnCancel->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\236\321\202\320\274\320\265\320\275\320\260", nullptr));
#if QT_CONFIG(tooltip)
        btnDiagramm0->setToolTip(QCoreApplication::translate("DialogProcessCmprs", "\320\240\320\260\321\201\321\207\321\221\321\202 \317\206,c", nullptr));
#endif // QT_CONFIG(tooltip)
        btnDiagramm0->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\240\320\260\321\201\321\207\321\221\321\202 \317\206,c", nullptr));
        label->setText(QString());
        lblMainTitle->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\236\320\261\321\200\320\260\320\261\320\276\321\202\320\272\320\260 \320\264\320\260\320\275\320\275\321\213\321\205 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202\320\276\320\262 \320\272\320\276\320\274\320\277\321\200\320\265\321\201\321\201\320\270\320\276\320\275\320\275\320\276\320\263\320\276 \321\201\320\266\320\260\321\202\320\270\321\217", nullptr));
        btnIntervals->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\230\320\275\321\202\320\265\321\200\320\262\320\260\320\273\321\213", nullptr));
        btnProcessConfig->setText(QCoreApplication::translate("DialogProcessCmprs", "...", nullptr));
        grpCommonData->setTitle(QCoreApplication::translate("DialogProcessCmprs", "\320\236\320\261\321\211\320\270\320\265 \320\264\320\260\320\275\320\275\321\213\320\265", nullptr));
        lblTitleSkvazhinaID->setText(QCoreApplication::translate("DialogProcessCmprs", "ID \320\241\320\272\320\262\320\260\320\266\320\270\320\275\321\213", nullptr));
        lblSkvazhinaID->setText(QCoreApplication::translate("DialogProcessCmprs", "TextLabel", nullptr));
        lblSkvazhinaName->setText(QCoreApplication::translate("DialogProcessCmprs", "TextLabel", nullptr));
        lblTitleSkvazhinaName->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\241\320\272\320\262\320\260\320\266\320\270\320\275\320\260", nullptr));
        lblTitleDescription->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\224\320\276\320\277. \321\201\320\262\320\265\320\264\320\265\320\275\320\270\321\217", nullptr));
        lblDescription->setText(QCoreApplication::translate("DialogProcessCmprs", "TextLabel", nullptr));
        lblTitleObjectDescription->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\236\320\277\320\270\321\201\320\260\320\275\320\270\320\265 \320\276\320\261\321\212\320\265\320\272\321\202\320\260", nullptr));
        lblObjectDescription->setText(QCoreApplication::translate("DialogProcessCmprs", "TextLabel", nullptr));
        lblTitleObjectID->setText(QCoreApplication::translate("DialogProcessCmprs", "ID \320\236\320\261\321\212\320\265\320\272\321\202\320\260", nullptr));
        lblObjectID->setText(QCoreApplication::translate("DialogProcessCmprs", "TextLabel", nullptr));
        lblTitleObjectName->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\236\320\261\321\212\320\265\320\272\321\202", nullptr));
        lblObjectName->setText(QCoreApplication::translate("DialogProcessCmprs", "TextLabel", nullptr));
        lblTitleID->setText(QCoreApplication::translate("DialogProcessCmprs", "ID", nullptr));
        lblID->setText(QCoreApplication::translate("DialogProcessCmprs", "TextLabel", nullptr));
        lblTitleProbaID->setText(QCoreApplication::translate("DialogProcessCmprs", "ID \320\234\320\276\320\275\320\276\320\273\320\270\321\202\320\260", nullptr));
        lblProbaID->setText(QCoreApplication::translate("DialogProcessCmprs", "TextLabel", nullptr));
        lblTitleProbaName->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\233\320\260\320\261\320\276\321\200\320\260\321\202\320\276\321\200\320\275\321\213\320\271 \342\204\226 \320\274\320\276\320\275\320\276\320\273\320\270\321\202\320\260", nullptr));
        lblProbaName->setText(QCoreApplication::translate("DialogProcessCmprs", "TextLabel", nullptr));
        lblTitleProbaDeep->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\223\320\273\321\203\320\261\320\270\320\275\320\260 \320\276\321\202\320\261\320\276\321\200\320\260 (\320\274)", nullptr));
        lblProbaDeep->setText(QCoreApplication::translate("DialogProcessCmprs", "TextLabel", nullptr));
        lblTitleProbaNaturalPress->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\221\321\213\321\202. \320\264\320\260\320\262\320\273. (\320\272\320\237\320\260)", nullptr));
        lblProbaNaturalPress->setText(QCoreApplication::translate("DialogProcessCmprs", "TextLabel", nullptr));
        groupBox->setTitle(QCoreApplication::translate("DialogProcessCmprs", "\320\240\320\260\321\201\321\201\321\207\321\221\321\202\320\275\321\213\320\265 \320\267\320\275\320\260\321\207\320\265\320\275\320\270\321\217", nullptr));
        groupBox_4->setTitle(QCoreApplication::translate("DialogProcessCmprs", "\320\227\320\275\320\260\321\207\320\265\320\275\320\270\321\217 \320\264\320\273\321\217 P ref", nullptr));
        lblUnitsFi_10->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p><br/></p></body></html>", nullptr));
        lblTitleFi_14->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p>\320\277\321\200\320\270 P<span style=\" vertical-align:super;\">ref</span> (\320\272\320\237\320\260)</p></body></html>", nullptr));
        lblValPref->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p><span style=\" color:#0000ff;\">#####</span></p></body></html>", nullptr));
        lblUnitsFi_8->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\272\320\237\320\260", nullptr));
        lblTitleFi_18->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p>m</p></body></html>", nullptr));
        lblValM->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p><span style=\" color:#0000ff;\">#####</span></p></body></html>", nullptr));
        lblTitleE_3->setText(QCoreApplication::translate("DialogProcessCmprs", "E<sub>oed</sub><sup>ref</sup>", nullptr));
        lblValEoed_ref->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p><span style=\" color:#0000ff;\">#####</span></p></body></html>", nullptr));
        groupBox_3->setTitle(QCoreApplication::translate("DialogProcessCmprs", "\320\227\320\275\320\260\321\207\320\265\320\275\320\270\321\217 \320\264\320\273\321\217 \320\262\321\213\320\261\321\200\320\260\320\275\320\275\320\276\320\263\320\276 \320\270\320\275\321\202\320\265\321\200\320\262\320\260\320\273\320\260 P", nullptr));
        lblValBeta->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p><span style=\" color:#0000ff;\">#####</span></p></body></html>", nullptr));
        lblValPoristE0->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p><span style=\" color:#0000ff;\">#####</span></p></body></html>", nullptr));
        lblUnitsBeta->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p>\320\264.\320\265.</p></body></html>", nullptr));
        lblUnitsPoristE0->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p>\320\264.\320\265.</p></body></html>", nullptr));
        lblTitleM0->setText(QCoreApplication::translate("DialogProcessCmprs", "m<sub>0</sub>", nullptr));
        lblValM0->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p><span style=\" color:#0000ff;\">#####</span></p></body></html>", nullptr));
        lblUnitsEk->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\272\320\237\320\260", nullptr));
        lblTitlePoristE0->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p>\320\277\321\200\320\270 e<span style=\" vertical-align:sub;\">0</span></p></body></html>", nullptr));
        lblTitleBeta->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p>\320\277\321\200\320\270 \316\262</p></body></html>", nullptr));
        lblUnitsM0->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p>\320\272\320\237\320\260<span style=\" vertical-align:super;\">-1</span></p></body></html>", nullptr));
        lblTitleFi_6->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p>\320\270\320\275\321\202\320\265\321\200\320\262\320\260\320\273 (\320\272\320\237\320\260)</p></body></html>", nullptr));
        lblTitleFi_3->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\276\321\202", nullptr));
        lblValPi_1->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p><span style=\" color:#0000ff;\">#####</span></p></body></html>", nullptr));
        lblUnitsFi_3->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\264\320\276", nullptr));
        lblValPi->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p><span style=\" color:#0000ff;\">####</span></p></body></html>", nullptr));
        lblUnitsEoed->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\272\320\237\320\260", nullptr));
        lblTitleEk->setText(QCoreApplication::translate("DialogProcessCmprs", "E<sub>k</sub>", nullptr));
        lblValEk->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p><span style=\" color:#0000ff;\">#####</span></p></body></html>", nullptr));
        lblTitleEoed->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p>E<sub>oed</sub></p></body></html>", nullptr));
        lblValEoed->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p><span style=\" color:#0000ff;\">#####</span></p></body></html>", nullptr));
        groupBox_11->setTitle(QCoreApplication::translate("DialogProcessCmprs", "\320\236\320\261\321\211\320\270\320\265 \320\267\320\275\320\260\321\207\320\265\320\275\320\270\321\217", nullptr));
        lblTitleEoedK->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p>E<sub>oed</sub><sup>K</sup></p></body></html>", nullptr));
        lblValEoedK->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p><span style=\" color:#0000ff;\">#####</span></p></body></html>", nullptr));
        lblUnitsEoedK->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\272\320\237\320\260", nullptr));
        lblTitleSigmaZG->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p>\320\277\321\200\320\270 \317\203<span style=\" vertical-align:sub;\">zg</span></p></body></html>", nullptr));
        lblValSigmaZG->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p><span style=\" color:#0000ff;\">#####</span></p></body></html>", nullptr));
        lblUnitsSigmaZG->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p>\320\272\320\237\320\260</p></body></html>", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("DialogProcessCmprs", "\320\224\320\260\320\275\320\275\321\213\320\265 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202\320\276\320\262", nullptr));
        grpReport->setTitle(QCoreApplication::translate("DialogProcessCmprs", "\320\236\321\202\321\207\321\221\321\202 \320\276\320\261 \320\270\321\201\320\277\321\213\321\202\320\260\320\275\320\270\321\217\321\205", nullptr));
        btnReportView->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\237\321\200\320\276\321\201\320\274\320\276\321\202\321\200\320\265\321\202\321\214 \320\276\321\202\321\207\321\221\321\202", nullptr));
        btnReportDelete->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214 \320\276\321\202\321\207\321\221\321\202", nullptr));
        btnReportNew->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\240\320\265\320\264\320\260\320\272\321\202\320\270\321\200\320\276\320\262\320\260\321\202\321\214  \320\276\321\202\321\207\321\221\321\202", nullptr));
        lbNolReportMsg->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\236\321\202\321\207\321\221\321\202 \320\275\320\265 \321\201\321\204\320\276\321\200\320\274\320\270\321\200\320\276\320\262\320\260\320\275", nullptr));
        lblTitleReportFileName->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\244\320\260\320\271\320\273 \320\276\321\202\321\207\321\221\321\202\320\260:", nullptr));
        lblReportFileName->setText(QCoreApplication::translate("DialogProcessCmprs", "TextLabel", nullptr));
        btnReportCreate->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\241\321\204\320\276\321\200\320\274\320\270\321\200\320\276\320\262\320\260\321\202\321\214 \320\276\321\202\321\207\321\221\321\202", nullptr));
        grpSigmaEpsylon_2->setTitle(QCoreApplication::translate("DialogProcessCmprs", "\320\240\320\260\321\201\321\207\321\221\321\202 \320\277\320\260\321\200\320\260\320\274\320\265\321\202\321\200\320\276\320\262", nullptr));
        groupBox_7->setTitle(QString());
        lblCalcPref->setText(QCoreApplication::translate("DialogProcessCmprs", "Pref (\320\272\320\237\320\260):", nullptr));
        btnCalcPref->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\227\320\260\320\264\320\260\321\202\321\214 \320\275\320\260 \320\263\321\200\320\260\321\204\320\270\320\272\320\265", nullptr));
        chkShowEpsylonApproxPref->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\237\320\276\320\272\320\260\320\267\320\260\321\202\321\214 \321\200\320\260\321\201\321\207. \320\272\321\200\320\270\320\262\321\203\321\216 \316\265 \320\277\320\276 Pref", nullptr));
        groupBox_5->setTitle(QString());
        lblBeta->setText(QCoreApplication::translate("DialogProcessCmprs", "\316\262", nullptr));
        groupBox_6->setTitle(QString());
        lblE50_3->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\262\321\213\320\264\320\265\320\273\320\270\321\202\320\265 \320\270\320\275\321\202\320\265\321\200\320\262\320\260\320\273 \320\264\320\273\321\217 \321\200\320\260\321\201\321\207\321\221\321\202\320\260 Eoed \n"
"\320\262 \321\202\320\260\320\261\320\273\320\270\321\206\320\265 \320\270\320\273\320\270 \320\262\320\262\320\265\320\264\320\270\321\202\320\265 \320\262\321\200\321\203\321\207\320\275\321\203\321\216 ", nullptr));
        label_3->setText(QCoreApplication::translate("DialogProcessCmprs", "...", nullptr));
        label_2->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\272\320\237\320\260", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QCoreApplication::translate("DialogProcessCmprs", "Eoed, e, m0, Eoed ref, m", nullptr));
        grpCalcParamsE->setTitle(QCoreApplication::translate("DialogProcessCmprs", "\320\237\320\260\321\200\320\260\320\274\320\265\321\202\321\200\321\213 \321\200\320\260\321\201\321\207\321\221\321\202\320\260 E", nullptr));
        rbtCalcParamsE_Auto->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\233\320\270\320\275. \321\203\321\207\320\260\321\201\321\202\320\276\320\272 (\320\260\320\262\321\202\320\276)", nullptr));
        rbtCalcParamsE_Manual->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\222\321\200\321\203\321\207\320\275\321\203\321\216", nullptr));
        label_7->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\235\320\260\321\207\320\260\320\273\321\214\320\275\320\260\321\217 \321\202\320\276\321\207\320\272\320\260", nullptr));
        label_8->setText(QCoreApplication::translate("DialogProcessCmprs", "\316\2651 (\320\264.\320\265.)", nullptr));
        lblCalcParamsE_Point1_x->setText(QCoreApplication::translate("DialogProcessCmprs", "?????", nullptr));
        label_13->setText(QCoreApplication::translate("DialogProcessCmprs", "\317\203 (\320\272\320\237\320\260)", nullptr));
        lblCalcParamsE_Point1_y->setText(QCoreApplication::translate("DialogProcessCmprs", "?????", nullptr));
        btnCalcParamsE_Point1->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\227\320\260\320\264\320\260\321\202\321\214", nullptr));
        label_15->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\232\320\276\320\275\320\265\321\207\320\275\320\260\321\217 \321\202\320\276\321\207\320\272\320\260", nullptr));
        label_16->setText(QCoreApplication::translate("DialogProcessCmprs", "\316\2651 (\320\264.\320\265.)", nullptr));
        lblCalcParamsE_Point2_x->setText(QCoreApplication::translate("DialogProcessCmprs", "?????", nullptr));
        label_17->setText(QCoreApplication::translate("DialogProcessCmprs", "\317\203 (\320\272\320\237\320\260)", nullptr));
        lblCalcParamsE_Point2_y->setText(QCoreApplication::translate("DialogProcessCmprs", "?????", nullptr));
        btnCalcParamsE_Point2->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\227\320\260\320\264\320\260\321\202\321\214", nullptr));
        label_9->setText(QCoreApplication::translate("DialogProcessCmprs", "\316\265v (\320\264.\320\265.)", nullptr));
        lblCalcParamsE_Point1_ev->setText(QCoreApplication::translate("DialogProcessCmprs", "?????", nullptr));
        label_18->setText(QCoreApplication::translate("DialogProcessCmprs", "\316\265v (\320\264.\320\265.)", nullptr));
        lblCalcParamsE_Point2_ev->setText(QCoreApplication::translate("DialogProcessCmprs", "?????", nullptr));
        rbtCalcParamsE_GOST->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\223\320\236\320\241\320\242 12248.3", nullptr));
        groupBox_10->setTitle(QCoreApplication::translate("DialogProcessCmprs", "\320\240\320\260\321\201\321\207\321\221\321\202\320\275\321\213\320\265 \320\277\320\260\321\200\320\260\320\274\320\265\321\202\321\200\321\213", nullptr));
        label_6->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p><span style=\" font-size:12pt;\">\317\203</span>zg<span style=\" font-size:12pt;\"> = </span></p></body></html>", nullptr));
        lblEoedKCalcVal_SigmaZG->setText(QCoreApplication::translate("DialogProcessCmprs", "#####.##", nullptr));
        label_11->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p><span style=\" font-size:12pt;\">\316\265</span>A <span style=\" font-size:12pt;\">= </span></p></body></html>", nullptr));
        lblEoedKCalcVal_EpsylonA->setText(QCoreApplication::translate("DialogProcessCmprs", "#####.##", nullptr));
        label_12->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p><span style=\" font-size:12pt;\">\316\265</span>zg<span style=\" font-size:12pt;\"> = </span></p></body></html>", nullptr));
        lblEoedKCalcVal_EpsylonZG->setText(QCoreApplication::translate("DialogProcessCmprs", "#####.##", nullptr));
        label_14->setText(QCoreApplication::translate("DialogProcessCmprs", "<html><head/><body><p><span style=\" font-size:12pt;\">E</span>oed<span style=\" font-size:12pt;\"><sup>K</sup> = </span></p></body></html>", nullptr));
        lblEoedKCalcVal_EoedK->setText(QCoreApplication::translate("DialogProcessCmprs", "#####.##", nullptr));
        btnCalcParamEoedK->setText(QCoreApplication::translate("DialogProcessCmprs", "...", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QCoreApplication::translate("DialogProcessCmprs", "Eoed K", nullptr));
        groupBox_8->setTitle(QCoreApplication::translate("DialogProcessCmprs", "\320\240\320\265\320\267\321\203\320\273\321\214\321\202\320\260\321\202\321\213 \320\264\320\273\321\217 \320\262\321\213\320\261\321\200\320\260\320\275\320\275\320\276\320\263\320\276 \320\270\320\275\321\202\320\265\321\200\320\262\320\260\320\273\320\260", nullptr));
        lblTitleCalcEoed->setText(QCoreApplication::translate("DialogProcessCmprs", "Eoed (\320\272\320\237\320\260): ", nullptr));
        lblTitleCalcM0->setText(QCoreApplication::translate("DialogProcessCmprs", "m0 (\320\272\320\237\320\260-1): ", nullptr));
        lblCalcEoed->setText(QCoreApplication::translate("DialogProcessCmprs", "#####", nullptr));
        lblTitleCalcInterval->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\230\320\275\321\202\320\265\321\200\320\262\320\260\320\273 P (\320\272\320\237\320\260): ", nullptr));
        lblTitleCalcEk->setText(QCoreApplication::translate("DialogProcessCmprs", "Ek (\320\272\320\237\320\260): ", nullptr));
        lblCalcEk->setText(QCoreApplication::translate("DialogProcessCmprs", "#####", nullptr));
        lblCalcM0->setText(QCoreApplication::translate("DialogProcessCmprs", "#####", nullptr));
        lblCalcInterval->setText(QCoreApplication::translate("DialogProcessCmprs", "#####", nullptr));
        groupBox_9->setTitle(QCoreApplication::translate("DialogProcessCmprs", "\320\240\320\265\320\267\321\203\320\273\321\214\321\202\320\260\321\202\321\213 \320\264\320\273\321\217 Pref", nullptr));
        lblTitleCalcEoed_ref->setText(QCoreApplication::translate("DialogProcessCmprs", "Eoed ref (\320\272\320\237\320\260): ", nullptr));
        lblCalcEoed_ref->setText(QCoreApplication::translate("DialogProcessCmprs", "#####", nullptr));
        lblTitleCalcPref_2->setText(QCoreApplication::translate("DialogProcessCmprs", "Pref (\320\272\320\237\320\260): ", nullptr));
        lblCalcPref_2->setText(QCoreApplication::translate("DialogProcessCmprs", "#####", nullptr));
        lblTitleCalcM->setText(QCoreApplication::translate("DialogProcessCmprs", "m:", nullptr));
        lblCalcM->setText(QCoreApplication::translate("DialogProcessCmprs", "#####", nullptr));
        groupBox_12->setTitle(QCoreApplication::translate("DialogProcessCmprs", "\320\240\320\265\320\267\321\203\320\273\321\214\321\202\320\260\321\202\321\213 \320\264\320\273\321\217 EoedK", nullptr));
        lblTitleCalcSigmaZG->setText(QCoreApplication::translate("DialogProcessCmprs", "\317\203zg (\320\272\320\237\320\260): ", nullptr));
        lblCalcEoedK->setText(QCoreApplication::translate("DialogProcessCmprs", "#####", nullptr));
        lblCalcSigmaZG->setText(QCoreApplication::translate("DialogProcessCmprs", "#####", nullptr));
        lblTitleCalcEoedK->setText(QCoreApplication::translate("DialogProcessCmprs", "EoedK (\320\272\320\237\320\260): ", nullptr));
#if QT_CONFIG(tooltip)
        btnCalcAllOk->setToolTip(QCoreApplication::translate("DialogProcessCmprs", "\320\240\320\260\321\201\321\207\321\221\321\202 \317\206,c", nullptr));
#endif // QT_CONFIG(tooltip)
        btnCalcAllOk->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\240\320\260\321\201\321\207\321\221\321\202 \317\206,c", nullptr));
#if QT_CONFIG(tooltip)
        btnCalcAllCancel->setToolTip(QCoreApplication::translate("DialogProcessCmprs", "\320\240\320\260\321\201\321\207\321\221\321\202 \317\206,c", nullptr));
#endif // QT_CONFIG(tooltip)
        btnCalcAllCancel->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\240\320\260\321\201\321\207\321\221\321\202 \317\206,c", nullptr));
#if QT_CONFIG(tooltip)
        btnCalcAllClose->setToolTip(QCoreApplication::translate("DialogProcessCmprs", "\320\240\320\260\321\201\321\207\321\221\321\202 \317\206,c", nullptr));
#endif // QT_CONFIG(tooltip)
        btnCalcAllClose->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\240\320\260\321\201\321\207\321\221\321\202 \317\206,c", nullptr));
        label_5->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\223\321\200\320\260\321\204\320\270\320\272 \320\270\321\201\321\205\320\276\320\264\320\275\321\213\321\205 \320\264\320\260\320\275\320\275\321\213\321\205 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202\320\260", nullptr));
        label_19->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\223\321\200\320\260\321\204\320\270\320\272 \321\200\320\260\321\201\321\207\321\221\321\202\320\260 EoedK", nullptr));
        grpSigmaEpsylon_3->setTitle(QCoreApplication::translate("DialogProcessCmprs", "\320\240\320\260\321\201\321\207\321\221\321\202 \320\277\320\260\321\200\320\260\320\274\320\265\321\202\321\200\320\276\320\262", nullptr));
#if QT_CONFIG(tooltip)
        btnDiagramm3->setToolTip(QCoreApplication::translate("DialogProcessCmprs", "\320\240\320\260\321\201\321\207\321\221\321\202 E", nullptr));
#endif // QT_CONFIG(tooltip)
        btnDiagramm3->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\240\320\260\321\201\321\207\321\221\321\202 E", nullptr));
#if QT_CONFIG(tooltip)
        btnDiagramm1->setToolTip(QCoreApplication::translate("DialogProcessCmprs", "\320\224\320\270\320\260\320\263\321\200\320\260\320\274\320\274\320\260 \320\235\320\260\320\277\321\200\321\217\320\266\320\265\320\275\320\270\320\265 - \320\236\321\202\320\275. \320\264\320\265\321\204\320\276\321\200\320\274\320\260\321\206\320\270\321\217", nullptr));
#endif // QT_CONFIG(tooltip)
        btnDiagramm1->setText(QCoreApplication::translate("DialogProcessCmprs", "\320\224\320\270\320\260\320\263\321\200\320\260\320\274\320\274\320\260 \320\235\320\260\320\277\321\200\321\217\320\266\320\265\320\275\320\270\320\265 - \320\236\321\202\320\275. \320\264\320\265\321\204\320\276\321\200\320\274\320\260\321\206\320\270\321\217", nullptr));
        label_10->setText(QString());
        grpSigmaEpsylon_4->setTitle(QCoreApplication::translate("DialogProcessCmprs", "\320\223\321\200\320\260\321\204\320\270\320\272\320\270 \320\264\320\273\321\217 \320\262\321\201\321\202\320\260\320\262\320\272\320\270 \320\262 \320\276\321\202\321\207\321\221\321\202", nullptr));
        pushButton->setText(QCoreApplication::translate("DialogProcessCmprs", "PushButton", nullptr));
        label_4->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class DialogProcessCmprs: public Ui_DialogProcessCmprs {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DLG_PROCESSCMPRS_H
