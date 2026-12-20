#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernorCollectionBuilder.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Player/Governors.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb700
const char * GovernorCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Governors";
}

// Linux XP2 RVA 0x21fb710
const char * GovernorCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AssignCityState, Description, GovernorType, IdentityPressure, Image, Name, ShortTitle,"
           " Title, TraitType, TransitionStrength FROM Governors ORDER BY rowid";
}

// Linux XP2 RVA 0x21fb540
Governor * GovernorCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Governor>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAssignCityState(query->GetBool(1));
    row->SetDescription(query->GetText(2));
    row->SetGovernorType(query->GetText(3));
    row->SetIdentityPressure(query->GetInt(4));
    row->SetImage(query->GetText(5));
    row->SetName(query->GetText(6));
    row->SetShortTitle(query->GetText(7));
    row->SetTitle(query->GetText(8));
    row->SetTraitType(query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(9));
    row->SetTransitionStrength(query->GetInt(10));
    return row.release();
}

} // namespace GameCore::Definition
