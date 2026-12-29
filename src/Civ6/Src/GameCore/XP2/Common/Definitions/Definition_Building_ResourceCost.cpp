#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_ResourceCost.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_ResourceCost.parts/Building_ResourceCost.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Building_ResourceCostBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_ResourceCostBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287a50
    static const char * GetPropertySql();
    // XP2 declaration 0x2287a90
    static void AssignProperty(GameCore::Definition::Building_ResourceCost * building_ResourceCost, const GameCore::Definition::Building * buildingReference);
};

inline const char * Building_ResourceCostBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Building_ResourceCosts as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Building_ResourceCostBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_ResourceCost * row, const GameCore::Definition::Building * value) {
    row->SetBuildingReference(value);
}

class Building_ResourceCostResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_ResourceCostResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287ab0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287ac0
    static void AssignProperty(GameCore::Definition::Building_ResourceCost * building_ResourceCost, const GameCore::Definition::Resource * resourceReference);
};

inline const char * Building_ResourceCostResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Building_ResourceCosts as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Building_ResourceCostResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_ResourceCost * row, const GameCore::Definition::Resource * value) {
    row->SetResourceReference(value);
}

// Linux XP2 RVA 0x21ee140
GameCore::Definition::Building_ResourceCost * Building_ResourceCostCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2227590
    auto* row = new Building_ResourceCost();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetPerTurnMaintenanceCost(query->GetInt(2));
    row->SetResourceType(query->GetText(3));
    row->SetStartProductionCost(query->GetInt(4));
    return row;
}

// Linux XP2 RVA 0x21ee240
void ResolveReferences_Building_ResourceCostBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_ResourceCostCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Building_ResourceCostBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ee250
void ResolveReferences_Building_ResourceCostResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_ResourceCostCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Building_ResourceCostResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ee100
void Building_ResourceCost::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
    } else {
        m_BuildingType.Empty();
    }
}

// Linux XP2 RVA 0x21ee120
void Building_ResourceCost::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}

// Linux XP2 RVA 0x21ee220
const char * Building_ResourceCostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_ResourceCosts";
}

// Linux XP2 RVA 0x21ee230
const char * Building_ResourceCostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, PerTurnMaintenanceCost, ResourceType, StartProductionCost FROM "
           "Building_ResourceCosts ORDER BY rowid";
}

} // namespace GameCore::Definition
