#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Building_YieldPerEra : public IProperties {
public:
    std::uint32_t m_BuildingTypeHash{};
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x289c3a0
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }
    // Linux XP2 RVA 0x289c3c0
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }
    // Linux XP2 RVA 0x289c3b0
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

public:
    // XP2 declaration 0x21eea60
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x21eeaa0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2228330
    static void Construct();
    // XP2 declaration 0x2228390
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22283a0
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x2279820
    // XP2 declaration 0x2279850
    void Destruct();
    // XP2 declaration 0x2287130
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22b3a20
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b110
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
