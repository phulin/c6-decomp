#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class NamedOceanCivilization : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_CivilizationType{};
    std::string m_NamedOceanType{};
    const NamedOcean* m_NamedOceanReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetNamedOceanReference(const NamedOcean* namedOceanReference);

    [[nodiscard]] const char* GetCivilizationType() const;
    [[nodiscard]] const NamedOcean* GetNamedOceanReference() const;

    void SetCivilizationType(const char * civilizationType);
    void SetNamedOceanType(const char * namedOceanType);
    NamedOceanCivilization();
    ~NamedOceanCivilization() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
