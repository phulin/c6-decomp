#pragma once

#include "Localization/String.hpp"

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Player/Diplomacy/Contact.hpp"

namespace GameCore::Rules::Espionage::Shared { struct Instance; }

namespace Simulation::Gossip {
using Diplomacy::Int;

}

namespace GameCore::Game::Gossip {

class TurnVisibility {
public:
    TurnVisibility() noexcept;
    TurnVisibility(const TurnVisibility&) noexcept;
    TurnVisibility& operator=(const TurnVisibility&) = default;
    bool operator==(const TurnVisibility&) const = default;
    void SetTurn(Simulation::Gossip::Int) noexcept;
    void SetViewingPlayer(Simulation::Gossip::Int) noexcept;
    void SetViewedPlayer(Simulation::Gossip::Int) noexcept;
    void SetVisibility(Simulation::Gossip::Int) noexcept;
    void SetSource(Simulation::Gossip::Int) noexcept;
    void SetSourceNameIndex(Simulation::Gossip::Int) noexcept;
    [[nodiscard]] Simulation::Gossip::Int GetTurn() const noexcept;
    [[nodiscard]] Simulation::Gossip::Int GetViewingPlayer() const noexcept;
    [[nodiscard]] Simulation::Gossip::Int GetViewedPlayer() const noexcept;
    [[nodiscard]] Simulation::Gossip::Int GetVisibility() const noexcept;
    [[nodiscard]] Simulation::Gossip::Int GetSource() const noexcept;
    [[nodiscard]] Simulation::Gossip::Int GetSourceNameIndex() const noexcept;

private:
    std::uint16_t turn;
    std::int8_t viewing, viewed, visibility, source;
    Simulation::Gossip::Int name;

public:
    // XP2 declaration 0x29b38b0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

struct Manager {
    Simulation::Contact::Manager& contacts;
    TurnVisibility fallback{};
    std::vector<TurnVisibility> history{};
    const GameCore::Rules::Espionage::Shared::Instance* spies = nullptr;
    std::function<void(const GameCore::Player::Instance*, const GameCore::Player::Instance*)> changed{};

    [[nodiscard]] const TurnVisibility& GetMostRecent(Simulation::Gossip::Int viewing, Simulation::Gossip::Int viewed) const;
    Simulation::Gossip::Int ChooseNewSource(Simulation::Gossip::Int viewing, Simulation::Gossip::Int origin);
    void AddTurnVisibility(TurnVisibility);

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
    static void Construct();
    // XP2 declaration 0x29b1890
    // XP2 declaration 0x29b18f0
    void Destruct();
    // XP2 declaration 0x29b1910
    void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x29b1990
    void SubscribeToSignals();
    // XP2 declaration 0x29b1aa0
    void Uninitialize();
    // XP2 declaration 0x29b1ac0
    void UnsubscribeToSignals();
    // XP2 declaration 0x29b1b80
    void Reset();
    // XP2 declaration 0x29b1f60
    void OnTurnStart(const GameCore::Player::Instance *);
    // XP2 declaration 0x29b2420
    void SendGossip(GameCore::PlayerTypes ePlayer, const GameCore::Game::Gossip::OccurrenceRef pkItem);
    // XP2 declaration 0x29b25d0
    void AddGossipItem(GameCore::Game::Gossip::OccurrenceRef pkItem);
    // XP2 declaration 0x29b2670
    void ReportGossip(GameCore::Game::Gossip::OccurrenceRef pkItem);
    // XP2 declaration 0x29b2840
    // DWARF: bool FormatGossip(Localization::String & result, const GameCore::Game::Gossip::OccurrenceRef pkItem, const GameCore::Game::Gossip::TurnVisibility & kVis) const;
    bool FormatGossip(Localization::String & result, const GameCore::Game::Gossip::OccurrenceRef pkItem, const GameCore::Game::Gossip::TurnVisibility & kVis) const;
    // XP2 declaration 0x29b2c10
    void RegisterType(GameCore::GossipTypes eType, GameCore::Game::Gossip::CreateFunc * pCreate, GameCore::Game::Gossip::SubscribeToSignalsFunc * pSubscribe, GameCore::Game::Gossip::UnsubscribeFromSignalsFunc * pUnsubscribe);
    // XP2 declaration 0x29b2c60
    GameCore::Game::Gossip::Occurrence * CreateOccurrence(GameCore::GossipTypes eType);
};

} // namespace GameCore::Game::Gossip
