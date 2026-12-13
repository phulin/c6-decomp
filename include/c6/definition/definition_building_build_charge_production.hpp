#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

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

#if 0 // XP2 scaffold
// GameCore::Definition::Building_BuildChargeProduction
    // XP2 declaration 0x2226eb0
    Building_BuildChargeProduction();
    // XP2 declaration 0x22794a0
    // XP2 declaration 0x22794d0
    virtual ~Building_BuildChargeProduction();  // virtual slot 0
    // No separate body
    Building_BuildChargeProduction(const GameCore::Definition::Building_BuildChargeProduction &);
    // No separate body
    Building_BuildChargeProduction(GameCore::Definition::Building_BuildChargeProduction &&);
    // No separate body
    GameCore::Definition::Building_BuildChargeProduction & operator=(const GameCore::Definition::Building_BuildChargeProduction &);
    // No separate body
    GameCore::Definition::Building_BuildChargeProduction & operator=(GameCore::Definition::Building_BuildChargeProduction &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2226f10
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b11d0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21eda60
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2226f20
    void SetPercentProductionPerCharge(int32 percentProductionPerCharge);
    // XP2 declaration 0x21eda80
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x231aff0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Building_BuildChargeProductionCollectionBuilder
namespace GameCore::Definition {
class Building_BuildChargeProductionCollectionBuilder {
public:
    // XP2 declaration 0x21edaa0
    static GameCore::Definition::Building_BuildChargeProduction * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21edb60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21edb70
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
