#include "toolbarwidget.h"
#include "ui_toolbarwidget.h"

ToolBarWidget::ToolBarWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ToolBarWidget)
{
    ui->setupUi(this);
/*
    // добавлению логотипа в QToolBar
    QString logo_name = ":/PICS/progressgeo3.png";
    int logo_height = QPixmap (logo_name).height();
    int logo_width  = QPixmap (logo_name).width ();
    pToolButtonLogo = new QToolButton (parent);
    pToolButtonLogo->setIcon (QIcon (logo_name));
    pToolButtonLogo->setMinimumHeight (logo_height);
    pToolButtonLogo->setMinimumWidth  (logo_width );
    pToolButtonLogo->setMaximumHeight (logo_height);
    pToolButtonLogo->setMaximumWidth  (logo_width );
    pToolButtonLogo->setSizePolicy (QSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding));
    this->layout()->addWidget (pToolButtonLogo);

    pLogoWidget = new QWidget ();
    pLogoWidget->setStyleSheet("border-image: url(:/PICS/ToolBarBorder_02.png);");
    pLogoWidget->setSizePolicy (QSizePolicy::Expanding, QSizePolicy::Expanding);

    pToolButtonLogo->setStyleSheet("border: 2px solid #8f8f91;");
*/
    this->setSizePolicy (QSizePolicy::Expanding, QSizePolicy::Expanding);
    QObject :: connect (ui->btnLogo, SIGNAL(clicked()), this, SIGNAL(SignalLogoButtonPressed ()));
}

ToolBarWidget::~ToolBarWidget()
{
    delete ui;
}
