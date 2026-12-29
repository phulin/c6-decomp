#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Quests { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_QuestsManager_Reflection.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Cache::Quests {

class Manager {
protected:
    GameCore::QuestsManager::Reflection::Constants1 m_kConstants;
    GameCore::QuestsManager::Reflection::Variants1 m_kVariants;
public:
    // XP2 declaration 0x27f8cc0
    Manager();
    // XP2 declaration 0x27f8cd0
    ~Manager();
    // XP2 declaration 0x27f8ce0
    void Initialize(const GameCore::Quests::Manager * pkQuestsManager, bool bInitailizeChildObjects);
    // XP2 declaration 0x27f8d10
    void Uninitialize();
    // XP2 declaration 0x27f8d20
    void Update(const GameCore::Quests::Manager * pkQuestsManager, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27f8d30
    bool HasActiveQuestFromPlayer(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest) const;
    // XP2 declaration 0x27f8d60
    ::String::Basic GetActiveQuestName(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest) const;
    // XP2 declaration 0x27f8db0
    ::String::Basic GetActiveQuestDescription(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest) const;
    // XP2 declaration 0x27f8e00
    ::String::Basic GetActiveQuestReward(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest) const;
    // XP2 declaration 0x27f8cf0
    static void Fill(const GameCore::Quests::Manager * pkQuestsManager, GameCore::QuestsManager::Reflection::Constants1 * pkData);
    // XP2 declaration 0x27f8d00
    static void Fill(const GameCore::Quests::Manager * pkQuestsManager, GameCore::QuestsManager::Reflection::Variants1 * pkData, bool bOnlyChanged);
};

} // namespace GameCore::Cache::Quests

#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"

namespace GameCore::Cache::Quests {
inline void Manager::Fill(const GameCore::Quests::Manager*, QuestsManager::Reflection::Constants1*) {}
}
namespace GameCore::Cache::Quests {
inline void Manager::Fill(const GameCore::Quests::Manager*, QuestsManager::Reflection::Variants1*, bool) {}
}

namespace GameCore::Cache::Quests {
inline Manager::~Manager() {}
}
