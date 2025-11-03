#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

#include "softwareregistration.h"
void MainWindow::on_pushButton_clicked()
{
    TSoftwareRegistration SR;
    SR.Clear ();
}
