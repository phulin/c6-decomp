#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Adjacent_AppealYieldChange : public IProperties {
public:
    bool m_Unimproved{};
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x2bf6b10
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }
    // Linux XP2 RVA 0x2bf6b20
    [[nodiscard]] bool IsUnimproved() const { return m_Unimproved; }

    std::uint32_t m_BuildingTypeHash{};
    std::int32_t m_MaximumValue{};
    std::int32_t m_MinimumValue{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2bf6b30
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }
    // Linux XP2 RVA 0x2bf6b50
    [[nodiscard]] std::int32_t GetMaximumValue() const { return m_MaximumValue; }
    // Linux XP2 RVA 0x2bf6b40
    [[nodiscard]] std::int32_t GetMinimumValue() const { return m_MinimumValue; }
    // Linux XP2 RVA 0x2bf6b60
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

public:
    // XP2 declaration 0x21e7d50
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x21e7d90
    void SetDescription(const char * description);
    // XP2 declaration 0x21e7db0
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x21e7dd0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x22205b0
    static void Construct();
    // XP2 declaration 0x2220640
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2220650
    void SetMaximumValue(int32_t maximumValue);
    // XP2 declaration 0x2220660
    void SetMinimumValue(int32_t minimumValue);
    // XP2 declaration 0x2220670
    void SetIsUnimproved(bool unimproved);
    // XP2 declaration 0x2220680
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x22780f0
    // XP2 declaration 0x2278130
    void Destruct();
    // XP2 declaration 0x2282240
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2282260
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22a6b10
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231a980
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
