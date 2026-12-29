#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Unit_XP2ResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Unit_XP2ResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23257d0
    static const char * GetPropertySql();
    // XP2 declaration 0x23257f0
    static void AssignProperty(GameCore::Definition::Unit_XP2 * unit_XP2, const GameCore::Definition::Resource * resourceReference);
};

inline const char * Unit_XP2ResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Units_XP2 as T2 on T2.ResourceMaintenanceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Unit_XP2ResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit_XP2 * row, const GameCore::Definition::Resource * value) {
    row->SetResourceReference(value);
}

// Linux XP2 RVA 0x221e960
void Unit_XP2::SetResourceMaintenanceType(const char * resourceMaintenanceType) {
    if (resourceMaintenanceType) {
        m_ResourceMaintenanceType = resourceMaintenanceType;
        m_ResourceMaintenanceTypeHash = GameCore::Utilities::MakeHash(resourceMaintenanceType);
    } else {
        m_ResourceMaintenanceType.Clear();
        m_ResourceMaintenanceTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231ee40
const char * Unit_XP2::GetTypeName() const {
    return m_UnitType.c_str();
}

// Linux XP2 RVA 0x221ea20
GameCore::Definition::Unit_XP2 * Unit_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2277420
    auto* row = new Unit_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsCanCauseDisasters(query->GetBool(1));
    row->SetIsCanEarnExperience(query->GetBool(2));
    row->SetIsCanFormMilitaryFormation(query->GetBool(3));
    row->SetIsCanSacrificeUnits(query->GetBool(4));
    row->SetIsMajorCivOnly(query->GetBool(5));
    row->SetResourceCost(query->GetInt(6));
    row->SetResourceMaintenanceAmount(query->GetInt(7));
    if (query->ColumnType(8) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetResourceMaintenanceType(nullptr);
    } else {
        row->SetResourceMaintenanceType(query->GetText(8));
    }
    row->SetTourismBomb(query->GetInt(9));
    row->SetIsTourismBombPossible(query->GetBool(10));
    row->SetUnitType(query->GetText(11));
    return row;
}

// Linux XP2 RVA 0x2211fa0
void ResolveReferences_Unit_XP2ResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Unit_XP2Collection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Unit_XP2ResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e9e0
void Unit_XP2::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221ebf0
const char * Unit_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Units_XP2";
}

// Linux XP2 RVA 0x221ec00
const char * Unit_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CanCauseDisasters, CanEarnExperience, CanFormMilitaryFormation, CanSacrificeUnits, "
           "MajorCivOnly, ResourceCost, ResourceMaintenanceAmount, ResourceMaintenanceType, TourismBomb, "
           "TourismBombPossible, UnitType FROM Units_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
