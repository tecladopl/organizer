#ifndef TASK_H
#define TASK_H

#include <QObject>
#include <QDateTime>

enum class Priority {Low, Medium, High};
enum class Status {ToDo, InProgress, Done};

class Task
{
public:
    Task(const QString& desc, QDateTime due, Priority p, Status s);

    QString description() const { return m_description; }
    QDateTime dueDate() const { return m_due_date; }
    Priority priority() const { return m_priority; }
    Status status() const { return m_status; }

    void setStatus(Status s) { m_status = s; }
    void setDescription(const QString& desc);
    void setDueDate(const QDateTime& due);
    void setPriority(const Priority& priority);

private:
    QString m_description;
    QDateTime m_due_date;
    Priority m_priority;
    Status m_status;
};

#endif
