#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "taskmodel.h"
#include <QMainWindow>
#include <QLabel.h>
#include <qpushbutton.h>
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    QLabel *label_current_date;
    QLabel *label_cureent_time;
    QPushButton *pushButton_open_calendar;
    QPushButton *pushButton_open_tasks;

private slots:
    void updateDateTime();
    void on_pushButton_open_tasks_clicked();
    void on_pushButton_open_calendar_clicked();

public slots:
    void updateDailyTasks();

private:
    Ui::MainWindow *ui;
    QTimer *m_timer;
    TaskModel *m_taskModel;
};
#endif // MAINWINDOW_H
