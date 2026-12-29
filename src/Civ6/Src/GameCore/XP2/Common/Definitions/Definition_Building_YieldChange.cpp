#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Building_YieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287bd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287c00
    static void AssignProperty(GameCore::Definition::Building_YieldChange * building_YieldChange, const GameCore::Definition::Yield * yieldReference);
};

inline const char * Building_YieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Building_YieldChanges as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Building_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_YieldChange * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

// Linux XP2 RVA 0x21ee6b0
GameCore::Definition::Building_YieldChange * Building_YieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2227ca0
    auto* row = new Building_YieldChange();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21ee790
void ResolveReferences_Building_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Building_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.parts/Building_YieldChange.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee650
void Building_YieldChange::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ee690
void Building_YieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}

// Linux XP2 RVA 0x21ee770
const char * Building_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_YieldChanges";
}

// Linux XP2 RVA 0x21ee780
const char * Building_YieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, YieldChange, YieldType FROM Building_YieldChanges ORDER BY rowid";
}

} // namespace GameCore::Definition
