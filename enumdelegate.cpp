// enumdelegate.cpp

#include "enumdelegate.h"

EnumDelegate::EnumDelegate(const QStringList& items, QObject *parent)
    : QStyledItemDelegate(parent), m_items(items)
{
}

QWidget *EnumDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                                    const QModelIndex &index) const
{
    QComboBox *editor = new QComboBox(parent);
    editor->addItems(m_items);
    return editor;
}

void EnumDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QString currentText = index.model()->data(index, Qt::DisplayRole).toString();
    QComboBox *comboBox = static_cast<QComboBox*>(editor);
    int currentIndex = comboBox->findText(currentText);
    if (currentIndex >= 0) {
        comboBox->setCurrentIndex(currentIndex);
    } else {
        comboBox->setCurrentIndex(0); // Domyślnie pierwszy element
    }
}

void EnumDelegate::setModelData(QWidget *editor, QAbstractItemModel *model,
                                const QModelIndex &index) const
{
    QComboBox *comboBox = static_cast<QComboBox*>(editor);

    // Zapisz indeks wybranego elementu do modelu.
    // Indeks jest kluczem do mapowania na enum w modelu.
    model->setData(index, comboBox->currentIndex(), Qt::EditRole);
}

void EnumDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option,
                                        const QModelIndex &index) const
{
    editor->setGeometry(option.rect);
}
