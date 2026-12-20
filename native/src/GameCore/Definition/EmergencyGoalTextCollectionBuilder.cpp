#include "GameCore/Definition/EmergencyGoalTextCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/EmergencyGoalText.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6a20
GameCore::Definition::EmergencyGoalText * EmergencyGoalTextCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<EmergencyGoalText>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGoalDescription(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetGoalType(query->GetText(2));
    row->SetListGoal(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(3));
    row->SetShortGoalDescription(query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(4));
    row->SetShortTargetGoalDescription(query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(5));
    row->SetTargetListGoal(query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(6));
    row->SetTentativeGoalDescription(query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(7));
    return row.release();
}

// Linux XP2 RVA 0x21f6c20
const char * EmergencyGoalTextCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from EmergencyGoalTexts";
}

// Linux XP2 RVA 0x21f6c30
const char * EmergencyGoalTextCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GoalDescription, GoalType, ListGoal, ShortGoalDescription, ShortTargetGoalDescription,"
           " TargetListGoal, TentativeGoalDescription FROM EmergencyGoalTexts ORDER BY rowid";
}

} // namespace GameCore::Definition
