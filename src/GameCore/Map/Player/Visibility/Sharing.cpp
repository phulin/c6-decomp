#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"

#include <algorithm>

namespace c6::visibility {
namespace {
constexpr Index sharing_event = 0x5a9a0329;
} // namespace

void Manager::propagate_shared(Id player, Id plot, State state, Index mask, bool first) {
    if (!AreVisibilityUpdateMessagesDisabled() && player == game_.local_observer)
        PropagateVisibilityChanges(player, plot, state, mask, first, -1, 0, no_source);
}

// Shared by a new grant and removal of the last blocker. Only the grant
// modifies detection. The transition compares the full sum before narrowing.
void Manager::install_sight(Instance& from, Instance& to, Change change) {
    if (!game_.map) return;
    const Id player = to.GetPlayerID();
    const auto size = static_cast<Id>(game_.map->GetPlotCount());
    for (Id plot = 0; plot < size; ++plot) {
        const bool first = to.GetRevealedState(plot) == State::unknown;
        const bool discover = first && from.GetRevealedState(plot) != State::unknown;
        if (discover) to.SetGroupRevealed(combined, plot, true);

        const Id amount = from.GetGroupVisibilityCount(own, plot);
        const Id before = to.GetGroupVisibilityCount(combined, plot);
        Id after = before;
        if (amount > 0) {
            after += amount;
            to.SetGroupVisibilityCount(combined, plot, after);
        }
        if (discover && resources) resources->UpdateRevealedAt(game_.map->GetPlot(plot), player);
        else if (discover && effects.update_revealed_at)
            effects.update_revealed_at(game_.map->GetPlot(plot), player);

        bool new_detection = false;
        if (change == Change::grant) {
            auto& layer = to.EditLayer(combined, hidden_layers_[0]);
            const Count hidden = from.EditLayer(own, hidden_layers_[0]).GetCount(plot);
            if (hidden > 0) {
                new_detection = layer.GetCount(plot) == 0;
                layer.ChangeCount(plot, hidden);
            }
        }
        if ((before > 0) != (after > 0)) {
            propagate_shared(player, plot, State::visible, 0xff, first);
            if (discovery) ViewPlotContents(player, plot, -1, first, State::visible, no_source);
            else if (effects.view_plot_contents)
                effects.view_plot_contents(player, plot, -1, first, State::visible, no_source);
            continue;
        }
        if (new_detection) propagate_shared(player, plot, to.GetRevealedState(plot), 0x80, false);
        if (discover && after == 0) {
            const State state = to.GetRevealedState(plot);
            propagate_shared(player, plot, state, 0xff, false);
            // For a grant the native visitor receives the zero count in r9d.
            const State reported = change == Change::grant ? State::unknown : state;
            if (discovery) ViewPlotContents(player, plot, -1, true, reported, no_source);
            else if (effects.view_plot_contents)
                effects.view_plot_contents(player, plot, -1, true, reported, no_source);
        }
    }
}

// Linux XP2 RVA 0x2bc3f90
bool Manager::AddOutgoingVisibility(Id source, Id recipient) {
    if (!IsValid(recipient) || !IsValid(source)) return false;
    auto& to = EditVisibility(recipient);
    auto& from = EditVisibility(source);
    if (!from.AddOutgoingVisibility(recipient) || from.HasOutgoingVisibilityBlocker(recipient)) return false;
    if (effects.report_block) effects.report_block(sharing_event, true);
    install_sight(from, to, Change::grant);
    if (effects.report_block) effects.report_block(sharing_event, false);
    return false;
}

void Manager::withdraw_sight(Instance& from, Instance& to, Change change) {
    if (!game_.map) return;
    const auto size = static_cast<Id>(game_.map->GetPlotCount());
    for (Id plot = 0; plot < size; ++plot) {
        const Id amount = from.GetGroupVisibilityCount(own, plot);
        const Id before = to.GetGroupVisibilityCount(combined, plot);
        Id after = before;
        if (amount > 0) {
            after = std::max(0, before - amount);
            to.SetGroupVisibilityCount(combined, plot, after);
        }
        bool had_detection = false;
        if (change == Change::grant) {
            auto& layer = to.EditLayer(combined, hidden_layers_[0]);
            const Count hidden = from.EditLayer(own, hidden_layers_[0]).GetCount(plot);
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
bool Manager::RemoveOutgoingVisibility(Id source, Id recipient) {
    if (!IsValid(recipient) || !IsValid(source)) return false;
    auto& to = EditVisibility(recipient);
    auto& from = EditVisibility(source);
    if (!from.RemoveOutgoingVisibility(recipient) || from.HasOutgoingVisibilityBlocker(recipient)) return false;
    if (effects.report_block) effects.report_block(sharing_event, true);
    withdraw_sight(from, to, Change::grant);
    if (effects.report_block) effects.report_block(sharing_event, false);
    return false;
}

// Linux XP2 RVA 0x2bc48b0
const std::vector<PlayerCount>& Manager::GetOutgoingVisibilityBlockers(Id player) const {
    static const std::vector<PlayerCount> empty;
    return IsValid(player) ? GetVisibility(player).GetOutgoingVisibilityBlockers() : empty;
}

// Linux XP2 RVA 0x2bc4950
bool Manager::AddOutgoingVisibilityBlocker(Id source, Id recipient) {
    if (!IsValid(recipient) || !IsValid(source)) return false;
    auto& to = EditVisibility(recipient);
    auto& from = EditVisibility(source);
    if (from.AddOutgoingVisibilityBlocker(recipient) && from.HasOutgoingVisibilityTo(recipient))
        withdraw_sight(from, to, Change::blocker);
    return false;
}

// Linux XP2 RVA 0x2bc4ae0
bool Manager::RemoveOutgoingVisibilityBlocker(Id source, Id recipient) {
    if (!IsValid(recipient) || !IsValid(source)) return false;
    auto& to = EditVisibility(recipient);
    auto& from = EditVisibility(source);
    if (from.RemoveOutgoingVisibilityBlocker(recipient) && from.HasOutgoingVisibilityTo(recipient))
        install_sight(from, to, Change::blocker);
    return false;
}

// Linux XP2 RVA 0x2bc5570
Index Instance::GetLayerCount() const {
    return static_cast<Index>(layers_[own].size());
}

// Linux XP2 RVA 0x2bc5930
Index Instance::GetLayerIndexID(Index index) const {
    return index < layers_[own].size() ? layers_[own][index].id : UINT32_MAX;
}

// Linux XP2 RVA 0x2bc5070
Index Manager::GetLayerCount() const {
    return GetVisibility(1000).GetLayerCount();
}

// Linux XP2 RVA 0x2bc5090
Index Manager::GetLayerIndexID(Index index) const {
    return GetVisibility(1000).GetLayerIndexID(index);
}

// Linux XP2 RVA 0x2bc4670
void Manager::RecalculateOutgoingVisibility() {
    if (!game_.map) return;
    const Index size = game_.map->GetPlotCount();
    for (Id player : game_.lists.ever_alive) {
        if (!IsValid(player)) continue;
        auto& view = EditVisibility(player);
        // The loop always clears the same hidden layer. Ordinary combined
        // counts survive this pass and accumulate on repeated calls.
        for (Index i = 0; i < view.GetLayerCount(); ++i)
            view.AddLayer(combined, hidden_layers_[0]).Clear(0);
    }
    for (Id player : game_.lists.ever_alive) {
        if (!IsValid(player)) continue;
        auto& from = EditVisibility(player);
        for (const auto& recipient : from.GetOutgoingVisibility()) {
            if (from.HasOutgoingVisibilityBlocker(recipient.player)) continue;
            auto& to = EditVisibility(recipient.player);
            for (Index plot = 0; plot < size; ++plot) {
                to.ChangeGroupVisibilityCount(combined, plot, from.GetGroupVisibilityCount(own, plot));
                auto& layer = to.EditLayer(combined, hidden_layers_[0]);
                layer.ChangeCount(plot, from.EditLayer(own, hidden_layers_[0]).GetCount(plot));
            }
        }
    }
}

// Linux XP2 RVA 0x2bc4e10
bool Manager::IsVisibleToAnyHuman(Id plot) const {
    for (Id player : game_.lists.alive)
        if (game_.config.slots.at(player).IsHuman() && GetVisibility(player).GetVisibilityCount(plot) > 0)
            return true;
    return false;
}

// Linux XP2 RVA 0x2c91f20
bool Manager::IsVisibleToAnyHuman(Id x, Id y) const {
    return IsVisibleToAnyHuman(static_cast<Id>(width_ * static_cast<Index>(y) + static_cast<Index>(x)));
}

// Linux XP2 RVA 0x2da30f0
bool Manager::IsVisibleToAnyHuman(PlotCoord coord) const {
    return IsVisibleToAnyHuman(static_cast<Id>(width_ * static_cast<Index>(coord.y) + static_cast<Index>(coord.x)));
}

// Linux XP2 RVA 0x2bc4f20
bool Manager::IsVisibleToPlayerOfCivLevel(Id plot, Index level) const {
    constexpr Index minor = 0xc2577075;
    for (Id player : game_.lists.alive) {
        const auto actual = game_.config.slots.at(player).level;
        if ((level == initialization::major || level == minor) && actual == initialization::barbarian) continue;
        if (level == initialization::major && actual == minor) continue;
        if (GetVisibility(player).GetVisibilityCount(plot) > 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bc4ff0
bool Manager::IsVisibleToNonOwner(const TurnUnit* unit) const {
    if (!unit) return false;
    for (Id player : game_.lists.alive)
        if (player != unit->movement.owner && GetVisibility(player).IsVisible(unit)) return true;
    return false;
}

// Linux XP2 RVA 0x23aa070
bool AllianceGrantSharedVis::Initialize(const requirements::Object& modifier_owner) {
    owner = modifier_owner;
    return true;
}

// Linux XP2 RVA 0x23aa0d0
bool AllianceGrantSharedVis::Apply(Id first, Id second, const diplomacy::DiplomaticRelations& game) {
    if (game.GetAlliesShareVisFlag()) {
        manager.AddOutgoingVisibility(first, second);
        manager.AddOutgoingVisibility(second, first);
    }
    return true;
}

// Linux XP2 RVA 0x23aa150
bool AllianceGrantSharedVis::Remove(Id first, Id second, const diplomacy::DiplomaticRelations& game) {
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
bool AdjustPlayerAllAlliancesProvideSharedVis::Apply(diplomacy::PlayerDiplomacy& player) {
    player.shared_visibility = share;
    return true;
}

// Linux XP2 RVA 0x23a5a40
bool AdjustPlayerAllAlliancesProvideSharedVis::Remove(diplomacy::PlayerDiplomacy& player) {
    player.shared_visibility = !share;
    return true;
}

} // namespace c6::visibility
