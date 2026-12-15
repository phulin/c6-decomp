#include "GameCore/Definition/Building_BuildChargeProduction.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eda60
void Building_BuildChargeProduction::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
}

// Linux XP2 RVA 0x21eda80
void Building_BuildChargeProduction::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
}

// Linux XP2 RVA 0x2226eb0
Building_BuildChargeProduction::Building_BuildChargeProduction() = default;

// Linux XP2 RVA 0x22794a0
// Linux XP2 RVA 0x22794d0
Building_BuildChargeProduction::~Building_BuildChargeProduction() = default;

// Linux XP2 RVA 0x231aff0
void Building_BuildChargeProduction::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2226f10
    void Building_BuildChargeProduction::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b11d0
    void Building_BuildChargeProduction::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2226f20
    void Building_BuildChargeProduction::SetPercentProductionPerCharge(std::int32_t percentProductionPerCharge) { m_PercentProductionPerCharge = percentProductionPerCharge; }

    // Linux XP2 RVA 0x2d7ef20
    [[nodiscard]] const char* Building_BuildChargeProduction::GetBuildingType() const { return m_BuildingType.c_str(); }

    // Linux XP2 RVA 0x2d7ef30
    [[nodiscard]] const char* Building_BuildChargeProduction::GetUnitType() const { return m_UnitType.c_str(); }

    // Linux XP2 RVA 0x2d7ef40
    [[nodiscard]] std::int32_t Building_BuildChargeProduction::GetPercentProductionPerCharge() const { return m_PercentProductionPerCharge; }

}
