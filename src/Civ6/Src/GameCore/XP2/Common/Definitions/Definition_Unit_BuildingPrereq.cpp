#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_BuildingPrereq.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2325760
    static const char * GetPropertySql();
    // XP2 declaration 0x2325780
    static void AssignProperty(GameCore::Definition::Unit_BuildingPrereq * unit_BuildingPrereq, const GameCore::Definition::Building * prereqBuildingReference);
};

inline const char * Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Unit_BuildingPrereqs as T2 on T2.PrereqBuilding = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit_BuildingPrereq * row, const GameCore::Definition::Building * value) {
    row->SetPrereqBuildingReference(value);
}

class Unit_BuildingPrereqUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Unit_BuildingPrereqUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23257a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23257b0
    static void AssignProperty(GameCore::Definition::Unit_BuildingPrereq * unit_BuildingPrereq, const GameCore::Definition::Unit * unitReference);
};

inline const char * Unit_BuildingPrereqUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Unit_BuildingPrereqs as T2 on T2.Unit = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Unit_BuildingPrereqUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit_BuildingPrereq * row, const GameCore::Definition::Unit * value) {
    row->SetUnitReference(value);
}

// Linux XP2 RVA 0x221e3b0
GameCore::Definition::Unit_BuildingPrereq * Unit_BuildingPrereqCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2276fb0
    auto* row = new Unit_BuildingPrereq();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetNumSupported(query->GetInt(1));
    row->SetPrereqBuilding(query->GetText(2));
    row->SetUnit(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x2211f80
void ResolveReferences_Unit_BuildingPrereqPrereqBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Unit_BuildingPrereqCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211f90
void ResolveReferences_Unit_BuildingPrereqUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Unit_BuildingPrereqCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    Unit_BuildingPrereqUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_BuildingPrereq.parts/Unit_BuildingPrereq.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e370
void Unit_BuildingPrereq::SetPrereqBuilding(const char * prereqBuilding) {
    if (prereqBuilding) {
        m_PrereqBuilding = prereqBuilding;
    } else {
        m_PrereqBuilding.Empty();
    }
}

// Linux XP2 RVA 0x221e390
void Unit_BuildingPrereq::SetUnit(const char * unit) {
    if (unit) {
        m_Unit = unit;
    } else {
        m_Unit.Empty();
    }
}

// Linux XP2 RVA 0x221e470
const char * Unit_BuildingPrereqCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Unit_BuildingPrereqs";
}

// Linux XP2 RVA 0x221e480
const char * Unit_BuildingPrereqCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, NumSupported, PrereqBuilding, Unit FROM Unit_BuildingPrereqs ORDER BY rowid";
}

} // namespace GameCore::Definition
