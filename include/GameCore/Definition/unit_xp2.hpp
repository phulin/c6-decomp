#pragma once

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

};
}
