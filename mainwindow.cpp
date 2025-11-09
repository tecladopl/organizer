#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDateTime>
#include "taskswindow.h"
#include "calendarwindow.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    m_taskModel = new TaskModel(this);
    m_taskModel->addTask({"Pisać kod Qt", QDateTime(QDate::currentDate().addDays(0), QTime(10, 0)), Priority::High, Status::InProgress});
    m_taskModel->addTask({"Kupić mleko", QDateTime(QDate::currentDate().addDays(0), QTime(17, 30)), Priority::Low, Status::ToDo});
    m_taskModel->addTask({"Przygotować prezentację", QDateTime(QDate::currentDate().addDays(2), QTime(9, 0)), Priority::Medium, Status::ToDo});

    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &MainWindow::updateDateTime);
    m_timer->start(1000);

    updateDateTime();
    updateDailyTasks();

}

void MainWindow::updateDateTime() {
    QDateTime now = QDateTime::currentDateTime();
    ui->label_current_date->setText(now.toString("dd.MM.yyyy"));
    ui->label_current_time->setText(now.toString("hh:mm:ss"));

    if (now.time().second() == 0) {
        updateDailyTasks();
    }
}

void MainWindow::updateDailyTasks() {
    ui->listWidget_daily_tasks->clear(); // Usuń stare elementy
    QDate today = QDate::currentDate();

    for (const Task& task : m_taskModel->getTask()) {
        if (task.dueDate().date() == today) {
            QString itemText = QString("[%1] %2 (%3)")
            .arg(task.status() == Status::Done ? "ZROBIONE" : "DO ZROBIENIA")
                .arg(task.description())
                .arg(task.dueDate().toString("hh:mm"));

            QListWidgetItem *item = new QListWidgetItem(itemText);

            if (task.priority() == Priority::High) {
                item->setForeground(Qt::red);
            }
            ui->listWidget_daily_tasks->addItem(item);
        }
    }
}

void MainWindow::on_pushButton_open_tasks_clicked() {
    TasksWindow *tasksWin = new TasksWindow(m_taskModel, this);
    tasksWin->show();
}

void MainWindow::on_pushButton_open_calendar_clicked() {
    CalendarWindow *calWin = new CalendarWindow(m_taskModel, this);
    calWin->show();
}

MainWindow::~MainWindow()
{
    delete ui;
}
