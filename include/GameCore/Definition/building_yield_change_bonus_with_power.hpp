#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Building_YieldChangeBonusWithPower : public IProperties {
public:
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x289c320
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::uint32_t m_BuildingTypeHash{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x289c310
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }
    // Linux XP2 RVA 0x289c330
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

public:
    // XP2 declaration 0x21ee7a0
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x21ee7e0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2227e20
    static void Construct();
    // XP2 declaration 0x2227e80
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2227e90
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x2279770
    // XP2 declaration 0x22797a0
    void Destruct();
    // XP2 declaration 0x2287c50
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2287c70
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22b3420
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b0d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
