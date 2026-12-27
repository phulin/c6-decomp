#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Game::Gossip { class Manager; }
namespace GameCore::Game::Gossip { struct Occurrence; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Player { class Instance; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/DiplomaticSourceTypes.hpp"
#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Game/CreateComponentFunc.hpp"
#include "GameCore/Game/Gossip/CreateFunc.hpp"
#include "GameCore/Game/Gossip/OccurrenceList.hpp"
#include "GameCore/Game/Gossip/OccurrenceRef.hpp"
#include "GameCore/Game/Gossip/RegistrationMap.hpp"
#include "GameCore/Game/Gossip/SubscribeToSignalsFunc.hpp"
#include "GameCore/Game/Gossip/TurnVisibility.hpp"
#include "GameCore/Game/Gossip/UnsubscribeFromSignalsFunc.hpp"
#include "GameCore/GossipTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::Gossip::Manager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::Gossip::Manager &);
}

namespace GameCore::Game::Gossip {

class Manager : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::Gossip::Manager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::Gossip::Manager &);
    friend class GameCore::Cache::Game::Gossip::Manager;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    FAutoArchiveClassContainer<GameCore::Game::Gossip::Manager> m_syncArchive;
    GameCore::Game::Gossip::RegistrationMap m_kRegisteredHandlers;
    GameCore::Message::Handle m_turnStartHandle;
    GameCore::Game::Gossip::OccurrenceList m_queuedGossips;
    GameCore::Game::Gossip::TurnVisibility m_emptyVisibility;
    GameCore::Game::Gossip::OccurrenceList m_gossipItems;
    FAutoVariable<eastl::vector<GameCore::Game::Gossip::TurnVisibility, eastl::allocator>, GameCore::Game::Gossip::Manager> m_turnVisibilities;
public:
    // XP2 declaration 0x29b13d0
    static const GameCore::Game::Gossip::Manager & Get();
    // XP2 declaration 0x29b13f0
    static GameCore::Game::Gossip::Manager & Edit();
    // XP2 declaration 0x29b1410
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x29b1490
    static GameCore::Game::Gossip::Manager * CreateComponent();
    // XP2 declaration 0x29b1500
    Manager();
    // XP2 declaration 0x29b1890
    // XP2 declaration 0x29b18f0
    virtual ~Manager() = default;
    // XP2 declaration 0x29b1910
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x29b1aa0
    virtual void Uninitialize();
    // XP2 declaration 0x29b1b80
    virtual void Reset();
    // XP2 declaration 0x29b1bb0
    void AddTurnVisibility(GameCore::Game::Gossip::TurnVisibility kTurnRecord);
    // XP2 declaration 0x29b1e10
    const GameCore::Game::Gossip::TurnVisibility & GetMostRecent(GameCore::PlayerTypes eViewingPlayer, GameCore::PlayerTypes eViewedPlayer) const;
    // XP2 declaration 0x29b25d0
    void AddGossipItem(GameCore::Game::Gossip::OccurrenceRef pkItem);
    // XP2 declaration 0x29b2c60
    GameCore::Game::Gossip::Occurrence * CreateOccurrence(GameCore::GossipTypes eType);
    // XP2 declaration 0x29b2c10
    void RegisterType(GameCore::GossipTypes eType, GameCore::Game::Gossip::CreateFunc * pCreate, GameCore::Game::Gossip::SubscribeToSignalsFunc * pSubscribe, GameCore::Game::Gossip::UnsubscribeFromSignalsFunc * pUnsubscribe);
private:
    // XP2 declaration 0x29b1990
    void SubscribeToSignals();
    // XP2 declaration 0x29b1ac0
    void UnsubscribeToSignals();
    // XP2 declaration 0x29b1f60
    void OnTurnStart(const GameCore::Player::Instance *);
    // XP2 declaration 0x29b2670
    void ReportGossip(GameCore::Game::Gossip::OccurrenceRef pkItem);
    // XP2 declaration 0x29b2420
    void SendGossip(GameCore::PlayerTypes ePlayer, const GameCore::Game::Gossip::OccurrenceRef pkItem);
    // XP2 declaration 0x29b2840
    bool FormatGossip(Localization::String & result, const GameCore::Game::Gossip::OccurrenceRef pkItem, const GameCore::Game::Gossip::TurnVisibility & kVis) const;
    // XP2 declaration 0x29b1ef0
    int ChooseNewSource(GameCore::PlayerTypes ePlayer, GameCore::DiplomaticSourceTypes eSourceType);
};

} // namespace GameCore::Game::Gossip
