#ifndef CONTACTFACTORY_H
#define CONTACTFACTORY_H

#include "contact.h"

#include <QJsonObject>
#include <QStringList>
#include <memory>

class ContactFactory final
{
public:
    static std::unique_ptr<Contact> createEmpty(const QString &typeName);
    static std::unique_ptr<Contact> createFromJson(const QJsonObject &obj);
    static QStringList supportedTypes();
};

#endif // CONTACTFACTORY_H
