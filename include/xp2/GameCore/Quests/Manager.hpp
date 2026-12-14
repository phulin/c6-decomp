#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Quests {

class Manager : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x26a6f10
    static GameCore::Quests::Manager * CreateComponent();
    // XP2 declaration 0x26a71e0
    // XP2 declaration 0x26a7260
    virtual ~Manager();
    // XP2 declaration 0x26a78c0
    void GetActiveQuestName(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, String::Basic & sText) const;
    // XP2 declaration 0x26a7a10
    void GetActiveQuestDescription(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, String::Basic & sText) const;
    // XP2 declaration 0x26a7b60
    void GetActiveQuestReward(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, String::Basic & sText) const;
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Quests::Manager>"> m_syncArchive;  // 0x18
    xp2::Type<"FAutoVariable<int, GameCore::Quests::Manager>"> m_iNumQuestsEverAssigned;  // 0xb0
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Quests::QuestData, eastl::allocator>, GameCore::Quests::Manager>"> m_vCurrentQuestData;  // 0xc8
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Quests::QuestData, eastl::allocator>, GameCore::Quests::Manager>"> m_vCompletedQuestData;  // 0xf8
    xp2::Type<"GameCore::QuestIndexList<std::unique_ptr<Logic::BaseQuest> >"> m_vpQuestLogic;  // 0x128
    xp2::Type<"GameCore::Message::Handle"> m_onPlayersMet;  // 0x148
    xp2::Type<"GameCore::Message::Handle"> m_onPlayerChangeEra;  // 0x158
    xp2::Type<"GameCore::Message::Handle"> m_onGameEraChanged;  // 0x168
};

} // namespace xp2::GameCore::Quests
