#ifndef CALENDARWINDOW_H
#define CALENDARWINDOW_H

#include <QDialog>
#include "taskmodel.h"

namespace Ui {
class CalendarWindow;
}

class CalendarWindow : public QDialog
{
    Q_OBJECT

public:
    explicit CalendarWindow(TaskModel *model, QWidget *parent= nullptr);
    ~CalendarWindow();

private slots:
    void on_calendarWidget_clicked(const QDate &date);

private:
    Ui::CalendarWindow *ui;
    TaskModel *m_model;
};

#endif
