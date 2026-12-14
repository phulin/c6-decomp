#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Quests {

class Manager {
public:
    // XP2 declaration 0x27f8cc0
    Manager();
    // XP2 declaration 0x27f8cd0
    ~Manager();
    // XP2 declaration 0x27f8ce0
    void Initialize(const GameCore::Quests::Manager * pkQuestsManager, bool bInitailizeChildObjects);
    // XP2 declaration 0x27f8cf0
    // DWARF: static void Fill(const GameCore::Quests::Manager * pkQuestsManager, GameCore::QuestsManager::Reflection::Constants1 * pkData);
    static void Fill(const GameCore::Quests::Manager * pkQuestsManager, xp2::Type<"GameCore::QuestsManager::Reflection::Constants1"> * pkData);
    // XP2 declaration 0x27f8d00
    // DWARF: static void Fill(const GameCore::Quests::Manager * pkQuestsManager, GameCore::QuestsManager::Reflection::Variants1 * pkData, bool bOnlyChanged);
    static void Fill(const GameCore::Quests::Manager * pkQuestsManager, xp2::Type<"GameCore::QuestsManager::Reflection::Variants1"> * pkData, bool bOnlyChanged);
    // XP2 declaration 0x27f8d10
    void Uninitialize();
    // XP2 declaration 0x27f8d20
    void Update(const GameCore::Quests::Manager * pkQuestsManager, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27f8d30
    bool HasActiveQuestFromPlayer(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest) const;
    // XP2 declaration 0x27f8d60
    String::Basic GetActiveQuestName(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest) const;
    // XP2 declaration 0x27f8db0
    String::Basic GetActiveQuestDescription(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest) const;
    // XP2 declaration 0x27f8e00
    String::Basic GetActiveQuestReward(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest) const;
private:
    xp2::Type<"GameCore::QuestsManager::Reflection::Constants1"> m_kConstants;  // 0x0
    xp2::Type<"GameCore::QuestsManager::Reflection::Variants1"> m_kVariants;  // 0x1
};

} // namespace xp2::GameCore::Cache::Quests
