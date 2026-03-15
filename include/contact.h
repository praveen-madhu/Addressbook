#pragma once

#include <QString>
#include <QDate>

/**
 * @brief Represents a single contact in the address book.
 *
 * Holds all fields for a contact: name, mobile number, email address,
 * and birthday. The id field is managed by the database layer.
 */
struct Contact {
    int     id       = -1;   ///< Database primary key; -1 means not persisted
    QString name;
    QString mobile;
    QString email;
    QDate   birthday;

    /// Returns true if this contact has been persisted to the database.
    bool isValid() const { return id >= 0; }
};
