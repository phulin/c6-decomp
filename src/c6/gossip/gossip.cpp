#include "c6/gossip/gossip.hpp"
#include "c6/initialization/player_events.hpp"

#include "c6/spy_operations.hpp"
#include "c6/initialization/starting_grants.hpp"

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
