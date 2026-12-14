#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Game::Gossip {

class Manager : public GameCore::Game::Component::IInstance {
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
    virtual ~Manager();
    // XP2 declaration 0x29b1910
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
private:
    // XP2 declaration 0x29b1990
    void SubscribeToSignals();
public:
    // XP2 declaration 0x29b1aa0
    virtual void Uninitialize();
private:
    // XP2 declaration 0x29b1ac0
    void UnsubscribeToSignals();
public:
    // XP2 declaration 0x29b1b80
    virtual void Reset();
private:
    // XP2 declaration 0x29b1f60
    void OnTurnStart(const GameCore::Player::Instance *);
    // XP2 declaration 0x29b2420
    void SendGossip(GameCore::PlayerTypes ePlayer, const GameCore::Game::Gossip::OccurrenceRef pkItem);
public:
    // XP2 declaration 0x29b25d0
    void AddGossipItem(GameCore::Game::Gossip::OccurrenceRef pkItem);
private:
    // XP2 declaration 0x29b2670
    void ReportGossip(GameCore::Game::Gossip::OccurrenceRef pkItem);
    // XP2 declaration 0x29b2840
    // DWARF: bool FormatGossip(Localization::String & result, const GameCore::Game::Gossip::OccurrenceRef pkItem, const GameCore::Game::Gossip::TurnVisibility & kVis) const;
    bool FormatGossip(xp2::Type<"Localization::String"> & result, const GameCore::Game::Gossip::OccurrenceRef pkItem, const GameCore::Game::Gossip::TurnVisibility & kVis) const;
public:
    // XP2 declaration 0x29b2c10
    void RegisterType(GameCore::GossipTypes eType, GameCore::Game::Gossip::CreateFunc * pCreate, GameCore::Game::Gossip::SubscribeToSignalsFunc * pSubscribe, GameCore::Game::Gossip::UnsubscribeFromSignalsFunc * pUnsubscribe);
    // XP2 declaration 0x29b2c60
    GameCore::Game::Gossip::Occurrence * CreateOccurrence(GameCore::GossipTypes eType);
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Game::Gossip::Manager>"> m_syncArchive;  // 0x18
    GameCore::Game::Gossip::RegistrationMap m_kRegisteredHandlers;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_turnStartHandle;  // 0xd8
    GameCore::Game::Gossip::OccurrenceList m_queuedGossips;  // 0xe8
    xp2::Type<"GameCore::Game::Gossip::TurnVisibility"> m_emptyVisibility;  // 0x100
    GameCore::Game::Gossip::OccurrenceList m_gossipItems;  // 0x110
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::Gossip::TurnVisibility, eastl::allocator>, GameCore::Game::Gossip::Manager>"> m_turnVisibilities;  // 0x128
};

} // namespace xp2::GameCore::Game::Gossip
