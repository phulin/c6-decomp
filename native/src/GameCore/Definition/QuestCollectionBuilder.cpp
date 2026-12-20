#include "GameCore/Definition/QuestCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Quest.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207ba0
GameCore::Definition::Quest * QuestCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Quest>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->GetText(1));
    row->SetIconString(query->GetText(2));
    row->SetInstanceDescription(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(3));
    row->SetInstanceName(query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(4));
    row->SetInstanceReward(query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(5));
    row->SetName(query->GetText(6));
    row->SetQuestType(query->GetText(7));
    row->SetReward(query->GetText(8));
    return row.release();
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
