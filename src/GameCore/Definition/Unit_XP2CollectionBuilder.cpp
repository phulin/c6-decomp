#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Unit_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "au/GameCore/Definition/Unit_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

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





} // namespace GameCore::Definition
