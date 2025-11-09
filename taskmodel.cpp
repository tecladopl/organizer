#include "taskmodel.h"

enum TaskColumns {
    DescriptionCol,
    DueDateCol,
    StatusCol,
    PriorityCol,
    COLUMN_COUNT
};

TaskModel::TaskModel(QObject *parent)
    : QAbstractTableModel(parent)
{

}

bool TaskModel::removeRows(int row, int count, const QModelIndex &parent)
{
    if (parent.isValid() || row < 0 || row >= m_tasks.size() || (row + count) > m_tasks.size())
        return false;

    beginRemoveRows(QModelIndex(), row, row + count - 1);

    for (int i = 0; i < count; ++i) {
        m_tasks.removeAt(row);
    }

    endRemoveRows();
    return true;
}

int TaskModel::rowCount(const QModelIndex &parent) const {
    if (parent.isValid()) return 0;
    return m_tasks.count();
}

int TaskModel::columnCount(const QModelIndex &parent) const {
    if (parent.isValid()) return 0;
    return COLUMN_COUNT;
}

QVariant TaskModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) return QVariant();

    switch (section) {
    case DescriptionCol: return "Opis";
    case DueDateCol: return "Data Wykonania";
    case StatusCol: return "Status";
    case PriorityCol: return "Priorytet";
    }
    return QVariant();
}

QVariant TaskModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid()) return QVariant();
    if (index.row() >= m_tasks.size()) return QVariant();

    const Task &task = m_tasks.at(index.row());

    if (role == Qt::EditRole) {
        if (index.column() == DescriptionCol) return task.description();
        if (index.column() == DueDateCol) return task.dueDate();
    }

    if (role == Qt::DisplayRole) {
        switch (index.column()) {
        case DescriptionCol: return task.description();
        case DueDateCol: return task.dueDate().toString("dd.MM.yyyy hh:mm");
        case StatusCol:
            if (task.status() == Status::ToDo) return "Do zrobienia";
            if (task.status() == Status::InProgress) return "W trakcie";
            if (task.status() == Status::Done) return "Zrobione";
            break;
        case PriorityCol:
            if (task.priority() == Priority::Low) return "Niski";
            if (task.priority() == Priority::Medium) return "Średni";
            if (task.priority() == Priority::High) return "Wysoki";
            break;
        }
    }
    return QVariant();
}


Qt::ItemFlags TaskModel::flags(const QModelIndex &index) const {
    if (!index.isValid()) return Qt::NoItemFlags;
    return Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable;
}

void TaskModel::addTask(const Task &task) {
    beginInsertRows(QModelIndex(), m_tasks.count(), m_tasks.count());
    m_tasks.append(task);
    endInsertRows();
}

bool TaskModel::setData(const QModelIndex &index, const QVariant &value, int role) {
    if (role != Qt::EditRole || !index.isValid()) return false;

    Task &task = m_tasks[index.row()];

    if (index.column() == DescriptionCol) {
        task.setDescription(value.toString());
        emit dataChanged(index, index);
        return true;
    }
    if (index.column() == DueDateCol) {
        task.setDueDate(value.toDateTime());
        emit dataChanged(index, index, {Qt::DisplayRole, Qt::EditRole});
        return true;
    }
    if (index.column() == StatusCol) {
        // Indeks (0, 1, 2) mapuje bezpośrednio na enum (ToDo, InProgress, Done)
        task.setStatus(static_cast<Status>(value.toInt()));
        emit dataChanged(index, index, {Qt::DisplayRole, Qt::EditRole});
        return true;
    }
    else if (index.column() == PriorityCol) {
        // Indeks (0, 1, 2) mapuje bezpośrednio na enum (Low, Medium, High)
        task.setPriority(static_cast<Priority>(value.toInt()));
        emit dataChanged(index, index, {Qt::DisplayRole, Qt::EditRole});
        return true;
    }
    return false;
}

void TaskModel::sort(int column, Qt::SortOrder order) {

    std::sort(m_tasks.begin(), m_tasks.end(), [column, order](const Task& a, const Task& b) {
        bool less = false;

        switch (column) {
        case DescriptionCol: less = a.description() < b.description(); break;
        case DueDateCol: less = a.dueDate() < b.dueDate(); break;
        case StatusCol: less = a.status() < b.status(); break;
        case PriorityCol: less = a.priority() < b.priority(); break;
        }

        return (order == Qt::AscendingOrder) ? less : !less;
    });

    emit layoutChanged();
}
