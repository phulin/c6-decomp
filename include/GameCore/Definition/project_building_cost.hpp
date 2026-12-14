#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Project_BuildingCost : public IProperties {
public:
    const Building* m_ConsumedBuildingReference{};

    // Linux XP2 RVA 0x21d6200
    [[nodiscard]] const Building* GetConsumedBuildingReference() const { return m_ConsumedBuildingReference; }

    std::uint32_t m_ProjectTypeHash{};

    // Linux XP2 RVA 0x285fd90
    [[nodiscard]] std::uint32_t GetProjectTypeHash() const { return m_ProjectTypeHash; }

};
}
