#include "taskswindow.h"
#include "ui_taskswindow.h"
#include "mainwindow.h"
#include <QHeaderView>
#include <QInputDialog>
#include <QMessageBox>
#include "enumdelegate.h"
#include "datetimedelegate.h"

TasksWindow::TasksWindow(TaskModel *model, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::TasksWindow),
    m_model(model)
{
    ui->setupUi(this);

    ui->tableView_tasks->setModel(m_model);
    ui->tableView_tasks->setSortingEnabled(true);
    ui->tableView_tasks->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    const int DueDateCol = 1;

    ui->tableView_tasks->setItemDelegateForColumn(
        DueDateCol,
        new DateTimeDelegate(ui->tableView_tasks)
    );
    const int StatusCol = 2;
    QStringList statusItems = {"Do zrobienia", "W trakcie", "Zrobione"};
    ui->tableView_tasks->setItemDelegateForColumn(
        StatusCol,
        new EnumDelegate(statusItems, ui->tableView_tasks)
        );

    const int PriorityCol = 3;
    QStringList priorityItems = {"Niski", "Średni", "Wysoki"};
    ui->tableView_tasks->setItemDelegateForColumn(
        PriorityCol,
        new EnumDelegate(priorityItems, ui->tableView_tasks)
        );
}

void TasksWindow::on_pushButton_add_clicked()
{
    bool ok;
    QString text = QInputDialog::getText(this,
                                         "Nowe Zadanie",
                                         "Opis zadania:",
                                         QLineEdit::Normal,
                                         QString(),
                                         &ok);

    if (ok && !text.isEmpty()) {

        Task newTask(text, QDateTime::currentDateTime(), Priority::Medium, Status::ToDo);
        m_model->addTask(newTask);

        emit taskDataChanged(); // lub mw->updateDailyTasks();
    }
}

void TasksWindow::on_pushButton_delete_clicked()
{

    QModelIndexList selectedIndexes = ui->tableView_tasks->selectionModel()->selectedRows();

    if (selectedIndexes.isEmpty()) {
        QMessageBox::warning(this, "Usuwanie", "Proszę zaznaczyć zadanie do usunięcia.");
        return;
    }

    std::sort(selectedIndexes.begin(), selectedIndexes.end(),
              [](const QModelIndex& a, const QModelIndex& b){
                  return a.row() > b.row();
              });

    for (const QModelIndex& index : selectedIndexes) {
        m_model->removeRows(index.row(), 1);
    }

    if (MainWindow *mw = qobject_cast<MainWindow*>(this->parent())) {
        mw->updateDailyTasks();
    }
}

void TasksWindow::on_tableView_tasks_doubleClicked(const QModelIndex &index)
{

}

TasksWindow::~TasksWindow() {
    delete ui;
}
