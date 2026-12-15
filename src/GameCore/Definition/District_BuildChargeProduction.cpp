#include "GameCore/Definition/District_BuildChargeProduction.hpp"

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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22303f0
    void District_BuildChargeProduction::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c3650
    void District_BuildChargeProduction::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2230400
    void District_BuildChargeProduction::SetPercentProductionPerCharge(std::int32_t percentProductionPerCharge) { m_PercentProductionPerCharge = percentProductionPerCharge; }

    // Linux XP2 RVA 0x2d93720
    [[nodiscard]] const char* District_BuildChargeProduction::GetDistrictType() const { return m_DistrictType.c_str(); }

    // Linux XP2 RVA 0x2d93730
    [[nodiscard]] const char* District_BuildChargeProduction::GetUnitType() const { return m_UnitType.c_str(); }

    // Linux XP2 RVA 0x2d93740
    [[nodiscard]] std::int32_t District_BuildChargeProduction::GetPercentProductionPerCharge() const { return m_PercentProductionPerCharge; }

}
