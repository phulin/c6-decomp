#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement_YieldsOutsideTerritory : public IProperties {
public:
    std::uint32_t m_ImprovementTypeHash{};

    // Linux XP2 RVA 0x289c440
    [[nodiscard]] std::uint32_t GetImprovementTypeHash() const { return m_ImprovementTypeHash; }

public:
    // XP2 declaration 0x2201190
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x223d8b0
    static void Construct();
    // XP2 declaration 0x223d8f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227da70
    // XP2 declaration 0x227daa0
    void Destruct();
    // XP2 declaration 0x22e1740
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22e1c70
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231cc20
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231cc50
    const char * GetTypeName() const;
};
}
