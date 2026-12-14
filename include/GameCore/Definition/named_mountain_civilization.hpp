#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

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

    // Linux XP2 RVA 0x229a1a0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2240220
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22eacc0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x229a210
    void SetNamedMountainReference(const NamedMountain* namedMountainReference) { m_NamedMountainReference = namedMountainReference; }

    // Linux XP2 RVA 0x2df2ba0
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2df2bb0
    [[nodiscard]] const NamedMountain* GetNamedMountainReference() const { return m_NamedMountainReference; }

    void SetCivilizationType(const char * civilizationType);
    void SetNamedMountainType(const char * namedMountainType);
    NamedMountainCivilization();
    ~NamedMountainCivilization() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
