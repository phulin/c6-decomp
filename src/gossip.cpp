#include "c6/gossip.hpp"
#include "c6/player_events.hpp"

#include "c6/spy_operations.hpp"
#include "c6/starting_grants.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::gossip {

// Linux XP2 RVA 0x2756a20
TurnVisibility::TurnVisibility() noexcept
    : turn(0), viewing(-1), viewed(-1), visibility(-1), source(-1), name(-1) {}

// Linux XP2 RVA 0x2756c90
TurnVisibility::TurnVisibility(const TurnVisibility&) noexcept = default;

// Linux XP2 RVA 0x29b3160
void TurnVisibility::SetTurn(Int value) noexcept { turn = static_cast<std::uint16_t>(value); }

// Linux XP2 RVA 0x29b3170
void TurnVisibility::SetViewingPlayer(Int value) noexcept { viewing = static_cast<std::int8_t>(value); }

// Linux XP2 RVA 0x29b3180
void TurnVisibility::SetViewedPlayer(Int value) noexcept { viewed = static_cast<std::int8_t>(value); }

// Linux XP2 RVA 0x29b3190
void TurnVisibility::SetVisibility(Int value) noexcept { visibility = static_cast<std::int8_t>(value); }

// Linux XP2 RVA 0x29b31a0
void TurnVisibility::SetSource(Int value) noexcept { source = static_cast<std::int8_t>(value); }

// Linux XP2 RVA 0x29b31b0
void TurnVisibility::SetSourceNameIndex(Int value) noexcept { name = value; }

// Linux XP2 RVA 0x2756fb0
Int TurnVisibility::GetTurn() const noexcept { return turn; }

// Linux XP2 RVA 0x2756fc0
Int TurnVisibility::GetViewingPlayer() const noexcept { return viewing; }

// Linux XP2 RVA 0x2756fd0
Int TurnVisibility::GetViewedPlayer() const noexcept { return viewed; }

// Linux XP2 RVA 0x2756e20
Int TurnVisibility::GetVisibility() const noexcept { return visibility; }

// Linux XP2 RVA 0x29b3130
Int TurnVisibility::GetSource() const noexcept { return source; }

// Linux XP2 RVA 0x29b3140
Int TurnVisibility::GetSourceNameIndex() const noexcept { return name; }

// Linux XP2 RVA 0x29b1e10
const TurnVisibility& Manager::GetMostRecent(Int viewing, Int viewed) const {
    if (viewing != viewed) {
        for (auto it = history.rbegin(); it != history.rend(); ++it) {
            if (it->GetViewingPlayer() == viewing && it->GetViewedPlayer() == viewed) return *it;
        }
    }
    return fallback;
}

// Linux XP2 RVA 0x29b1ef0
Int Manager::ChooseNewSource(Int viewing, Int origin) {
    auto* grants = contacts.game.grants;
    if (!grants) throw std::logic_error("Gossip requires the player's citizen name manager");
    return grants->GetNextCitizenNameIndex(viewing, origin);
}

// Linux XP2 RVA 0x29b1bb0
void Manager::AddTurnVisibility(TurnVisibility row) {
    const Int viewer = row.GetViewingPlayer(), target = row.GetViewedPlayer();
    const auto& previous = GetMostRecent(viewer, target);
    const Int source = row.GetSource();
    if (previous.GetSource() == source && previous.GetVisibility() == row.GetVisibility()) return;

    const contact::VisibilitySource* definition = nullptr;
    if (source != -1) {
        const auto& sources = contacts.sources;
        const auto it = std::ranges::find(sources, source, &contact::VisibilitySource::index);
        if (it == sources.end()) throw std::logic_error("Missing diplomatic visibility source");
        definition = &*it;
    }
    Int name;
    if (definition && definition->spy) {
        if (!spies) throw std::logic_error("Gossip requires the listening post roster");
        name = spies->GetSpyNameIndex(viewer, target);
        row.SetSourceNameIndex(name);
    } else {
        Int origin = 0;
        if (definition && (definition->tech || definition->trait)) {
            const auto& player = contacts.relations.player(viewer);
            for (const auto& addition : player.GetDynamicVisibility(source)) origin = addition.origin;
        }
        // Selection consumes a name even if the level will hide it.
        name = ChooseNewSource(viewer, origin);
    }
    if (row.GetVisibility() > 0) row.SetSourceNameIndex(name);
    history.push_back(row);
    if (changed || !contacts.game.GetSignals().diplomatic_visibility_changed.Empty()) {
        auto& game = contacts.game;
        const auto* first = game.GetPlayer(viewer);
        const auto* second = game.GetPlayer(target);
        game.GetSignals().diplomatic_visibility_changed.Emit(first, second);
        if (changed) changed(first, second);
    }
}

} // namespace c6::gossip

namespace c6::diplomacy {

// Linux XP2 RVA 0x2aad880
void PlayerDiplomacy::RecordVisibilityLevels(gossip::Manager& manager) const {
    const auto& game = manager.contacts.game;
    const auto& majors = game.GetAliveMajors();
    const auto end = majors.size();
    for (std::size_t i = 0; i < end; ++i) {
        const Int other = majors.at(i);
        if (player == other || !HasMet(other, manager.contacts.relations)) continue;
        gossip::TurnVisibility row;
        row.SetViewingPlayer(player);
        row.SetViewedPlayer(other);
        row.SetTurn(game.GetCurrentGameTurn());
        row.SetVisibility(GetVisibilityOn(other));
        row.SetSource(GetVisibilitySource(other));
        manager.AddTurnVisibility(row);
    }
}

} // namespace c6::diplomacy

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::Manager
// XP2 pending 0x29b13d0
const GameCore::Game::Gossip::Manager & c6::gossip::Manager::Get() {
    throw "TODO: reconstruct 0x29b13d0";
}
// XP2 pending 0x29b13f0
GameCore::Game::Gossip::Manager & c6::gossip::Manager::Edit() {
    throw "TODO: reconstruct 0x29b13f0";
}
// XP2 pending 0x29b1410
void c6::gossip::Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    throw "TODO: reconstruct 0x29b1410";
}
// XP2 pending 0x29b1490
GameCore::Game::Gossip::Manager * c6::gossip::Manager::CreateComponent() {
    throw "TODO: reconstruct 0x29b1490";
}
// XP2 pending 0x29b1500
c6::gossip::Manager::Manager() {
    throw "TODO: reconstruct 0x29b1500";
}
// XP2 pending 0x29b1890
c6::gossip::Manager::~Manager() {
    throw "TODO: reconstruct 0x29b1890";
}
// XP2 pending 0x29b18f0
c6::gossip::Manager::~Manager() {
    throw "TODO: reconstruct 0x29b18f0";
}
// XP2 pending 0x29b1910
void c6::gossip::Manager::Initialize(GameCore::Game::IInstance * pkParent) {
    throw "TODO: reconstruct 0x29b1910";
}
// XP2 pending 0x29b1aa0
void c6::gossip::Manager::Uninitialize() {
    throw "TODO: reconstruct 0x29b1aa0";
}
// XP2 pending 0x29b1b80
void c6::gossip::Manager::Reset() {
    throw "TODO: reconstruct 0x29b1b80";
}
// XP2 pending 0x29b25d0
void c6::gossip::Manager::AddGossipItem(GameCore::Game::Gossip::OccurrenceRef pkItem) {
    throw "TODO: reconstruct 0x29b25d0";
}
// XP2 pending 0x29b2c60
GameCore::Game::Gossip::Occurrence * c6::gossip::Manager::CreateOccurrence(GameCore::GossipTypes eType) {
    throw "TODO: reconstruct 0x29b2c60";
}
// XP2 pending 0x29b2c10
void c6::gossip::Manager::RegisterType(GameCore::GossipTypes eType, GameCore::Game::Gossip::CreateFunc * pCreate, GameCore::Game::Gossip::SubscribeToSignalsFunc * pSubscribe, GameCore::Game::Gossip::UnsubscribeFromSignalsFunc * pUnsubscribe) {
    throw "TODO: reconstruct 0x29b2c10";
}
// XP2 pending 0x29b1990
void c6::gossip::Manager::SubscribeToSignals() {
    throw "TODO: reconstruct 0x29b1990";
}
// XP2 pending 0x29b1ac0
void c6::gossip::Manager::UnsubscribeToSignals() {
    throw "TODO: reconstruct 0x29b1ac0";
}
// XP2 pending 0x29b1f60
void c6::gossip::Manager::OnTurnStart(const GameCore::Player::Instance *) {
    throw "TODO: reconstruct 0x29b1f60";
}
// XP2 pending 0x29b2670
void c6::gossip::Manager::ReportGossip(GameCore::Game::Gossip::OccurrenceRef pkItem) {
    throw "TODO: reconstruct 0x29b2670";
}
// XP2 pending 0x29b2420
void c6::gossip::Manager::SendGossip(GameCore::PlayerTypes ePlayer, const GameCore::Game::Gossip::OccurrenceRef pkItem) {
    throw "TODO: reconstruct 0x29b2420";
}
// XP2 pending 0x29b2840
bool c6::gossip::Manager::FormatGossip(Localization::String & result, const GameCore::Game::Gossip::OccurrenceRef pkItem, const GameCore::Game::Gossip::TurnVisibility & kVis) const {
    throw "TODO: reconstruct 0x29b2840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::TurnVisibility
// XP2 pending 0x29b38b0
AutoVariableString c6::gossip::TurnVisibility::toString() const {
    throw "TODO: reconstruct 0x29b38b0";
}
#endif // XP2 scaffold
