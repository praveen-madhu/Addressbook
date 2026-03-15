#pragma once

#include <QDialog>
#include "contact.h"

QT_BEGIN_NAMESPACE
class QLineEdit;
class QDateEdit;
class QLabel;
class QDialogButtonBox;
QT_END_NAMESPACE

/**
 * @brief Modal dialog for creating or editing a Contact.
 *
 * Pass an existing Contact to pre-populate fields (edit mode).
 * Leave default-constructed to start with empty fields (add mode).
 * After exec() returns Accepted, call contact() to retrieve the result.
 */
class ContactDialog : public QDialog {
    Q_OBJECT

public:
    explicit ContactDialog(QWidget *parent = nullptr);
    explicit ContactDialog(const Contact &contact, QWidget *parent = nullptr);

    /// Returns the contact populated from the form fields.
    Contact contact() const;

private slots:
    void onAccepted();

private:
    void setupUi();
    void populateFields(const Contact &contact);
    bool validate();

    QLineEdit        *m_nameEdit    = nullptr;
    QLineEdit        *m_mobileEdit  = nullptr;
    QLineEdit        *m_emailEdit   = nullptr;
    QDateEdit        *m_birthdayEdit = nullptr;
    QLabel           *m_errorLabel  = nullptr;
    QDialogButtonBox *m_buttons     = nullptr;

    Contact m_contact;
};
