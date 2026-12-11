#include "mainwindow.h"
#include "ui_mainwindow.h"
#include<QMainWindow>
#include<QMessageBox>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}







/*void MainWindow::on_add_clicked()
{   QString text = ui->lineEdit->text();
   if(text. isEmpty()){
         QMessageBox::warning(this,tr("警告"),tr("输入框不能为空"));
         return;
    }
        ui->listWidget->addItem(text);
         ui->lineEdit->clear();


}


void MainWindow::on_pushButton_clicked()
{

}*/




