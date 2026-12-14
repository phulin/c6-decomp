#include "GameCore/Definition/district_build_charge_production.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5570
void District_BuildChargeProduction::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
}

// Linux XP2 RVA 0x21f5590
void District_BuildChargeProduction::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
}

// Linux XP2 RVA 0x2230390
District_BuildChargeProduction::District_BuildChargeProduction() = default;

// Linux XP2 RVA 0x227b140
// Linux XP2 RVA 0x227b170
District_BuildChargeProduction::~District_BuildChargeProduction() = default;

// Linux XP2 RVA 0x231ba90
void District_BuildChargeProduction::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
