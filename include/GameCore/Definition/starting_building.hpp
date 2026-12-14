#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class StartingBuilding : public IProperties {
public:
    bool m_MinorOnly{};
    const Building* m_BuildingReference{};
    const Difficulty* m_DifficultyReference{};
    const District* m_DistrictReference{};

    // Linux XP2 RVA 0x2b2c670
    [[nodiscard]] const Building* GetBuildingReference() const { return m_BuildingReference; }
    // Linux XP2 RVA 0x2b2c690
    [[nodiscard]] const Difficulty* GetDifficultyReference() const { return m_DifficultyReference; }
    // Linux XP2 RVA 0x2b2c680
    [[nodiscard]] const District* GetDistrictReference() const { return m_DistrictReference; }
    // Linux XP2 RVA 0x2b2c6a0
    [[nodiscard]] bool IsMinorOnly() const { return m_MinorOnly; }

};
}
