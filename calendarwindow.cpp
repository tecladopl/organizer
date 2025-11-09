#include "calendarwindow.h"
#include "ui_calendarwindow.h"
#include <QListWidgetItem>
#include "taskmodel.h"

CalendarWindow::CalendarWindow(TaskModel *model, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CalendarWindow),
    m_model(model)
{
    ui->setupUi(this);
    on_calendarWidget_clicked(QDate::currentDate());
}

void CalendarWindow::on_calendarWidget_clicked(const QDate &date) {
    ui->listWidget_takss_on_date->clear(); // Wyczyść listę

    for (const Task& task : m_model->getTask()) {
        if (task.dueDate().date() == date) {
            QString itemText = QString("[%1] %2")
            .arg(task.status() == Status::Done ? "ZROBIONE" : "DO ZROBIENIA")
                .arg(task.description());
            ui->listWidget_takss_on_date->addItem(itemText);
        }
    }

    ui->listWidget_takss_on_date->setWindowTitle(QString("Zadania na: %1").arg(date.toString("dd.MM.yyyy")));
}

CalendarWindow::~CalendarWindow()
{
    delete ui;
}
