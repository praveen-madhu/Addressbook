#include <QApplication>
#include <QStandardPaths>
#include <QDir>
#include <QMessageBox>

#include "databasemanager.h"
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("AddressBook"));
    app.setApplicationVersion(QStringLiteral("1.0.0"));
    app.setOrganizationName(QStringLiteral("AddressBookProject"));

    // ── Locate/create the user-data directory ─────────────────────────────────
    const QString dataDir =
        QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dataDir);

    const QString dbPath = dataDir + QStringLiteral("/addressbook.db");

    // ── Open database ─────────────────────────────────────────────────────────
    DatabaseManager db(dbPath);
    if (!db.isOpen()) {
        QMessageBox::critical(nullptr,
            QStringLiteral("Fatal Error"),
            QStringLiteral("Cannot open database:\n") + db.lastError());
        return 1;
    }

    // ── Show main window ──────────────────────────────────────────────────────
    MainWindow w(&db);
    w.show();

    return app.exec();
}
