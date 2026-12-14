#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Building_ResourceCost : public IProperties {
public:
    const Building* m_BuildingReference{};
    const Resource* m_ResourceReference{};

    // Linux XP2 RVA 0x2705cd0
    [[nodiscard]] const Building* GetBuildingReference() const { return m_BuildingReference; }
    // Linux XP2 RVA 0x2705ce0
    [[nodiscard]] const Resource* GetResourceReference() const { return m_ResourceReference; }

    std::int32_t m_PerTurnMaintenanceCost{};
    std::int32_t m_StartProductionCost{};

    // Linux XP2 RVA 0x2b74b40
    [[nodiscard]] std::int32_t GetPerTurnMaintenanceCost() const { return m_PerTurnMaintenanceCost; }
    // Linux XP2 RVA 0x2705cf0
    [[nodiscard]] std::int32_t GetStartProductionCost() const { return m_StartProductionCost; }

};
}
