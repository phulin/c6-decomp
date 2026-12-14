#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class NamedRiverCivilization : public IProperties {
public:
    std::string m_NamedRiverType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x229a3c0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2240860
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22ec320
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x229a430
    void SetNamedRiverReference(const NamedRiver* namedRiverReference) { m_NamedRiverReference = namedRiverReference; }

    std::string m_CivilizationType{};
    const NamedRiver* m_NamedRiverReference{};

    // Linux XP2 RVA 0x2dea240
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2dea250
    [[nodiscard]] const NamedRiver* GetNamedRiverReference() const { return m_NamedRiverReference; }

    void SetCivilizationType(const char * civilizationType);
    void SetNamedRiverType(const char * namedRiverType);
    // XP2 declaration 0x2240800
    static void Construct();
    // XP2 declaration 0x227e540
    // XP2 declaration 0x227e570
    void Destruct();
    // XP2 declaration 0x231d270
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
