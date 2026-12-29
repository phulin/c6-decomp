#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Quest.h"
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
