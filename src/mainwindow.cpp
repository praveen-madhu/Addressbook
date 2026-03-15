#include "mainwindow.h"
#include "contactdialog.h"

#include <QTableWidget>
#include <QTableWidgetItem>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QToolBar>
#include <QStatusBar>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QWidget>
#include <QHeaderView>
#include <QMessageBox>
#include <QAction>
#include <QMenuBar>
#include <QMenu>
#include <QApplication>
#include <QIcon>

// Column indices
enum Column { ColName = 0, ColMobile, ColEmail, ColBirthday, ColCount };

// ──────────────────────────────────────────────────────────────────────────────
// Constructor
// ──────────────────────────────────────────────────────────────────────────────

MainWindow::MainWindow(DatabaseManager *db, QWidget *parent)
    : QMainWindow(parent)
    , m_db(db)
{
    setWindowTitle(tr("Address Book"));
    resize(820, 520);
    setupUi();
    setupMenuBar();
    loadContacts();
}

// ──────────────────────────────────────────────────────────────────────────────
// UI construction
// ──────────────────────────────────────────────────────────────────────────────

void MainWindow::setupUi()
{
    // ── Central widget ────────────────────────────────────────────────────────
    auto *central = new QWidget(this);
    setCentralWidget(central);
    auto *vbox = new QVBoxLayout(central);
    vbox->setContentsMargins(8, 8, 8, 4);
    vbox->setSpacing(6);

    // ── Search bar ────────────────────────────────────────────────────────────
    auto *searchRow = new QHBoxLayout;
    auto *searchLabel = new QLabel(tr("🔍  Search:"), this);
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText(tr("Filter by name, mobile, or email…"));
    m_searchEdit->setClearButtonEnabled(true);
    searchRow->addWidget(searchLabel);
    searchRow->addWidget(m_searchEdit);
    vbox->addLayout(searchRow);

    // ── Contact table ─────────────────────────────────────────────────────────
    m_table = new QTableWidget(this);
    m_table->setColumnCount(ColCount);
    m_table->setHorizontalHeaderLabels({
        tr("Name"), tr("Mobile"), tr("Email"), tr("Birthday")
    });
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    m_table->setSortingEnabled(true);
    m_table->verticalHeader()->hide();
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setSectionResizeMode(ColName,     QHeaderView::Interactive);
    m_table->horizontalHeader()->setSectionResizeMode(ColMobile,   QHeaderView::Interactive);
    m_table->horizontalHeader()->setSectionResizeMode(ColEmail,    QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(ColBirthday, QHeaderView::ResizeToContents);
    m_table->setColumnWidth(ColName,   200);
    m_table->setColumnWidth(ColMobile, 140);
    vbox->addWidget(m_table);

    // ── Action buttons ────────────────────────────────────────────────────────
    auto *btnRow = new QHBoxLayout;
    m_addBtn    = new QPushButton(tr("➕  Add"),    this);
    m_editBtn   = new QPushButton(tr("✏️  Edit"),   this);
    m_deleteBtn = new QPushButton(tr("🗑  Delete"), this);

    m_addBtn->setFixedHeight(32);
    m_editBtn->setFixedHeight(32);
    m_deleteBtn->setFixedHeight(32);

    // Style the delete button to stand out
    m_deleteBtn->setStyleSheet(
        QStringLiteral("QPushButton { color: #c0392b; } "
                        "QPushButton:disabled { color: #aaa; }"));

    m_editBtn->setEnabled(false);
    m_deleteBtn->setEnabled(false);

    btnRow->addWidget(m_addBtn);
    btnRow->addWidget(m_editBtn);
    btnRow->addStretch();
    btnRow->addWidget(m_deleteBtn);
    vbox->addLayout(btnRow);

    // ── Status bar ────────────────────────────────────────────────────────────
    m_statusLabel = new QLabel(this);
    statusBar()->addWidget(m_statusLabel);

    // ── Signals ───────────────────────────────────────────────────────────────
    connect(m_addBtn,    &QPushButton::clicked, this, &MainWindow::onAdd);
    connect(m_editBtn,   &QPushButton::clicked, this, &MainWindow::onEdit);
    connect(m_deleteBtn, &QPushButton::clicked, this, &MainWindow::onDelete);

    connect(m_searchEdit, &QLineEdit::textChanged, this, &MainWindow::onSearch);

    connect(m_table, &QTableWidget::itemSelectionChanged,
            this, &MainWindow::onSelectionChanged);
    connect(m_table, &QTableWidget::itemDoubleClicked,
            this, [this](QTableWidgetItem *) { onEdit(); });
}

void MainWindow::setupMenuBar()
{
    auto *fileMenu = menuBar()->addMenu(tr("&File"));

    auto *addAction = fileMenu->addAction(tr("&Add Contact…"));
    addAction->setShortcut(QKeySequence::New);
    connect(addAction, &QAction::triggered, this, &MainWindow::onAdd);

    fileMenu->addSeparator();

    auto *quitAction = fileMenu->addAction(tr("&Quit"));
    quitAction->setShortcut(QKeySequence::Quit);
    connect(quitAction, &QAction::triggered, qApp, &QApplication::quit);

    auto *helpMenu  = menuBar()->addMenu(tr("&Help"));
    auto *aboutAction = helpMenu->addAction(tr("&About"));
    connect(aboutAction, &QAction::triggered, this, [this]() {
        QMessageBox::about(this, tr("About Address Book"),
            tr("<b>Address Book</b> v1.0<br/>"
               "A simple Qt/C++ contact manager backed by SQLite.<br/><br/>"
               "Built with Qt %1").arg(QT_VERSION_STR));
    });
}

// ──────────────────────────────────────────────────────────────────────────────
// Data helpers
// ──────────────────────────────────────────────────────────────────────────────

void MainWindow::loadContacts(const QString &filter)
{
    const QList<Contact> contacts = m_db->allContacts();

    // Disable sorting while populating to avoid row-index confusion
    m_table->setSortingEnabled(false);
    m_table->setRowCount(0);

    const QString lowerFilter = filter.toLower().trimmed();

    for (const Contact &c : contacts) {
        if (!lowerFilter.isEmpty()) {
            const bool match =
                c.name.toLower().contains(lowerFilter)   ||
                c.mobile.toLower().contains(lowerFilter) ||
                c.email.toLower().contains(lowerFilter);
            if (!match)
                continue;
        }

        const int row = m_table->rowCount();
        m_table->insertRow(row);

        auto *nameItem     = new QTableWidgetItem(c.name);
        auto *mobileItem   = new QTableWidgetItem(c.mobile);
        auto *emailItem    = new QTableWidgetItem(c.email);
        auto *birthdayItem = new QTableWidgetItem(
            c.birthday.toString(QStringLiteral("dd MMM yyyy")));

        // Store the contact id in the name item for retrieval
        nameItem->setData(Qt::UserRole, c.id);

        m_table->setItem(row, ColName,     nameItem);
        m_table->setItem(row, ColMobile,   mobileItem);
        m_table->setItem(row, ColEmail,    emailItem);
        m_table->setItem(row, ColBirthday, birthdayItem);
    }

    m_table->setSortingEnabled(true);
    refreshStatus();
}

void MainWindow::refreshStatus()
{
    m_statusLabel->setText(tr("%1 contact(s)").arg(m_table->rowCount()));
}

// ──────────────────────────────────────────────────────────────────────────────
// Slots
// ──────────────────────────────────────────────────────────────────────────────

void MainWindow::onAdd()
{
    ContactDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted)
        return;

    Contact c = dlg.contact();
    if (!m_db->addContact(c)) {
        QMessageBox::critical(this, tr("Error"),
            tr("Could not save contact:\n%1").arg(m_db->lastError()));
        return;
    }
    loadContacts(m_searchEdit->text());
}

void MainWindow::onEdit()
{
    const int row = m_table->currentRow();
    if (row < 0)
        return;

    const int contactId =
        m_table->item(row, ColName)->data(Qt::UserRole).toInt();

    // Find the contact from the database by id
    const QList<Contact> all = m_db->allContacts();
    Contact existing;
    bool found = false;
    for (const Contact &c : all) {
        if (c.id == contactId) { existing = c; found = true; break; }
    }
    if (!found)
        return;

    ContactDialog dlg(existing, this);
    if (dlg.exec() != QDialog::Accepted)
        return;

    const Contact updated = dlg.contact();
    if (!m_db->updateContact(updated)) {
        QMessageBox::critical(this, tr("Error"),
            tr("Could not update contact:\n%1").arg(m_db->lastError()));
        return;
    }
    loadContacts(m_searchEdit->text());
}

void MainWindow::onDelete()
{
    const int row = m_table->currentRow();
    if (row < 0)
        return;

    const QString name =
        m_table->item(row, ColName)->text();
    const int contactId =
        m_table->item(row, ColName)->data(Qt::UserRole).toInt();

    const auto answer = QMessageBox::question(
        this, tr("Delete Contact"),
        tr("Are you sure you want to delete <b>%1</b>?").arg(name),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);

    if (answer != QMessageBox::Yes)
        return;

    if (!m_db->deleteContact(contactId)) {
        QMessageBox::critical(this, tr("Error"),
            tr("Could not delete contact:\n%1").arg(m_db->lastError()));
        return;
    }
    loadContacts(m_searchEdit->text());
}

void MainWindow::onSearch(const QString &text)
{
    loadContacts(text);
}

void MainWindow::onSelectionChanged()
{
    const bool hasSelection = m_table->currentRow() >= 0;
    m_editBtn->setEnabled(hasSelection);
    m_deleteBtn->setEnabled(hasSelection);
}
