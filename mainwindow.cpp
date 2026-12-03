#include "mainwindow.h"
#include "purchase_delegate.h"
#include <QLineEdit>
#include <QListView>
#include <QLabel>
#include <QPushButton>
#include <QStringListModel>
#include <QItemSelectionModel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QAbstractItemView>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent) : QWidget(parent) {
    setWindowTitle("Менеджер списка покупок — Model-View");
    resize(560, 460);
    auto *root = new QVBoxLayout(this);
    m_input = new QLineEdit(this);
    m_input->setPlaceholderText("Название товара");
    root->addWidget(m_input);
    m_model = new QStringListModel(this);
    m_view = new QListView(this);
    m_view->setModel(m_model);
    m_view->setEditTriggers(QAbstractItemView::DoubleClicked);
    m_view->setSelectionMode(QAbstractItemView::SingleSelection);
    m_view->setItemDelegate(new PurchaseDelegate(m_view));
    root->addWidget(m_view, 1);
    auto *buttons = new QHBoxLayout;
    auto *add = new QPushButton("Добавить", this);
    auto *remove = new QPushButton("Удалить", this);
    auto *clear = new QPushButton("Очистить", this);
    buttons->addWidget(add); buttons->addWidget(remove); buttons->addWidget(clear);
    root->addLayout(buttons);
    m_status = new QLabel("Элементов: 0", this);
    root->addWidget(m_status);
    connect(add, &QPushButton::clicked, this, &MainWindow::addItem);
    connect(m_input, &QLineEdit::returnPressed, this, &MainWindow::addItem);
    connect(remove, &QPushButton::clicked, this, &MainWindow::removeSelected);
    connect(clear, &QPushButton::clicked, this, &MainWindow::clearItems);
    connect(m_view->selectionModel(), &QItemSelectionModel::selectionChanged,
            this, [this] { refreshStatus(); });
}
void MainWindow::addItem() {
    const QString text = m_input->text().trimmed();
    if (text.isEmpty()) return;
    const int row = m_model->rowCount();
    m_model->insertRow(row);
    m_model->setData(m_model->index(row, 0), text, Qt::EditRole);
    m_input->clear();
    refreshStatus();
    qDebug() << "[MODEL] inserted" << text;
}
void MainWindow::removeSelected() {
    const QModelIndex index = m_view->currentIndex();
    if (index.isValid()) m_model->removeRow(index.row());
    refreshStatus();
}
void MainWindow::clearItems() {
    m_model->setStringList({});
    refreshStatus();
}
void MainWindow::refreshStatus() {
    m_status->setText(QString("Элементов: %1 | Выбрано: %2")
        .arg(m_model->rowCount()).arg(m_view->currentIndex().isValid() ? 1 : 0));
}
