#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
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
    // Linux XP2 RVA 0x2236850
    auto* row = new Governor();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAssignCityState(query->GetBool(1));
    row->SetDescription(query->GetText(2));
    row->SetGovernorType(query->GetText(3));
    row->SetIdentityPressure(query->GetInt(4));
    row->SetImage(query->GetText(5));
    row->SetName(query->GetText(6));
    row->SetShortTitle(query->GetText(7));
    row->SetTitle(query->GetText(8));
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTraitType(nullptr);
    } else {
        row->SetTraitType(query->GetText(9));
    }
    row->SetTransitionStrength(query->GetInt(10));
    return row;
}

} // namespace GameCore::Definition
