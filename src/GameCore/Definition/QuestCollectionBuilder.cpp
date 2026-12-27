#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/QuestCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Quest.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207ba0
GameCore::Definition::Quest * QuestCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2244210
    auto* row = new Quest();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->GetText(1));
    row->SetIconString(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInstanceDescription(nullptr);
    } else {
        row->SetInstanceDescription(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInstanceName(nullptr);
    } else {
        row->SetInstanceName(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInstanceReward(nullptr);
    } else {
        row->SetInstanceReward(query->GetText(5));
    }
    row->SetName(query->GetText(6));
    row->SetQuestType(query->GetText(7));
    row->SetReward(query->GetText(8));
    return row;
}

// Linux XP2 RVA 0x2207d60
const char * QuestCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Quests";
}

// Linux XP2 RVA 0x2207d70
const char * QuestCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, IconString, InstanceDescription, InstanceName, InstanceReward, Name, "
           "QuestType, Reward FROM Quests ORDER BY rowid";
}

} // namespace GameCore::Definition
