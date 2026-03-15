#include "contactdialog.h"
#include "validator.h"

#include <QVBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QDateEdit>
#include <QLabel>
#include <QDialogButtonBox>
#include <QPushButton>

// ──────────────────────────────────────────────────────────────────────────────
// Constructors
// ──────────────────────────────────────────────────────────────────────────────

ContactDialog::ContactDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Add Contact"));
    setupUi();
}

ContactDialog::ContactDialog(const Contact &contact, QWidget *parent)
    : QDialog(parent)
    , m_contact(contact)
{
    setWindowTitle(tr("Edit Contact"));
    setupUi();
    populateFields(contact);
}

// ──────────────────────────────────────────────────────────────────────────────
// Public interface
// ──────────────────────────────────────────────────────────────────────────────

Contact ContactDialog::contact() const
{
    return m_contact;
}

// ──────────────────────────────────────────────────────────────────────────────
// UI setup
// ──────────────────────────────────────────────────────────────────────────────

void ContactDialog::setupUi()
{
    setMinimumWidth(380);
    setModal(true);

    auto *root = new QVBoxLayout(this);
    root->setSpacing(12);
    root->setContentsMargins(16, 16, 16, 16);

    // ── Form fields ──────────────────────────────────────────────────────────
    auto *form = new QFormLayout;
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    m_nameEdit = new QLineEdit(this);
    m_nameEdit->setPlaceholderText(tr("Full name"));
    m_nameEdit->setMaxLength(100);
    form->addRow(tr("Name *"), m_nameEdit);

    m_mobileEdit = new QLineEdit(this);
    m_mobileEdit->setPlaceholderText(tr("+91 98765 43210"));
    form->addRow(tr("Mobile *"), m_mobileEdit);

    m_emailEdit = new QLineEdit(this);
    m_emailEdit->setPlaceholderText(tr("user@example.com"));
    form->addRow(tr("Email *"), m_emailEdit);

    m_birthdayEdit = new QDateEdit(this);
    m_birthdayEdit->setCalendarPopup(true);
    m_birthdayEdit->setDisplayFormat(QStringLiteral("dd MMM yyyy"));
    m_birthdayEdit->setDate(QDate(1990, 1, 1));
    m_birthdayEdit->setMaximumDate(QDate::currentDate());
    form->addRow(tr("Birthday *"), m_birthdayEdit);

    root->addLayout(form);

    // ── Error label ──────────────────────────────────────────────────────────
    m_errorLabel = new QLabel(this);
    m_errorLabel->setObjectName(QStringLiteral("errorLabel"));
    m_errorLabel->setWordWrap(true);
    m_errorLabel->setStyleSheet(QStringLiteral(
        "QLabel#errorLabel { color: #c0392b; font-size: 11px; }"));
    m_errorLabel->hide();
    root->addWidget(m_errorLabel);

    // ── Buttons ──────────────────────────────────────────────────────────────
    m_buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    m_buttons->button(QDialogButtonBox::Ok)->setText(tr("Save"));
    root->addWidget(m_buttons);

    connect(m_buttons, &QDialogButtonBox::accepted, this, &ContactDialog::onAccepted);
    connect(m_buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

void ContactDialog::populateFields(const Contact &contact)
{
    m_nameEdit->setText(contact.name);
    m_mobileEdit->setText(contact.mobile);
    m_emailEdit->setText(contact.email);
    if (contact.birthday.isValid())
        m_birthdayEdit->setDate(contact.birthday);
}

// ──────────────────────────────────────────────────────────────────────────────
// Slots
// ──────────────────────────────────────────────────────────────────────────────

void ContactDialog::onAccepted()
{
    if (!validate())
        return;

    m_contact.name     = m_nameEdit->text().trimmed();
    m_contact.mobile   = m_mobileEdit->text().trimmed();
    m_contact.email    = m_emailEdit->text().trimmed().toLower();
    m_contact.birthday = m_birthdayEdit->date();

    accept();
}

bool ContactDialog::validate()
{
    Contact tmp;
    tmp.name     = m_nameEdit->text();
    tmp.mobile   = m_mobileEdit->text();
    tmp.email    = m_emailEdit->text();
    tmp.birthday = m_birthdayEdit->date();

    const QString errors = Validator::validateContact(tmp);
    if (errors.isEmpty()) {
        m_errorLabel->hide();
        return true;
    }

    m_errorLabel->setText(errors.trimmed());
    m_errorLabel->show();
    return false;
}
