#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/DiplomaticVisibilitySourceCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f4180
GameCore::Definition::DiplomaticVisibilitySource * DiplomaticVisibilitySourceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222db90
    auto* row = new DiplomaticVisibilitySource();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetActionDescription(query->GetText(1));
    row->SetIsAlly(query->GetBool(2));
    row->SetIsDelegate(query->GetBool(3));
    row->SetDescription(query->GetText(4));
    row->SetIsFromCitizen(query->GetBool(5));
    row->SetGossipString(query->GetText(6));
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGreatPersonIndividualType(nullptr);
    } else {
        row->SetGreatPersonIndividualType(query->GetText(7));
    }
    row->SetLevelRequired(query->GetInt(8));
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(9));
    }
    row->SetIsSpy(query->GetBool(10));
    row->SetIsTrader(query->GetBool(11));
    if (query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTraitType(nullptr);
    } else {
        row->SetTraitType(query->GetText(12));
    }
    row->SetVisibilitySourceType(query->GetText(13));
    return row;
}

// Linux XP2 RVA 0x21f43d0
const char * DiplomaticVisibilitySourceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticVisibilitySources";
}

// Linux XP2 RVA 0x21f43e0
const char * DiplomaticVisibilitySourceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ActionDescription, Ally, Delegate, Description, FromCitizen, GossipString, "
           "GreatPersonIndividualType, LevelRequired, PrereqTech, Spy, Trader, TraitType, VisibilitySourceType "
           "FROM DiplomaticVisibilitySources ORDER BY rowid";
}

} // namespace GameCore::Definition
