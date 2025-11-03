/********************************************************************************
** Form generated from reading UI file 'dlg_onerecskvazhina.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DLG_ONERECSKVAZHINA_H
#define UI_DLG_ONERECSKVAZHINA_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_DBOneRecDialogSkvazhini
{
public:
    QGridLayout *gridLayout;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label;
    QLabel *lblMainTitle;
    QHBoxLayout *horizontalLayout;
    QLabel *lblTitleID;
    QLabel *lblID;
    QSpacerItem *horizontalSpacer;
    QHBoxLayout *horizontalLayout_4;
    QLabel *lblTitleObjectID;
    QLabel *lblObjectID;
    QSpacerItem *horizontalSpacer_2;
    QLabel *lblTitleObjectName;
    QLabel *lblObjectName;
    QSpacerItem *horizontalSpacer_4;
    QHBoxLayout *horizontalLayout_5;
    QLabel *lblTitleObjectDescription;
    QLabel *lblObjectDescription;
    QSpacerItem *horizontalSpacer_3;
    QHBoxLayout *horizontalLayout_2;
    QLabel *lblTitleName;
    QLineEdit *edtName;
    QHBoxLayout *horizontalLayout_3;
    QLabel *lblTitleDescription;
    QLineEdit *edtDescription;
    QHBoxLayout *horizontalLayout_7;
    QSpacerItem *horizontalSpacer_5;
    QPushButton *btnOk;
    QPushButton *btnCancel;

    void setupUi(QDialog *DBOneRecDialogSkvazhini)
    {
        if (DBOneRecDialogSkvazhini->objectName().isEmpty())
            DBOneRecDialogSkvazhini->setObjectName(QString::fromUtf8("DBOneRecDialogSkvazhini"));
        DBOneRecDialogSkvazhini->resize(508, 270);
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(DBOneRecDialogSkvazhini->sizePolicy().hasHeightForWidth());
        DBOneRecDialogSkvazhini->setSizePolicy(sizePolicy);
        gridLayout = new QGridLayout(DBOneRecDialogSkvazhini);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        label = new QLabel(DBOneRecDialogSkvazhini);
        label->setObjectName(QString::fromUtf8("label"));
        QSizePolicy sizePolicy1(QSizePolicy::Fixed, QSizePolicy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy1);
        label->setMaximumSize(QSize(40, 40));
        label->setPixmap(QPixmap(QString::fromUtf8(":/PICS/skvazhina05.png")));
        label->setScaledContents(true);

        horizontalLayout_6->addWidget(label);

        lblMainTitle = new QLabel(DBOneRecDialogSkvazhini);
        lblMainTitle->setObjectName(QString::fromUtf8("lblMainTitle"));
        QSizePolicy sizePolicy2(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(lblMainTitle->sizePolicy().hasHeightForWidth());
        lblMainTitle->setSizePolicy(sizePolicy2);
        lblMainTitle->setLayoutDirection(Qt::LeftToRight);
        lblMainTitle->setAlignment(Qt::AlignCenter);

        horizontalLayout_6->addWidget(lblMainTitle);


        verticalLayout->addLayout(horizontalLayout_6);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout->setContentsMargins(-1, 0, -1, 0);
        lblTitleID = new QLabel(DBOneRecDialogSkvazhini);
        lblTitleID->setObjectName(QString::fromUtf8("lblTitleID"));
        sizePolicy2.setHeightForWidth(lblTitleID->sizePolicy().hasHeightForWidth());
        lblTitleID->setSizePolicy(sizePolicy2);

        horizontalLayout->addWidget(lblTitleID);

        lblID = new QLabel(DBOneRecDialogSkvazhini);
        lblID->setObjectName(QString::fromUtf8("lblID"));
        sizePolicy2.setHeightForWidth(lblID->sizePolicy().hasHeightForWidth());
        lblID->setSizePolicy(sizePolicy2);

        horizontalLayout->addWidget(lblID);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        horizontalLayout_4->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout_4->setContentsMargins(-1, 0, -1, 0);
        lblTitleObjectID = new QLabel(DBOneRecDialogSkvazhini);
        lblTitleObjectID->setObjectName(QString::fromUtf8("lblTitleObjectID"));
        sizePolicy2.setHeightForWidth(lblTitleObjectID->sizePolicy().hasHeightForWidth());
        lblTitleObjectID->setSizePolicy(sizePolicy2);

        horizontalLayout_4->addWidget(lblTitleObjectID);

        lblObjectID = new QLabel(DBOneRecDialogSkvazhini);
        lblObjectID->setObjectName(QString::fromUtf8("lblObjectID"));
        sizePolicy2.setHeightForWidth(lblObjectID->sizePolicy().hasHeightForWidth());
        lblObjectID->setSizePolicy(sizePolicy2);

        horizontalLayout_4->addWidget(lblObjectID);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_2);

        lblTitleObjectName = new QLabel(DBOneRecDialogSkvazhini);
        lblTitleObjectName->setObjectName(QString::fromUtf8("lblTitleObjectName"));
        sizePolicy2.setHeightForWidth(lblTitleObjectName->sizePolicy().hasHeightForWidth());
        lblTitleObjectName->setSizePolicy(sizePolicy2);

        horizontalLayout_4->addWidget(lblTitleObjectName);

        lblObjectName = new QLabel(DBOneRecDialogSkvazhini);
        lblObjectName->setObjectName(QString::fromUtf8("lblObjectName"));
        sizePolicy2.setHeightForWidth(lblObjectName->sizePolicy().hasHeightForWidth());
        lblObjectName->setSizePolicy(sizePolicy2);

        horizontalLayout_4->addWidget(lblObjectName);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_4);


        verticalLayout->addLayout(horizontalLayout_4);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setSpacing(6);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        horizontalLayout_5->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout_5->setContentsMargins(-1, 0, -1, 0);
        lblTitleObjectDescription = new QLabel(DBOneRecDialogSkvazhini);
        lblTitleObjectDescription->setObjectName(QString::fromUtf8("lblTitleObjectDescription"));

        horizontalLayout_5->addWidget(lblTitleObjectDescription);

        lblObjectDescription = new QLabel(DBOneRecDialogSkvazhini);
        lblObjectDescription->setObjectName(QString::fromUtf8("lblObjectDescription"));

        horizontalLayout_5->addWidget(lblObjectDescription);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_3);


        verticalLayout->addLayout(horizontalLayout_5);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        lblTitleName = new QLabel(DBOneRecDialogSkvazhini);
        lblTitleName->setObjectName(QString::fromUtf8("lblTitleName"));

        horizontalLayout_2->addWidget(lblTitleName);

        edtName = new QLineEdit(DBOneRecDialogSkvazhini);
        edtName->setObjectName(QString::fromUtf8("edtName"));

        horizontalLayout_2->addWidget(edtName);


        verticalLayout->addLayout(horizontalLayout_2);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        lblTitleDescription = new QLabel(DBOneRecDialogSkvazhini);
        lblTitleDescription->setObjectName(QString::fromUtf8("lblTitleDescription"));

        horizontalLayout_3->addWidget(lblTitleDescription);

        edtDescription = new QLineEdit(DBOneRecDialogSkvazhini);
        edtDescription->setObjectName(QString::fromUtf8("edtDescription"));

        horizontalLayout_3->addWidget(edtDescription);


        verticalLayout->addLayout(horizontalLayout_3);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_7->addItem(horizontalSpacer_5);

        btnOk = new QPushButton(DBOneRecDialogSkvazhini);
        btnOk->setObjectName(QString::fromUtf8("btnOk"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/PICS/Ok.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnOk->setIcon(icon);

        horizontalLayout_7->addWidget(btnOk);

        btnCancel = new QPushButton(DBOneRecDialogSkvazhini);
        btnCancel->setObjectName(QString::fromUtf8("btnCancel"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/PICS/Cancel.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnCancel->setIcon(icon1);

        horizontalLayout_7->addWidget(btnCancel);


        verticalLayout->addLayout(horizontalLayout_7);


        gridLayout->addLayout(verticalLayout, 0, 0, 1, 1);


        retranslateUi(DBOneRecDialogSkvazhini);
        QObject::connect(btnOk, SIGNAL(clicked()), DBOneRecDialogSkvazhini, SLOT(accept()));
        QObject::connect(btnCancel, SIGNAL(clicked()), DBOneRecDialogSkvazhini, SLOT(reject()));

        QMetaObject::connectSlotsByName(DBOneRecDialogSkvazhini);
    } // setupUi

    void retranslateUi(QDialog *DBOneRecDialogSkvazhini)
    {
        DBOneRecDialogSkvazhini->setWindowTitle(QCoreApplication::translate("DBOneRecDialogSkvazhini", "Dialog", nullptr));
        label->setText(QString());
        lblMainTitle->setText(QCoreApplication::translate("DBOneRecDialogSkvazhini", "TextLabel", nullptr));
        lblTitleID->setText(QCoreApplication::translate("DBOneRecDialogSkvazhini", "ID", nullptr));
        lblID->setText(QCoreApplication::translate("DBOneRecDialogSkvazhini", "TextLabel", nullptr));
        lblTitleObjectID->setText(QCoreApplication::translate("DBOneRecDialogSkvazhini", "ID \320\236\320\261\321\212\320\265\320\272\321\202\320\260", nullptr));
        lblObjectID->setText(QCoreApplication::translate("DBOneRecDialogSkvazhini", "TextLabel", nullptr));
        lblTitleObjectName->setText(QCoreApplication::translate("DBOneRecDialogSkvazhini", "\320\236\320\261\321\212\320\265\320\272\321\202", nullptr));
        lblObjectName->setText(QCoreApplication::translate("DBOneRecDialogSkvazhini", "TextLabel", nullptr));
        lblTitleObjectDescription->setText(QCoreApplication::translate("DBOneRecDialogSkvazhini", "\320\236\320\277\320\270\321\201\320\260\320\275\320\270\320\265 \320\276\320\261\321\212\320\265\320\272\321\202\320\260", nullptr));
        lblObjectDescription->setText(QCoreApplication::translate("DBOneRecDialogSkvazhini", "TextLabel", nullptr));
        lblTitleName->setText(QCoreApplication::translate("DBOneRecDialogSkvazhini", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265", nullptr));
        lblTitleDescription->setText(QCoreApplication::translate("DBOneRecDialogSkvazhini", "\320\237\320\276\321\217\321\201\320\275\320\265\320\275\320\270\321\217", nullptr));
        btnOk->setText(QCoreApplication::translate("DBOneRecDialogSkvazhini", "Ok", nullptr));
        btnCancel->setText(QCoreApplication::translate("DBOneRecDialogSkvazhini", "\320\236\321\202\320\274\320\265\320\275\320\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DBOneRecDialogSkvazhini: public Ui_DBOneRecDialogSkvazhini {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DLG_ONERECSKVAZHINA_H
