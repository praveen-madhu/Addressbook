#pragma once

#include <QString>
#include "contact.h"

/**
 * @brief Provides field-level validation for Contact data.
 *
 * All methods are static. Each returns an empty string on success,
 * or a human-readable error message on failure.
 */
class Validator {
public:
    /// Name must be non-empty and at most 100 characters.
    static QString validateName(const QString &name);

    /// Mobile must match an international or local phone pattern.
    static QString validateMobile(const QString &mobile);

    /// Email must satisfy a basic RFC-5322-like pattern.
    static QString validateEmail(const QString &email);

    /// Birthday must not be in the future.
    static QString validateBirthday(const QDate &date);

    /**
     * @brief Validates all fields of a contact.
     * @return Empty string if valid; concatenated error messages otherwise.
     */
    static QString validateContact(const Contact &contact);
};
