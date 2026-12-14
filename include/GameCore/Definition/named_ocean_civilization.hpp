#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class NamedOceanCivilization : public IProperties {
public:
    std::string m_NamedOceanType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x229a2b0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2240540
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22eb7f0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x229a320
    void SetNamedOceanReference(const NamedOcean* namedOceanReference) { m_NamedOceanReference = namedOceanReference; }

    std::string m_CivilizationType{};
    const NamedOcean* m_NamedOceanReference{};

    // Linux XP2 RVA 0x2df2e10
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2df2e20
    [[nodiscard]] const NamedOcean* GetNamedOceanReference() const { return m_NamedOceanReference; }

    void SetCivilizationType(const char * civilizationType);
    void SetNamedOceanType(const char * namedOceanType);
    // XP2 declaration 0x22404e0
    static void Construct();
    // XP2 declaration 0x227e490
    // XP2 declaration 0x227e4c0
    void Destruct();
    // XP2 declaration 0x231d220
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
