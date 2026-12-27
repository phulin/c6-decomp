#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Quest; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Quests::Logic { class BaseQuest; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/GetQuestDefinitions.hpp"
#include "GameCore/EraTypes.hpp"
#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Game/CreateComponentFunc.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/QuestTypes.hpp"
#include "GameCore/Quests/QuestData.hpp"
#include "String/Basic.hpp"
#include "uint.hpp"

namespace GameCore::Quests { class Manager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Quests::Manager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Quests::Manager &);
}

namespace GameCore::Quests {

class Manager : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Quests::Manager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Quests::Manager &);
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    FAutoArchiveClassContainer<GameCore::Quests::Manager> m_syncArchive;
    FAutoVariable<int, GameCore::Quests::Manager> m_iNumQuestsEverAssigned;
    FAutoVariable<eastl::vector<GameCore::Quests::QuestData, eastl::allocator>, GameCore::Quests::Manager> m_vCurrentQuestData;
    FAutoVariable<eastl::vector<GameCore::Quests::QuestData, eastl::allocator>, GameCore::Quests::Manager> m_vCompletedQuestData;
    GameCore::IndexList<std::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void> m_vpQuestLogic;
    GameCore::Message::Handle m_onPlayersMet;
    GameCore::Message::Handle m_onPlayerChangeEra;
    GameCore::Message::Handle m_onGameEraChanged;
public:
    // XP2 declaration 0x26a6e50
    static const GameCore::Quests::Manager & Get();
    // XP2 declaration 0x26a6e70
    static GameCore::Quests::Manager & Edit();
    // XP2 declaration 0x26a6e90
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x26a6f10
    static GameCore::Quests::Manager * CreateComponent();
    const GameCore::Game::Instance & GetParent() const;
    // XP2 declaration 0x26a8d10
    GameCore::Game::Instance & EditParent();
    // XP2 declaration 0x26a6f80
    Manager();
    // XP2 declaration 0x26a71e0
    // XP2 declaration 0x26a7260
    virtual ~Manager() = default;
    Manager(const GameCore::Quests::Manager &);
    GameCore::Quests::Manager & operator=(const GameCore::Quests::Manager &);
    // XP2 declaration 0x26a7280
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x26a7640
    virtual void Uninitialize();
    // XP2 declaration 0x26a7400
    virtual void Reset();
    // XP2 declaration 0x26a7710
    virtual void DoTurn();
    // XP2 declaration 0x26a77d0
    bool HasActiveQuestFromPlayer(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest) const;
    // XP2 declaration 0x26a7850
    int CountActiveQuestsFromPlayer(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer) const;
    // XP2 declaration 0x26a78c0
    void GetActiveQuestName(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, ::String::Basic & sText) const;
    // XP2 declaration 0x26a7a10
    void GetActiveQuestDescription(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, ::String::Basic & sText) const;
    // XP2 declaration 0x26a7b60
    void GetActiveQuestReward(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, ::String::Basic & sText) const;
    // XP2 declaration 0x2c958b0
    eastl::vector<GameCore::Quests::QuestData, eastl::allocator> & GetCurrentQuestData();
    const eastl::vector<GameCore::Quests::QuestData, eastl::allocator> & GetCurrentQuestData() const;
    const eastl::vector<GameCore::Quests::QuestData, eastl::allocator> & GetCompletedQuestData() const;
private:
    // XP2 declaration 0x26a7720
    void CleanupFinishedQuests();
    // XP2 declaration 0x26a7cb0
    void AttemptNewQuests(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor);
    // XP2 declaration 0x26a7460
    void SubscribeToSignals();
    // XP2 declaration 0x26a76c0
    void UnsubscribeFromSignals();
    // XP2 declaration 0x26a7fc0
    void OnPlayersMet(GameCore::Player::Instance * pFirstPlayer, GameCore::Player::Instance * pSecondPlayer);
    // XP2 declaration 0x26a80e0
    void OnPlayerChangeEra(GameCore::PlayerTypes ePlayer, GameCore::EraTypes eOldEra, GameCore::EraTypes eNewEra);
    // XP2 declaration 0x26a8030
    void OnGameEraChanged(GameCore::EraTypes eOldEra, GameCore::EraTypes eNewEra);
    // XP2 declaration 0x26a8510
    // XP2 declaration 0x26a85e0
    // XP2 declaration 0x26a86b0
    // XP2 declaration 0x26a8780
    // XP2 declaration 0x26a8850
    // XP2 declaration 0x26a8920
    // XP2 declaration 0x26a89f0
    // XP2 declaration 0x26a8ac0
    template<class MethodT0>
    void AllocateAndRegisterQuest(GameCore::QuestTypes q);
};

} // namespace GameCore::Quests
