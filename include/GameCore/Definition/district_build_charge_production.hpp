#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class District_BuildChargeProduction : public IProperties {
public:
    std::string m_DistrictType{};
    std::string m_UnitType{};

    // Linux XP2 RVA 0x2d93720
    [[nodiscard]] const char* GetDistrictType() const { return m_DistrictType.c_str(); }
    // Linux XP2 RVA 0x2d93730
    [[nodiscard]] const char* GetUnitType() const { return m_UnitType.c_str(); }

    std::int32_t m_PercentProductionPerCharge{};

    // Linux XP2 RVA 0x2d93740
    [[nodiscard]] std::int32_t GetPercentProductionPerCharge() const { return m_PercentProductionPerCharge; }

};
}
