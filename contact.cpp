#include "contact.h"

#include <QApplication>
#include <QFormLayout>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QSpinBox>
#include <QStyle>
#include <QWidget>

namespace
{
QString toJsonString(const QJsonObject &obj)
{
    return QString::fromUtf8(QJsonDocument(obj).toJson(QJsonDocument::Compact));
}
}

PersonContact::PersonContact()
    : PersonContact("New Person", "", "")
{
}

PersonContact::PersonContact(const QString &name, const QString &phone, const QString &email)
    : name_(name)
    , phone_(phone)
    , email_(email)
{
}

QString PersonContact::getName() const
{
    return name_.isEmpty() ? "Unnamed Person" : name_;
}

QString PersonContact::getContactInfo() const
{
    return QString("Phone: %1, Email: %2").arg(phone_.isEmpty() ? "-" : phone_, email_.isEmpty() ? "-" : email_);
}

QIcon PersonContact::getIcon() const
{
    return QApplication::style()->standardIcon(QStyle::SP_DirHomeIcon);
}

QWidget *PersonContact::createDetailWidget()
{
    QWidget *panel = new QWidget;
    QFormLayout *form = new QFormLayout(panel);

    QLineEdit *nameEdit = new QLineEdit(name_, panel);
    QLineEdit *phoneEdit = new QLineEdit(phone_, panel);
    QLineEdit *emailEdit = new QLineEdit(email_, panel);

    form->addRow("Name:", nameEdit);
    form->addRow("Phone:", phoneEdit);
    form->addRow("Email:", emailEdit);

    QObject::connect(nameEdit, &QLineEdit::textChanged, panel, [this](const QString &text) { name_ = text; });
    QObject::connect(phoneEdit, &QLineEdit::textChanged, panel, [this](const QString &text) { phone_ = text; });
    QObject::connect(emailEdit, &QLineEdit::textChanged, panel, [this](const QString &text) { email_ = text; });

    return panel;
}

QString PersonContact::serialize() const
{
    QJsonObject obj;
    obj["type"] = typeName();
    obj["name"] = name_;
    obj["phone"] = phone_;
    obj["email"] = email_;
    return toJsonString(obj);
}

QString PersonContact::typeName() const
{
    return "Person";
}

CompanyContact::CompanyContact()
    : CompanyContact("New Company", "", "", "")
{
}

CompanyContact::CompanyContact(const QString &companyName, const QString &phone, const QString &website, const QString &address)
    : companyName_(companyName)
    , phone_(phone)
    , website_(website)
    , address_(address)
{
}

QString CompanyContact::getName() const
{
    return companyName_.isEmpty() ? "Unnamed Company" : companyName_;
}

QString CompanyContact::getContactInfo() const
{
    return QString("Phone: %1, Website: %2").arg(phone_.isEmpty() ? "-" : phone_, website_.isEmpty() ? "-" : website_);
}

QIcon CompanyContact::getIcon() const
{
    return QApplication::style()->standardIcon(QStyle::SP_ComputerIcon);
}

QWidget *CompanyContact::createDetailWidget()
{
    QWidget *panel = new QWidget;
    QFormLayout *form = new QFormLayout(panel);

    QLineEdit *nameEdit = new QLineEdit(companyName_, panel);
    QLineEdit *phoneEdit = new QLineEdit(phone_, panel);
    QLineEdit *websiteEdit = new QLineEdit(website_, panel);
    QLineEdit *addressEdit = new QLineEdit(address_, panel);

    form->addRow("Company:", nameEdit);
    form->addRow("Phone:", phoneEdit);
    form->addRow("Website:", websiteEdit);
    form->addRow("Address:", addressEdit);

    QObject::connect(nameEdit, &QLineEdit::textChanged, panel, [this](const QString &text) { companyName_ = text; });
    QObject::connect(phoneEdit, &QLineEdit::textChanged, panel, [this](const QString &text) { phone_ = text; });
    QObject::connect(websiteEdit, &QLineEdit::textChanged, panel, [this](const QString &text) { website_ = text; });
    QObject::connect(addressEdit, &QLineEdit::textChanged, panel, [this](const QString &text) { address_ = text; });

    return panel;
}

QString CompanyContact::serialize() const
{
    QJsonObject obj;
    obj["type"] = typeName();
    obj["companyName"] = companyName_;
    obj["phone"] = phone_;
    obj["website"] = website_;
    obj["address"] = address_;
    return toJsonString(obj);
}

QString CompanyContact::typeName() const
{
    return "Company";
}

GroupContact::GroupContact()
    : GroupContact("New Group", "", {})
{
}

GroupContact::GroupContact(const QString &groupName, const QString &description, const QStringList &members)
    : groupName_(groupName)
    , description_(description)
    , members_(members)
{
}

QString GroupContact::getName() const
{
    return groupName_.isEmpty() ? "Unnamed Group" : groupName_;
}

QString GroupContact::getContactInfo() const
{
    return QString("Members: %1").arg(QString::number(members_.size()));
}

QIcon GroupContact::getIcon() const
{
    return QApplication::style()->standardIcon(QStyle::SP_DirIcon);
}

QWidget *GroupContact::createDetailWidget()
{
    QWidget *panel = new QWidget;
    QFormLayout *form = new QFormLayout(panel);

    QLineEdit *nameEdit = new QLineEdit(groupName_, panel);
    QPlainTextEdit *descriptionEdit = new QPlainTextEdit(description_, panel);
    QLineEdit *membersEdit = new QLineEdit(members_.join(", "), panel);

    form->addRow("Group:", nameEdit);
    form->addRow("Description:", descriptionEdit);
    form->addRow("Members (comma separated):", membersEdit);

    QObject::connect(nameEdit, &QLineEdit::textChanged, panel, [this](const QString &text) { groupName_ = text; });
    QObject::connect(descriptionEdit, &QPlainTextEdit::textChanged, panel, [this, descriptionEdit]() {
        description_ = descriptionEdit->toPlainText();
    });
    QObject::connect(membersEdit, &QLineEdit::textChanged, panel, [this](const QString &text) {
        members_ = text.split(',', Qt::SkipEmptyParts);
        for (QString &member : members_) {
            member = member.trimmed();
        }
    });

    return panel;
}

QString GroupContact::serialize() const
{
    QJsonObject obj;
    obj["type"] = typeName();
    obj["groupName"] = groupName_;
    obj["description"] = description_;

    QJsonArray members;
    for (const QString &member : members_) {
        members.append(member);
    }
    obj["members"] = members;

    return toJsonString(obj);
}

QString GroupContact::typeName() const
{
    return "Group";
}

EmergencyContact::EmergencyContact()
    : EmergencyContact("Emergency Contact", "", "", 1)
{
}

EmergencyContact::EmergencyContact(const QString &name, const QString &relation, const QString &phone, int priority)
    : name_(name)
    , relation_(relation)
    , phone_(phone)
    , priority_(priority)
{
}

QString EmergencyContact::getName() const
{
    return name_.isEmpty() ? "Unnamed Emergency Contact" : name_;
}

QString EmergencyContact::getContactInfo() const
{
    return QString("Relation: %1, Phone: %2, Priority: %3")
        .arg(relation_.isEmpty() ? "-" : relation_, phone_.isEmpty() ? "-" : phone_, QString::number(priority_));
}

QIcon EmergencyContact::getIcon() const
{
    return QApplication::style()->standardIcon(QStyle::SP_MessageBoxWarning);
}

QWidget *EmergencyContact::createDetailWidget()
{
    QWidget *panel = new QWidget;
    QFormLayout *form = new QFormLayout(panel);

    QLineEdit *nameEdit = new QLineEdit(name_, panel);
    QLineEdit *relationEdit = new QLineEdit(relation_, panel);
    QLineEdit *phoneEdit = new QLineEdit(phone_, panel);
    QSpinBox *prioritySpin = new QSpinBox(panel);
    prioritySpin->setRange(1, 5);
    prioritySpin->setValue(priority_);

    form->addRow("Name:", nameEdit);
    form->addRow("Relation:", relationEdit);
    form->addRow("Phone:", phoneEdit);
    form->addRow("Priority (1-5):", prioritySpin);

    QObject::connect(nameEdit, &QLineEdit::textChanged, panel, [this](const QString &text) { name_ = text; });
    QObject::connect(relationEdit, &QLineEdit::textChanged, panel, [this](const QString &text) { relation_ = text; });
    QObject::connect(phoneEdit, &QLineEdit::textChanged, panel, [this](const QString &text) { phone_ = text; });
    QObject::connect(prioritySpin, QOverload<int>::of(&QSpinBox::valueChanged), panel, [this](int value) {
        priority_ = value;
    });

    return panel;
}

QString EmergencyContact::serialize() const
{
    QJsonObject obj;
    obj["type"] = typeName();
    obj["name"] = name_;
    obj["relation"] = relation_;
    obj["phone"] = phone_;
    obj["priority"] = priority_;
    return toJsonString(obj);
}

QString EmergencyContact::typeName() const
{
    return "Emergency";
}
