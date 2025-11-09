// datetimedelegate.h

#ifndef DATETIMEDELEGATE_H
#define DATETIMEDELEGATE_H

#include <QStyledItemDelegate>
#include <QDateTimeEdit>

class DateTimeDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit DateTimeDelegate(QObject *parent = nullptr);

    // Tworzy QDateTimeEdit, gdy użytkownik zaczyna edycję
    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                          const QModelIndex &index) const override;

    // Ustawia dane z modelu do edytora
    void setEditorData(QWidget *editor, const QModelIndex &index) const override;

    // Pobiera dane z edytora i zapisuje je do modelu
    void setModelData(QWidget *editor, QAbstractItemModel *model,
                      const QModelIndex &index) const override;

    // Ustawia rozmiar edytora
    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option,
                              const QModelIndex &index) const override;
};

#endif // DATETIMEDELEGATE_H
