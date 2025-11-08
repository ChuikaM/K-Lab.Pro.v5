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
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionConnect;
    QAction *actionDisconnect;
    QAction *actionAbout;
    QAction *actionDB_Open;
    QAction *actionDB_Close;
    QAction *actionDB_Open_Dialog;
    QAction *actionExit;
    QAction *actionDB_Dialog_Objects;
    QAction *actionImport;
    QAction *actionAbout_2;
    QAction *actionEnable_Processing;
    QAction *actionDisable_Processing;
    QAction *actionDB_Create;
    QAction *actionSettings;
    QAction *actionDBStructureUpdate;
    QAction *actionDBBackupMake;
    QAction *actionDBCompareWithOther;
    QAction *actionDBRestoreFromBackup;
    QAction *actionReportTemplateEdit;
    QWidget *centralWidget;
    QGridLayout *gridLayout;
    QSplitter *splitter;
    QFrame *horizontalFrame;
    QHBoxLayout *horizontalLayout_8;
    QVBoxLayout *verticalLayout;
    QLabel *lblTest1;
    QMenuBar *menuBar;
    QMenu *menuDataBase;
    QMenu *menuHelp;
    QMenu *menu;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(1242, 1010);
        MainWindow->setStyleSheet(QString::fromUtf8(""));
        actionConnect = new QAction(MainWindow);
        actionConnect->setObjectName(QString::fromUtf8("actionConnect"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/PICS/progressgeo.png"), QSize(), QIcon::Normal, QIcon::Off);
        actionConnect->setIcon(icon);
        actionDisconnect = new QAction(MainWindow);
        actionDisconnect->setObjectName(QString::fromUtf8("actionDisconnect"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/PICS/Cancel_2.png"), QSize(), QIcon::Normal, QIcon::Off);
        actionDisconnect->setIcon(icon1);
        actionAbout = new QAction(MainWindow);
        actionAbout->setObjectName(QString::fromUtf8("actionAbout"));
        actionDB_Open = new QAction(MainWindow);
        actionDB_Open->setObjectName(QString::fromUtf8("actionDB_Open"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/PICS/db_open_2.png"), QSize(), QIcon::Normal, QIcon::Off);
        actionDB_Open->setIcon(icon2);
        actionDB_Close = new QAction(MainWindow);
        actionDB_Close->setObjectName(QString::fromUtf8("actionDB_Close"));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/PICS/db_close_2a.png"), QSize(), QIcon::Normal, QIcon::Off);
        actionDB_Close->setIcon(icon3);
        actionDB_Open_Dialog = new QAction(MainWindow);
        actionDB_Open_Dialog->setObjectName(QString::fromUtf8("actionDB_Open_Dialog"));
        actionExit = new QAction(MainWindow);
        actionExit->setObjectName(QString::fromUtf8("actionExit"));
        actionDB_Dialog_Objects = new QAction(MainWindow);
        actionDB_Dialog_Objects->setObjectName(QString::fromUtf8("actionDB_Dialog_Objects"));
        actionImport = new QAction(MainWindow);
        actionImport->setObjectName(QString::fromUtf8("actionImport"));
        actionAbout_2 = new QAction(MainWindow);
        actionAbout_2->setObjectName(QString::fromUtf8("actionAbout_2"));
        actionEnable_Processing = new QAction(MainWindow);
        actionEnable_Processing->setObjectName(QString::fromUtf8("actionEnable_Processing"));
        actionDisable_Processing = new QAction(MainWindow);
        actionDisable_Processing->setObjectName(QString::fromUtf8("actionDisable_Processing"));
        actionDB_Create = new QAction(MainWindow);
        actionDB_Create->setObjectName(QString::fromUtf8("actionDB_Create"));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/PICS/db_new_2b.png"), QSize(), QIcon::Normal, QIcon::Off);
        actionDB_Create->setIcon(icon4);
        actionSettings = new QAction(MainWindow);
        actionSettings->setObjectName(QString::fromUtf8("actionSettings"));
        actionDBStructureUpdate = new QAction(MainWindow);
        actionDBStructureUpdate->setObjectName(QString::fromUtf8("actionDBStructureUpdate"));
        actionDBBackupMake = new QAction(MainWindow);
        actionDBBackupMake->setObjectName(QString::fromUtf8("actionDBBackupMake"));
        actionDBCompareWithOther = new QAction(MainWindow);
        actionDBCompareWithOther->setObjectName(QString::fromUtf8("actionDBCompareWithOther"));
        actionDBRestoreFromBackup = new QAction(MainWindow);
        actionDBRestoreFromBackup->setObjectName(QString::fromUtf8("actionDBRestoreFromBackup"));
        actionReportTemplateEdit = new QAction(MainWindow);
        actionReportTemplateEdit->setObjectName(QString::fromUtf8("actionReportTemplateEdit"));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/PICS/Edit_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        actionReportTemplateEdit->setIcon(icon5);
        centralWidget = new QWidget(MainWindow);
        centralWidget->setObjectName(QString::fromUtf8("centralWidget"));
        gridLayout = new QGridLayout(centralWidget);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        splitter = new QSplitter(centralWidget);
        splitter->setObjectName(QString::fromUtf8("splitter"));
        splitter->setOrientation(Qt::Horizontal);
        splitter->setHandleWidth(15);
        horizontalFrame = new QFrame(splitter);
        horizontalFrame->setObjectName(QString::fromUtf8("horizontalFrame"));
        horizontalLayout_8 = new QHBoxLayout(horizontalFrame);
        horizontalLayout_8->setSpacing(6);
        horizontalLayout_8->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_8->setObjectName(QString::fromUtf8("horizontalLayout_8"));
        verticalLayout = new QVBoxLayout();
        verticalLayout->setSpacing(6);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));

        horizontalLayout_8->addLayout(verticalLayout);

        splitter->addWidget(horizontalFrame);

        gridLayout->addWidget(splitter, 0, 0, 1, 1);

        lblTest1 = new QLabel(centralWidget);
        lblTest1->setObjectName(QString::fromUtf8("lblTest1"));

        gridLayout->addWidget(lblTest1, 1, 0, 1, 1);

        gridLayout->setRowStretch(0, 1);
        MainWindow->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(MainWindow);
        menuBar->setObjectName(QString::fromUtf8("menuBar"));
        menuBar->setGeometry(QRect(0, 0, 1242, 25));
        menuDataBase = new QMenu(menuBar);
        menuDataBase->setObjectName(QString::fromUtf8("menuDataBase"));
        menuHelp = new QMenu(menuBar);
        menuHelp->setObjectName(QString::fromUtf8("menuHelp"));
        menu = new QMenu(menuBar);
        menu->setObjectName(QString::fromUtf8("menu"));
        MainWindow->setMenuBar(menuBar);
        statusBar = new QStatusBar(MainWindow);
        statusBar->setObjectName(QString::fromUtf8("statusBar"));
        MainWindow->setStatusBar(statusBar);

        menuBar->addAction(menuDataBase->menuAction());
        menuBar->addAction(menu->menuAction());
        menuBar->addAction(menuHelp->menuAction());
        menuDataBase->addAction(actionDB_Open);
        menuDataBase->addAction(actionDB_Close);
        menuDataBase->addAction(actionDB_Create);
        menuDataBase->addAction(actionExit);
        menuHelp->addAction(actionAbout_2);
        menu->addAction(actionSettings);
        menu->addAction(actionDBStructureUpdate);
        menu->addAction(actionDBBackupMake);
        menu->addAction(actionDBCompareWithOther);
        menu->addAction(actionDBRestoreFromBackup);
        menu->addAction(actionReportTemplateEdit);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        actionConnect->setText(QCoreApplication::translate("MainWindow", "Connect", nullptr));
        actionDisconnect->setText(QCoreApplication::translate("MainWindow", "Disconnect", nullptr));
        actionAbout->setText(QCoreApplication::translate("MainWindow", "About", nullptr));
        actionDB_Open->setText(QCoreApplication::translate("MainWindow", "\320\236\321\202\320\272\321\200\321\213\321\202\321\214 \320\221\320\260\320\267\321\203 \320\224\320\260\320\275\320\275\321\213\321\205", nullptr));
        actionDB_Close->setText(QCoreApplication::translate("MainWindow", "\320\227\320\260\320\272\321\200\321\213\321\202\321\214 \320\221\320\260\320\267\321\203 \320\224\320\260\320\275\320\275\321\213\321\205", nullptr));
        actionDB_Open_Dialog->setText(QCoreApplication::translate("MainWindow", "DB Open with Plugin-Dialog", nullptr));
        actionExit->setText(QCoreApplication::translate("MainWindow", "\320\222\321\213\321\205\320\276\320\264", nullptr));
        actionDB_Dialog_Objects->setText(QCoreApplication::translate("MainWindow", "DB Dialog Objects", nullptr));
        actionImport->setText(QCoreApplication::translate("MainWindow", "Import", nullptr));
        actionAbout_2->setText(QCoreApplication::translate("MainWindow", "\320\236 \320\277\321\200\320\276\320\263\321\200\320\260\320\274\320\274\320\265", nullptr));
        actionEnable_Processing->setText(QCoreApplication::translate("MainWindow", "Enable Processing", nullptr));
        actionDisable_Processing->setText(QCoreApplication::translate("MainWindow", "Disable Processing", nullptr));
        actionDB_Create->setText(QCoreApplication::translate("MainWindow", "\320\241\320\276\320\267\320\264\320\260\321\202\321\214 \320\221\320\260\320\267\321\203 \320\224\320\260\320\275\320\275\321\213\321\205", nullptr));
        actionSettings->setText(QCoreApplication::translate("MainWindow", "\320\235\320\260\321\201\321\202\321\200\320\276\320\271\320\272\320\270", nullptr));
        actionDBStructureUpdate->setText(QCoreApplication::translate("MainWindow", "\320\236\320\261\320\275\320\276\320\262\320\273\320\265\320\275\320\270\320\265 \321\201\321\202\321\200\321\203\320\272\321\202\321\203\321\200\321\213 \320\221\320\260\320\267\321\213 \320\264\320\260\320\275\320\275\321\213\321\205", nullptr));
        actionDBBackupMake->setText(QCoreApplication::translate("MainWindow", "\320\241\320\276\320\267\320\264\320\260\321\202\321\214 \321\200\320\265\320\267\320\265\321\200\320\262\320\275\321\203\321\216 \320\272\320\276\320\277\320\270\321\216 \320\221\320\260\320\267\321\213 \320\264\320\260\320\275\320\275\321\213\321\205", nullptr));
        actionDBCompareWithOther->setText(QCoreApplication::translate("MainWindow", "\320\241\321\200\320\260\320\262\320\275\320\270\321\202\321\214 \321\201 \320\264\320\260\320\275\320\275\321\213\320\274\320\270 \320\270\320\267 \320\264\321\200\321\203\320\263\320\276\320\271 \320\261\320\260\320\267\321\213", nullptr));
        actionDBRestoreFromBackup->setText(QCoreApplication::translate("MainWindow", "\320\222\320\276\321\201\321\201\321\202\320\260\320\275\320\276\320\262\320\270\321\202\321\214 \320\261\320\260\320\267\321\203 \320\264\320\260\320\275\320\275\321\213\321\205 \320\270\320\267 \321\200\320\265\320\267\320\265\321\200\320\262\320\275\320\276\320\271 \320\272\320\276\320\277\320\270\320\270", nullptr));
        actionReportTemplateEdit->setText(QCoreApplication::translate("MainWindow", "\320\240\320\260\320\267\320\274\320\265\321\202\320\272\320\260 \321\204\320\260\320\271\320\273\320\260 \321\210\320\260\320\261\320\273\320\276\320\275\320\260 \320\276\321\202\321\207\321\221\321\202\320\260", nullptr));
        lblTest1->setText(QCoreApplication::translate("MainWindow", "TextLabel", nullptr));
        menuDataBase->setTitle(QCoreApplication::translate("MainWindow", "\320\221\320\260\320\267\320\260 \320\264\320\260\320\275\320\275\321\213\321\205", nullptr));
        menuHelp->setTitle(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\274\320\276\321\211\321\214", nullptr));
        menu->setTitle(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\277\320\276\320\273\320\275\320\270\321\202\320\265\320\273\321\214\320\275\320\276", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
