#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldDistrictCopy.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Building_YieldDistrictCopyBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldDistrictCopyBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287c80
    static const char * GetPropertySql();
    // XP2 declaration 0x2287cb0
    static void AssignProperty(GameCore::Definition::Building_YieldDistrictCopy * building_YieldDistrictCopy, const GameCore::Definition::Building * buildingReference);
};

inline const char * Building_YieldDistrictCopyBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Building_YieldDistrictCopies as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Building_YieldDistrictCopyBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_YieldDistrictCopy * row, const GameCore::Definition::Building * value) {
    row->SetBuildingReference(value);
}

class Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287cd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287ce0
    static void AssignProperty(GameCore::Definition::Building_YieldDistrictCopy * building_YieldDistrictCopy, const GameCore::Definition::Yield * newYieldTypeReference);
};

inline const char * Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Building_YieldDistrictCopies as T2 on T2.NewYieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_YieldDistrictCopy * row, const GameCore::Definition::Yield * value) {
    row->SetNewYieldTypeReference(value);
}

class Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287d00
    static const char * GetPropertySql();
    // XP2 declaration 0x2287d10
    static void AssignProperty(GameCore::Definition::Building_YieldDistrictCopy * building_YieldDistrictCopy, const GameCore::Definition::Yield * oldYieldTypeReference);
};

inline const char * Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Building_YieldDistrictCopies as T2 on T2.OldYieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_YieldDistrictCopy * row, const GameCore::Definition::Yield * value) {
    row->SetOldYieldTypeReference(value);
}

// Linux XP2 RVA 0x21ee950
GameCore::Definition::Building_YieldDistrictCopy * Building_YieldDistrictCopyCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2227fa0
    auto* row = new Building_YieldDistrictCopy();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetNewYieldType(query->GetText(2));
    row->SetOldYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21eea30
void ResolveReferences_Building_YieldDistrictCopyBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_YieldDistrictCopyCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Building_YieldDistrictCopyBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eea40
void ResolveReferences_Building_YieldDistrictCopyNewYieldTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_YieldDistrictCopyCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eea50
void ResolveReferences_Building_YieldDistrictCopyOldYieldTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_YieldDistrictCopyCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldDistrictCopy.parts/Building_YieldDistrictCopy.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee8f0
void Building_YieldDistrictCopy::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
    } else {
        m_BuildingType.Empty();
    }
}

// Linux XP2 RVA 0x21ee910
void Building_YieldDistrictCopy::SetNewYieldType(const char * newYieldType) {
    if (newYieldType) {
        m_NewYieldType = newYieldType;
    } else {
        m_NewYieldType.Empty();
    }
}

// Linux XP2 RVA 0x21ee930
void Building_YieldDistrictCopy::SetOldYieldType(const char * oldYieldType) {
    if (oldYieldType) {
        m_OldYieldType = oldYieldType;
    } else {
        m_OldYieldType.Empty();
    }
}

// Linux XP2 RVA 0x21eea10
const char * Building_YieldDistrictCopyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_YieldDistrictCopies";
}

// Linux XP2 RVA 0x21eea20
const char * Building_YieldDistrictCopyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, NewYieldType, OldYieldType FROM Building_YieldDistrictCopies ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
