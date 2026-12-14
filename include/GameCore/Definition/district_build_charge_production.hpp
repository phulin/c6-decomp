#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class District_BuildChargeProduction : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x22303f0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c3650
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2230400
    void SetPercentProductionPerCharge(std::int32_t percentProductionPerCharge) { m_PercentProductionPerCharge = percentProductionPerCharge; }

    std::string m_DistrictType{};
    std::string m_UnitType{};

    // Linux XP2 RVA 0x2d93720
    [[nodiscard]] const char* GetDistrictType() const { return m_DistrictType.c_str(); }
    // Linux XP2 RVA 0x2d93730
    [[nodiscard]] const char* GetUnitType() const { return m_UnitType.c_str(); }

    std::int32_t m_PercentProductionPerCharge{};

    // Linux XP2 RVA 0x2d93740
    [[nodiscard]] std::int32_t GetPercentProductionPerCharge() const { return m_PercentProductionPerCharge; }

    // XP2 declaration 0x21f5570
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x21f5590
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2230390
    static void Construct();
    // XP2 declaration 0x227b140
    // XP2 declaration 0x227b170
    void Destruct();
    // XP2 declaration 0x231ba90
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
