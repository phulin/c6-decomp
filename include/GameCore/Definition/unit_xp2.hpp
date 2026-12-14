#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Unit_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    bool m_CanCauseDisasters{};
    bool m_CanSacrificeUnits{};

    // Linux XP2 RVA 0x23257e0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2277480
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2311540
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x26da270
    [[nodiscard]] bool IsCanCauseDisasters() const { return m_CanCauseDisasters; }
    // Linux XP2 RVA 0x2277490
    void SetIsCanCauseDisasters(bool canCauseDisasters) { m_CanCauseDisasters = canCauseDisasters; }
    // Linux XP2 RVA 0x22774a0
    void SetIsCanEarnExperience(bool canEarnExperience) { m_CanEarnExperience = canEarnExperience; }
    // Linux XP2 RVA 0x22774b0
    void SetIsCanFormMilitaryFormation(bool canFormMilitaryFormation) { m_CanFormMilitaryFormation = canFormMilitaryFormation; }
    // Linux XP2 RVA 0x22774c0
    void SetIsCanSacrificeUnits(bool canSacrificeUnits) { m_CanSacrificeUnits = canSacrificeUnits; }
    // Linux XP2 RVA 0x22774d0
    void SetIsMajorCivOnly(bool majorCivOnly) { m_MajorCivOnly = majorCivOnly; }
    // Linux XP2 RVA 0x22774e0
    void SetResourceCost(std::int32_t resourceCost) { m_ResourceCost = resourceCost; }
    // Linux XP2 RVA 0x22774f0
    void SetResourceMaintenanceAmount(std::int32_t resourceMaintenanceAmount) { m_ResourceMaintenanceAmount = resourceMaintenanceAmount; }
    // Linux XP2 RVA 0x2277500
    void SetTourismBomb(std::int32_t tourismBomb) { m_TourismBomb = tourismBomb; }
    // Linux XP2 RVA 0x2277510
    void SetIsTourismBombPossible(bool tourismBombPossible) { m_TourismBombPossible = tourismBombPossible; }
    // Linux XP2 RVA 0x2325800
    void SetResourceReference(const Resource* resourceReference) { m_ResourceReference = resourceReference; }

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

    // XP2 declaration 0x221e960
    void SetResourceMaintenanceType(const char * resourceMaintenanceType);
    // XP2 declaration 0x221e9e0
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2277420
    static void Construct();
    // XP2 declaration 0x2281be0
    // XP2 declaration 0x2281c10
    void Destruct();
    // XP2 declaration 0x231ee10
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ee40
    const char * GetTypeName() const;
};
}
