#ifndef TASKSWINDOW_H
#define TASKSWINDOW_H

#include <QDialog>
#include "taskmodel.h"

namespace Ui {
class TasksWindow;
}

class TasksWindow : public QDialog
{
    Q_OBJECT

public:
    explicit TasksWindow(TaskModel *model, QWidget *parent = nullptr);
    ~TasksWindow();

signals:
    void taskDataChanged();

private slots:
    void on_pushButton_add_clicked();
    void on_pushButton_delete_clicked();
    void on_tableView_tasks_doubleClicked(const QModelIndex &index);

private:
    Ui::TasksWindow *ui;
    TaskModel *m_model;
};

#endif // TASKSWINDOW_H
