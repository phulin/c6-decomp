#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/DiplomaticAction_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DiplomaticAction_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3120
GameCore::Definition::DiplomaticAction_XP2 * DiplomaticAction_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222c580
    auto* row = new DiplomaticAction_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDiplomaticActionType(query->GetText(1));
    row->SetFavorCost(query->GetInt(2));
    row->SetGrievanceCost(query->GetInt(3));
    row->SetGrievancesForRefusal(query->GetInt(4));
    row->SetGrievancesPerIncursion(query->GetInt(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPromiseType(nullptr);
    } else {
        row->SetPromiseType(query->GetText(6));
    }
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRequiredPromise(nullptr);
    } else {
        row->SetRequiredPromise(query->GetText(7));
    }
    return row;
}

// Linux XP2 RVA 0x21f3290
const char * DiplomaticAction_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticActions_XP2";
}

// Linux XP2 RVA 0x21f32a0
const char * DiplomaticAction_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DiplomaticActionType, FavorCost, GrievanceCost, GrievancesForRefusal, "
           "GrievancesPerIncursion, PromiseType, RequiredPromise FROM DiplomaticActions_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
