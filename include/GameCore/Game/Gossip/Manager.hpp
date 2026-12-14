#pragma once

#include "Localization/String.hpp"

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Player/Diplomacy/Contact.hpp"

namespace c6::spy_operations { struct World; }

namespace c6::gossip {
using diplomacy::Int;

class TurnVisibility {
public:
    TurnVisibility() noexcept;
    TurnVisibility(const TurnVisibility&) noexcept;
    TurnVisibility& operator=(const TurnVisibility&) = default;
    bool operator==(const TurnVisibility&) const = default;
    void SetTurn(Int) noexcept;
    void SetViewingPlayer(Int) noexcept;
    void SetViewedPlayer(Int) noexcept;
    void SetVisibility(Int) noexcept;
    void SetSource(Int) noexcept;
    void SetSourceNameIndex(Int) noexcept;
    [[nodiscard]] Int GetTurn() const noexcept;
    [[nodiscard]] Int GetViewingPlayer() const noexcept;
    [[nodiscard]] Int GetViewedPlayer() const noexcept;
    [[nodiscard]] Int GetVisibility() const noexcept;
    [[nodiscard]] Int GetSource() const noexcept;
    [[nodiscard]] Int GetSourceNameIndex() const noexcept;

private:
    std::uint16_t turn;
    std::int8_t viewing, viewed, visibility, source;
    Int name;

public:
    // XP2 declaration 0x29b38b0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

struct Manager {
    contact::Manager& contacts;
    TurnVisibility fallback{};
    std::vector<TurnVisibility> history{};
    const spy_operations::World* spies = nullptr;
    std::function<void(const initialization::Player*, const initialization::Player*)> changed{};

    [[nodiscard]] const TurnVisibility& GetMostRecent(Int viewing, Int viewed) const;
    Int ChooseNewSource(Int viewing, Int origin);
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

} // namespace c6::gossip
