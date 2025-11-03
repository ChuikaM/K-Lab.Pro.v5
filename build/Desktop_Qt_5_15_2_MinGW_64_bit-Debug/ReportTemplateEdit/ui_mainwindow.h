/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actOpen;
    QAction *actExit;
    QAction *actSave;
    QAction *actFinish;
    QWidget *centralWidget;
    QGridLayout *gridLayout;
    QGroupBox *groupBox;
    QGridLayout *gridLayout_2;
    QHBoxLayout *horizontalLayout;
    QCheckBox *chkShowTags;
    QCheckBox *chkAutoInsertTag;
    QTabWidget *tabWidget;
    QWidget *tab_6;
    QGridLayout *gridLayout_5;
    QListWidget *lstTags_Common;
    QTableWidget *tabTags_Common;
    QWidget *tab_2;
    QGridLayout *gridLayout_4;
    QListWidget *lstTags_Prs3;
    QTableWidget *tabTags_Prs3;
    QWidget *tab_3;
    QGridLayout *gridLayout_6;
    QListWidget *lstTags_Cmprs;
    QTableWidget *tabTags_Cmprs;
    QWidget *tab_4;
    QGridLayout *gridLayout_7;
    QListWidget *lstTags_Shear;
    QTableWidget *tabTags_Shear;
    QWidget *tab_7;
    QGridLayout *gridLayout_9;
    QListWidget *lstTags_FrozenCmprs;
    QTableWidget *tabTags_FrozenCmprs;
    QWidget *tab_5;
    QGridLayout *gridLayout_8;
    QListWidget *lstTags_Graph;
    QTableWidget *tabTags_Graph;
    QWidget *tab;
    QGridLayout *gridLayout_3;
    QListWidget *lstTags;
    QTableWidget *tabTags;
    QMenuBar *menuBar;
    QMenu *menu;
    QToolBar *mainToolBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(505, 423);
        actOpen = new QAction(MainWindow);
        actOpen->setObjectName(QString::fromUtf8("actOpen"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/PICS/FILE_Open_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        actOpen->setIcon(icon);
        actExit = new QAction(MainWindow);
        actExit->setObjectName(QString::fromUtf8("actExit"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/PICS/exit.png"), QSize(), QIcon::Normal, QIcon::Off);
        actExit->setIcon(icon1);
        actSave = new QAction(MainWindow);
        actSave->setObjectName(QString::fromUtf8("actSave"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/PICS/FILE_Save_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        actSave->setIcon(icon2);
        actFinish = new QAction(MainWindow);
        actFinish->setObjectName(QString::fromUtf8("actFinish"));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/PICS/Ok_2.png"), QSize(), QIcon::Normal, QIcon::Off);
        actFinish->setIcon(icon3);
        centralWidget = new QWidget(MainWindow);
        centralWidget->setObjectName(QString::fromUtf8("centralWidget"));
        gridLayout = new QGridLayout(centralWidget);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        groupBox = new QGroupBox(centralWidget);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        gridLayout_2 = new QGridLayout(groupBox);
        gridLayout_2->setSpacing(6);
        gridLayout_2->setContentsMargins(11, 11, 11, 11);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        chkShowTags = new QCheckBox(groupBox);
        chkShowTags->setObjectName(QString::fromUtf8("chkShowTags"));

        horizontalLayout->addWidget(chkShowTags);

        chkAutoInsertTag = new QCheckBox(groupBox);
        chkAutoInsertTag->setObjectName(QString::fromUtf8("chkAutoInsertTag"));

        horizontalLayout->addWidget(chkAutoInsertTag);


        gridLayout_2->addLayout(horizontalLayout, 3, 0, 1, 1);

        tabWidget = new QTabWidget(groupBox);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tabWidget->setStyleSheet(QString::fromUtf8("/*\n"
"  QTabBar QToolButton::right-arrow { /* the arrow mark in the tool buttons */\n"
"/*     \n"
"	image: url(:/PICS/Right_m.png);\n"
"  }\n"
"\n"
"  QTabBar QToolButton::left-arrow {\n"
"     \n"
"	image: url(:/PICS/Left_m.png);\n"
"  }\n"
"*/"));
        tab_6 = new QWidget();
        tab_6->setObjectName(QString::fromUtf8("tab_6"));
        gridLayout_5 = new QGridLayout(tab_6);
        gridLayout_5->setSpacing(6);
        gridLayout_5->setContentsMargins(11, 11, 11, 11);
        gridLayout_5->setObjectName(QString::fromUtf8("gridLayout_5"));
        lstTags_Common = new QListWidget(tab_6);
        lstTags_Common->setObjectName(QString::fromUtf8("lstTags_Common"));

        gridLayout_5->addWidget(lstTags_Common, 0, 0, 1, 1);

        tabTags_Common = new QTableWidget(tab_6);
        tabTags_Common->setObjectName(QString::fromUtf8("tabTags_Common"));

        gridLayout_5->addWidget(tabTags_Common, 1, 0, 1, 1);

        tabWidget->addTab(tab_6, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName(QString::fromUtf8("tab_2"));
        gridLayout_4 = new QGridLayout(tab_2);
        gridLayout_4->setSpacing(6);
        gridLayout_4->setContentsMargins(11, 11, 11, 11);
        gridLayout_4->setObjectName(QString::fromUtf8("gridLayout_4"));
        lstTags_Prs3 = new QListWidget(tab_2);
        lstTags_Prs3->setObjectName(QString::fromUtf8("lstTags_Prs3"));

        gridLayout_4->addWidget(lstTags_Prs3, 0, 0, 1, 1);

        tabTags_Prs3 = new QTableWidget(tab_2);
        tabTags_Prs3->setObjectName(QString::fromUtf8("tabTags_Prs3"));

        gridLayout_4->addWidget(tabTags_Prs3, 1, 0, 1, 1);

        tabWidget->addTab(tab_2, QString());
        tab_3 = new QWidget();
        tab_3->setObjectName(QString::fromUtf8("tab_3"));
        gridLayout_6 = new QGridLayout(tab_3);
        gridLayout_6->setSpacing(6);
        gridLayout_6->setContentsMargins(11, 11, 11, 11);
        gridLayout_6->setObjectName(QString::fromUtf8("gridLayout_6"));
        lstTags_Cmprs = new QListWidget(tab_3);
        lstTags_Cmprs->setObjectName(QString::fromUtf8("lstTags_Cmprs"));

        gridLayout_6->addWidget(lstTags_Cmprs, 0, 0, 1, 1);

        tabTags_Cmprs = new QTableWidget(tab_3);
        tabTags_Cmprs->setObjectName(QString::fromUtf8("tabTags_Cmprs"));

        gridLayout_6->addWidget(tabTags_Cmprs, 1, 0, 1, 1);

        tabWidget->addTab(tab_3, QString());
        tab_4 = new QWidget();
        tab_4->setObjectName(QString::fromUtf8("tab_4"));
        gridLayout_7 = new QGridLayout(tab_4);
        gridLayout_7->setSpacing(6);
        gridLayout_7->setContentsMargins(11, 11, 11, 11);
        gridLayout_7->setObjectName(QString::fromUtf8("gridLayout_7"));
        lstTags_Shear = new QListWidget(tab_4);
        lstTags_Shear->setObjectName(QString::fromUtf8("lstTags_Shear"));

        gridLayout_7->addWidget(lstTags_Shear, 0, 0, 1, 1);

        tabTags_Shear = new QTableWidget(tab_4);
        tabTags_Shear->setObjectName(QString::fromUtf8("tabTags_Shear"));

        gridLayout_7->addWidget(tabTags_Shear, 1, 0, 1, 1);

        tabWidget->addTab(tab_4, QString());
        tab_7 = new QWidget();
        tab_7->setObjectName(QString::fromUtf8("tab_7"));
        gridLayout_9 = new QGridLayout(tab_7);
        gridLayout_9->setSpacing(6);
        gridLayout_9->setContentsMargins(11, 11, 11, 11);
        gridLayout_9->setObjectName(QString::fromUtf8("gridLayout_9"));
        lstTags_FrozenCmprs = new QListWidget(tab_7);
        lstTags_FrozenCmprs->setObjectName(QString::fromUtf8("lstTags_FrozenCmprs"));

        gridLayout_9->addWidget(lstTags_FrozenCmprs, 0, 0, 1, 1);

        tabTags_FrozenCmprs = new QTableWidget(tab_7);
        tabTags_FrozenCmprs->setObjectName(QString::fromUtf8("tabTags_FrozenCmprs"));

        gridLayout_9->addWidget(tabTags_FrozenCmprs, 1, 0, 1, 1);

        tabWidget->addTab(tab_7, QString());
        tab_5 = new QWidget();
        tab_5->setObjectName(QString::fromUtf8("tab_5"));
        gridLayout_8 = new QGridLayout(tab_5);
        gridLayout_8->setSpacing(6);
        gridLayout_8->setContentsMargins(11, 11, 11, 11);
        gridLayout_8->setObjectName(QString::fromUtf8("gridLayout_8"));
        lstTags_Graph = new QListWidget(tab_5);
        lstTags_Graph->setObjectName(QString::fromUtf8("lstTags_Graph"));

        gridLayout_8->addWidget(lstTags_Graph, 0, 0, 1, 1);

        tabTags_Graph = new QTableWidget(tab_5);
        tabTags_Graph->setObjectName(QString::fromUtf8("tabTags_Graph"));

        gridLayout_8->addWidget(tabTags_Graph, 1, 0, 1, 1);

        tabWidget->addTab(tab_5, QString());
        tab = new QWidget();
        tab->setObjectName(QString::fromUtf8("tab"));
        gridLayout_3 = new QGridLayout(tab);
        gridLayout_3->setSpacing(6);
        gridLayout_3->setContentsMargins(11, 11, 11, 11);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        lstTags = new QListWidget(tab);
        lstTags->setObjectName(QString::fromUtf8("lstTags"));

        gridLayout_3->addWidget(lstTags, 0, 0, 1, 1);

        tabTags = new QTableWidget(tab);
        tabTags->setObjectName(QString::fromUtf8("tabTags"));

        gridLayout_3->addWidget(tabTags, 1, 0, 1, 1);

        tabWidget->addTab(tab, QString());

        gridLayout_2->addWidget(tabWidget, 6, 0, 1, 1);


        gridLayout->addWidget(groupBox, 0, 0, 1, 1);

        MainWindow->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(MainWindow);
        menuBar->setObjectName(QString::fromUtf8("menuBar"));
        menuBar->setGeometry(QRect(0, 0, 505, 18));
        menu = new QMenu(menuBar);
        menu->setObjectName(QString::fromUtf8("menu"));
        MainWindow->setMenuBar(menuBar);
        mainToolBar = new QToolBar(MainWindow);
        mainToolBar->setObjectName(QString::fromUtf8("mainToolBar"));
        MainWindow->addToolBar(Qt::TopToolBarArea, mainToolBar);
        statusBar = new QStatusBar(MainWindow);
        statusBar->setObjectName(QString::fromUtf8("statusBar"));
        MainWindow->setStatusBar(statusBar);

        menuBar->addAction(menu->menuAction());
        menu->addAction(actOpen);
        menu->addAction(actExit);
        mainToolBar->addAction(actOpen);
        mainToolBar->addAction(actExit);

        retranslateUi(MainWindow);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        actOpen->setText(QCoreApplication::translate("MainWindow", "\320\236\321\202\320\272\321\200\321\213\321\202\321\214 \321\204\320\260\320\271\320\273 \321\201 \320\264\320\260\320\275\320\275\321\213\320\274\320\270", nullptr));
        actExit->setText(QCoreApplication::translate("MainWindow", "\320\222\321\213\321\205\320\276\320\264", nullptr));
        actSave->setText(QCoreApplication::translate("MainWindow", "\320\241\320\276\321\205\321\200\320\260\320\275\320\270\321\202\321\214 \321\200\320\265\320\267\321\203\320\273\321\214\321\202\320\260\321\202\321\213", nullptr));
        actFinish->setText(QCoreApplication::translate("MainWindow", "\320\227\320\260\320\262\320\265\321\200\321\210\320\270\321\202\321\214 \320\262\320\262\320\276\320\264 \321\202\320\265\320\263\320\276\320\262", nullptr));
#if QT_CONFIG(tooltip)
        actFinish->setToolTip(QCoreApplication::translate("MainWindow", "\320\227\320\260\320\262\320\265\321\200\321\210\320\270\321\202\321\214 \320\262\320\262\320\276\320\264 \321\202\320\265\320\263\320\276\320\262", nullptr));
#endif // QT_CONFIG(tooltip)
        groupBox->setTitle(QCoreApplication::translate("MainWindow", "\320\241\320\277\320\270\321\201\320\276\320\272 \320\262\320\276\320\267\320\274\320\276\320\266\320\275\321\213\321\205 \320\277\320\260\321\200\320\260\320\274\320\265\321\202\321\200\320\276\320\262", nullptr));
        chkShowTags->setText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\272\320\260\320\267\320\260\321\202\321\214 \321\202\321\215\320\263\320\270", nullptr));
        chkAutoInsertTag->setText(QCoreApplication::translate("MainWindow", "\320\237\321\200\320\270 \320\262\321\213\320\261\320\276\321\200\320\265 \320\277\320\260\321\200\320\260\320\274\320\265\321\202\321\200\320\260 \320\260\320\262\321\202\320\276\320\274\320\260\321\202\320\270\321\207\320\265\321\201\320\272\320\270 \320\262\321\201\321\202\320\260\320\262\320\273\321\217\321\202\321\214 \321\202\321\215\320\263 \320\262 \321\210\320\260\320\261\320\273\320\276\320\275", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_6), QCoreApplication::translate("MainWindow", "\320\236\320\261\321\211\320\270\320\265 \320\277\320\260\321\200\320\260\320\274\320\265\321\202\321\200\321\213", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QCoreApplication::translate("MainWindow", "\320\242\321\200\321\221\321\205\320\276\321\201\320\275\320\276\320\265 \321\201\320\266\320\260\321\202\320\270\320\265", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_3), QCoreApplication::translate("MainWindow", "\320\232\320\276\320\274\320\277\321\200. \321\201\320\266\320\260\321\202\320\270\320\265", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_4), QCoreApplication::translate("MainWindow", "\320\236\320\264\320\275\320\276\320\277\320\273. \321\201\321\200\320\265\320\267", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_7), QCoreApplication::translate("MainWindow", "\320\232\320\276\320\274\320\277\321\200. \321\201\320\266. \320\274\320\265\321\200\320\267\320\273.", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_5), QCoreApplication::translate("MainWindow", "\320\223\321\200\320\260\321\204\320\270\320\272\320\270", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QCoreApplication::translate("MainWindow", "\320\222\321\201\320\265 \320\277\320\260\321\200\320\260\320\274\320\265\321\202\321\200\321\213", nullptr));
        menu->setTitle(QCoreApplication::translate("MainWindow", "\320\244\320\260\320\271\320\273", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
