#pragma once

#include "Localization/String.hpp"
#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/Game/Gossip/RegistrationEntry.hpp"
#include <EASTL/list.h>
#include <unordered_map>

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

struct Manager : GameCore::Game::Component::IInstance {
    Manager();
    explicit Manager(Simulation::Contact::Manager&);
    ~Manager() override;
    static const Manager* Get(const Simulation::Components::Game&);
    static Manager* Edit(Simulation::Components::Game&);
    static void RegisterComponent(Simulation::Components::Game&, const char*, GameCore::Game::CreateComponentFunc);
    static std::unique_ptr<Manager> CreateComponent();
    void Initialize(GameCore::Game::IInstance*) override;
    void SubscribeToSignals();
    void Uninitialize() override;
    void UnsubscribeToSignals();
    virtual void Reset();

    Simulation::Contact::Manager* contacts = nullptr;
    std::uint64_t archive_id = UINT32_MAX;
    std::shared_ptr<GameCore::Message::ISignal> turn_start_endpoint;
    GameCore::Message::Handle turn_start;
    std::unordered_map<GameCore::GossipTypes, RegistrationEntry> m_kRegisteredHandlers;
    OccurrenceList queued, items;
    TurnVisibility fallback{};
    std::vector<TurnVisibility> history{};
    const GameCore::Rules::Espionage::Shared::Instance* spies = nullptr;
    std::function<void(const GameCore::Player::Instance*, const GameCore::Player::Instance*)> changed{};

    [[nodiscard]] const TurnVisibility& GetMostRecent(Simulation::Gossip::Int viewing, Simulation::Gossip::Int viewed) const;
    Simulation::Gossip::Int ChooseNewSource(Simulation::Gossip::Int viewing, Simulation::Gossip::Int origin);
    void AddTurnVisibility(TurnVisibility);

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
    void RegisterType(GameCore::GossipTypes eType, GameCore::Game::Gossip::CreateFunc * pCreate, GameCore::Game::Gossip::SubscribeToSignalsFunc * pSubscribe, GameCore::Game::Gossip::UnsubscribeFromSignalsFunc * pUnsubscribe);
    GameCore::Game::Gossip::Occurrence * CreateOccurrence(GameCore::GossipTypes eType);
};

} // namespace GameCore::Game::Gossip
