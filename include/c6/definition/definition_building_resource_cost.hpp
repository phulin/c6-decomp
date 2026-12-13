#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Building_ResourceCost : public IProperties {
public:
    std::int32_t m_PerTurnMaintenanceCost{};
    std::int32_t m_StartProductionCost{};

    // Linux XP2 RVA 0x2b74b40
    [[nodiscard]] std::int32_t GetPerTurnMaintenanceCost() const { return m_PerTurnMaintenanceCost; }
    // Linux XP2 RVA 0x2705cf0
    [[nodiscard]] std::int32_t GetStartProductionCost() const { return m_StartProductionCost; }

#if 0 // XP2 scaffold
// GameCore::Definition::Building_ResourceCost
    // XP2 declaration 0x2227590
    Building_ResourceCost();
    // XP2 declaration 0x2279630
    // XP2 declaration 0x2279660
    virtual ~Building_ResourceCost();  // virtual slot 0
    // No separate body
    Building_ResourceCost(const GameCore::Definition::Building_ResourceCost &);
    // No separate body
    Building_ResourceCost(GameCore::Definition::Building_ResourceCost &&);
    // No separate body
    GameCore::Definition::Building_ResourceCost & operator=(const GameCore::Definition::Building_ResourceCost &);
    // No separate body
    GameCore::Definition::Building_ResourceCost & operator=(GameCore::Definition::Building_ResourceCost &&);
    // XP2 declaration 0x2287a80
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22275f0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b1dd0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetBuildingType() const;
    // XP2 declaration 0x21ee100
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2227600
    void SetPerTurnMaintenanceCost(int32 perTurnMaintenanceCost);
    // No separate body
    const char * GetResourceType() const;
    // XP2 declaration 0x21ee120
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x2227610
    void SetStartProductionCost(int32 startProductionCost);
    // XP2 declaration 0x2705cd0  stock definition
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x2287aa0
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x2705ce0  stock definition
    const GameCore::Definition::Resource * GetResourceReference() const;
    // XP2 declaration 0x2287ad0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x231b030
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_BuildingType;  // offset 0x20
    String::Basic m_ResourceType;  // offset 0x28
    const GameCore::Definition::Building * m_BuildingReference;  // offset 0x30
    const GameCore::Definition::Resource * m_ResourceReference;  // offset 0x38
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Building_ResourceCostBuildingReferencePropertyBuilder
namespace GameCore::Definition {
class Building_ResourceCostBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_ResourceCostBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287a50
    static const char * GetPropertySql();
    // XP2 declaration 0x2287a90
    static void AssignProperty(GameCore::Definition::Building_ResourceCost * building_ResourceCost, const GameCore::Definition::Building * buildingReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_ResourceCostCollectionBuilder
namespace GameCore::Definition {
class Building_ResourceCostCollectionBuilder {
public:
    // XP2 declaration 0x21ee140
    static GameCore::Definition::Building_ResourceCost * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ee220
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ee230
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_ResourceCostResourceReferencePropertyBuilder
namespace GameCore::Definition {
class Building_ResourceCostResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_ResourceCostResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287ab0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287ac0
    static void AssignProperty(GameCore::Definition::Building_ResourceCost * building_ResourceCost, const GameCore::Definition::Resource * resourceReference);
};
}
#endif // XP2 scaffold
