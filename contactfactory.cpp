#include "contactfactory.h"

#include <QJsonArray>

std::unique_ptr<Contact> ContactFactory::createEmpty(const QString &typeName)
{
    if (typeName == "Person") {
        return std::make_unique<PersonContact>();
    }
    if (typeName == "Company") {
        return std::make_unique<CompanyContact>();
    }
    if (typeName == "Group") {
        return std::make_unique<GroupContact>();
    }
    if (typeName == "Emergency") {
        return std::make_unique<EmergencyContact>();
    }
    return nullptr;
}

std::unique_ptr<Contact> ContactFactory::createFromJson(const QJsonObject &obj)
{
    const QString typeName = obj.value("type").toString();

    if (typeName == "Person") {
        return std::make_unique<PersonContact>(obj.value("name").toString(),
                                               obj.value("phone").toString(),
                                               obj.value("email").toString());
    }

    if (typeName == "Company") {
        return std::make_unique<CompanyContact>(obj.value("companyName").toString(),
                                                obj.value("phone").toString(),
                                                obj.value("website").toString(),
                                                obj.value("address").toString());
    }

    if (typeName == "Group") {
        QStringList members;
        const QJsonArray membersArray = obj.value("members").toArray();
        for (const QJsonValue &memberValue : membersArray) {
            members.append(memberValue.toString());
        }
        return std::make_unique<GroupContact>(obj.value("groupName").toString(),
                                              obj.value("description").toString(),
                                              members);
    }

    if (typeName == "Emergency") {
        return std::make_unique<EmergencyContact>(obj.value("name").toString(),
                                                  obj.value("relation").toString(),
                                                  obj.value("phone").toString(),
                                                  obj.value("priority").toInt(1));
    }

    return nullptr;
}

QStringList ContactFactory::supportedTypes()
{
    return {"Person", "Company", "Group", "Emergency"};
}
