#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Unit_XP2 : public IProperties {
public:
    std::optional<std::string> m_ResourceMaintenanceType{};
    bool m_TourismBombPossible{};
    bool m_MajorCivOnly{};
    bool m_CanFormMilitaryFormation{};
    bool m_CanEarnExperience{};
    const Resource* m_ResourceReference{};

    // Linux XP2 RVA 0x2bab2a0
    [[nodiscard]] const char* GetResourceMaintenanceType() const { return m_ResourceMaintenanceType ? m_ResourceMaintenanceType->c_str() : nullptr; }
    // Linux XP2 RVA 0x21c11b0
    [[nodiscard]] const Resource* GetResourceReference() const { return m_ResourceReference; }
    // Linux XP2 RVA 0x2c19260
    [[nodiscard]] bool IsCanEarnExperience() const { return m_CanEarnExperience; }
    // Linux XP2 RVA 0x285fab0
    [[nodiscard]] bool IsCanFormMilitaryFormation() const { return m_CanFormMilitaryFormation; }
    // Linux XP2 RVA 0x2832740
    [[nodiscard]] bool IsMajorCivOnly() const { return m_MajorCivOnly; }
    // Linux XP2 RVA 0x21d64c0
    [[nodiscard]] bool IsTourismBombPossible() const { return m_TourismBombPossible; }

    std::uint32_t m_UnitTypeHash{};
    std::uint32_t m_ResourceMaintenanceTypeHash{};
    std::int32_t m_ResourceCost{};
    std::int32_t m_ResourceMaintenanceAmount{};
    std::int32_t m_TourismBomb{};

    // Linux XP2 RVA 0x21d6890
    [[nodiscard]] std::int32_t GetResourceCost() const { return m_ResourceCost; }
    // Linux XP2 RVA 0x21c11c0
    [[nodiscard]] std::int32_t GetResourceMaintenanceAmount() const { return m_ResourceMaintenanceAmount; }
    // Linux XP2 RVA 0x2bab2d0
    [[nodiscard]] std::uint32_t GetResourceMaintenanceTypeHash() const { return m_ResourceMaintenanceTypeHash; }
    // Linux XP2 RVA 0x21d64b0
    [[nodiscard]] std::int32_t GetTourismBomb() const { return m_TourismBomb; }
    // Linux XP2 RVA 0x21c15e0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_UnitTypeHash; }

public:
    // XP2 declaration 0x221e960
    void SetResourceMaintenanceType(const char * resourceMaintenanceType);
    // XP2 declaration 0x221e9e0
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2277420
    static void Construct();
    // XP2 declaration 0x2277480
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2277490
    void SetIsCanCauseDisasters(bool canCauseDisasters);
    // XP2 declaration 0x22774a0
    void SetIsCanEarnExperience(bool canEarnExperience);
    // XP2 declaration 0x22774b0
    void SetIsCanFormMilitaryFormation(bool canFormMilitaryFormation);
    // XP2 declaration 0x22774c0
    void SetIsCanSacrificeUnits(bool canSacrificeUnits);
    // XP2 declaration 0x22774d0
    void SetIsMajorCivOnly(bool majorCivOnly);
    // XP2 declaration 0x22774e0
    void SetResourceCost(int32_t resourceCost);
    // XP2 declaration 0x22774f0
    void SetResourceMaintenanceAmount(int32_t resourceMaintenanceAmount);
    // XP2 declaration 0x2277500
    void SetTourismBomb(int32_t tourismBomb);
    // XP2 declaration 0x2277510
    void SetIsTourismBombPossible(bool tourismBombPossible);
    // XP2 declaration 0x2281be0
    // XP2 declaration 0x2281c10
    void Destruct();
    // XP2 declaration 0x2311540
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ee10
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ee40
    const char * GetTypeName() const;
    // XP2 declaration 0x23257e0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2325800
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x26da270
    bool IsCanCauseDisasters() const;
};
}
