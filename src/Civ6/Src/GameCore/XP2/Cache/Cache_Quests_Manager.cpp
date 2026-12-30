#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Quests_Manager.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"

namespace GameCore::Cache::Quests {

// Linux XP2 RVA 0x27f8d30
bool Manager::HasActiveQuestFromPlayer(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest) const {
    return GameCore::Quests::Manager::Get().HasActiveQuestFromPlayer(eActor, eFromPlayer, eQuest);
}

} // namespace GameCore::Cache::Quests

#ifdef _MSC_VER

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

namespace GameCore::Cache::Quests {

// Linux XP2 RVA 0x27f8cc0
Manager::Manager() {}

// Linux XP2 RVA 0x27f8ce0
void Manager::Initialize(const GameCore::Quests::Manager*, bool) {}

// Linux XP2 RVA 0x27f8d10
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x27f8d20
void Manager::Update(const GameCore::Quests::Manager*, bool, bool) {}

} // namespace GameCore::Cache::Quests

namespace GameCore::Cache::Quests {

void Manager::Fill(const GameCore::Quests::Manager*, QuestsManager::Reflection::Constants1*) {}

void Manager::Fill(const GameCore::Quests::Manager*, QuestsManager::Reflection::Variants1*, bool) {}

Manager::~Manager() {}

} // namespace GameCore::Cache::Quests
