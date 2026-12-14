#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedDesertCivilization : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2299f80
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x223fbe0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22e9660
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2299ff0
    void SetNamedDesertReference(const NamedDesert* namedDesertReference) { m_NamedDesertReference = namedDesertReference; }

    std::string m_CivilizationType{};
    const NamedDesert* m_NamedDesertReference{};

    // Linux XP2 RVA 0x2df2a70
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2df2a80
    [[nodiscard]] const NamedDesert* GetNamedDesertReference() const { return m_NamedDesertReference; }

    // XP2 declaration 0x2203880
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x22038a0
    void SetNamedDesertType(const char * namedDesertType);
    // XP2 declaration 0x223fb80
    static void Construct();
    // XP2 declaration 0x227e280
    // XP2 declaration 0x227e2b0
    void Destruct();
    // XP2 declaration 0x231d130
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
