#ifndef TASKSTORAGE_H
#define TASKSTORAGE_H

#include <QString>
#include <QList>


struct task
{
    QString text;
    bool done;

    task() : done(false) {}
    task(const QString &t, bool d) : text(t), done(d) {}


    QString display() const {
        return done ? "[已完成]" + text : text;
    }
};


class taskstorage
{
public:
    void saveTasks(const QList<task> &tasks);
    void loadTasks(QList<task> &tasks);
};

#endif // TASKSTORAGE_H
