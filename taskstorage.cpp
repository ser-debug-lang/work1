#include "taskstorage.h"
#include <QFile>
#include <QTextStream>

 QString fileName = "D:/chap02/work1/tasks.txt";
void taskstorage::saveTasks(const QList<task> &tasks)
{
    QFile file(fileName);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return;

    QTextStream out(&file);
    out.setCodec("UTF-8");

    for (int i = 0; i < tasks.size(); i++) {
        QString state = tasks[i].done ? "已完成" : "未完成";
        QString line = state + "|" + tasks[i].text;
        out << line << "\n";
    }

    file.close();
}
void taskstorage::loadTasks(QList<task> &tasks)
{
    tasks.clear();
    QFile file(fileName); 
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);
    in.setCodec("UTF-8");

    while (!in.atEnd()) {
        QString line = in.readLine();
        if (line.isEmpty()) continue;


        int idx = line.indexOf("|");
        if (idx < 0) continue;

        QString left = line.left(idx);
        QString right = line.mid(idx + 1);

        bool done = (left == "已完成");
        tasks.append(task(right, done));
    }

    file.close();
}
