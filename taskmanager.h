#ifndef TASKMANAGER_H
#define TASKMANAGER_H
#include<QListWidget>
#include <QMainWindow>
#include "taskstorage.h"   // struct task 和文件存储函数都在这里面

QT_BEGIN_NAMESPACE
namespace Ui { class TASKManager; }
QT_END_NAMESPACE

class TASKManager : public QMainWindow
{
    Q_OBJECT

public:
    explicit TASKManager(QWidget *parent = nullptr);
    ~TASKManager();
void taskcount();
    void refreshList();
private slots:

    void on_add_clicked();
  void  on_delete_2_clicked();

    void on_remove_clicked();

    void doubleclicked(QListWidgetItem *item);

    void on_save_clicked();
    void changefont(QListWidgetItem *item);
private:
    Ui::TASKManager *ui;
    taskstorage storage;   // 存储工具对象（非静态函数要通过对象调用）
    QListWidget list;
    QList<task> tasks;
};

#endif // TASKMANAGER_H
