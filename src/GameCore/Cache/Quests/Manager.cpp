#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Cache/Quests/Manager.hpp"
#include "au/GameCore/Cache/Quests/Manager.cpp.h"

namespace GameCore::Cache::Quests {



// Linux XP2 RVA 0x27f8ce0
void Manager::Initialize(const GameCore::Quests::Manager*, bool) {}

// Linux XP2 RVA 0x27f8cf0
void Manager::Fill(const GameCore::Quests::Manager*, QuestsManager::Reflection::Constants1*) {}

// Linux XP2 RVA 0x27f8d00
void Manager::Fill(const GameCore::Quests::Manager*, QuestsManager::Reflection::Variants1*, bool) {}

// Linux XP2 RVA 0x27f8d10
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x27f8d20
void Manager::Update(const GameCore::Quests::Manager*, bool, bool) {}

} // namespace GameCore::Cache::Quests

namespace GameCore::Cache::Quests {
Manager::Manager() {}
}

namespace GameCore::Cache::Quests {
Manager::~Manager() {}
}

namespace GameCore::Cache::Quests {

// Linux XP2 RVA 0x27f8d30
bool Manager::HasActiveQuestFromPlayer(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest) const {
    return GameCore::Quests::Manager::Get().HasActiveQuestFromPlayer(eActor, eFromPlayer, eQuest);
}

} // namespace GameCore::Cache::Quests
