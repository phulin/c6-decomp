#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"

#include <algorithm>

namespace Simulation::Visibility {
namespace {
constexpr Index sharing_event = 0x5a9a0329;
} // namespace

}

namespace GameCore::Map::Player::Visibility {

void Manager::propagate_shared(Simulation::Visibility::Id player, Simulation::Visibility::Id plot, Simulation::Visibility::State state, Simulation::Visibility::Index mask, bool first) {
    if (!AreVisibilityUpdateMessagesDisabled() && player == game_.local_observer)
        PropagateVisibilityChanges(player, plot, state, mask, first, -1, 0, Simulation::Visibility::no_source);
}

// Shared by a new grant and removal of the last blocker. Only the grant
// modifies detection. The transition compares the full sum before narrowing.
void Manager::install_sight(Instance& from, Instance& to, Change change) {
    if (!game_.map) return;
    const Simulation::Visibility::Id player = to.GetPlayerID();
    const auto size = static_cast<Simulation::Visibility::Id>(game_.map->GetPlotCount());
    for (Simulation::Visibility::Id plot = 0; plot < size; ++plot) {
        const bool first = to.GetRevealedState(plot) == Simulation::Visibility::State::unknown;
        const bool discover = first && from.GetRevealedState(plot) != Simulation::Visibility::State::unknown;
        if (discover) to.SetGroupRevealed(Simulation::Visibility::combined, plot, true);

        const Simulation::Visibility::Id amount = from.GetGroupVisibilityCount(Simulation::Visibility::own, plot);
        const Simulation::Visibility::Id before = to.GetGroupVisibilityCount(Simulation::Visibility::combined, plot);
        Simulation::Visibility::Id after = before;
        if (amount > 0) {
            after += amount;
            to.SetGroupVisibilityCount(Simulation::Visibility::combined, plot, after);
        }
        if (discover && resources) resources->UpdateRevealedAt(game_.map->GetPlot(plot), player);
        else if (discover && effects.update_revealed_at)
            effects.update_revealed_at(game_.map->GetPlot(plot), player);

        bool new_detection = false;
        if (change == Change::grant) {
            auto& layer = to.EditLayer(Simulation::Visibility::combined, hidden_layers_[0]);
            const Simulation::Visibility::Count hidden = from.EditLayer(Simulation::Visibility::own, hidden_layers_[0]).GetCount(plot);
            if (hidden > 0) {
                new_detection = layer.GetCount(plot) == 0;
                layer.ChangeCount(plot, hidden);
            }
        }
        if ((before > 0) != (after > 0)) {
            propagate_shared(player, plot, Simulation::Visibility::State::visible, 0xff, first);
            if (discovery) ViewPlotContents(player, plot, -1, first, Simulation::Visibility::State::visible, Simulation::Visibility::no_source);
            else if (effects.view_plot_contents)
                effects.view_plot_contents(player, plot, -1, first, Simulation::Visibility::State::visible, Simulation::Visibility::no_source);
            continue;
        }
        if (new_detection) propagate_shared(player, plot, to.GetRevealedState(plot), 0x80, false);
        if (discover && after == 0) {
            const Simulation::Visibility::State state = to.GetRevealedState(plot);
            propagate_shared(player, plot, state, 0xff, false);
            // For a grant the native visitor receives the zero count in r9d.
            const Simulation::Visibility::State reported = change == Change::grant ? Simulation::Visibility::State::unknown : state;
            if (discovery) ViewPlotContents(player, plot, -1, true, reported, Simulation::Visibility::no_source);
            else if (effects.view_plot_contents)
                effects.view_plot_contents(player, plot, -1, true, reported, Simulation::Visibility::no_source);
        }
    }
}

// Linux XP2 RVA 0x2bc3f90
bool Manager::AddOutgoingVisibility(Simulation::Visibility::Id source, Simulation::Visibility::Id recipient) {
    if (!IsValid(recipient) || !IsValid(source)) return false;
    auto& to = EditVisibility(recipient);
    auto& from = EditVisibility(source);
    if (!from.AddOutgoingVisibility(recipient) || from.HasOutgoingVisibilityBlocker(recipient)) return false;
    if (effects.report_block) effects.report_block(Simulation::Visibility::sharing_event, true);
    install_sight(from, to, Change::grant);
    if (effects.report_block) effects.report_block(Simulation::Visibility::sharing_event, false);
    return false;
}

void Manager::withdraw_sight(Instance& from, Instance& to, Change change) {
    if (!game_.map) return;
    const auto size = static_cast<Simulation::Visibility::Id>(game_.map->GetPlotCount());
    for (Simulation::Visibility::Id plot = 0; plot < size; ++plot) {
        const Simulation::Visibility::Id amount = from.GetGroupVisibilityCount(Simulation::Visibility::own, plot);
        const Simulation::Visibility::Id before = to.GetGroupVisibilityCount(Simulation::Visibility::combined, plot);
        Simulation::Visibility::Id after = before;
        if (amount > 0) {
            after = std::max(0, before - amount);
            to.SetGroupVisibilityCount(Simulation::Visibility::combined, plot, after);
        }
        bool had_detection = false;
        if (change == Change::grant) {
            auto& layer = to.EditLayer(Simulation::Visibility::combined, hidden_layers_[0]);
            const Simulation::Visibility::Count hidden = from.EditLayer(Simulation::Visibility::own, hidden_layers_[0]).GetCount(plot);
            if (hidden > 0) {
                had_detection = layer.GetCount(plot) > 0;
                if (layer.ChangeCount(plot, -hidden) < 0) layer.SetCount(plot, 0);
            }
        }
        const bool changed = (before > 0) != (after > 0);
        // Removing any positive detection contribution can request a refresh,
        // even when another source still detects hidden units on this plot.
        if (changed || had_detection)
            propagate_shared(to.GetPlayerID(), plot, to.GetRevealedState(plot), changed ? 0xff : 0x80, false);
    }
}

// Linux XP2 RVA 0x2bc43c0
bool Manager::RemoveOutgoingVisibility(Simulation::Visibility::Id source, Simulation::Visibility::Id recipient) {
    if (!IsValid(recipient) || !IsValid(source)) return false;
    auto& to = EditVisibility(recipient);
    auto& from = EditVisibility(source);
    if (!from.RemoveOutgoingVisibility(recipient) || from.HasOutgoingVisibilityBlocker(recipient)) return false;
    if (effects.report_block) effects.report_block(Simulation::Visibility::sharing_event, true);
    withdraw_sight(from, to, Change::grant);
    if (effects.report_block) effects.report_block(Simulation::Visibility::sharing_event, false);
    return false;
}

// Linux XP2 RVA 0x2bc48b0
const std::vector<Simulation::Visibility::PlayerCount>& Manager::GetOutgoingVisibilityBlockers(Simulation::Visibility::Id player) const {
    static const std::vector<Simulation::Visibility::PlayerCount> empty;
    return IsValid(player) ? GetVisibility(player).GetOutgoingVisibilityBlockers() : empty;
}

// Linux XP2 RVA 0x2bc4950
bool Manager::AddOutgoingVisibilityBlocker(Simulation::Visibility::Id source, Simulation::Visibility::Id recipient) {
    if (!IsValid(recipient) || !IsValid(source)) return false;
    auto& to = EditVisibility(recipient);
    auto& from = EditVisibility(source);
    if (from.AddOutgoingVisibilityBlocker(recipient) && from.HasOutgoingVisibilityTo(recipient))
        withdraw_sight(from, to, Change::blocker);
    return false;
}

// Linux XP2 RVA 0x2bc4ae0
bool Manager::RemoveOutgoingVisibilityBlocker(Simulation::Visibility::Id source, Simulation::Visibility::Id recipient) {
    if (!IsValid(recipient) || !IsValid(source)) return false;
    auto& to = EditVisibility(recipient);
    auto& from = EditVisibility(source);
    if (from.RemoveOutgoingVisibilityBlocker(recipient) && from.HasOutgoingVisibilityTo(recipient))
        install_sight(from, to, Change::blocker);
    return false;
}

// Linux XP2 RVA 0x2bc5570
Simulation::Visibility::Index Instance::GetLayerCount() const {
    return static_cast<Simulation::Visibility::Index>(layers_[Simulation::Visibility::own].size());
}

// Linux XP2 RVA 0x2bc5930
Simulation::Visibility::Index Instance::GetLayerIndexID(Simulation::Visibility::Index index) const {
    return index < layers_[Simulation::Visibility::own].size() ? layers_[Simulation::Visibility::own][index].id : UINT32_MAX;
}

// Linux XP2 RVA 0x2bc5070
Simulation::Visibility::Index Manager::GetLayerCount() const {
    return GetVisibility(1000).GetLayerCount();
}

// Linux XP2 RVA 0x2bc5090
Simulation::Visibility::Index Manager::GetLayerIndexID(Simulation::Visibility::Index index) const {
    return GetVisibility(1000).GetLayerIndexID(index);
}

// Linux XP2 RVA 0x2bc4670
void Manager::RecalculateOutgoingVisibility() {
    if (!game_.map) return;
    const Simulation::Visibility::Index size = game_.map->GetPlotCount();
    for (Simulation::Visibility::Id player : game_.lists.ever_alive) {
        if (!IsValid(player)) continue;
        auto& view = EditVisibility(player);
        // The loop always clears the same hidden layer. Ordinary combined
        // counts survive this pass and accumulate on repeated calls.
        for (Simulation::Visibility::Index i = 0; i < view.GetLayerCount(); ++i)
            view.AddLayer(Simulation::Visibility::combined, hidden_layers_[0]).Clear(0);
    }
    for (Simulation::Visibility::Id player : game_.lists.ever_alive) {
        if (!IsValid(player)) continue;
        auto& from = EditVisibility(player);
        for (const auto& recipient : from.GetOutgoingVisibility()) {
            if (from.HasOutgoingVisibilityBlocker(recipient.player)) continue;
            auto& to = EditVisibility(recipient.player);
            for (Simulation::Visibility::Index plot = 0; plot < size; ++plot) {
                to.ChangeGroupVisibilityCount(Simulation::Visibility::combined, plot, from.GetGroupVisibilityCount(Simulation::Visibility::own, plot));
                auto& layer = to.EditLayer(Simulation::Visibility::combined, hidden_layers_[0]);
                layer.ChangeCount(plot, from.EditLayer(Simulation::Visibility::own, hidden_layers_[0]).GetCount(plot));
            }
        }
    }
}

// Linux XP2 RVA 0x2bc4e10
bool Manager::IsVisibleToAnyHuman(Simulation::Visibility::Id plot) const {
    for (Simulation::Visibility::Id player : game_.lists.alive)
        if (game_.config.slots.at(player).IsHuman() && GetVisibility(player).GetVisibilityCount(plot) > 0)
            return true;
    return false;
}

// Linux XP2 RVA 0x2c91f20
bool Manager::IsVisibleToAnyHuman(Simulation::Visibility::Id x, Simulation::Visibility::Id y) const {
    return IsVisibleToAnyHuman(static_cast<Simulation::Visibility::Id>(width_ * static_cast<Simulation::Visibility::Index>(y) + static_cast<Simulation::Visibility::Index>(x)));
}

// Linux XP2 RVA 0x2da30f0
bool Manager::IsVisibleToAnyHuman(Simulation::PlotCoord coord) const {
    return IsVisibleToAnyHuman(static_cast<Simulation::Visibility::Id>(width_ * static_cast<Simulation::Visibility::Index>(coord.y) + static_cast<Simulation::Visibility::Index>(coord.x)));
}

// Linux XP2 RVA 0x2bc4f20
bool Manager::IsVisibleToPlayerOfCivLevel(Simulation::Visibility::Id plot, Simulation::Visibility::Index level) const {
    constexpr Simulation::Visibility::Index minor = 0xc2577075;
    for (Simulation::Visibility::Id player : game_.lists.alive) {
        const auto actual = game_.config.slots.at(player).level;
        if ((level == Simulation::Initialization::major || level == minor) && actual == Simulation::Initialization::barbarian) continue;
        if (level == Simulation::Initialization::major && actual == minor) continue;
        if (GetVisibility(player).GetVisibilityCount(plot) > 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bc4ff0
bool Manager::IsVisibleToNonOwner(const Simulation::TurnUnit* unit) const {
    if (!unit) return false;
    for (Simulation::Visibility::Id player : game_.lists.alive)
        if (player != unit->movement.owner && GetVisibility(player).IsVisible(unit)) return true;
    return false;
}

} // namespace GameCore::Map::Player::Visibility

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aa070
bool AllianceGrantSharedVis::Initialize(const Simulation::Requirements::Object& modifier_owner) {
    owner = modifier_owner;
    return true;
}

// Linux XP2 RVA 0x23aa0d0
bool AllianceGrantSharedVis::Apply(Simulation::Visibility::Id first, Simulation::Visibility::Id second, const GameCore::Game::DiplomaticRelations& game) {
    if (game.GetAlliesShareVisFlag()) {
        manager.AddOutgoingVisibility(first, second);
        manager.AddOutgoingVisibility(second, first);
    }
    return true;
}

// Linux XP2 RVA 0x23aa150
bool AllianceGrantSharedVis::Remove(Simulation::Visibility::Id first, Simulation::Visibility::Id second, const GameCore::Game::DiplomaticRelations& game) {
    if (game.GetAlliesShareVisFlag()) {
        manager.RemoveOutgoingVisibility(first, second);
        manager.RemoveOutgoingVisibility(second, first);
    }
    return true;
}

// Linux XP2 RVA 0x23a59c0
bool AdjustPlayerAllAlliancesProvideSharedVis::Initialize(std::optional<bool> share_vis) {
    share = share_vis.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23a5a20
bool AdjustPlayerAllAlliancesProvideSharedVis::Apply(GameCore::Player::Diplomacy& player) {
    player.shared_visibility = share;
    return true;
}

// Linux XP2 RVA 0x23a5a40
bool AdjustPlayerAllAlliancesProvideSharedVis::Remove(GameCore::Player::Diplomacy& player) {
    player.shared_visibility = !share;
    return true;
}

} // namespace GameEffects::Effects
