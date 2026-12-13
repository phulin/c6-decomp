#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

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

#if 0 // XP2 scaffold
// GameCore::Definition::District_BuildChargeProduction
    // XP2 declaration 0x2230390
    District_BuildChargeProduction();
    // XP2 declaration 0x227b140
    // XP2 declaration 0x227b170
    virtual ~District_BuildChargeProduction();  // virtual slot 0
    // No separate body
    District_BuildChargeProduction(const GameCore::Definition::District_BuildChargeProduction &);
    // No separate body
    District_BuildChargeProduction(GameCore::Definition::District_BuildChargeProduction &&);
    // No separate body
    GameCore::Definition::District_BuildChargeProduction & operator=(const GameCore::Definition::District_BuildChargeProduction &);
    // No separate body
    GameCore::Definition::District_BuildChargeProduction & operator=(GameCore::Definition::District_BuildChargeProduction &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22303f0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c3650
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21f5570
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x2230400
    void SetPercentProductionPerCharge(int32 percentProductionPerCharge);
    // XP2 declaration 0x21f5590
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x231ba90
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::District_BuildChargeProductionCollectionBuilder
namespace GameCore::Definition {
class District_BuildChargeProductionCollectionBuilder {
public:
    // XP2 declaration 0x21f55b0
    static GameCore::Definition::District_BuildChargeProduction * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f5670
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5680
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
