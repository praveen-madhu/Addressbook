#pragma once

#include <QMainWindow>
#include "databasemanager.h"

QT_BEGIN_NAMESPACE
class QTableWidget;
class QPushButton;
class QLineEdit;
class QLabel;
QT_END_NAMESPACE

/**
 * @brief Main application window showing the contact list.
 *
 * Provides the contact table and the Add / Edit / Delete toolbar.
 * All persistence is delegated to DatabaseManager.
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(DatabaseManager *db, QWidget *parent = nullptr);

private slots:
    void onAdd();
    void onEdit();
    void onDelete();
    void onSearch(const QString &text);
    void onSelectionChanged();

private:
    void setupUi();
    void setupMenuBar();
    void loadContacts(const QString &filter = {});
    void refreshStatus();

    DatabaseManager *m_db          = nullptr;
    QTableWidget    *m_table       = nullptr;
    QPushButton     *m_addBtn      = nullptr;
    QPushButton     *m_editBtn     = nullptr;
    QPushButton     *m_deleteBtn   = nullptr;
    QLineEdit       *m_searchEdit  = nullptr;
    QLabel          *m_statusLabel = nullptr;
};
