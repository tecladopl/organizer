#include "task.h"

Task::Task(const QString& desc, QDateTime due, Priority p, Status s)
    : m_description(desc),
    m_due_date(due),
    m_priority(p),
    m_status(s)
{

}

void Task::setDescription(const QString& desc) {
    m_description = desc;
}

void Task::setDueDate(const QDateTime& due) {
    m_due_date = due;
}


void Task::setPriority(const Priority& priority) {
    m_priority = priority;
}
