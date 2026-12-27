#pragma once
#include "GameCore/Definition/QuestCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * QuestCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Quests";
}
}
namespace GameCore::Definition {
inline const char * QuestCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, IconString, InstanceDescription, InstanceName, InstanceReward, Name, "
           "QuestType, Reward FROM Quests ORDER BY rowid";
}
}
