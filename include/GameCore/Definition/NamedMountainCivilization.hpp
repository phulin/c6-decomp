#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class NamedMountainCivilization : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_CivilizationType{};
    std::string m_NamedMountainType{};
    const NamedMountain* m_NamedMountainReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetNamedMountainReference(const NamedMountain* namedMountainReference);

    [[nodiscard]] const char* GetCivilizationType() const;
    [[nodiscard]] const NamedMountain* GetNamedMountainReference() const;

    void SetCivilizationType(const char * civilizationType);
    void SetNamedMountainType(const char * namedMountainType);
    NamedMountainCivilization();
    ~NamedMountainCivilization() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
