#pragma once

#include <QtTest/QtTest>
#include <QTemporaryFile>
#include <QDir>
#include "databasemanager.h"

class TestDatabaseManager : public QObject {
    Q_OBJECT

private:
    QString m_dbPath;

    Contact makeContact(const QString &name     = QStringLiteral("Alice"),
                        const QString &mobile   = QStringLiteral("+91 98765 43210"),
                        const QString &email    = QStringLiteral("alice@example.com"),
                        const QDate   &birthday = QDate(1990, 1, 1))
    {
        Contact c;
        c.name     = name;
        c.mobile   = mobile;
        c.email    = email;
        c.birthday = birthday;
        return c;
    }

private slots:

    void init()
    {
        // Use a fresh in-memory path per test via a unique temp file name
        QTemporaryFile tmp;
        tmp.open();
        m_dbPath = tmp.fileName() + QStringLiteral("_ab.db");
        tmp.close();
    }

    void cleanup()
    {
        QFile::remove(m_dbPath);
    }

    // ── Open ──────────────────────────────────────────────────────────────────
    void open_validPath_isOpen()
    {
        DatabaseManager db(m_dbPath);
        QVERIFY(db.isOpen());
    }

    // ── Add ───────────────────────────────────────────────────────────────────
    void add_setsId()
    {
        DatabaseManager db(m_dbPath);
        Contact c = makeContact();
        QVERIFY(db.addContact(c));
        QVERIFY(c.id >= 0);
    }

    void add_multipleContacts_uniqueIds()
    {
        DatabaseManager db(m_dbPath);
        Contact c1 = makeContact(QStringLiteral("Alice"));
        Contact c2 = makeContact(QStringLiteral("Bob"),
                                 QStringLiteral("+91 11111 22222"),
                                 QStringLiteral("bob@example.com"));
        QVERIFY(db.addContact(c1));
        QVERIFY(db.addContact(c2));
        QVERIFY(c1.id != c2.id);
    }

    // ── All contacts ──────────────────────────────────────────────────────────
    void allContacts_empty_returnsEmpty()
    {
        DatabaseManager db(m_dbPath);
        QCOMPARE(db.allContacts().size(), 0);
    }

    void allContacts_afterAdd_returnsOne()
    {
        DatabaseManager db(m_dbPath);
        Contact c = makeContact();
        db.addContact(c);
        QCOMPARE(db.allContacts().size(), 1);
    }

    void allContacts_preservesFields()
    {
        DatabaseManager db(m_dbPath);
        Contact c = makeContact(
            QStringLiteral("Charlie"),
            QStringLiteral("+44 7700 900123"),
            QStringLiteral("charlie@example.org"),
            QDate(1995, 7, 20));
        db.addContact(c);

        const QList<Contact> all = db.allContacts();
        QCOMPARE(all.size(), 1);
        QCOMPARE(all[0].name,     QStringLiteral("Charlie"));
        QCOMPARE(all[0].mobile,   QStringLiteral("+44 7700 900123"));
        QCOMPARE(all[0].email,    QStringLiteral("charlie@example.org"));
        QCOMPARE(all[0].birthday, QDate(1995, 7, 20));
    }

    void allContacts_sortedByName()
    {
        DatabaseManager db(m_dbPath);
        Contact c1 = makeContact(QStringLiteral("Zelda"),
                                 QStringLiteral("+1 200 000 0001"),
                                 QStringLiteral("z@example.com"));
        Contact c2 = makeContact(QStringLiteral("Alice"),
                                 QStringLiteral("+1 200 000 0002"),
                                 QStringLiteral("a@example.com"));
        Contact c3 = makeContact(QStringLiteral("Mike"),
                                 QStringLiteral("+1 200 000 0003"),
                                 QStringLiteral("m@example.com"));
        db.addContact(c1);
        db.addContact(c2);
        db.addContact(c3);

        const QList<Contact> all = db.allContacts();
        QCOMPARE(all[0].name, QStringLiteral("Alice"));
        QCOMPARE(all[1].name, QStringLiteral("Mike"));
        QCOMPARE(all[2].name, QStringLiteral("Zelda"));
    }

    // ── Update ────────────────────────────────────────────────────────────────
    void update_changesFields()
    {
        DatabaseManager db(m_dbPath);
        Contact c = makeContact();
        db.addContact(c);

        c.name   = QStringLiteral("Alice Updated");
        c.email  = QStringLiteral("updated@example.com");
        QVERIFY(db.updateContact(c));

        const QList<Contact> all = db.allContacts();
        QCOMPARE(all[0].name,  QStringLiteral("Alice Updated"));
        QCOMPARE(all[0].email, QStringLiteral("updated@example.com"));
    }

    // ── Delete ────────────────────────────────────────────────────────────────
    void delete_removesContact()
    {
        DatabaseManager db(m_dbPath);
        Contact c = makeContact();
        db.addContact(c);
        QCOMPARE(db.allContacts().size(), 1);

        QVERIFY(db.deleteContact(c.id));
        QCOMPARE(db.allContacts().size(), 0);
    }

    void delete_nonExistent_returnsTrue()
    {
        // SQLite DELETE on a non-existent row still succeeds (0 rows affected)
        DatabaseManager db(m_dbPath);
        QVERIFY(db.deleteContact(9999));
    }

    // ── Persistence across instances ─────────────────────────────────────────
    void persistence_surviveReopened()
    {
        {
            DatabaseManager db(m_dbPath);
            Contact c = makeContact();
            db.addContact(c);
        }
        // Re-open a new instance
        DatabaseManager db2(m_dbPath);
        QVERIFY(db2.isOpen());
        QCOMPARE(db2.allContacts().size(), 1);
    }

    // ── Email stored lowercase ────────────────────────────────────────────────
    void add_emailStoredLowercase()
    {
        DatabaseManager db(m_dbPath);
        Contact c = makeContact(QStringLiteral("Test"),
                                QStringLiteral("+1 555 0000"),
                                QStringLiteral("TEST@EXAMPLE.COM"));
        db.addContact(c);
        QCOMPARE(db.allContacts()[0].email, QStringLiteral("test@example.com"));
    }
};
