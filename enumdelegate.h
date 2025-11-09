// enumdelegate.h

#ifndef ENUMDELEGATE_H
#define ENUMDELEGATE_H

#include <QStyledItemDelegate>
#include <QComboBox>
#include <QStringList>

class EnumDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit EnumDelegate(const QStringList& items, QObject *parent = nullptr);

    // Tworzy QComboBox
    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                          const QModelIndex &index) const override;

    // Ustawia wartość QComboBox na podstawie danych z modelu
    void setEditorData(QWidget *editor, const QModelIndex &index) const override;

    // Pobiera aktualnie wybraną wartość z QComboBox i zapisuje ją do modelu
    void setModelData(QWidget *editor, QAbstractItemModel *model,
                      const QModelIndex &index) const override;
    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option,
                              const QModelIndex &index) const override;

private:
    QStringList m_items; // Lista tekstowych wartości dla ComboBox
};

#endif // ENUMDELEGATE_H
