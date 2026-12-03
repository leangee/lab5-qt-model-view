#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QWidget>
class QLineEdit;
class QListView;
class QLabel;
class QStringListModel;
class MainWindow : public QWidget {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
private slots:
    void addItem();
    void removeSelected();
    void clearItems();
    void refreshStatus();
private:
    QLineEdit *m_input;
    QListView *m_view;
    QLabel *m_status;
    QStringListModel *m_model;
};
#endif
