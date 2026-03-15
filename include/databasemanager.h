#pragma once

#include <QObject>
#include <QList>
#include <QString>
#include "contact.h"

/**
 * @brief Manages all SQLite database operations for the address book.
 *
 * DatabaseManager owns the SQLite connection and exposes a simple CRUD
 * interface.  The schema is created automatically on first run.
 */
class DatabaseManager : public QObject {
    Q_OBJECT

public:
    explicit DatabaseManager(const QString &dbPath, QObject *parent = nullptr);
    ~DatabaseManager() override;

    /// Returns true if the database was opened and the schema is ready.
    bool isOpen() const;

    /// Returns a human-readable error string from the last failed operation.
    QString lastError() const;

    // ── CRUD ──────────────────────────────────────────────────────────────
    QList<Contact> allContacts() const;
    bool           addContact(Contact &contact);     ///< Sets contact.id on success
    bool           updateContact(const Contact &contact);
    bool           deleteContact(int id);

private:
    bool initSchema();

    QString m_dbPath;
    QString m_lastError;
    QString m_connectionName;
};
