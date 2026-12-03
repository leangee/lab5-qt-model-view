#include "purchase_delegate.h"
#include <QLineEdit>
#include <QPainter>
#include <QApplication>
#include <QStyle>

PurchaseDelegate::PurchaseDelegate(QObject *parent) : QStyledItemDelegate(parent) {}
QWidget *PurchaseDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &,
                                        const QModelIndex &) const {
    return new QLineEdit(parent);
}
void PurchaseDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const {
    auto *edit = qobject_cast<QLineEdit *>(editor);
    if (edit) edit->setText(index.data(Qt::EditRole).toString());
}
void PurchaseDelegate::setModelData(QWidget *editor, QAbstractItemModel *model,
                                    const QModelIndex &index) const {
    auto *edit = qobject_cast<QLineEdit *>(editor);
    if (edit) model->setData(index, edit->text().trimmed(), Qt::EditRole);
}
void PurchaseDelegate::updateEditorGeometry(QWidget *editor,
    const QStyleOptionViewItem &option, const QModelIndex &) const {
    editor->setGeometry(option.rect);
}
void PurchaseDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option,
                             const QModelIndex &index) const {
    QStyledItemDelegate::paint(painter, option, index);
    painter->save();
    const QRect marker(option.rect.left() + 5, option.rect.center().y() - 4, 8, 8);
    painter->setPen(Qt::NoPen);
    painter->setBrush(option.palette.color(QPalette::Highlight));
    painter->drawEllipse(marker);
    painter->restore();
}
