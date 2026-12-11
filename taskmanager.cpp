#include "taskmanager.h"
#include "ui_taskmanager.h"
#include <QMessageBox>
#include<QLabel>
#include<QFont>
TASKManager::TASKManager(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::TASKManager)
{
   ui->setupUi(this);

    connect(ui->listWidget, &QListWidget::itemDoubleClicked,
            this,&TASKManager::doubleclicked);

    storage.loadTasks(tasks);   // 启动时先从 txt 读出之前的记录
    refreshList();
   taskcount();
}

TASKManager::~TASKManager()
{
    delete ui;
}

void TASKManager::refreshList()
{
    ui->listWidget->clear();
    for (const auto &t : tasks) {
        ui->listWidget->addItem(t.display());
    }
}//还要写这个，改了tasks并不代表页面会自动刷新
void TASKManager::on_add_clicked()
{
    QString text = ui->lineEdit->text();


    if (text.isEmpty()) {
        QMessageBox::warning(this, tr("警告"), tr("输入框不能为空"));
        return;


    }
    tasks.append(task(text, false));//这里要加不然会导致后面doubleclicked中的函数row获取行列的时候出现错误
    ui->listWidget->addItem(text);
    ui->lineEdit->clear();
    taskcount();
}
void TASKManager::on_delete_2_clicked()
{
    int row = ui->listWidget->currentRow();
    if (row < 0) return;
    tasks.removeAt(row);             // 先从数据源删
    refreshList();                   // 再刷新界面
    taskcount();
}//刚开始想用row找出it所在行，再对it的所在行进行删除，结果发现并不用


void TASKManager::on_remove_clicked()
{
    QMessageBox::StandardButton reply;
    reply=QMessageBox::question(this
                                  ,tr("确认清空")
                                  ,tr("是否确认全部清空?"),
                                   QMessageBox::Yes| QMessageBox::No,
                                  QMessageBox::No);
    if(reply==QMessageBox::Yes)
    {
        tasks.clear();                // 先清空数据源
        refreshList();                // 再刷新界面
    }else{

    }
    taskcount();
}

void TASKManager::taskcount()
{
    int a=ui->listWidget->count();//刚开始没在其他函数内调用taskcount()函数，导致没办法显示
    ui->label->setText(QString("一共还有%1条代办").arg(a));
}

void TASKManager::doubleclicked(QListWidgetItem *item)
{

int row = ui->listWidget->row(item);
    if (row < 0 || row >= tasks.size()) return;
    tasks[row].done = !tasks[row].done;
    item->setText(tasks[row].display());
    changefont(item);
}

void TASKManager::on_save_clicked()
{
    storage.saveTasks(tasks);                          // 点"保存"按钮才写到 txt
    QMessageBox::information(this, tr("提示"), tr("保存成功"));
}

void TASKManager::changefont(QListWidgetItem *item)
{
    int row=ui->listWidget->row(item);
    if(row<0||row>=tasks.size())return;
    QFont f = item->font();
     f.setBold(!f.bold());
      item->setFont(f);

}


