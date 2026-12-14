#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Building_YieldChange : public IProperties {
public:
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x20dd9b0
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x20dd9c0
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

public:
    // XP2 declaration 0x21ee650
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x21ee690
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2227ca0
    static void Construct();
    // XP2 declaration 0x2227d00
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2227d10
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x2279720
    // XP2 declaration 0x2279750
    void Destruct();
    // XP2 declaration 0x2286a30
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2287c10
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22b3120
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b0c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
