#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Building_BuildChargeProduction : public IProperties {
public:
    std::string m_BuildingType{};
    std::string m_UnitType{};

    // Linux XP2 RVA 0x2d7ef20
    [[nodiscard]] const char* GetBuildingType() const { return m_BuildingType.c_str(); }
    // Linux XP2 RVA 0x2d7ef30
    [[nodiscard]] const char* GetUnitType() const { return m_UnitType.c_str(); }

    std::int32_t m_PercentProductionPerCharge{};

    // Linux XP2 RVA 0x2d7ef40
    [[nodiscard]] std::int32_t GetPercentProductionPerCharge() const { return m_PercentProductionPerCharge; }

};
}
