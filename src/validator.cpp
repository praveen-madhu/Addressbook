#include "validator.h"

#include <QRegularExpression>
#include <QDate>
#include <QStringList>

// ──────────────────────────────────────────────────────────────────────────────
// Individual field validators
// ──────────────────────────────────────────────────────────────────────────────

QString Validator::validateName(const QString &name)
{
    const QString trimmed = name.trimmed();
    if (trimmed.isEmpty())
        return QStringLiteral("Name must not be empty.\n");
    if (trimmed.length() > 100)
        return QStringLiteral("Name must be 100 characters or fewer.\n");
    return {};
}

QString Validator::validateMobile(const QString &mobile)
{
    const QString trimmed = mobile.trimmed();
    if (trimmed.isEmpty())
        return QStringLiteral("Mobile number must not be empty.\n");

    // Accepts optional leading + followed by 7–15 digits, spaces, hyphens, parens
    static const QRegularExpression re(
        QStringLiteral(R"(^\+?[\d\s\-\(\)]{7,20}$)"));
    if (!re.match(trimmed).hasMatch())
        return QStringLiteral("Mobile number format is invalid (e.g. +91 98765 43210).\n");

    return {};
}

QString Validator::validateEmail(const QString &email)
{
    const QString trimmed = email.trimmed();
    if (trimmed.isEmpty())
        return QStringLiteral("Email address must not be empty.\n");

    // Basic RFC-5322 local@domain.tld pattern
    static const QRegularExpression re(
        QStringLiteral(R"(^[A-Za-z0-9._%+\-]+@[A-Za-z0-9.\-]+\.[A-Za-z]{2,}$)"));
    if (!re.match(trimmed).hasMatch())
        return QStringLiteral("Email address format is invalid (e.g. user@example.com).\n");

    return {};
}

QString Validator::validateBirthday(const QDate &date)
{
    if (!date.isValid())
        return QStringLiteral("Birthday is not a valid date.\n");
    if (date > QDate::currentDate())
        return QStringLiteral("Birthday cannot be in the future.\n");
    return {};
}

// ──────────────────────────────────────────────────────────────────────────────
// Composite validator
// ──────────────────────────────────────────────────────────────────────────────

QString Validator::validateContact(const Contact &contact)
{
    QString errors;
    errors += validateName(contact.name);
    errors += validateMobile(contact.mobile);
    errors += validateEmail(contact.email);
    errors += validateBirthday(contact.birthday);
    return errors;
}
