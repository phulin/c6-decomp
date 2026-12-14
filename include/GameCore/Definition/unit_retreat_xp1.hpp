#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class UnitRetreat_XP1 : public IProperties {
public:
    std::optional<std::string> m_BuildingType{};
    std::optional<std::string> m_ImprovementType{};

    // Linux XP2 RVA 0x28e1360
    [[nodiscard]] const char* GetBuildingType() const { return m_BuildingType ? m_BuildingType->c_str() : nullptr; }
    // Linux XP2 RVA 0x28e13c0
    [[nodiscard]] const char* GetImprovementType() const { return m_ImprovementType ? m_ImprovementType->c_str() : nullptr; }

    std::uint32_t m_UnitTypeHash{};
    std::uint32_t m_BuildingTypeHash{};
    std::uint32_t m_ImprovementTypeHash{};

    // Linux XP2 RVA 0x28e13b0
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }
    // Linux XP2 RVA 0x28e1410
    [[nodiscard]] std::uint32_t GetImprovementTypeHash() const { return m_ImprovementTypeHash; }
    // Linux XP2 RVA 0x28e05a0
    [[nodiscard]] std::uint32_t GetUnitTypeHash() const { return m_UnitTypeHash; }

};
}
