#ifndef CONTACT_H
#define CONTACT_H

#include <QIcon>
#include <QString>
#include <QStringList>
#include <QWidget>

class Contact
{
public:
    virtual ~Contact() = default;

    virtual QString getName() const = 0;
    virtual QString getContactInfo() const = 0;
    virtual QIcon getIcon() const = 0;
    virtual QWidget *createDetailWidget() = 0;
    virtual QString serialize() const = 0;
    virtual QString typeName() const = 0;
};

class PersonContact final : public Contact
{
public:
    PersonContact();
    PersonContact(const QString &name, const QString &phone, const QString &email);

    QString getName() const override;
    QString getContactInfo() const override;
    QIcon getIcon() const override;
    QWidget *createDetailWidget() override;
    QString serialize() const override;
    QString typeName() const override;

private:
    QString name_;
    QString phone_;
    QString email_;
};

class CompanyContact final : public Contact
{
public:
    CompanyContact();
    CompanyContact(const QString &companyName, const QString &phone, const QString &website, const QString &address);

    QString getName() const override;
    QString getContactInfo() const override;
    QIcon getIcon() const override;
    QWidget *createDetailWidget() override;
    QString serialize() const override;
    QString typeName() const override;

private:
    QString companyName_;
    QString phone_;
    QString website_;
    QString address_;
};

class GroupContact final : public Contact
{
public:
    GroupContact();
    GroupContact(const QString &groupName, const QString &description, const QStringList &members);

    QString getName() const override;
    QString getContactInfo() const override;
    QIcon getIcon() const override;
    QWidget *createDetailWidget() override;
    QString serialize() const override;
    QString typeName() const override;

private:
    QString groupName_;
    QString description_;
    QStringList members_;
};

class EmergencyContact final : public Contact
{
public:
    EmergencyContact();
    EmergencyContact(const QString &name, const QString &relation, const QString &phone, int priority);

    QString getName() const override;
    QString getContactInfo() const override;
    QIcon getIcon() const override;
    QWidget *createDetailWidget() override;
    QString serialize() const override;
    QString typeName() const override;

private:
    QString name_;
    QString relation_;
    QString phone_;
    int priority_ = 1;
};

#endif // CONTACT_H
