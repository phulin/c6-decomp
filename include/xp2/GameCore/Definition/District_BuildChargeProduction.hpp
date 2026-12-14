#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class District_BuildChargeProduction : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f5570
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x21f5590
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2230390
    District_BuildChargeProduction();
    // XP2 declaration 0x22303f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2230400
    void SetPercentProductionPerCharge(int32_t percentProductionPerCharge);
    // XP2 declaration 0x227b140
    // XP2 declaration 0x227b170
    virtual ~District_BuildChargeProduction();
    // XP2 declaration 0x22c3650
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ba90
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_PercentProductionPerCharge;  // 0x18
    String::Basic m_DistrictType;  // 0x20
    String::Basic m_UnitType;  // 0x28
};

} // namespace xp2::GameCore::Definition
