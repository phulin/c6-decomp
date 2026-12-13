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
    throw "TODO: reconstruct 0x2bbb130";
}
// XP2 pending 0x2bbb6d0
void c6::visibility::Instance::Uninitialize() {
    throw "TODO: reconstruct 0x2bbb6d0";
}
// XP2 pending 0x28e04c0
GameCore::Map::Player::Visibility::Manager & c6::visibility::Instance::GetParent() const {
    throw "TODO: reconstruct 0x28e04c0";
}
// XP2 pending 0x2bbb890
bool c6::visibility::Instance::IsGroupLayerIndexVisible(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiPlotIndex, uint uiLayerIndex) const {
    throw "TODO: reconstruct 0x2bbb890";
}
// XP2 pending 0x2bba740
AutoVariableString c6::visibility::Instance::toString() const {
    throw "TODO: reconstruct 0x2bba740";
}
// XP2 pending 0x2bbb760
const c6::visibility::Instance::LayerArray & c6::visibility::Instance::GetGroupLayerArray(GameCore::Map::Player::Visibility::VisibilityGroup eGroup) const {
    throw "TODO: reconstruct 0x2bbb760";
}
// XP2 pending 0x2bbb120
void c6::visibility::Instance::OnLayerDesync(FAutoVariableBase * desyncedVariableBase) {
    throw "TODO: reconstruct 0x2bbb120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Player::Visibility::Instance::Layer
// XP2 pending 0x2bbfb90
c6::visibility::Instance::Layer::Layer() {
    throw "TODO: reconstruct 0x2bbfb90";
}
// XP2 pending 0x2bbaa40
c6::visibility::Instance::Layer::~Layer() {
    throw "TODO: reconstruct 0x2bbaa40";
}
// XP2 pending 0x2bba9e0
bool c6::visibility::Instance::Layer::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2bba9e0";
}
// XP2 pending 0x2bba5f0
bool c6::visibility::Instance::Layer::ReadCountData(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2bba5f0";
}
// XP2 pending 0x2bba970
bool c6::visibility::Instance::Layer::Write(Serialization::OStream & writeTo) const {
    throw "TODO: reconstruct 0x2bba970";
}
// XP2 pending 0x2bba830
AutoVariableString c6::visibility::Instance::Layer::toString() const {
    throw "TODO: reconstruct 0x2bba830";
}
// XP2 pending 0x2bbab20
bool c6::visibility::Instance::Layer::WriteCountData(Serialization::OStream & writeTo) const {
    throw "TODO: reconstruct 0x2bbab20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Player::Visibility::Manager
// XP2 pending 0x2bc14d0
c6::visibility::Manager::Manager() {
    throw "TODO: reconstruct 0x2bc14d0";
}
// XP2 pending 0x2bc1510
c6::visibility::Manager::~Manager() {
    throw "TODO: reconstruct 0x2bc1510";
}
// XP2 pending 0x2bc5210
const GameCore::Map::Player::Visibility::Instance & c6::visibility::Manager::GetNoVisibilityInstance() const {
    throw "TODO: reconstruct 0x2bc5210";
}
// XP2 pending 0x2bc5230
const GameCore::Map::Player::Visibility::Instance & c6::visibility::Manager::GetAllVisibilityInstance() const {
    throw "TODO: reconstruct 0x2bc5230";
}
// XP2 pending 0x2c91ea0
bool c6::visibility::Manager::IsValid(int iX, int iY) const {
    throw "TODO: reconstruct 0x2c91ea0";
}
// XP2 pending 0x2c91ec0
bool c6::visibility::Manager::IsValid(GameCore::PlotCoord kLocation) const {
    throw "TODO: reconstruct 0x2c91ec0";
}
// XP2 pending 0x2c91f00
bool c6::visibility::Manager::IsValid(uint uiPlotIndex) const {
    throw "TODO: reconstruct 0x2c91f00";
}
// XP2 pending 0x2bc1430
AutoVariableString c6::visibility::Manager::toString() const {
    throw "TODO: reconstruct 0x2bc1430";
}
// XP2 pending 0x2bc5250
GameCore::Map::Player::Visibility::Manager & c6::visibility::Manager::GetInstance() {
    throw "TODO: reconstruct 0x2bc5250";
}
// XP2 pending 0x2bc13d0
void c6::visibility::Manager::Validate() {
    throw "TODO: reconstruct 0x2bc13d0";
}
// XP2 pending 0x2bc5220
GameCore::Map::Player::Visibility::Instance & c6::visibility::Manager::EditNoVisibilityInstance() {
    throw "TODO: reconstruct 0x2bc5220";
}
// XP2 pending 0x2bc5240
GameCore::Map::Player::Visibility::Instance & c6::visibility::Manager::EditAllVisibilityInstance() {
    throw "TODO: reconstruct 0x2bc5240";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis
// XP2 pending 0x2435f70
c6::visibility::AdjustPlayerAllAlliancesProvideSharedVis::~AdjustPlayerAllAlliancesProvideSharedVis() {
    throw "TODO: reconstruct 0x2435f70";
}
// XP2 pending 0x2585ab0
c6::visibility::AdjustPlayerAllAlliancesProvideSharedVis::AdjustPlayerAllAlliancesProvideSharedVis() {
    throw "TODO: reconstruct 0x2585ab0";
}
// XP2 pending 0x23a59a0
const char * c6::visibility::AdjustPlayerAllAlliancesProvideSharedVis::GetTypeName() {
    throw "TODO: reconstruct 0x23a59a0";
}
// XP2 pending 0x23a59b0
void c6::visibility::AdjustPlayerAllAlliancesProvideSharedVis::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a59b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AllianceGrantSharedVis
// XP2 pending 0x24366b0
c6::visibility::AllianceGrantSharedVis::~AllianceGrantSharedVis() {
    throw "TODO: reconstruct 0x24366b0";
}
// XP2 pending 0x24366e0
c6::visibility::AllianceGrantSharedVis::~AllianceGrantSharedVis() {
    throw "TODO: reconstruct 0x24366e0";
}
// XP2 pending 0x2597910
c6::visibility::AllianceGrantSharedVis::AllianceGrantSharedVis() {
    throw "TODO: reconstruct 0x2597910";
}
// XP2 pending 0x23aa050
const char * c6::visibility::AllianceGrantSharedVis::GetTypeName() {
    throw "TODO: reconstruct 0x23aa050";
}
// XP2 pending 0x23aa060
void c6::visibility::AllianceGrantSharedVis::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23aa060";
}
#endif // XP2 scaffold
