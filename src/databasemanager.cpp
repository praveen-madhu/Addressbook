#include "databasemanager.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QUuid>

// ──────────────────────────────────────────────────────────────────────────────
// Construction / teardown
// ──────────────────────────────────────────────────────────────────────────────

DatabaseManager::DatabaseManager(const QString &dbPath, QObject *parent)
    : QObject(parent)
    , m_dbPath(dbPath)
    , m_connectionName(QUuid::createUuid().toString())
{
    QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"),
                                                m_connectionName);
    db.setDatabaseName(dbPath);

    if (!db.open()) {
        m_lastError = db.lastError().text();
        return;
    }

    // Enable WAL mode and foreign keys
    QSqlQuery q(db);
    q.exec(QStringLiteral("PRAGMA journal_mode=WAL"));
    q.exec(QStringLiteral("PRAGMA foreign_keys=ON"));

    initSchema();
}

DatabaseManager::~DatabaseManager()
{
    {
        QSqlDatabase db = QSqlDatabase::database(m_connectionName);
        if (db.isOpen())
            db.close();
    }
    QSqlDatabase::removeDatabase(m_connectionName);
}

// ──────────────────────────────────────────────────────────────────────────────
// Status helpers
// ──────────────────────────────────────────────────────────────────────────────

bool DatabaseManager::isOpen() const
{
    return QSqlDatabase::database(m_connectionName).isOpen();
}

QString DatabaseManager::lastError() const
{
    return m_lastError;
}

// ──────────────────────────────────────────────────────────────────────────────
// Schema initialisation
// ──────────────────────────────────────────────────────────────────────────────

bool DatabaseManager::initSchema()
{
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery q(db);

    const QString ddl = QStringLiteral(
        "CREATE TABLE IF NOT EXISTS contacts ("
        "  id       INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  name     TEXT    NOT NULL,"
        "  mobile   TEXT    NOT NULL,"
        "  email    TEXT    NOT NULL,"
        "  birthday TEXT    NOT NULL"   // stored as ISO-8601: YYYY-MM-DD
        ")");

    if (!q.exec(ddl)) {
        m_lastError = q.lastError().text();
        return false;
    }

    // Schema version table for future migrations
    q.exec(QStringLiteral(
        "CREATE TABLE IF NOT EXISTS schema_version ("
        "  version INTEGER NOT NULL"
        ")"));

    QSqlQuery chk(db);
    chk.exec(QStringLiteral("SELECT COUNT(*) FROM schema_version"));
    if (chk.next() && chk.value(0).toInt() == 0) {
        QSqlQuery ins(db);
        ins.exec(QStringLiteral("INSERT INTO schema_version VALUES (1)"));
    }

    return true;
}

// ──────────────────────────────────────────────────────────────────────────────
// CRUD
// ──────────────────────────────────────────────────────────────────────────────

QList<Contact> DatabaseManager::allContacts() const
{
    QList<Contact> result;
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery q(db);

    if (!q.exec(QStringLiteral(
            "SELECT id, name, mobile, email, birthday "
            "FROM contacts ORDER BY name COLLATE NOCASE")))
    {
        return result;
    }

    while (q.next()) {
        Contact c;
        c.id       = q.value(0).toInt();
        c.name     = q.value(1).toString();
        c.mobile   = q.value(2).toString();
        c.email    = q.value(3).toString();
        c.birthday = QDate::fromString(q.value(4).toString(),
                                       Qt::ISODate);
        result.append(c);
    }
    return result;
}

bool DatabaseManager::addContact(Contact &contact)
{
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery q(db);

    q.prepare(QStringLiteral(
        "INSERT INTO contacts (name, mobile, email, birthday) "
        "VALUES (:name, :mobile, :email, :birthday)"));
    q.bindValue(QStringLiteral(":name"),     contact.name.trimmed());
    q.bindValue(QStringLiteral(":mobile"),   contact.mobile.trimmed());
    q.bindValue(QStringLiteral(":email"),    contact.email.trimmed().toLower());
    q.bindValue(QStringLiteral(":birthday"), contact.birthday.toString(Qt::ISODate));

    if (!q.exec()) {
        m_lastError = q.lastError().text();
        return false;
    }
    contact.id = q.lastInsertId().toInt();
    return true;
}

bool DatabaseManager::updateContact(const Contact &contact)
{
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery q(db);

    q.prepare(QStringLiteral(
        "UPDATE contacts "
        "SET name=:name, mobile=:mobile, email=:email, birthday=:birthday "
        "WHERE id=:id"));
    q.bindValue(QStringLiteral(":name"),     contact.name.trimmed());
    q.bindValue(QStringLiteral(":mobile"),   contact.mobile.trimmed());
    q.bindValue(QStringLiteral(":email"),    contact.email.trimmed().toLower());
    q.bindValue(QStringLiteral(":birthday"), contact.birthday.toString(Qt::ISODate));
    q.bindValue(QStringLiteral(":id"),       contact.id);

    if (!q.exec()) {
        m_lastError = q.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::deleteContact(int id)
{
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery q(db);

    q.prepare(QStringLiteral("DELETE FROM contacts WHERE id=:id"));
    q.bindValue(QStringLiteral(":id"), id);

    if (!q.exec()) {
        m_lastError = q.lastError().text();
        return false;
    }
    return true;
}
