#pragma once

#include "xp2/types.hpp"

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

public:
    // XP2 declaration 0x21eda60
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x21eda80
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2226eb0
    static void Construct();
    // XP2 declaration 0x2226f10
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2226f20
    void SetPercentProductionPerCharge(int32_t percentProductionPerCharge);
    // XP2 declaration 0x22794a0
    // XP2 declaration 0x22794d0
    void Destruct();
    // XP2 declaration 0x22b11d0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231aff0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
