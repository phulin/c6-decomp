#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Cache/Quests/Manager.hpp"
#include "au/GameCore/Cache/Quests/Manager.cpp.h"

namespace GameCore::Cache::Quests {













} // namespace GameCore::Cache::Quests

namespace GameCore::Cache::Quests {

}

namespace GameCore::Cache::Quests {

}

namespace GameCore::Cache::Quests {

// Linux XP2 RVA 0x27f8d30
bool Manager::HasActiveQuestFromPlayer(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest) const {
    return GameCore::Quests::Manager::Get().HasActiveQuestFromPlayer(eActor, eFromPlayer, eQuest);
}

} // namespace GameCore::Cache::Quests

#ifdef _MSC_VER
#include "String/BasicT.inl"

namespace GameCore::Cache::Quests {

::String::Basic Manager::GetActiveQuestName(PlayerTypes actor, PlayerTypes from, QuestTypes quest) const {
    ::String::Basic text;
    GameCore::Quests::Manager::Get().GetActiveQuestName(actor, from, quest, text);
    return text;
}

::String::Basic Manager::GetActiveQuestDescription(PlayerTypes actor, PlayerTypes from, QuestTypes quest) const {
    ::String::Basic text;
    GameCore::Quests::Manager::Get().GetActiveQuestDescription(actor, from, quest, text);
    return text;
}

::String::Basic Manager::GetActiveQuestReward(PlayerTypes actor, PlayerTypes from, QuestTypes quest) const {
    ::String::Basic text;
    GameCore::Quests::Manager::Get().GetActiveQuestReward(actor, from, quest, text);
    return text;
}

} // namespace GameCore::Cache::Quests
#endif
