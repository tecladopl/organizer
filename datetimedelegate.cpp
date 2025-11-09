// datetimedelegate.cpp

#include "datetimedelegate.h"

DateTimeDelegate::DateTimeDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

QWidget *DateTimeDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                                        const QModelIndex &index) const
{
    // Tworzenie edytora QDateTimeEdit
    QDateTimeEdit *editor = new QDateTimeEdit(parent);
    editor->setDisplayFormat("dd.MM.yyyy hh:mm");
    editor->setCalendarPopup(true); // Opcjonalnie: pokazuje kalendarz
    editor->setMinimumDateTime(QDateTime::currentDateTime().addDays(-365)); // Walidacja minimalnej daty

    return editor;
}

void DateTimeDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    // Pobierz dane z modelu (Qt::EditRole zwróci QDateTime)
    QDateTime value = index.model()->data(index, Qt::EditRole).toDateTime();
    QDateTimeEdit *dateTimeEditor = static_cast<QDateTimeEdit*>(editor);
    dateTimeEditor->setDateTime(value);
}

void DateTimeDelegate::setModelData(QWidget *editor, QAbstractItemModel *model,
                                    const QModelIndex &index) const
{
    QDateTimeEdit *dateTimeEditor = static_cast<QDateTimeEdit*>(editor);
    // Zapisz QDateTime z edytora do modelu (Qt::EditRole)
    model->setData(index, dateTimeEditor->dateTime(), Qt::EditRole);
}

void DateTimeDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option,
                                            const QModelIndex &index) const
{
    // Ustawienie rozmiaru i pozycji edytora
    editor->setGeometry(option.rect);
}
