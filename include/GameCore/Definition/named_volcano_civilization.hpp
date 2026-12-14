#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class NamedVolcanoCivilization : public IProperties {
public:
    std::string m_NamedVolcanoType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x229a5e0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2240ea0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22ed980
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x229a650
    void SetNamedVolcanoReference(const NamedVolcano* namedVolcanoReference) { m_NamedVolcanoReference = namedVolcanoReference; }

    std::string m_CivilizationType{};
    const NamedVolcano* m_NamedVolcanoReference{};

    // Linux XP2 RVA 0x2dd9650
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2dd9660
    [[nodiscard]] const NamedVolcano* GetNamedVolcanoReference() const { return m_NamedVolcanoReference; }

    void SetCivilizationType(const char * civilizationType);
    void SetNamedVolcanoType(const char * namedVolcanoType);
    // XP2 declaration 0x2240e40
    static void Construct();
    // XP2 declaration 0x227e6a0
    // XP2 declaration 0x227e6d0
    void Destruct();
    // XP2 declaration 0x231d310
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
