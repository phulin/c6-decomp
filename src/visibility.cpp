#include "c6/visibility.hpp"
#include "c6/resource_reveal.hpp"
#include "c6/trade_operations.hpp"
#include "c6/starting_grants.hpp"
#include "c6/builder_operations.hpp"
#include "c6/contact.hpp"
#include "c6/culture_operations.hpp"
#include "c6/discovery.hpp"
#include "c6/fallout.hpp"
#include "c6/healing.hpp"
#include "c6/map_instance.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace c6::visibility {
namespace {
constexpr std::array<Index, 3> content{0xf7a356cf, 0xd180288f, 0xa8a6f95c};

Index linear(Index width, PlotCoord coord) {
    return static_cast<Index>(coord.y) * width + static_cast<Index>(coord.x);
}
} // namespace

// Linux XP2 RVA 0x2bbab70
Instance::Instance() = default;

// Linux XP2 RVA 0x2bbb740
std::vector<Instance::Layer>& Instance::EditGroupLayerArray(Group group) {
    return layers_[group == own ? own : combined];
}

// Linux XP2 RVA 0x2bba4c0
void Instance::Validate(const builder::World& world) {
    auto validate = [&](Index id, const auto& rows) {
        auto* layer = FindLayer(own, id);
        if (!layer) return;
        for (Index i = layer->GetSize(); i != 0; --i) {
            const Id value = layer->GetCount(i - 1);
            if (value != -1 && rows.GetIndex(Index(value)) == -1)
                layer->SetCount(i - 1, -1);
        }
    };
    validate(content[1], trade_operations::Resources{world.yields.defs});
    validate(content[0], unit_operations::Improvements{world});
}

// Linux XP2 RVA 0x2bbab40
void Instance::Layer::MoveCopy(Layer&& source) noexcept {
    id = source.id;
    index = source.index;
    width = source.width;
    counts = std::move(source.counts);
    source.counts.clear();
}

// Linux XP2 RVA 0x2bbc980
Instance::Layer::Layer(Layer&& source) noexcept { MoveCopy(std::move(source)); }

// Linux XP2 RVA 0x2bbc0d0
Instance::Layer::Layer(Index id, Index index) : id(id), index(index) {}

// Linux XP2 RVA 0x2bbaa50
void Instance::Layer::Destroy() {
    std::vector<Count>().swap(counts);
}

// Linux XP2 RVA 0x2bbaa80
void Instance::Layer::Initialize(Index size, Index row_width) {
    if (!counts.empty() && counts.size() != size) Destroy();
    width = row_width;
    if (counts.empty()) counts.resize(size);
}

// Linux XP2 RVA 0x27be1c0
bool Instance::Layer::IsInitialized() const {
    return !counts.empty();
}

// Linux XP2 RVA 0x2bbab00
void Instance::Layer::Clear(Count value) {
    std::ranges::fill(counts, value);
}

// Linux XP2 RVA 0x2bc5970
Index Instance::Layer::GetIndex() const {
    return index;
}

// Linux XP2 RVA 0x27f5110
Index Instance::Layer::GetSize() const {
    return static_cast<Index>(counts.size());
}

// Linux XP2 RVA 0x2005450
Count Instance::Layer::GetCount(Index plot) const {
    return plot < counts.size() ? counts[plot] : 0;
}

// Linux XP2 RVA 0x2bc59e0
Count* Instance::Layer::GetEntry(Index plot) {
    return &counts.at(plot);
}

// Linux XP2 RVA 0x2bbc5a0
void Instance::Layer::SetCount(Index plot, Id value) {
    counts.at(plot) = static_cast<Count>(value);
}

// Linux XP2 RVA 0x2bbc610
Count Instance::Layer::ChangeCount(Index plot, Id delta) {
    auto& count = counts.at(plot);
    count = static_cast<Count>(count + static_cast<Count>(delta));
    return count;
}

// Linux XP2 RVA 0x2bbb630
Instance::Layer* Instance::FindLayer(Group group, Index id) {
    if (group > combined) return nullptr;
    auto& layers = layers_[group];
    auto it = std::ranges::find(layers, id, &Layer::id);
    return it == layers.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2bbb800
const Instance::Layer* Instance::FindLayer(Group group, Index id) const {
    if (group > combined) return nullptr;
    const auto& layers = layers_[group];
    auto it = std::ranges::find(layers, id, &Layer::id);
    return it == layers.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x27f50c0
const Instance::Layer* Instance::GetLayerIndex(Group group, Index index) const {
    if (group > combined || index >= layers_[group].size()) return nullptr;
    return &layers_[group][index];
}

// Linux XP2 RVA 0x2bc54c0
Index Instance::GetLayerIDIndex(Index id) const {
    auto* layer = FindLayer(own, id);
    return layer ? layer->GetIndex() : UINT32_MAX;
}

// Linux XP2 RVA 0x2bc5980
Instance::Layer* Instance::EditLayerIndex(Group group, Index index) {
    if (group > combined || index >= layers_[group].size()) return nullptr;
    return &layers_[group][index];
}

// Linux XP2 RVA 0x2bc54f0
Count* Instance::EditLayerIndexEntry(Group group, Index plot, Index index) {
    auto* layer = EditLayerIndex(group, index);
    return layer ? layer->GetEntry(plot) : nullptr;
}

// Linux XP2 RVA 0x2bc5530
Count* Instance::EditLayerEntry(Group group, Index plot, Index id) {
    auto* layer = FindLayer(group, id);
    return layer ? layer->GetEntry(plot) : nullptr;
}

// Linux XP2 RVA 0x2bbb510
Instance::Layer& Instance::EditLayer(Group group, Index id) {
    if (auto* layer = FindLayer(group, id)) {
        if (!layer->IsInitialized()) layer->Initialize(size_, width_);
        return *layer;
    }
    // Keep indices aligned, but allocate counts only for the requested group.
    for (Group g : {own, combined}) {
        auto& layers = EditGroupLayerArray(g);
        layers.push_back({id, static_cast<Index>(layers.size())});
        if (g == group) layers.back().Initialize(size_, width_);
    }
    InitializeVisibilityLayer();
    return layers_.at(group).back();
}

// Linux XP2 RVA 0x2bba5e0
Instance::Layer& Instance::AddLayer(Group group, Index id) {
    return EditLayer(group, id);
}

// Linux XP2 RVA 0x2bba5a0
void Instance::InitializeVisibilityLayer() {
    for (Group group : {own, combined}) sight_index_[group] = EditLayer(group, sight).index;
}

// Linux XP2 RVA 0x2bbb280
void Instance::Destroy() {
    for (auto& layers : layers_) layers.clear();
    std::vector<std::uint8_t>().swap(revealed_);
    size_ = 0;
}

// Linux XP2 RVA 0x2bbb2f0
bool Instance::Initialize(Manager* manager, Id player, Index width, Index height, bool wrap_x, bool wrap_y) {
    const Index size = width * height;
    if (initialized_ && parent_ == manager && player_ == player && size_ == size &&
        wrap_x_ == wrap_x && wrap_y_ == wrap_y) return false;
    if (size_ != size) Destroy();
    parent_ = manager;
    player_ = player;
    revealed_count_ = 0;
    dirty_ = false;
    size_ = size;
    width_ = width;
    height_ = height;
    wrap_x_ = wrap_x;
    wrap_y_ = wrap_y;
    outgoing_ = {{player, 1}};
    blockers_.clear();
    InitializeVisibilityLayer();
    revealed_.assign(size_, 0);
    initialized_ = true;
    return true;
}

// Linux XP2 RVA 0x27f5080
Id Instance::GetPlayerID() const {
    return player_;
}

// Linux XP2 RVA 0x2bc5550
Count Instance::GetGroupVisibilityCount(Group group, Index plot) const {
    return layers_.at(group).at(sight_index_.at(group)).GetCount(plot);
}

// Linux XP2 RVA 0x2bc54a0
void Instance::SetGroupVisibilityCount(Group group, Index plot, Id value) {
    if (group <= combined) layers_[group].at(sight_index_[group]).SetCount(plot, value);
}

// Linux XP2 RVA 0x2bbb780
Count Instance::ChangeGroupVisibilityCount(Group group, Index plot, Id delta) {
    return layers_.at(group).at(sight_index_.at(group)).ChangeCount(plot, delta);
}

// Linux XP2 RVA 0x2bbb7a0
Count Instance::ChangeGroupVisibilityCount(Group group, Index plot, Id delta, Index layer) {
    auto* found = FindLayer(group, layer);
    return found ? found->ChangeCount(plot, delta) : 0;
}

// Linux XP2 RVA 0x2bc5920
Count Instance::GetVisibilityCount(Index plot) const {
    return GetGroupVisibilityCount(combined, plot);
}

// Linux XP2 RVA 0x2d61ee0
Count Instance::GetVisibilityCount(PlotCoord coord) const {
    return GetVisibilityCount(linear(width_, coord));
}

// Linux XP2 RVA 0x27bd880
Count Instance::GetVisibilityCount(Index plot, Index layer) const {
    const auto* found = FindLayer(combined, layer);
    if (!found || !found->IsInitialized()) found = FindLayer(own, layer);
    return found ? found->GetCount(plot) : 0;
}

// Linux XP2 RVA 0x2bbb7d0
bool Instance::IsGroupLayerVisible(Group group, Index plot, Index layer) const {
    const auto* found = FindLayer(group, layer);
    return found && found->GetCount(plot) > 0;
}

// Linux XP2 RVA 0x28e1500
bool Instance::IsLayerVisible(Index plot, Index layer) const {
    return IsGroupLayerVisible(combined, plot, layer);
}

// Linux XP2 RVA 0x28e04a0
bool Instance::IsLayerVisible(PlotCoord coord, Index layer) const {
    return IsLayerVisible(linear(width_, coord), layer);
}

// Linux XP2 RVA 0x2c91910
bool Instance::IsLayerVisible(Id x, Id y, Index layer) const {
    return IsLayerVisible(linear(width_, {x, y}), layer);
}

// Linux XP2 RVA 0x2c918e0
bool Instance::IsValid(Index plot) const {
    return plot < revealed_.size();
}

// Linux XP2 RVA 0x2c91870
bool Instance::IsValid(PlotCoord coord) const {
    return linear(width_, coord) < revealed_.size();
}

// Linux XP2 RVA 0x2c918b0
bool Instance::IsValid(Id x, Id y) const {
    return linear(width_, {x, y}) < revealed_.size();
}

// Linux XP2 RVA 0x1fe6b40
const std::vector<std::uint8_t>& Instance::GetGroupRevealedStateArray(Group) const {
    return revealed_;
}

// Linux XP2 RVA 0x2bc5510
bool Instance::IsRevealedToGroup(Group group, Index plot) const {
    return GetGroupRevealedStateArray(group).at(plot);
}

// Linux XP2 RVA 0x2a4fea0
void Instance::SetGroupRevealed(Group, Index plot, bool value) {
    revealed_.at(plot) = value;
    dirty_ = true;
}

// Linux XP2 RVA 0x2bbbb30
Index Instance::GetNumRevealedHexes() {
    if (dirty_) {
        revealed_count_ = static_cast<Index>(std::ranges::count(GetGroupRevealedStateArray(combined), 1));
        dirty_ = false;
    }
    return revealed_count_;
}

// Linux XP2 RVA 0x2036a70
bool Instance::IsRevealed(Index plot) const {
    return GetGroupRevealedStateArray(combined).at(plot);
}

// Linux XP2 RVA 0x1fe2370
bool Instance::IsRevealed(PlotCoord coord) const {
    return IsRevealed(linear(width_, coord));
}

// Linux XP2 RVA 0x2849c10
bool Instance::IsRevealed(Id x, Id y) const {
    return IsRevealed(linear(width_, {x, y}));
}

// Linux XP2 RVA 0x213d300
bool Instance::IsVisible(Index plot) const {
    return GetVisibilityCount(plot) > 0;
}

// Linux XP2 RVA 0x2004030
bool Instance::IsVisible(PlotCoord coord) const {
    return GetVisibilityCount(coord) > 0;
}

// Linux XP2 RVA 0x294ac50
bool Instance::IsVisible(Id x, Id y) const {
    return GetVisibilityCount(linear(width_, {x, y})) > 0;
}

// Linux XP2 RVA 0x2bbb9e0
bool Instance::IsVisible(const TurnUnit* unit) const {
    if (!unit || !unit->location.IsValid() || !IsVisible(unit->location)) return false;
    const bool ours = unit->movement.owner == player_;
    if (!ours && unit->movement.hidden_visibility &&
        !IsLayerVisible(unit->location, parent_->GetHiddenVisibilityLayerID(0))) return false;
    std::optional<bool> team;
    if (parent_->effects.team_visibility) team = parent_->effects.team_visibility(*unit);
    else if (const auto* map = parent_->game_.map_instance) {
        const auto& definitions = map->build.game.grants.types;
        if (Index(unit->type) < definitions.size()) team = definitions[unit->type].team_visibility;
    }
    return team && (!*team || ours);
}

// Linux XP2 RVA 0x26b1230
State Instance::GetRevealedState(Index plot) const {
    if (IsVisible(plot)) return State::visible;
    return IsRevealed(plot) ? State::revealed : State::unknown;
}

// Linux XP2 RVA 0x26b0ce0
State Instance::GetRevealedState(PlotCoord coord) const {
    return GetRevealedState(linear(width_, coord));
}

// Linux XP2 RVA 0x28bdf50
State Instance::GetRevealedState(Id x, Id y) const {
    return GetRevealedState(linear(width_, {x, y}));
}

// Linux XP2 RVA 0x2bbbac0
State Instance::GetRevealedState(const TurnUnit* unit) const {
    if (!unit || !unit->location.IsValid() || !IsRevealed(unit->location)) return State::unknown;
    return IsVisible(unit) ? State::visible : State::revealed;
}

// Linux XP2 RVA 0x2bbb8c0
Id Instance::GetAdjacentRevealedCount(Id x, Id y) const {
    Id count = 0;
    for (Id direction = 0; direction < 6; ++direction) {
        const auto adj = Map::GetAdjacentPlotCoord(x, y, direction, width_, height_, wrap_x_, wrap_y_);
        if (adj.IsValid() && IsRevealed(adj)) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2bbb950
Id Instance::GetAdjacentNonRevealedCount(Id x, Id y) const {
    Id count = 0;
    for (Id direction = 0; direction < 6; ++direction) {
        const auto adj = Map::GetAdjacentPlotCoord(x, y, direction, width_, height_, wrap_x_, wrap_y_);
        if (adj.IsValid() && !IsRevealed(adj)) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x294ad30
Id Instance::GetAdjacentNonRevealedCount(PlotCoord coord) const {
    return GetAdjacentNonRevealedCount(coord.x, coord.y);
}

// Linux XP2 RVA 0x2bc5580
const std::vector<PlayerCount>& Instance::GetOutgoingVisibility() const {
    return outgoing_;
}

// Linux XP2 RVA 0x2bc5590
const std::vector<PlayerCount>& Instance::GetOutgoingVisibilityBlockers() const {
    return blockers_;
}

namespace {
bool add_reference(std::vector<PlayerCount>& entries, Id player) {
    auto found = std::ranges::find(entries, player, &PlayerCount::player);
    if (found != entries.end()) {
        ++found->count;
        return false;
    }
    entries.push_back({player, 1});
    return true;
}

bool remove_reference(std::vector<PlayerCount>& entries, Id player) {
    auto found = std::ranges::find(entries, player, &PlayerCount::player);
    if (found == entries.end() || --found->count != 0) return false;
    entries.erase(found);
    return true;
}
} // namespace

// Linux XP2 RVA 0x2bbbbd0
bool Instance::AddOutgoingVisibility(Id player) {
    return parent_->IsValid(player) && add_reference(outgoing_, player);
}

// Linux XP2 RVA 0x2bbbc60
bool Instance::RemoveOutgoingVisibility(Id player) {
    return remove_reference(outgoing_, player);
}

// Linux XP2 RVA 0x2bbbcd0
bool Instance::HasOutgoingVisibilityTo(Id player) const {
    return parent_->IsValid(player) && (player == GetPlayerID() ||
        std::ranges::find(outgoing_, player, &PlayerCount::player) != outgoing_.end());
}

// Linux XP2 RVA 0x2bbbd40
bool Instance::AddOutgoingVisibilityBlocker(Id player) {
    return parent_->IsValid(player) && add_reference(blockers_, player);
}

// Linux XP2 RVA 0x2bbbdd0
bool Instance::RemoveOutgoingVisibilityBlocker(Id player) {
    return remove_reference(blockers_, player);
}

// Linux XP2 RVA 0x2bbbe40
bool Instance::HasOutgoingVisibilityBlocker(Id player) const {
    return parent_->IsValid(player) && player != GetPlayerID() &&
        std::ranges::find(blockers_, player, &PlayerCount::player) != blockers_.end();
}

Index Manager::slot(Id player) const {
    if (static_cast<Index>(player) > initialization::Initializer::scratch_id) return UINT32_MAX;
    if (game_.IsPlayerManagerInitialized())
        return static_cast<Index>(game_.GetPlayerToIndex()[player]);
    // Standalone visibility fixtures can supply allocation order without a player manager.
    const auto& allocation = game_.allocation;
    auto it = std::ranges::find(allocation, player);
    return it == allocation.end() ? UINT32_MAX : static_cast<Index>(it - allocation.begin());
}

// Linux XP2 RVA 0x2bc1570
void Manager::Initialize(Index width, Index height, bool wrap_x, bool wrap_y) {
    game_.visibility_disabled = false;
    width_ = width;
    height_ = height;
    wrap_x_ = wrap_x;
    wrap_y_ = wrap_y;
    hidden_layers_[0] = initialization::MakeHash("VISIBILITY_LAYER_STEALTH1");
    initialized_ = true;
    for (Id id : game_.GetWasEverAliveIDs()) InitializePlayer(id);
    InitializeCachedValues();
}

// Linux XP2 RVA 0x2bc1800
void Manager::Destroy() {
    while (!players_.empty()) players_.pop_back();
    player_count_ = 0;
    content_indices_.fill(UINT32_MAX);
    initialized_ = false;
}

// Linux XP2 RVA 0x2bc1060
bool Manager::InitializeIndex(Id index, Id player) {
    if (index < 0 || !initialized_) return false;
    if (Index(index) >= players_.size()) players_.resize(Index(index) + 1);
    players_[index] = std::make_unique<Instance>();
    return players_[index]->Initialize(this, player, width_, height_, wrap_x_, wrap_y_);
}

// Linux XP2 RVA 0x2bc1650
void Manager::InitializePlayer(Id player) {
    if (!initialized_) return;
    mapping_bound_ = true;
    const Index index = slot(player);
    if (index == UINT32_MAX) return;
    if (index >= players_.size()) players_.resize(index + 1);
    auto& view = players_[index];
    if (!view) view = std::make_unique<Instance>();
    if (view->Initialize(this, player, width_, height_, wrap_x_, wrap_y_)) {
        for (Index layer : content) view->AddLayer(own, layer).Clear(-1);
        for (Group group : {own, combined}) view->AddLayer(group, hidden_layers_[0]);
    }
    player_count_ = game_.GetWasEverAliveCount();
}

// Linux XP2 RVA 0x2bc1180
void Manager::InitializeCachedValues() {
    none_ = {};
    none_.Initialize(this, -1, width_, height_, wrap_x_, wrap_y_);
    all_ = {};
    all_.Initialize(this, 1000, width_, height_, wrap_x_, wrap_y_);
    for (Group group : {own, combined}) {
        if (group == own) {
            for (Index layer : content) all_.AddLayer(group, layer).Clear(-1);
        }
        all_.AddLayer(group, hidden_layers_[0]);
        for (Index plot = 0; plot < width_ * height_; ++plot) {
            all_.SetGroupRevealed(group, plot, true);
            all_.SetGroupVisibilityCount(group, plot, 1);
        }
    }
    for (Index i = 0; i < content.size(); ++i) content_indices_[i] = all_.GetLayerIDIndex(content[i]);
}

// Linux XP2 RVA 0x27f5e60
Index Manager::GetPlayerCount() const {
    return player_count_;
}

// Linux XP2 RVA 0x27227b0
bool Manager::IsValid(Id player) const {
    return static_cast<Index>(player) < 64 && mapping_bound_ && slot(player) != UINT32_MAX;
}

// Linux XP2 RVA 0x2bc18c0
const Instance& Manager::GetVisibility(Id player) const {
    if (player == 1000) return all_;
    if (!IsValid(player)) return none_;
    return GetVisibilityByIndex(slot(player));
}

// Linux XP2 RVA 0x2bc0fd0
const Instance& Manager::GetVisibilityByIndex(Index index) const {
    const auto& view = players_.at(index);
    if (!view) throw std::logic_error("Visibility player has not been initialized");
    return *view;
}

// Linux XP2 RVA 0x2bc1960
Instance& Manager::EditVisibility(Id player) {
    if (player == 1000) return all_;
    return EditVisibilityByIndex(slot(player));
}

// Linux XP2 RVA 0x2bc1170
Instance& Manager::EditVisibilityByIndex(Index index) {
    auto& view = players_.at(index);
    if (!view) throw std::logic_error("Visibility player has not been initialized");
    return *view;
}

// Linux XP2 RVA 0x28e04d0
Index Manager::GetHiddenVisibilityLayerID(Id type) const {
    return hidden_layers_.at(type);
}

// Linux XP2 RVA 0x2bc36f0
const std::vector<PlayerCount>& Manager::GetOutgoingVisibility(Id player) const {
    static const std::vector<PlayerCount> empty;
    return IsValid(player) ? GetVisibility(player).GetOutgoingVisibility() : empty;
}

namespace {
Id read_content(const Instance& view, Id plot, Index index) {
    const auto* layer = view.GetLayerIndex(own, index);
    return layer ? layer->GetCount(plot) : -1;
}

bool write_content(Instance& view, Id plot, Index index, Id value) {
    auto* entry = view.EditLayerIndexEntry(own, plot, index);
    if (!entry || *entry == value) return false;
    *entry = static_cast<Count>(value);
    return true;
}
} // namespace

// Linux XP2 RVA 0x2bc1880
Id Manager::GetRevealedImprovementType(Id player, Id plot) const {
    return read_content(GetVisibility(player), plot, content_indices_[0]);
}

// Linux XP2 RVA 0x2bc1910
bool Manager::SetRevealedImprovementType(Id player, Id plot, Id value) {
    return write_content(EditVisibility(player), plot, content_indices_[0], value);
}

// Linux XP2 RVA 0x2bc1990
Id Manager::GetRevealedResourceType(Id player, Id plot) const {
    return read_content(GetVisibility(player), plot, content_indices_[1]);
}

// Linux XP2 RVA 0x2bc19d0
bool Manager::SetRevealedResourceType(Id player, Id plot, Id value) {
    return write_content(EditVisibility(player), plot, content_indices_[1], value);
}

// Linux XP2 RVA 0x2bc1a20
Id Manager::GetRevealedRouteType(Id player, Id plot) const {
    return read_content(GetVisibility(player), plot, content_indices_[2]);
}

// Linux XP2 RVA 0x2bc1a60
bool Manager::SetRevealedRouteType(Id player, Id plot, Id value) {
    return write_content(EditVisibility(player), plot, content_indices_[2], value);
}

// Linux XP2 RVA 0x2bc3030
bool Manager::SetGroupRevealed(Group group, Id player, Id plot, bool value) {
    auto& view = EditVisibility(player);
    if (view.IsRevealedToGroup(group, plot) == value) return false;
    view.SetGroupRevealed(group, plot, value);
    return true;
}

// Linux XP2 RVA 0x2bc3080
bool Manager::ChangeGroupHiddenVisibilityCount(Group group, Id player, Id plot, Id type, Id delta) {
    if (!delta) return false;
    auto* entry = EditVisibility(player).EditLayerEntry(group, plot, GetHiddenVisibilityLayerID(type));
    if (!entry) return false;
    const bool before = *entry > 0;
    // Hidden counts compare the widened sum before narrowing it for storage.
    const Id sum = *entry + static_cast<Count>(delta);
    *entry = sum > 0 ? static_cast<Count>(sum) : 0;
    return before != (sum > 0);
}

// Linux XP2 RVA 0x26b0d00
bool Manager::AreVisibilityUpdateMessagesDisabled() const {
    return game_.visibility_disabled;
}

// Linux XP2 RVA 0x2bc1b20
void Manager::PropagateVisibilityChanges(Id player, Id index, State state, Index mask, bool first,
                                         Id origin, Id range, NotificationTarget source) {
    if (effects.propagate) {
        effects.propagate(player, index, state, mask, first, origin, range, source);
        return;
    }
    auto* map = game_.map_instance;
    if (!map) return;
    const auto* plot = map->grid.GetPlot(index);
    if (!plot) throw std::out_of_range("invalid visibility plot");
    const auto location = plot->location;
    const auto& rules = map->GetImprovementYields();
    const auto& tile = rules.plots.at(index);
    constexpr Index plot_event = 0x827289e6;
    const auto send = [&](Index event, State value, NotificationTarget target = {}, Id type = -1) {
        if (effects.report)
            effects.report({event, player, location, value, origin, range, source, target, type});
    };

    if (effects.report_block) effects.report_block(plot_event, true);
    if (mask & 1) {
        send(plot_event, state);
        if (map->fallout && map->fallout->HasFallout(index))
            send(0x8cbda9f3, state == State::visible ? State::visible : State::unknown);
    }
    if ((mask & 2) && tile.feature != -1) {
        send(0x878cd252, state);
        if (state != State::unknown && first && tile.IsNaturalWonder(rules.defs) &&
            !game_.players.at(player).GetRevealedFeature(tile.feature)) {
            if (effects.complete_movement) effects.complete_movement(source);
            else if (discovery && discovery->contacts) discovery->contacts->CompleteMovement(source);
            send(0x36c9b2b4, state, {}, tile.feature);
        }
    }
    if ((mask & 4) && GetRevealedResourceType(player, index) != -1) send(0x9aea8529, state);
    if (mask & 8) {
        if (tile.GetImprovementType() != -1) send(0xf391d7b3, state);
        const auto* routes = map->GetRouteBuilder();
        if (routes && routes->map.routes.at(index).GetRouteType() != -1) send(0x33d8725a, state);
        if (map->parks) {
            if (const auto* park = map->parks->GetAtLocation(location))
                send(0xd5243371, state, park->GetID());
        }
    }
    if ((mask & 0x10) && tile.GetDistrictType() != -1)
        send(0x28d6ebbe, state, map->GetCityAttributes(location).GetDistrict());
    if (mask & 0x20) {
        const combat::HealingWorld cities{rules, map->GetCities()};
        if (const auto* city = cities.GetPurchasedByCity(location)) {
            std::vector<Id> buildings;
            city->GetBuildings().GetBuildingsAtLocation(index, buildings);
            for (Id i = 0; i < city->GetBuildings().GetNumBuildingsAtLocation(index); ++i)
                send(0x037a1bee, state, {}, buildings.at(i));
            std::vector<Id> construction;
            harvest::GetConstructionsAtLocation(city->GetBuildQueue(), index, construction);
            for (Id type : construction) send(0x037a1bee, state, {}, type);
        }
    }
    if ((mask & 0x40) && tile.IsCity(rules.defs)) send(0x1d355e83, state, map->GetCity(index));
    if (mask & 0x80) {
        const auto& visibility = GetVisibility(player);
        const auto& units = map->GetUnits();
        Discovery lookup{map->build.game.grants, rules, 0};
        for (Id layer = 0; layer < units.GetLayerCount(); ++layer) {
            const auto list = units.GetUnits(location, units.GetLayerIndexID(layer));
            // One copy per layer. Listeners may move or remove occupants.
            const std::vector<initialization::Occupant> snapshot(list.begin(), list.end());
            for (const auto& entry : snapshot) {
                const NotificationTarget id{static_cast<std::int16_t>(entry.owner), 1, entry.id};
                if (const auto unit = lookup.GetUnit(id))
                    send(0xc1300ee7, visibility.GetRevealedState(&*unit), id);
            }
        }
    }
    if (effects.report_block) effects.report_block(plot_event, false);
}

// Linux XP2 RVA 0x2bc1ab0
void Manager::RefreshVisibility(Id player, Id plot, State state, Index mask) {
    if (!AreVisibilityUpdateMessagesDisabled() && player == game_.local_observer)
        PropagateVisibilityChanges(player, plot, state, mask, false, -1, 1, no_source);
}

// Linux XP2 RVA 0x2bc30f0
State Manager::ChangeVisibilityCount(Id player, Id plot, Id delta, Id hidden, bool, bool all_hidden,
                                     Id origin, Id range, NotificationTarget source) {
    State result = State::unknown;
    if (!IsValid(player)) return result;
    const auto& recipients = GetOutgoingVisibility(player);
    const auto& from = EditVisibility(player);
    for (const auto& recipient : recipients) {
        const Id id = recipient.player;
        if (from.HasOutgoingVisibilityBlocker(id)) continue;
        auto& view = EditVisibility(id);
        if (id == player && view.ChangeGroupVisibilityCount(own, plot, delta) < 0)
            view.SetGroupVisibilityCount(own, plot, 0);
        const bool was_visible = view.GetGroupVisibilityCount(combined, plot) > 0;
        Count count = view.ChangeGroupVisibilityCount(combined, plot, delta);
        if (count < 0) {
            count = 0;
            view.SetGroupVisibilityCount(combined, plot, 0);
        }
        bool hidden_changed = false;
        const Id type = all_hidden ? 0 : hidden;
        if (type != -1) {
            if (id == player) hidden_changed = ChangeGroupHiddenVisibilityCount(own, id, plot, type, delta);
            hidden_changed |= ChangeGroupHiddenVisibilityCount(combined, id, plot, type, delta);
        }
        const bool first = !view.IsRevealed(plot);
        if (origin < 0) origin = plot;
        const auto propagate = [&](State state, Index mask, bool first_reveal) {
            if (!AreVisibilityUpdateMessagesDisabled() && id == game_.local_observer)
                PropagateVisibilityChanges(id, plot, state, mask, first_reveal, origin, range, source);
        };

        if (was_visible == (count > 0)) {
            if (hidden_changed) propagate(view.GetRevealedState(plot), 0x80, first);
            // A zero-delta discovery leaves the plot out of sight.
            if (count != 0 || delta != 0 || !first) continue;
        } else if (count == 0) {
            result = State::revealed;
            propagate(view.GetRevealedState(plot), 0xff, false);
            continue;
        }

        if (first) {
            if (id == player) SetGroupRevealed(own, id, plot, true);
            SetGroupRevealed(combined, id, plot, true);
        }
        if (count > 0 && resources) resources->UpdateRevealedAt(game_.map->GetPlot(plot), id);
        else if (count > 0 && effects.update_revealed_at)
            effects.update_revealed_at(game_.map->GetPlot(plot), id);
        result = count > 0 ? State::visible : view.GetRevealedState(plot);
        propagate(result, 0xff, first);
        if (discovery) ViewPlotContents(id, plot, count > 0 ? origin : -1, first, result, source);
        else if (effects.view_plot_contents)
            effects.view_plot_contents(id, plot, count > 0 ? origin : -1, first, result, source);
    }
    return result;
}

// Linux XP2 RVA 0x2bc5330
void Manager::ChangeRadiusPlot(Id player, Id delta, const Map::Plot* plot) {
    if (plot) ChangeVisibilityCount(player, plot->index, delta, -1, false, false, -1, 1, no_source);
}

// Linux XP2 RVA 0x2bc50b0
void Manager::ChangeRadiusVisibilityCount(Id player, Id plot, Id radius, Id delta) {
    if (radius < 0 || !game_.map) return;
    const auto* center = game_.map->GetPlot(plot);
    if (!center) return;
    game_.map->IterateNeighbors(center->location.x, center->location.y, radius,
        [&](const Map::Plot* neighbor) { ChangeRadiusPlot(player, delta, neighbor); });
}

// Linux XP2 RVA 0x2bc5170
void Manager::RevealAllPlots(Id player) {
    if (!game_.map) return;
    const auto count = game_.map->GetPlotCount();
    for (Index i = 0; i < count; ++i) {
        if (const auto* plot = game_.map->GetPlot(i))
            ChangeVisibilityCount(player, plot->index, 0, -1, false, false, -1, 1, no_source);
    }
}

// Linux XP2 RVA 0x2bc4ea0
bool Manager::IsVisibleToAnyPlayer(Id plot) const {
    for (Id player : game_.lists.alive)
        if (GetVisibility(player).GetVisibilityCount(plot) > 0) return true;
    return false;
}

// Linux XP2 RVA 0x2c91f40
bool Manager::IsVisibleToAnyPlayer(Id x, Id y) const {
    return IsVisibleToAnyPlayer(static_cast<Id>(linear(width_, {x, y})));
}

// Linux XP2 RVA 0x2a4fdb0
void Builder::SetRevealed(Id player, Id plot, bool value) {
    if (!manager.IsValid(player)) return;
    auto& view = manager.EditVisibility(player);
    view.SetGroupRevealed(own, plot, value);
    view.SetGroupRevealed(combined, plot, value);
}

// Linux XP2 RVA 0x2a4fe30
Id Builder::ChangeVisibilityCount(Id player, Id plot, Id delta) {
    if (!manager.IsValid(player)) return 0;
    auto& view = manager.EditVisibility(player);
    view.ChangeGroupVisibilityCount(own, plot, delta);
    return view.ChangeGroupVisibilityCount(combined, plot, delta);
}

} // namespace c6::visibility

#if 0 // XP2 scaffold
// GameCore::Map::Player::Visibility::Instance
// XP2 pending 0x2bbb130
c6::visibility::Instance::~Instance() {
    /* XP2 assembly
    0x2bbb130: push   r14
    0x2bbb132: push   rbx
    0x2bbb133: push   rax
    0x2bbb134: mov    rbx,rdi
    0x2bbb137: call   1ef9570 <GameCore::Map::Player::Visibility::Instance::Destroy()@plt>
    0x2bbb13c: lea    rdi,[rbx+0x3a0]
    0x2bbb143: call   1e28300 <FAutoVariable<Types::Vector<GameCore::Map::Player::Visibility::PlayerTypeCount, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb148: lea    rdi,[rbx+0x378]
    0x2bbb14f: call   1e28300 <FAutoVariable<Types::Vector<GameCore::Map::Player::Visibility::PlayerTypeCount, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb154: lea    rdi,[rbx+0x280]
    0x2bbb15b: call   1fb6550 <FAutoVariable<Types::Vector<GameCore::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb160: lea    rdi,[rbx+0x188]
    0x2bbb167: call   1fb6550 <FAutoVariable<Types::Vector<GameCore::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb16c: lea    rdi,[rbx+0x160]
    0x2bbb173: call   1f3aa10 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb178: lea    rdi,[rbx+0x138]
    0x2bbb17f: call   1f39290 <FAutoVariable<bool, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb184: lea    rdi,[rbx+0x120]
    0x2bbb18b: call   1f39290 <FAutoVariable<bool, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb190: lea    rdi,[rbx+0x108]
    0x2bbb197: call   1f39290 <FAutoVariable<bool, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb19c: lea    rdi,[rbx+0xf0]
    0x2bbb1a3: call   1ec39a0 <FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb1a8: lea    rdi,[rbx+0xd8]
    0x2bbb1af: call   1ec39a0 <FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb1b4: lea    rdi,[rbx+0xc0]
    0x2bbb1bb: call   1ec39a0 <FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb1c0: lea    rdi,[rbx+0xa8]
    0x2bbb1c7: call   1ec39a0 <FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb1cc: mov    rdi,rbx
    0x2bbb1cf: add    rsp,0x8
    0x2bbb1d3: pop    rbx
    0x2bbb1d4: pop    r14
    0x2bbb1d6: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2bbb1db: mov    r14,rax
    0x2bbb1de: lea    rdi,[rbx+0x3a0]
    0x2bbb1e5: call   1e28300 <FAutoVariable<Types::Vector<GameCore::Map::Player::Visibility::PlayerTypeCount, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb1ea: lea    rdi,[rbx+0x378]
    0x2bbb1f1: call   1e28300 <FAutoVariable<Types::Vector<GameCore::Map::Player::Visibility::PlayerTypeCount, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb1f6: lea    rdi,[rbx+0x280]
    0x2bbb1fd: call   1fb6550 <FAutoVariable<Types::Vector<GameCore::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb202: lea    rdi,[rbx+0x188]
    0x2bbb209: call   1fb6550 <FAutoVariable<Types::Vector<GameCore::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb20e: lea    rdi,[rbx+0x160]
    0x2bbb215: call   1f3aa10 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb21a: lea    rdi,[rbx+0x138]
    0x2bbb221: call   1f39290 <FAutoVariable<bool, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb226: lea    rdi,[rbx+0x120]
    0x2bbb22d: call   1f39290 <FAutoVariable<bool, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb232: lea    rdi,[rbx+0x108]
    0x2bbb239: call   1f39290 <FAutoVariable<bool, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb23e: lea    rdi,[rbx+0xf0]
    0x2bbb245: call   1ec39a0 <FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb24a: lea    rdi,[rbx+0xd8]
    0x2bbb251: call   1ec39a0 <FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb256: lea    rdi,[rbx+0xc0]
    0x2bbb25d: call   1ec39a0 <FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb262: lea    rdi,[rbx+0xa8]
    0x2bbb269: call   1ec39a0 <FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb26e: mov    rdi,rbx
    0x2bbb271: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2bbb276: mov    rdi,r14
    0x2bbb279: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2bbb130";
}
// XP2 pending 0x2bbb6d0
void c6::visibility::Instance::Uninitialize() {
    /* XP2 assembly
    0x2bbb6d0: push   rbx
    0x2bbb6d1: sub    rsp,0x10
    0x2bbb6d5: mov    rbx,rdi
    0x2bbb6d8: mov    esi,0xffffffff
    0x2bbb6dd: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2bbb6e2: mov    BYTE PTR [rbx+0x3c8],0x0
    0x2bbb6e9: mov    QWORD PTR [rbx+0x98],0x0
    0x2bbb6f4: mov    DWORD PTR [rbx+0xa0],0xffffffff
    0x2bbb6fe: mov    DWORD PTR [rsp+0xc],0x0
    0x2bbb706: lea    rdi,[rbx+0xf0]
    0x2bbb70d: lea    rsi,[rsp+0xc]
    0x2bbb712: call   1ee9c30 <FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance>::operator=(unsigned int&&)@plt>
    0x2bbb717: mov    BYTE PTR [rsp+0xb],0x0
    0x2bbb71c: add    rbx,0x138
    0x2bbb723: lea    rsi,[rsp+0xb]
    0x2bbb728: mov    rdi,rbx
    0x2bbb72b: call   1e983f0 <FAutoVariable<bool, GameCore::Map::Player::Visibility::Instance>::operator=(bool&&)@plt>
    0x2bbb730: add    rsp,0x10
    0x2bbb734: pop    rbx
    0x2bbb735: ret
    */
    throw "TODO: reconstruct 0x2bbb6d0";
}
// XP2 pending 0x28e04c0
GameCore::Map::Player::Visibility::Manager & c6::visibility::Instance::GetParent() const {
    /* XP2 assembly
    0x28e04c0: mov    rax,QWORD PTR [rdi+0x98]
    0x28e04c7: ret
    */
    throw "TODO: reconstruct 0x28e04c0";
}
// XP2 pending 0x2bbb890
bool c6::visibility::Instance::IsGroupLayerIndexVisible(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiPlotIndex, uint uiLayerIndex) const {
    /* XP2 assembly
    0x2bbb890: push   rbx
    0x2bbb891: mov    ebx,edx
    0x2bbb893: mov    edx,ecx
    0x2bbb895: call   1e73ed0 <GameCore::Map::Player::Visibility::Instance::GetLayerIndex(GameCore::Map::Player::Visibility::VisibilityGroup, unsigned int) const@plt>
    0x2bbb89a: test   rax,rax
    0x2bbb89d: je     2bbb8b1
    0x2bbb89f: mov    rdi,rax
    0x2bbb8a2: mov    esi,ebx
    0x2bbb8a4: call   1f479b0 <GameCore::Map::Player::Visibility::Instance::Layer::GetCount(unsigned int) const@plt>
    0x2bbb8a9: test   ax,ax
    0x2bbb8ac: setg   al
    0x2bbb8af: jmp    2bbb8b3
    0x2bbb8b1: xor    eax,eax
    0x2bbb8b3: pop    rbx
    0x2bbb8b4: ret
    */
    throw "TODO: reconstruct 0x2bbb890";
}
// XP2 pending 0x2bba740
AutoVariableString c6::visibility::Instance::toString() const {
    /* XP2 assembly
    0x2bba740: push   r14
    0x2bba742: push   rbx
    0x2bba743: push   rax
    0x2bba744: mov    r14,rsi
    0x2bba747: mov    rbx,rdi
    0x2bba74a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2bba74f: mov    esi,0x200
    0x2bba754: mov    rdi,rbx
    0x2bba757: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2bba75c: mov    edx,DWORD PTR [r14+0xa0]
    0x2bba763: lea    rsi,[rip+0x3b030c]        # 2f6aa76 <Serialization::CurrentVersion+0x186>
    0x2bba76a: xor    eax,eax
    0x2bba76c: mov    rdi,rbx
    0x2bba76f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2bba774: mov    edx,DWORD PTR [r14+0x100]
    0x2bba77b: lea    rsi,[rip+0x3b0300]        # 2f6aa82 <Serialization::CurrentVersion+0x192>
    0x2bba782: xor    eax,eax
    0x2bba784: mov    rdi,rbx
    0x2bba787: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2bba78c: movzx  edx,BYTE PTR [r14+0x148]
    0x2bba794: lea    rsi,[rip+0x3b02f8]        # 2f6aa93 <Serialization::CurrentVersion+0x1a3>
    0x2bba79b: xor    eax,eax
    0x2bba79d: mov    rdi,rbx
    0x2bba7a0: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2bba7a5: add    r14,0x160
    0x2bba7ac: mov    rdi,rbx
    0x2bba7af: mov    rsi,r14
    0x2bba7b2: call   1e1f940 <AutoVariableString& operator<< <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Map::Player::Visibility::Instance>(AutoVariableString&, FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Map::Player::Visibility::Instance> const&)@plt>
    0x2bba7b7: mov    rax,rbx
    0x2bba7ba: add    rsp,0x8
    0x2bba7be: pop    rbx
    0x2bba7bf: pop    r14
    0x2bba7c1: ret
    0x2bba7c2: mov    r14,rax
    0x2bba7c5: mov    rdi,rbx
    0x2bba7c8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2bba7cd: mov    rdi,r14
    0x2bba7d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2bba740";
}
// XP2 pending 0x2bbb760
const c6::visibility::Instance::LayerArray & c6::visibility::Instance::GetGroupLayerArray(GameCore::Map::Player::Visibility::VisibilityGroup eGroup) const {
    /* XP2 assembly
    0x2bbb760: lea    rcx,[rdi+0x198]
    0x2bbb767: lea    rax,[rdi+0x290]
    0x2bbb76e: test   esi,esi
    0x2bbb770: cmove  rax,rcx
    0x2bbb774: ret
    */
    throw "TODO: reconstruct 0x2bbb760";
}
// XP2 pending 0x2bbb120
void c6::visibility::Instance::OnLayerDesync(FAutoVariableBase * desyncedVariableBase) {
    /* XP2 assembly
    0x2bbb120: jmp    1ea2b80 <GameCore::Map::Player::Visibility::Instance::InitializeVisibilityLayer()@plt>
    */
    throw "TODO: reconstruct 0x2bbb120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Player::Visibility::Instance::Layer
// XP2 pending 0x2bbfb90
c6::visibility::Instance::Layer::Layer() {
    /* XP2 assembly
    0x2bbfb90: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x2bbfb97: xorps  xmm0,xmm0
    0x2bbfb9a: movups XMMWORD PTR [rdi+0x8],xmm0
    0x2bbfb9e: ret
    */
    throw "TODO: reconstruct 0x2bbfb90";
}
// XP2 pending 0x2bbaa40
c6::visibility::Instance::Layer::~Layer() {
    /* XP2 assembly
    0x2bbaa40: jmp    1e6a5e0 <GameCore::Map::Player::Visibility::Instance::Layer::Destroy()@plt>
    */
    throw "TODO: reconstruct 0x2bbaa40";
}
// XP2 pending 0x2bba9e0
bool c6::visibility::Instance::Layer::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2bba9e0: push   r14
    0x2bba9e2: push   rbx
    0x2bba9e3: push   rax
    0x2bba9e4: mov    r14,rsi
    0x2bba9e7: mov    rbx,rdi
    0x2bba9ea: mov    rdi,r14
    0x2bba9ed: mov    rsi,rbx
    0x2bba9f0: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2bba9f5: lea    rsi,[rbx+0x4]
    0x2bba9f9: mov    rdi,r14
    0x2bba9fc: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2bbaa01: lea    rsi,[rbx+0x8]
    0x2bbaa05: mov    rdi,r14
    0x2bbaa08: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2bbaa0d: lea    rsi,[rbx+0xc]
    0x2bbaa11: mov    rdi,r14
    0x2bbaa14: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2bbaa19: mov    esi,DWORD PTR [rbx+0x8]
    0x2bbaa1c: mov    edx,DWORD PTR [rbx+0xc]
    0x2bbaa1f: mov    rdi,rbx
    0x2bbaa22: call   1f24fd0 <GameCore::Map::Player::Visibility::Instance::Layer::Initialize(unsigned int, unsigned int)@plt>
    0x2bbaa27: mov    rdi,rbx
    0x2bbaa2a: mov    rsi,r14
    0x2bbaa2d: call   1eb69f0 <GameCore::Map::Player::Visibility::Instance::Layer::ReadCountData(Serialization::IStream&)@plt>
    0x2bbaa32: mov    al,0x1
    0x2bbaa34: add    rsp,0x8
    0x2bbaa38: pop    rbx
    0x2bbaa39: pop    r14
    0x2bbaa3b: ret
    */
    throw "TODO: reconstruct 0x2bba9e0";
}
// XP2 pending 0x2bba5f0
bool c6::visibility::Instance::Layer::ReadCountData(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2bba5f0: push   rax
    0x2bba5f1: mov    rax,QWORD PTR [rdi+0x10]
    0x2bba5f5: mov    edx,DWORD PTR [rdi+0x8]
    0x2bba5f8: mov    rdi,rsi
    0x2bba5fb: mov    rsi,rax
    0x2bba5fe: call   1e93ef0 <Serialization::ReadArray(Serialization::IStream&, short*, unsigned long)@plt>
    0x2bba603: mov    al,0x1
    0x2bba605: pop    rcx
    0x2bba606: ret
    */
    throw "TODO: reconstruct 0x2bba5f0";
}
// XP2 pending 0x2bba970
bool c6::visibility::Instance::Layer::Write(Serialization::OStream & writeTo) const {
    /* XP2 assembly
    0x2bba970: push   r14
    0x2bba972: push   rbx
    0x2bba973: push   rax
    0x2bba974: mov    r14,rsi
    0x2bba977: mov    rbx,rdi
    0x2bba97a: mov    rdi,r14
    0x2bba97d: mov    rsi,rbx
    0x2bba980: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2bba985: lea    rsi,[rbx+0x4]
    0x2bba989: mov    rdi,r14
    0x2bba98c: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2bba991: lea    rsi,[rbx+0x8]
    0x2bba995: mov    rdi,r14
    0x2bba998: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2bba99d: lea    rsi,[rbx+0xc]
    0x2bba9a1: mov    rdi,r14
    0x2bba9a4: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2bba9a9: mov    rdi,rbx
    0x2bba9ac: mov    rsi,r14
    0x2bba9af: call   1e15370 <GameCore::Map::Player::Visibility::Instance::Layer::WriteCountData(Serialization::OStream&) const@plt>
    0x2bba9b4: mov    al,0x1
    0x2bba9b6: add    rsp,0x8
    0x2bba9ba: pop    rbx
    0x2bba9bb: pop    r14
    0x2bba9bd: ret
    */
    throw "TODO: reconstruct 0x2bba970";
}
// XP2 pending 0x2bba830
AutoVariableString c6::visibility::Instance::Layer::toString() const {
    /* XP2 assembly
    0x2bba830: push   rbp
    0x2bba831: push   r15
    0x2bba833: push   r14
    0x2bba835: push   r13
    0x2bba837: push   r12
    0x2bba839: push   rbx
    0x2bba83a: push   rax
    0x2bba83b: mov    r14,rsi
    0x2bba83e: mov    r13,rdi
    0x2bba841: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2bba846: lea    rsi,[rip+0x3b00fd]        # 2f6a94a <Serialization::CurrentVersion+0x5a>
    0x2bba84d: mov    rdi,r13
    0x2bba850: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2bba855: mov    rdi,r13
    0x2bba858: mov    rsi,r14
    0x2bba85b: call   1e40710 <operator<<(AutoVariableString&, unsigned int const&)@plt>
    0x2bba860: lea    rsi,[rip+0x3b00e7]        # 2f6a94e <Serialization::CurrentVersion+0x5e>
    0x2bba867: mov    rdi,r13
    0x2bba86a: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2bba86f: lea    rsi,[r14+0x4]
    0x2bba873: mov    rdi,r13
    0x2bba876: call   1e40710 <operator<<(AutoVariableString&, unsigned int const&)@plt>
    0x2bba87b: lea    rsi,[rip+0x3b00d5]        # 2f6a957 <Serialization::CurrentVersion+0x67>
    0x2bba882: mov    rdi,r13
    0x2bba885: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2bba88a: lea    r15,[r14+0x8]
    0x2bba88e: mov    rdi,r13
    0x2bba891: mov    rsi,r15
    0x2bba894: call   1e40710 <operator<<(AutoVariableString&, unsigned int const&)@plt>
    0x2bba899: lea    rsi,[rip+0x3b00c0]        # 2f6a960 <Serialization::CurrentVersion+0x70>
    0x2bba8a0: mov    rdi,r13
    0x2bba8a3: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2bba8a8: lea    rsi,[r14+0xc]
    0x2bba8ac: mov    rdi,r13
    0x2bba8af: call   1e40710 <operator<<(AutoVariableString&, unsigned int const&)@plt>
    0x2bba8b4: lea    rsi,[rip+0x3b00b2]        # 2f6a96d <Serialization::CurrentVersion+0x7d>
    0x2bba8bb: mov    rdi,r13
    0x2bba8be: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2bba8c3: cmp    DWORD PTR [r15],0x0
    0x2bba8c7: je     2bba90f
    0x2bba8c9: xor    ebx,ebx
    0x2bba8cb: lea    r12,[rip+0x271e92]        # 2e2c764 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x304>
    0x2bba8d2: xor    ebp,ebp
    0x2bba8d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2bba8e0: test   rbp,rbp
    0x2bba8e3: je     2bba8f0
    0x2bba8e5: mov    rdi,r13
    0x2bba8e8: mov    rsi,r12
    0x2bba8eb: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2bba8f0: mov    rsi,QWORD PTR [r14+0x10]
    0x2bba8f4: add    rsi,rbx
    0x2bba8f7: mov    rdi,r13
    0x2bba8fa: call   1f7ea40 <operator<<(AutoVariableString&, short const&)@plt>
    0x2bba8ff: add    rbp,0x1
    0x2bba903: mov    eax,DWORD PTR [r15]
    0x2bba906: add    rbx,0x2
    0x2bba90a: cmp    rbp,rax
    0x2bba90d: jb     2bba8e0
    0x2bba90f: lea    rsi,[rip+0x2db4a4]        # 2e95dba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x68a>
    0x2bba916: mov    rdi,r13
    0x2bba919: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2bba91e: mov    rax,r13
    0x2bba921: add    rsp,0x8
    0x2bba925: pop    rbx
    0x2bba926: pop    r12
    0x2bba928: pop    r13
    0x2bba92a: pop    r14
    0x2bba92c: pop    r15
    0x2bba92e: pop    rbp
    0x2bba92f: ret
    0x2bba930: jmp    2bba932
    0x2bba932: mov    r14,rax
    0x2bba935: mov    rdi,r13
    0x2bba938: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2bba93d: mov    rdi,r14
    0x2bba940: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2bba830";
}
// XP2 pending 0x2bbab20
bool c6::visibility::Instance::Layer::WriteCountData(Serialization::OStream & writeTo) const {
    /* XP2 assembly
    0x2bbab20: push   rax
    0x2bbab21: mov    rax,QWORD PTR [rdi+0x10]
    0x2bbab25: mov    edx,DWORD PTR [rdi+0x8]
    0x2bbab28: mov    rdi,rsi
    0x2bbab2b: mov    rsi,rax
    0x2bbab2e: call   1f06500 <Serialization::WriteArray(Serialization::OStream&, short const*, unsigned long)@plt>
    0x2bbab33: mov    al,0x1
    0x2bbab35: pop    rcx
    0x2bbab36: ret
    */
    throw "TODO: reconstruct 0x2bbab20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Player::Visibility::Manager
// XP2 pending 0x2bc14d0
c6::visibility::Manager::Manager() {
    /* XP2 assembly
    0x2bc14d0: mov    DWORD PTR [rdi],0x0
    0x2bc14d6: mov    QWORD PTR [rdi+0x8],0x0
    0x2bc14de: mov    QWORD PTR [rdi+0x18],0xffffffffffffffff
    0x2bc14e6: mov    DWORD PTR [rdi+0x20],0xffffffff
    0x2bc14ed: mov    WORD PTR [rdi+0x2a],0x0
    0x2bc14f3: xorps  xmm0,xmm0
    0x2bc14f6: movups XMMWORD PTR [rdi+0x40],xmm0
    0x2bc14fa: movups XMMWORD PTR [rdi+0x30],xmm0
    0x2bc14fe: mov    QWORD PTR [rdi+0x50],0x0
    0x2bc1506: mov    QWORD PTR [rip+0x104511b],rdi        # 3c06628 <GameCore::Map::Player::Visibility::ms_pkInstance>
    0x2bc150d: ret
    */
    throw "TODO: reconstruct 0x2bc14d0";
}
// XP2 pending 0x2bc1510
c6::visibility::Manager::~Manager() {
    /* XP2 assembly
    0x2bc1510: push   r14
    0x2bc1512: push   rbx
    0x2bc1513: push   rax
    0x2bc1514: mov    rbx,rdi
    0x2bc1517: mov    r14,QWORD PTR [rbx+0x50]
    0x2bc151b: mov    QWORD PTR [rbx+0x50],0x0
    0x2bc1523: test   r14,r14
    0x2bc1526: je     2bc1538
    0x2bc1528: mov    rdi,r14
    0x2bc152b: call   1f53b90 <GameCore::Map::Player::Visibility::Instance::~Instance()@plt>
    0x2bc1530: mov    rdi,r14
    0x2bc1533: call   1e79f60 <operator delete(void*)@plt>
    0x2bc1538: mov    r14,QWORD PTR [rbx+0x48]
    0x2bc153c: mov    QWORD PTR [rbx+0x48],0x0
    0x2bc1544: test   r14,r14
    0x2bc1547: je     2bc1559
    0x2bc1549: mov    rdi,r14
    0x2bc154c: call   1f53b90 <GameCore::Map::Player::Visibility::Instance::~Instance()@plt>
    0x2bc1551: mov    rdi,r14
    0x2bc1554: call   1e79f60 <operator delete(void*)@plt>
    0x2bc1559: add    rbx,0x30
    0x2bc155d: mov    rdi,rbx
    0x2bc1560: add    rsp,0x8
    0x2bc1564: pop    rbx
    0x2bc1565: pop    r14
    0x2bc1567: jmp    1f0f9c0 <std::__1::__vector_base<std::__1::unique_ptr<GameCore::Map::Player::Visibility::Instance, std::__1::default_delete<GameCore::Map::Player::Visibility::Instance> >, std::__1::allocator<std::__1::unique_ptr<GameCore::Map::Player::Visibility::Instance, std::__1::default_delete<GameCore::Map::Player::Visibility::Instance> > > >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2bc1510";
}
// XP2 pending 0x2bc5210
const GameCore::Map::Player::Visibility::Instance & c6::visibility::Manager::GetNoVisibilityInstance() const {
    /* XP2 assembly
    0x2bc5210: mov    rax,QWORD PTR [rdi+0x48]
    0x2bc5214: ret
    */
    throw "TODO: reconstruct 0x2bc5210";
}
// XP2 pending 0x2bc5230
const GameCore::Map::Player::Visibility::Instance & c6::visibility::Manager::GetAllVisibilityInstance() const {
    /* XP2 assembly
    0x2bc5230: mov    rax,QWORD PTR [rdi+0x50]
    0x2bc5234: ret
    */
    throw "TODO: reconstruct 0x2bc5230";
}
// XP2 pending 0x2c91ea0
bool c6::visibility::Manager::IsValid(int iX, int iY) const {
    /* XP2 assembly
    0x2c91ea0: cmp    DWORD PTR [rdi+0x10],esi
    0x2c91ea3: jbe    2c91eac
    0x2c91ea5: cmp    DWORD PTR [rdi+0x14],edx
    0x2c91ea8: seta   al
    0x2c91eab: ret
    0x2c91eac: xor    eax,eax
    0x2c91eae: ret
    */
    throw "TODO: reconstruct 0x2c91ea0";
}
// XP2 pending 0x2c91ec0
bool c6::visibility::Manager::IsValid(GameCore::PlotCoord kLocation) const {
    /* XP2 assembly
    0x2c91ec0: mov    eax,DWORD PTR [rsi]
    0x2c91ec2: cmp    eax,DWORD PTR [rdi+0x10]
    0x2c91ec5: jae    2c91ed1
    0x2c91ec7: mov    eax,DWORD PTR [rsi+0x4]
    0x2c91eca: cmp    eax,DWORD PTR [rdi+0x14]
    0x2c91ecd: setb   al
    0x2c91ed0: ret
    0x2c91ed1: xor    eax,eax
    0x2c91ed3: ret
    */
    throw "TODO: reconstruct 0x2c91ec0";
}
// XP2 pending 0x2c91f00
bool c6::visibility::Manager::IsValid(uint uiPlotIndex) const {
    /* XP2 assembly
    0x2c91f00: mov    eax,DWORD PTR [rdi+0x14]
    0x2c91f03: imul   eax,DWORD PTR [rdi+0x10]
    0x2c91f07: cmp    eax,esi
    0x2c91f09: seta   al
    0x2c91f0c: ret
    */
    throw "TODO: reconstruct 0x2c91f00";
}
// XP2 pending 0x2bc1430
AutoVariableString c6::visibility::Manager::toString() const {
    /* XP2 assembly
    0x2bc1430: push   r15
    0x2bc1432: push   r14
    0x2bc1434: push   r12
    0x2bc1436: push   rbx
    0x2bc1437: push   rax
    0x2bc1438: mov    r14,rsi
    0x2bc143b: mov    r15,rdi
    0x2bc143e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2bc1443: mov    esi,0x200
    0x2bc1448: mov    rdi,r15
    0x2bc144b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2bc1450: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x2bc1455: mov    rdi,rax
    0x2bc1458: call   1e9b910 <GameCore::Player::Manager::GetAliveIDs() const@plt>
    0x2bc145d: mov    r12,rax
    0x2bc1460: mov    rdi,r12
    0x2bc1463: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2bc1468: mov    rbx,rax
    0x2bc146b: mov    rdi,r12
    0x2bc146e: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2bc1473: mov    r12,rax
    0x2bc1476: cmp    rbx,r12
    0x2bc1479: je     2bc149e
    0x2bc147b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2bc1480: mov    esi,DWORD PTR [rbx]
    0x2bc1482: mov    rdi,r14
    0x2bc1485: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2bc148a: mov    rdi,r15
    0x2bc148d: mov    rsi,rax
    0x2bc1490: call   1f28c50 <operator<<(AutoVariableString&, GameCore::Map::Player::Visibility::Instance const&)@plt>
    0x2bc1495: add    rbx,0x4
    0x2bc1499: cmp    r12,rbx
    0x2bc149c: jne    2bc1480
    0x2bc149e: mov    rax,r15
    0x2bc14a1: add    rsp,0x8
    0x2bc14a5: pop    rbx
    0x2bc14a6: pop    r12
    0x2bc14a8: pop    r14
    0x2bc14aa: pop    r15
    0x2bc14ac: ret
    0x2bc14ad: jmp    2bc14b1
    0x2bc14af: jmp    2bc14b1
    0x2bc14b1: mov    rbx,rax
    0x2bc14b4: mov    rdi,r15
    0x2bc14b7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2bc14bc: mov    rdi,rbx
    0x2bc14bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2bc1430";
}
// XP2 pending 0x2bc5250
GameCore::Map::Player::Visibility::Manager & c6::visibility::Manager::GetInstance() {
    /* XP2 assembly
    0x2bc5250: mov    rax,QWORD PTR [rip+0x10413d1]        # 3c06628 <GameCore::Map::Player::Visibility::ms_pkInstance>
    0x2bc5257: ret
    */
    throw "TODO: reconstruct 0x2bc5250";
}
// XP2 pending 0x2bc13d0
void c6::visibility::Manager::Validate() {
    /* XP2 assembly
    0x2bc13d0: ret
    */
    throw "TODO: reconstruct 0x2bc13d0";
}
// XP2 pending 0x2bc5220
GameCore::Map::Player::Visibility::Instance & c6::visibility::Manager::EditNoVisibilityInstance() {
    /* XP2 assembly
    0x2bc5220: mov    rax,QWORD PTR [rdi+0x48]
    0x2bc5224: ret
    */
    throw "TODO: reconstruct 0x2bc5220";
}
// XP2 pending 0x2bc5240
GameCore::Map::Player::Visibility::Instance & c6::visibility::Manager::EditAllVisibilityInstance() {
    /* XP2 assembly
    0x2bc5240: mov    rax,QWORD PTR [rdi+0x50]
    0x2bc5244: ret
    */
    throw "TODO: reconstruct 0x2bc5240";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis
// XP2 pending 0x2435f70
c6::visibility::AdjustPlayerAllAlliancesProvideSharedVis::~AdjustPlayerAllAlliancesProvideSharedVis() {
    /* XP2 assembly
    0x2435f70: push   rbx
    0x2435f71: mov    rbx,rdi
    0x2435f74: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435f79: mov    rdi,rbx
    0x2435f7c: pop    rbx
    0x2435f7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435f70";
}
// XP2 pending 0x2585ab0
c6::visibility::AdjustPlayerAllAlliancesProvideSharedVis::AdjustPlayerAllAlliancesProvideSharedVis() {
    /* XP2 assembly
    0x2585ab0: push   rbx
    0x2585ab1: mov    rbx,rdi
    0x2585ab4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2585ab9: mov    rax,QWORD PTR [rip+0x1599ce0]        # 3b1f7a0 <vtable for GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis+0xcd828>
    0x2585ac0: add    rax,0x10
    0x2585ac4: mov    QWORD PTR [rbx],rax
    0x2585ac7: pop    rbx
    0x2585ac8: ret
    */
    throw "TODO: reconstruct 0x2585ab0";
}
// XP2 pending 0x23a59a0
const char * c6::visibility::AdjustPlayerAllAlliancesProvideSharedVis::GetTypeName() {
    /* XP2 assembly
    0x23a59a0: lea    rax,[rip+0xaf8af3]        # 2e9e49a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8d6a>
    0x23a59a7: ret
    */
    throw "TODO: reconstruct 0x23a59a0";
}
// XP2 pending 0x23a59b0
void c6::visibility::AdjustPlayerAllAlliancesProvideSharedVis::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a59b0: ret
    */
    throw "TODO: reconstruct 0x23a59b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AllianceGrantSharedVis
// XP2 pending 0x24366b0
c6::visibility::AllianceGrantSharedVis::~AllianceGrantSharedVis() {
    /* XP2 assembly
    0x24366b0: push   rbx
    0x24366b1: mov    rbx,rdi
    0x24366b4: mov    rax,QWORD PTR [rip+0x16d1d25]        # 3b083e0 <vtable for GameEffects::Effects::AllianceGrantSharedVis+0xb42a8>
    0x24366bb: add    rax,0x10
    0x24366bf: mov    QWORD PTR [rbx],rax
    0x24366c2: lea    rdi,[rbx+0x8]
    0x24366c6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x24366cb: mov    rdi,rbx
    0x24366ce: pop    rbx
    0x24366cf: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x24366b0";
}
// XP2 pending 0x24366e0
c6::visibility::AllianceGrantSharedVis::~AllianceGrantSharedVis() {
    /* XP2 assembly
    0x24366e0: push   rbx
    0x24366e1: mov    rbx,rdi
    0x24366e4: call   1e99de0 <GameEffects::Effects::AllianceGrantSharedVis::~AllianceGrantSharedVis()@plt>
    0x24366e9: mov    rdi,rbx
    0x24366ec: pop    rbx
    0x24366ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24366e0";
}
// XP2 pending 0x2597910
c6::visibility::AllianceGrantSharedVis::AllianceGrantSharedVis() {
    /* XP2 assembly
    0x2597910: push   rbx
    0x2597911: mov    rbx,rdi
    0x2597914: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x2597919: mov    rax,QWORD PTR [rip+0x1570ac0]        # 3b083e0 <vtable for GameEffects::Effects::AllianceGrantSharedVis+0xb42a8>
    0x2597920: add    rax,0x10
    0x2597924: mov    QWORD PTR [rbx],rax
    0x2597927: xorps  xmm0,xmm0
    0x259792a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x259792e: pop    rbx
    0x259792f: ret
    */
    throw "TODO: reconstruct 0x2597910";
}
// XP2 pending 0x23aa050
const char * c6::visibility::AllianceGrantSharedVis::GetTypeName() {
    /* XP2 assembly
    0x23aa050: lea    rax,[rip+0xaf4f7f]        # 2e9efd6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x98a6>
    0x23aa057: ret
    */
    throw "TODO: reconstruct 0x23aa050";
}
// XP2 pending 0x23aa060
void c6::visibility::AllianceGrantSharedVis::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aa060: ret
    */
    throw "TODO: reconstruct 0x23aa060";
}
#endif // XP2 scaffold
