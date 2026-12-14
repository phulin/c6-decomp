#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Building_BuildChargeProduction : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21eda60
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x21eda80
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2226eb0
    Building_BuildChargeProduction();
    // XP2 declaration 0x2226f10
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2226f20
    void SetPercentProductionPerCharge(int32_t percentProductionPerCharge);
    // XP2 declaration 0x22794a0
    // XP2 declaration 0x22794d0
    virtual ~Building_BuildChargeProduction();
    // XP2 declaration 0x22b11d0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231aff0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_PercentProductionPerCharge;  // 0x18
    String::Basic m_BuildingType;  // 0x20
    String::Basic m_UnitType;  // 0x28
};

} // namespace xp2::GameCore::Definition
