#pragma once

#include <QtTest/QtTest>
#include "validator.h"

class TestValidator : public QObject {
    Q_OBJECT

private slots:

    // ── Name ─────────────────────────────────────────────────────────────────
    void name_empty_isInvalid()
    {
        QVERIFY(!Validator::validateName(QString()).isEmpty());
    }

    void name_whitespaceOnly_isInvalid()
    {
        QVERIFY(!Validator::validateName(QStringLiteral("   ")).isEmpty());
    }

    void name_tooLong_isInvalid()
    {
        QVERIFY(!Validator::validateName(QString(101, QLatin1Char('A'))).isEmpty());
    }

    void name_valid_returnsEmpty()
    {
        QVERIFY(Validator::validateName(QStringLiteral("Alice Smith")).isEmpty());
    }

    void name_exactly100chars_isValid()
    {
        QVERIFY(Validator::validateName(QString(100, QLatin1Char('A'))).isEmpty());
    }

    // ── Mobile ────────────────────────────────────────────────────────────────
    void mobile_empty_isInvalid()
    {
        QVERIFY(!Validator::validateMobile(QString()).isEmpty());
    }

    void mobile_tooShort_isInvalid()
    {
        QVERIFY(!Validator::validateMobile(QStringLiteral("123")).isEmpty());
    }

    void mobile_letters_isInvalid()
    {
        QVERIFY(!Validator::validateMobile(QStringLiteral("abcdefghij")).isEmpty());
    }

    void mobile_international_isValid()
    {
        QVERIFY(Validator::validateMobile(QStringLiteral("+91 98765 43210")).isEmpty());
    }

    void mobile_localFormat_isValid()
    {
        QVERIFY(Validator::validateMobile(QStringLiteral("044-27500000")).isEmpty());
    }

    void mobile_parentheses_isValid()
    {
        QVERIFY(Validator::validateMobile(QStringLiteral("(555) 867-5309")).isEmpty());
    }

    // ── Email ─────────────────────────────────────────────────────────────────
    void email_empty_isInvalid()
    {
        QVERIFY(!Validator::validateEmail(QString()).isEmpty());
    }

    void email_noAt_isInvalid()
    {
        QVERIFY(!Validator::validateEmail(QStringLiteral("userexample.com")).isEmpty());
    }

    void email_noDomain_isInvalid()
    {
        QVERIFY(!Validator::validateEmail(QStringLiteral("user@")).isEmpty());
    }

    void email_noTld_isInvalid()
    {
        QVERIFY(!Validator::validateEmail(QStringLiteral("user@example")).isEmpty());
    }

    void email_valid_returnsEmpty()
    {
        QVERIFY(Validator::validateEmail(QStringLiteral("alice@example.com")).isEmpty());
    }

    void email_subdomain_isValid()
    {
        QVERIFY(Validator::validateEmail(QStringLiteral("user@mail.example.co.uk")).isEmpty());
    }

    void email_plusAddressing_isValid()
    {
        QVERIFY(Validator::validateEmail(QStringLiteral("user+tag@example.org")).isEmpty());
    }

    // ── Birthday ──────────────────────────────────────────────────────────────
    void birthday_future_isInvalid()
    {
        QVERIFY(!Validator::validateBirthday(
            QDate::currentDate().addDays(1)).isEmpty());
    }

    void birthday_today_isValid()
    {
        QVERIFY(Validator::validateBirthday(QDate::currentDate()).isEmpty());
    }

    void birthday_past_isValid()
    {
        QVERIFY(Validator::validateBirthday(QDate(1990, 6, 15)).isEmpty());
    }

    void birthday_invalid_isInvalid()
    {
        QVERIFY(!Validator::validateBirthday(QDate()).isEmpty());
    }

    // ── Composite ─────────────────────────────────────────────────────────────
    void contact_allValid_returnsEmpty()
    {
        Contact c;
        c.name     = QStringLiteral("Bob Jones");
        c.mobile   = QStringLiteral("+1 800 555 0199");
        c.email    = QStringLiteral("bob@example.com");
        c.birthday = QDate(1985, 3, 22);
        QVERIFY(Validator::validateContact(c).isEmpty());
    }

    void contact_multipleErrors_returnsAll()
    {
        Contact c;
        c.name     = QString();             // invalid
        c.mobile   = QStringLiteral("x");   // invalid
        c.email    = QStringLiteral("bad"); // invalid
        c.birthday = QDate::currentDate().addDays(5); // invalid
        const QString errs = Validator::validateContact(c);
        QVERIFY(!errs.isEmpty());
        // All four errors should be represented
        QVERIFY(errs.contains(QStringLiteral("Name")));
        QVERIFY(errs.contains(QStringLiteral("Mobile")));
        QVERIFY(errs.contains(QStringLiteral("Email")));
        QVERIFY(errs.contains(QStringLiteral("Birthday")));
    }
};
