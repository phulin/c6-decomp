#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/EmergencyGoalTextCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/EmergencyGoalText.hpp"
#include "au/GameCore/Definition/EmergencyGoalTextCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6a20
GameCore::Definition::EmergencyGoalText * EmergencyGoalTextCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2231b10
    auto* row = new EmergencyGoalText();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGoalDescription(nullptr);
    } else {
        row->SetGoalDescription(query->GetText(1));
    }
    row->SetGoalType(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetListGoal(nullptr);
    } else {
        row->SetListGoal(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetShortGoalDescription(nullptr);
    } else {
        row->SetShortGoalDescription(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetShortTargetGoalDescription(nullptr);
    } else {
        row->SetShortTargetGoalDescription(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTargetListGoal(nullptr);
    } else {
        row->SetTargetListGoal(query->GetText(6));
    }
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTentativeGoalDescription(nullptr);
    } else {
        row->SetTentativeGoalDescription(query->GetText(7));
    }
    return row;
}





} // namespace GameCore::Definition
