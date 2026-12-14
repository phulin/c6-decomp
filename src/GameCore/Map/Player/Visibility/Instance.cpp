#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Player/Discovery.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Map/Instance.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace Simulation::Visibility {
namespace {
GameCore::Map::Player::Visibility::Manager* ms_pkInstance = nullptr;
constexpr std::array<Index, 3> content{0xf7a356cf, 0xd180288f, 0xa8a6f95c};

Index linear(Index width, PlotCoord coord) {
    return static_cast<Index>(coord.y) * width + static_cast<Index>(coord.x);
}
} // namespace

}

namespace GameCore::Map::Player::Visibility {

// Linux XP2 RVA 0x2bbab70
Instance::Instance() : archive_(*this, "Visibility::Instance") {
    archive_.Register("m_uiPlotCount", &size_);
    archive_.Register("m_uiGridWidth", &width_);
    archive_.Register("m_uiGridHeight", &height_);
    archive_.Register("m_uiCachedNumRevealedHexes", &revealed_count_);
    archive_.Register("m_bWrapX", &wrap_x_);
    archive_.Register("m_bWrapY", &wrap_y_);
    archive_.Register("m_bCachedNumRevealedHexesOld", &dirty_);
    archive_.Register("m_pbPlayerRevealed", &revealed_);
    archive_.Register("m_aExplicitLayers", &layers_[Simulation::Visibility::own]);
    archive_.Register("m_aCombinedLayers", &layers_[Simulation::Visibility::combined]);
    archive_.Register("m_aOutgoingVisibilityBlockers", &blockers_);
    archive_.Register("m_aOutgoingVisibility", &outgoing_);
}

// Linux XP2 RVA 0x2bbb130
Instance::~Instance() {
    Destroy();
    archive_.Close();
}

// Linux XP2 RVA 0x28e04c0
Manager& Instance::GetParent() const { return *parent_; }

// Linux XP2 RVA 0x2bbb6d0
void Instance::Uninitialize() {
    archive_.SetID(UINT32_MAX);
    initialized_ = false;
    parent_ = nullptr;
    player_ = -1;
    revealed_count_ = 0;
    dirty_ = false;
}

// Linux XP2 RVA 0x2bbb120
void Instance::OnLayerDesync(FAutoVariableBase*) {
    InitializeVisibilityLayer();
}

// Linux XP2 RVA 0x2bbb760
const Instance::LayerArray& Instance::GetGroupLayerArray(Simulation::Visibility::Group group) const {
    return layers_[group == Simulation::Visibility::own ? Simulation::Visibility::own : Simulation::Visibility::combined];
}

// Linux XP2 RVA 0x2bbb740
Instance::LayerArray& Instance::EditGroupLayerArray(Simulation::Visibility::Group group) {
    return layers_[group == Simulation::Visibility::own ? Simulation::Visibility::own : Simulation::Visibility::combined];
}

// Linux XP2 RVA 0x2bba4c0
void Instance::Validate(const GameCore::Map::Improvement::Builder& world) {
    auto validate = [&](Simulation::Visibility::Index id, const auto& rows) {
        auto* layer = FindLayer(Simulation::Visibility::own, id);
        if (!layer) return;
        for (Simulation::Visibility::Index i = layer->GetSize(); i != 0; --i) {
            const Simulation::Visibility::Id value = layer->GetCount(i - 1);
            if (value != -1 && rows.GetIndex(Simulation::Visibility::Index(value)) == -1)
                layer->SetCount(i - 1, -1);
        }
    };
    validate(Simulation::Visibility::content[1], Simulation::TradeOperations::Resources{world.yields.defs});
    validate(Simulation::Visibility::content[0], Simulation::UnitOperations::Improvements{world});
}

// Linux XP2 RVA 0x2bbfb90
Instance::Layer::Layer() : id(UINT32_MAX), index(UINT32_MAX) {}

// Linux XP2 RVA 0x2bbaa40
Instance::Layer::~Layer() { Destroy(); }

// Linux XP2 RVA 0x2bbab40
void Instance::Layer::MoveCopy(Layer&& source) noexcept {
    id = source.id;
    index = source.index;
    size = std::exchange(source.size, 0);
    width = source.width;
    counts = std::move(source.counts);
}

// Linux XP2 RVA 0x2bbc980
Instance::Layer::Layer(Layer&& source) noexcept { MoveCopy(std::move(source)); }

// Linux XP2 RVA 0x2bbc0d0
Instance::Layer::Layer(Simulation::Visibility::Index id, Simulation::Visibility::Index index) : id(id), index(index) {}

// Linux XP2 RVA 0x2bbaa50
void Instance::Layer::Destroy() {
    if (!counts) return;
    counts.reset();
    size = 0;
}

// Linux XP2 RVA 0x2bbaa80
void Instance::Layer::Initialize(Simulation::Visibility::Index size, Simulation::Visibility::Index row_width) {
    if (this->size && this->size != size) Destroy();
    this->size = size;
    width = row_width;
    if (size && !counts) counts = std::make_unique<Simulation::Visibility::Count[]>(size);
}

// Linux XP2 RVA 0x27be1c0
bool Instance::Layer::IsInitialized() const {
    return counts != nullptr;
}

// Linux XP2 RVA 0x2bbab00
void Instance::Layer::Clear(Simulation::Visibility::Count value) {
    std::fill_n(counts.get(), size, value);
}

// Linux XP2 RVA 0x2bc5970
Simulation::Visibility::Index Instance::Layer::GetIndex() const {
    return index;
}

// Linux XP2 RVA 0x27f5110
Simulation::Visibility::Index Instance::Layer::GetSize() const {
    return size;
}

// Linux XP2 RVA 0x2005450
Simulation::Visibility::Count Instance::Layer::GetCount(Simulation::Visibility::Index plot) const {
    return plot < size ? counts[plot] : 0;
}

// Linux XP2 RVA 0x2bc59e0
Simulation::Visibility::Count* Instance::Layer::GetEntry(Simulation::Visibility::Index plot) {
    if (plot >= size) throw std::out_of_range("Visibility layer plot");
    return counts.get() + plot;
}

// Linux XP2 RVA 0x2bbc5a0
void Instance::Layer::SetCount(Simulation::Visibility::Index plot, Simulation::Visibility::Id value) {
    *GetEntry(plot) = static_cast<Simulation::Visibility::Count>(value);
}

// Linux XP2 RVA 0x2bbc610
Simulation::Visibility::Count Instance::Layer::ChangeCount(Simulation::Visibility::Index plot, Simulation::Visibility::Id delta) {
    auto& count = *GetEntry(plot);
    count = static_cast<Simulation::Visibility::Count>(count + static_cast<Simulation::Visibility::Count>(delta));
    return count;
}

// Linux XP2 RVA 0x2bbb630
Instance::Layer* Instance::FindLayer(Simulation::Visibility::Group group, Simulation::Visibility::Index id) {
    if (group > Simulation::Visibility::combined) return nullptr;
    auto& layers = layers_[group];
    auto it = std::ranges::find(layers, id, &Layer::id);
    return it == layers.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2bbb800
const Instance::Layer* Instance::FindLayer(Simulation::Visibility::Group group, Simulation::Visibility::Index id) const {
    if (group > Simulation::Visibility::combined) return nullptr;
    const auto& layers = GetGroupLayerArray(group);
    auto it = std::ranges::find(layers, id, &Layer::id);
    return it == layers.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x27f50c0
const Instance::Layer* Instance::GetLayerIndex(Simulation::Visibility::Group group, Simulation::Visibility::Index index) const {
    if (group > Simulation::Visibility::combined) return nullptr;
    const auto& layers = GetGroupLayerArray(group);
    return index < layers.size() ? &layers[index] : nullptr;
}

// Linux XP2 RVA 0x2bc54c0
Simulation::Visibility::Index Instance::GetLayerIDIndex(Simulation::Visibility::Index id) const {
    auto* layer = FindLayer(Simulation::Visibility::own, id);
    return layer ? layer->GetIndex() : UINT32_MAX;
}

// Linux XP2 RVA 0x2bc5980
Instance::Layer* Instance::EditLayerIndex(Simulation::Visibility::Group group, Simulation::Visibility::Index index) {
    if (group > Simulation::Visibility::combined || index >= layers_[group].size()) return nullptr;
    return &layers_[group][index];
}

// Linux XP2 RVA 0x2bc54f0
Simulation::Visibility::Count* Instance::EditLayerIndexEntry(Simulation::Visibility::Group group, Simulation::Visibility::Index plot, Simulation::Visibility::Index index) {
    auto* layer = EditLayerIndex(group, index);
    return layer ? layer->GetEntry(plot) : nullptr;
}

// Linux XP2 RVA 0x2bc5530
Simulation::Visibility::Count* Instance::EditLayerEntry(Simulation::Visibility::Group group, Simulation::Visibility::Index plot, Simulation::Visibility::Index id) {
    auto* layer = FindLayer(group, id);
    return layer ? layer->GetEntry(plot) : nullptr;
}

// Linux XP2 RVA 0x2bbb510
Instance::Layer& Instance::EditLayer(Simulation::Visibility::Group group, Simulation::Visibility::Index id) {
    if (auto* layer = FindLayer(group, id)) {
        if (!layer->IsInitialized()) layer->Initialize(size_, width_);
        return *layer;
    }
    // Keep indices aligned, but allocate counts only for the requested group.
    for (Simulation::Visibility::Group g : {Simulation::Visibility::own, Simulation::Visibility::combined}) {
        auto& layers = EditGroupLayerArray(g);
        layers.push_back({id, static_cast<Simulation::Visibility::Index>(layers.size())});
        if (g == group) layers.back().Initialize(size_, width_);
    }
    InitializeVisibilityLayer();
    return layers_.at(group).back();
}

// Linux XP2 RVA 0x2bba5e0
Instance::Layer& Instance::AddLayer(Simulation::Visibility::Group group, Simulation::Visibility::Index id) {
    return EditLayer(group, id);
}

// Linux XP2 RVA 0x2bba5a0
void Instance::InitializeVisibilityLayer() {
    for (Simulation::Visibility::Group group : {Simulation::Visibility::own, Simulation::Visibility::combined}) sight_layers_[group] = &EditLayer(group, Simulation::Visibility::sight);
}

// Linux XP2 RVA 0x2bbb280
void Instance::Destroy() {
    archive_.SetID(UINT32_MAX);
    for (auto& layers : layers_) layers.clear();
    sight_layers_.fill(nullptr);
    std::vector<std::uint8_t>().swap(revealed_);
    size_ = 0;
}

// Linux XP2 RVA 0x2bbb2f0
bool Instance::Initialize(Manager* manager, Simulation::Visibility::Id player, Simulation::Visibility::Index width, Simulation::Visibility::Index height, bool wrap_x, bool wrap_y) {
    const Simulation::Visibility::Index size = width * height;
    if (initialized_ && parent_ == manager && player_ == player && size_ == size &&
        wrap_x_ == wrap_x && wrap_y_ == wrap_y) return false;
    if (size_ != size) Destroy();
    archive_.SetID(player == -1 ? UINT32_MAX :
        GameCore::Player::ComponentID{static_cast<std::int16_t>(player), 0x25, Simulation::Visibility::Index(player)}.GetBits());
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
Simulation::Visibility::Id Instance::GetPlayerID() const {
    return player_;
}

// Linux XP2 RVA 0x2bc5550
Simulation::Visibility::Count Instance::GetGroupVisibilityCount(Simulation::Visibility::Group group, Simulation::Visibility::Index plot) const {
    return sight_layers_.at(group)->GetCount(plot);
}

// Linux XP2 RVA 0x2bc54a0
void Instance::SetGroupVisibilityCount(Simulation::Visibility::Group group, Simulation::Visibility::Index plot, Simulation::Visibility::Id value) {
    if (group <= Simulation::Visibility::combined) sight_layers_[group]->SetCount(plot, value);
}

// Linux XP2 RVA 0x2bbb780
Simulation::Visibility::Count Instance::ChangeGroupVisibilityCount(Simulation::Visibility::Group group, Simulation::Visibility::Index plot, Simulation::Visibility::Id delta) {
    return sight_layers_.at(group)->ChangeCount(plot, delta);
}

// Linux XP2 RVA 0x2bbb7a0
Simulation::Visibility::Count Instance::ChangeGroupVisibilityCount(Simulation::Visibility::Group group, Simulation::Visibility::Index plot, Simulation::Visibility::Id delta, Simulation::Visibility::Index layer) {
    auto* found = FindLayer(group, layer);
    return found ? found->ChangeCount(plot, delta) : 0;
}

// Linux XP2 RVA 0x2bc5920
Simulation::Visibility::Count Instance::GetVisibilityCount(Simulation::Visibility::Index plot) const {
    return GetGroupVisibilityCount(Simulation::Visibility::combined, plot);
}

// Linux XP2 RVA 0x2d61ee0
Simulation::Visibility::Count Instance::GetVisibilityCount(Simulation::PlotCoord coord) const {
    return GetVisibilityCount(Simulation::Visibility::linear(width_, coord));
}

// Linux XP2 RVA 0x27bd880
Simulation::Visibility::Count Instance::GetVisibilityCount(Simulation::Visibility::Index plot, Simulation::Visibility::Index layer) const {
    const auto* found = FindLayer(Simulation::Visibility::combined, layer);
    if (!found || !found->IsInitialized()) found = FindLayer(Simulation::Visibility::own, layer);
    return found ? found->GetCount(plot) : 0;
}

// Linux XP2 RVA 0x2bbb890
bool Instance::IsGroupLayerIndexVisible(Simulation::Visibility::Group group, Simulation::Visibility::Index plot, Simulation::Visibility::Index index) const {
    const auto* layer = GetLayerIndex(group, index);
    return layer && layer->GetCount(plot) > 0;
}

// Linux XP2 RVA 0x2bbb7d0
bool Instance::IsGroupLayerVisible(Simulation::Visibility::Group group, Simulation::Visibility::Index plot, Simulation::Visibility::Index layer) const {
    const auto* found = FindLayer(group, layer);
    return found && found->GetCount(plot) > 0;
}

// Linux XP2 RVA 0x28e1500
bool Instance::IsLayerVisible(Simulation::Visibility::Index plot, Simulation::Visibility::Index layer) const {
    return IsGroupLayerVisible(Simulation::Visibility::combined, plot, layer);
}

// Linux XP2 RVA 0x28e04a0
bool Instance::IsLayerVisible(Simulation::PlotCoord coord, Simulation::Visibility::Index layer) const {
    return IsLayerVisible(Simulation::Visibility::linear(width_, coord), layer);
}

// Linux XP2 RVA 0x2c91910
bool Instance::IsLayerVisible(Simulation::Visibility::Id x, Simulation::Visibility::Id y, Simulation::Visibility::Index layer) const {
    return IsLayerVisible(Simulation::Visibility::linear(width_, {x, y}), layer);
}

// Linux XP2 RVA 0x2c918e0
bool Instance::IsValid(Simulation::Visibility::Index plot) const {
    return plot < revealed_.size();
}

// Linux XP2 RVA 0x2c91870
bool Instance::IsValid(Simulation::PlotCoord coord) const {
    return Simulation::Visibility::linear(width_, coord) < revealed_.size();
}

// Linux XP2 RVA 0x2c918b0
bool Instance::IsValid(Simulation::Visibility::Id x, Simulation::Visibility::Id y) const {
    return Simulation::Visibility::linear(width_, {x, y}) < revealed_.size();
}

// Linux XP2 RVA 0x1fe6b40
const std::vector<std::uint8_t>& Instance::GetGroupRevealedStateArray(Simulation::Visibility::Group) const {
    return revealed_;
}

// Linux XP2 RVA 0x2bc5510
bool Instance::IsRevealedToGroup(Simulation::Visibility::Group group, Simulation::Visibility::Index plot) const {
    return GetGroupRevealedStateArray(group).at(plot);
}

// Linux XP2 RVA 0x2a4fea0
void Instance::SetGroupRevealed(Simulation::Visibility::Group, Simulation::Visibility::Index plot, bool value) {
    revealed_.at(plot) = value;
    dirty_ = true;
}

// Linux XP2 RVA 0x2bbbb30
Simulation::Visibility::Index Instance::GetNumRevealedHexes() {
    if (dirty_) {
        revealed_count_ = static_cast<Simulation::Visibility::Index>(std::ranges::count(GetGroupRevealedStateArray(Simulation::Visibility::combined), 1));
        dirty_ = false;
    }
    return revealed_count_;
}

// Linux XP2 RVA 0x2036a70
bool Instance::IsRevealed(Simulation::Visibility::Index plot) const {
    return GetGroupRevealedStateArray(Simulation::Visibility::combined).at(plot);
}

// Linux XP2 RVA 0x1fe2370
bool Instance::IsRevealed(Simulation::PlotCoord coord) const {
    return IsRevealed(Simulation::Visibility::linear(width_, coord));
}

// Linux XP2 RVA 0x2849c10
bool Instance::IsRevealed(Simulation::Visibility::Id x, Simulation::Visibility::Id y) const {
    return IsRevealed(Simulation::Visibility::linear(width_, {x, y}));
}

// Linux XP2 RVA 0x213d300
bool Instance::IsVisible(Simulation::Visibility::Index plot) const {
    return GetVisibilityCount(plot) > 0;
}

// Linux XP2 RVA 0x2004030
bool Instance::IsVisible(Simulation::PlotCoord coord) const {
    return GetVisibilityCount(coord) > 0;
}

// Linux XP2 RVA 0x294ac50
bool Instance::IsVisible(Simulation::Visibility::Id x, Simulation::Visibility::Id y) const {
    return GetVisibilityCount(Simulation::Visibility::linear(width_, {x, y})) > 0;
}

// Linux XP2 RVA 0x2bbb9e0
bool Instance::IsVisible(const Simulation::TurnUnit* unit) const {
    if (!unit || !unit->location.IsValid() || !IsVisible(unit->location)) return false;
    const bool ours = unit->movement.owner == player_;
    if (!ours && unit->movement.hidden_visibility &&
        !IsLayerVisible(unit->location, GetParent().GetHiddenVisibilityLayerID(0))) return false;
    std::optional<bool> team;
    if (GetParent().effects.team_visibility) team = GetParent().effects.team_visibility(*unit);
    else if (const auto* map = GetParent().game_.map_instance) {
        const auto& definitions = map->build.game.grants.types;
        if (Simulation::Visibility::Index(unit->type) < definitions.size()) team = definitions[unit->type].team_visibility;
    }
    return team && (!*team || ours);
}

// Linux XP2 RVA 0x26b1230
Simulation::Visibility::State Instance::GetRevealedState(Simulation::Visibility::Index plot) const {
    if (IsVisible(plot)) return Simulation::Visibility::State::visible;
    return IsRevealed(plot) ? Simulation::Visibility::State::revealed : Simulation::Visibility::State::unknown;
}

// Linux XP2 RVA 0x26b0ce0
Simulation::Visibility::State Instance::GetRevealedState(Simulation::PlotCoord coord) const {
    return GetRevealedState(Simulation::Visibility::linear(width_, coord));
}

// Linux XP2 RVA 0x28bdf50
Simulation::Visibility::State Instance::GetRevealedState(Simulation::Visibility::Id x, Simulation::Visibility::Id y) const {
    return GetRevealedState(Simulation::Visibility::linear(width_, {x, y}));
}

// Linux XP2 RVA 0x2bbbac0
Simulation::Visibility::State Instance::GetRevealedState(const Simulation::TurnUnit* unit) const {
    if (!unit || !unit->location.IsValid() || !IsRevealed(unit->location)) return Simulation::Visibility::State::unknown;
    return IsVisible(unit) ? Simulation::Visibility::State::visible : Simulation::Visibility::State::revealed;
}

// Linux XP2 RVA 0x2bbb8c0
Simulation::Visibility::Id Instance::GetAdjacentRevealedCount(Simulation::Visibility::Id x, Simulation::Visibility::Id y) const {
    Simulation::Visibility::Id count = 0;
    for (Simulation::Visibility::Id direction = 0; direction < 6; ++direction) {
        const auto adj = GameCore::Map::IInstance::GetAdjacentPlotCoord(x, y, direction, width_, height_, wrap_x_, wrap_y_);
        if (adj.IsValid() && IsRevealed(adj)) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2bbb950
Simulation::Visibility::Id Instance::GetAdjacentNonRevealedCount(Simulation::Visibility::Id x, Simulation::Visibility::Id y) const {
    Simulation::Visibility::Id count = 0;
    for (Simulation::Visibility::Id direction = 0; direction < 6; ++direction) {
        const auto adj = GameCore::Map::IInstance::GetAdjacentPlotCoord(x, y, direction, width_, height_, wrap_x_, wrap_y_);
        if (adj.IsValid() && !IsRevealed(adj)) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x294ad30
Simulation::Visibility::Id Instance::GetAdjacentNonRevealedCount(Simulation::PlotCoord coord) const {
    return GetAdjacentNonRevealedCount(coord.x, coord.y);
}

// Linux XP2 RVA 0x2bc5580
const std::vector<Simulation::Visibility::PlayerCount>& Instance::GetOutgoingVisibility() const {
    return outgoing_;
}

// Linux XP2 RVA 0x2bc5590
const std::vector<Simulation::Visibility::PlayerCount>& Instance::GetOutgoingVisibilityBlockers() const {
    return blockers_;
}

} // namespace GameCore::Map::Player::Visibility

namespace Simulation::Visibility {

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

}

namespace GameCore::Map::Player::Visibility {

// Linux XP2 RVA 0x2bbbbd0
bool Instance::AddOutgoingVisibility(Simulation::Visibility::Id player) {
    return GetParent().IsValid(player) && Simulation::Visibility::add_reference(outgoing_, player);
}

// Linux XP2 RVA 0x2bbbc60
bool Instance::RemoveOutgoingVisibility(Simulation::Visibility::Id player) {
    return Simulation::Visibility::remove_reference(outgoing_, player);
}

// Linux XP2 RVA 0x2bbbcd0
bool Instance::HasOutgoingVisibilityTo(Simulation::Visibility::Id player) const {
    return GetParent().IsValid(player) && (player == GetPlayerID() ||
        std::ranges::find(outgoing_, player, &Simulation::Visibility::PlayerCount::player) != outgoing_.end());
}

// Linux XP2 RVA 0x2bbbd40
bool Instance::AddOutgoingVisibilityBlocker(Simulation::Visibility::Id player) {
    return GetParent().IsValid(player) && Simulation::Visibility::add_reference(blockers_, player);
}

// Linux XP2 RVA 0x2bbbdd0
bool Instance::RemoveOutgoingVisibilityBlocker(Simulation::Visibility::Id player) {
    return Simulation::Visibility::remove_reference(blockers_, player);
}

// Linux XP2 RVA 0x2bbbe40
bool Instance::HasOutgoingVisibilityBlocker(Simulation::Visibility::Id player) const {
    return GetParent().IsValid(player) && player != GetPlayerID() &&
        std::ranges::find(blockers_, player, &Simulation::Visibility::PlayerCount::player) != blockers_.end();
}

// Linux XP2 RVA 0x2bc14d0
Manager::Manager(Simulation::Initialization::Initializer& game) : game_(game) {
    Simulation::Visibility::ms_pkInstance = this;
}

// Linux XP2 RVA 0x2bc1510
Manager::~Manager() {
    all_.reset();
    none_.reset();
    while (!players_.empty()) players_.pop_back();
}

// Linux XP2 RVA 0x2bc5250
Manager& Manager::GetInstance() { return *Simulation::Visibility::ms_pkInstance; }

// Linux XP2 RVA 0x2bc13d0
void Manager::Validate() {}

// Linux XP2 RVA 0x2bc5210
const Instance& Manager::GetNoVisibilityInstance() const { return *none_; }

// Linux XP2 RVA 0x2bc5220
Instance& Manager::EditNoVisibilityInstance() { return *none_; }

// Linux XP2 RVA 0x2bc5230
const Instance& Manager::GetAllVisibilityInstance() const { return *all_; }

// Linux XP2 RVA 0x2bc5240
Instance& Manager::EditAllVisibilityInstance() { return *all_; }

Simulation::Visibility::Index Manager::slot(Simulation::Visibility::Id player) const {
    if (static_cast<Simulation::Visibility::Index>(player) > Simulation::Initialization::Initializer::scratch_id) return UINT32_MAX;
    if (game_.IsPlayerManagerInitialized())
        return static_cast<Simulation::Visibility::Index>(game_.GetPlayerToIndex()[player]);
    // Standalone visibility fixtures can supply allocation order without a player manager.
    const auto& allocation = game_.allocation;
    auto it = std::ranges::find(allocation, player);
    return it == allocation.end() ? UINT32_MAX : static_cast<Simulation::Visibility::Index>(it - allocation.begin());
}

// Linux XP2 RVA 0x2bc1570
void Manager::Initialize(Simulation::Visibility::Index width, Simulation::Visibility::Index height, bool wrap_x, bool wrap_y) {
    game_.visibility_disabled = false;
    width_ = width;
    height_ = height;
    wrap_x_ = wrap_x;
    wrap_y_ = wrap_y;
    hidden_layers_[0] = GameCore::Utilities::MakeHash("VISIBILITY_LAYER_STEALTH1");
    initialized_ = true;
    for (Simulation::Visibility::Id id : game_.GetWasEverAliveIDs()) InitializePlayer(id);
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
bool Manager::InitializeIndex(Simulation::Visibility::Id index, Simulation::Visibility::Id player) {
    if (index < 0 || !initialized_) return false;
    if (Simulation::Visibility::Index(index) >= players_.size()) players_.resize(Simulation::Visibility::Index(index) + 1);
    players_[index] = std::make_unique<Instance>();
    return players_[index]->Initialize(this, player, width_, height_, wrap_x_, wrap_y_);
}

// Linux XP2 RVA 0x2bc1650
void Manager::InitializePlayer(Simulation::Visibility::Id player) {
    if (!initialized_) return;
    mapping_bound_ = true;
    const Simulation::Visibility::Index index = slot(player);
    if (index == UINT32_MAX) return;
    if (index >= players_.size()) players_.resize(index + 1);
    auto& view = players_[index];
    if (!view) view = std::make_unique<Instance>();
    if (view->Initialize(this, player, width_, height_, wrap_x_, wrap_y_)) {
        for (Simulation::Visibility::Index layer : Simulation::Visibility::content) view->AddLayer(Simulation::Visibility::own, layer).Clear(-1);
        for (Simulation::Visibility::Group group : {Simulation::Visibility::own, Simulation::Visibility::combined}) view->AddLayer(group, hidden_layers_[0]);
    }
    player_count_ = game_.GetWasEverAliveCount();
}

// Linux XP2 RVA 0x2bc1180
void Manager::InitializeCachedValues() {
    none_ = std::make_unique<Instance>();
    EditNoVisibilityInstance().Initialize(this, -1, width_, height_, wrap_x_, wrap_y_);
    all_ = std::make_unique<Instance>();
    auto& all = EditAllVisibilityInstance();
    all.Initialize(this, 1000, width_, height_, wrap_x_, wrap_y_);
    for (Simulation::Visibility::Group group : {Simulation::Visibility::own, Simulation::Visibility::combined}) {
        if (group == Simulation::Visibility::own) {
            for (Simulation::Visibility::Index layer : Simulation::Visibility::content) all.AddLayer(group, layer).Clear(-1);
        }
        all.AddLayer(group, hidden_layers_[0]);
        for (Simulation::Visibility::Index plot = 0; plot < width_ * height_; ++plot) {
            all.SetGroupRevealed(group, plot, true);
            all.SetGroupVisibilityCount(group, plot, 1);
        }
    }
    for (Simulation::Visibility::Index i = 0; i < Simulation::Visibility::content.size(); ++i) content_indices_[i] = all.GetLayerIDIndex(Simulation::Visibility::content[i]);
}

// Linux XP2 RVA 0x27f5e60
Simulation::Visibility::Index Manager::GetPlayerCount() const {
    return player_count_;
}

// Linux XP2 RVA 0x27227b0
bool Manager::IsValid(Simulation::Visibility::Id player) const {
    return static_cast<Simulation::Visibility::Index>(player) < 64 && mapping_bound_ && slot(player) != UINT32_MAX;
}

// Linux XP2 RVA 0x2c91ea0
bool Manager::IsValid(Simulation::Visibility::Id x, Simulation::Visibility::Id y) const {
    return Simulation::Visibility::Index(x) < width_ && Simulation::Visibility::Index(y) < height_;
}

// Linux XP2 RVA 0x2c91ec0
bool Manager::IsValid(Simulation::PlotCoord coord) const {
    return Simulation::Visibility::Index(coord.x) < width_ && Simulation::Visibility::Index(coord.y) < height_;
}

// Linux XP2 RVA 0x2c91f00
bool Manager::IsValid(Simulation::Visibility::Index plot) const {
    return plot < width_ * height_;
}

// Linux XP2 RVA 0x2bc18c0
const Instance& Manager::GetVisibility(Simulation::Visibility::Id player) const {
    if (player == 1000) return GetAllVisibilityInstance();
    if (!IsValid(player)) return GetNoVisibilityInstance();
    return GetVisibilityByIndex(slot(player));
}

// Linux XP2 RVA 0x2bc0fd0
const Instance& Manager::GetVisibilityByIndex(Simulation::Visibility::Index index) const {
    const auto& view = players_.at(index);
    if (!view) throw std::logic_error("Visibility player has not been initialized");
    return *view;
}

// Linux XP2 RVA 0x2bc1960
Instance& Manager::EditVisibility(Simulation::Visibility::Id player) {
    if (player == 1000) return EditAllVisibilityInstance();
    return EditVisibilityByIndex(slot(player));
}

// Linux XP2 RVA 0x2bc1170
Instance& Manager::EditVisibilityByIndex(Simulation::Visibility::Index index) {
    auto& view = players_.at(index);
    if (!view) throw std::logic_error("Visibility player has not been initialized");
    return *view;
}

// Linux XP2 RVA 0x28e04d0
Simulation::Visibility::Index Manager::GetHiddenVisibilityLayerID(Simulation::Visibility::Id type) const {
    return hidden_layers_.at(type);
}

// Linux XP2 RVA 0x2bc36f0
const std::vector<Simulation::Visibility::PlayerCount>& Manager::GetOutgoingVisibility(Simulation::Visibility::Id player) const {
    static const std::vector<Simulation::Visibility::PlayerCount> empty;
    return IsValid(player) ? GetVisibility(player).GetOutgoingVisibility() : empty;
}

} // namespace GameCore::Map::Player::Visibility

namespace Simulation::Visibility {

namespace {
Id read_content(const GameCore::Map::Player::Visibility::Instance& view, Id plot, Index index) {
    const auto* layer = view.GetLayerIndex(own, index);
    return layer ? layer->GetCount(plot) : -1;
}

bool write_content(GameCore::Map::Player::Visibility::Instance& view, Id plot, Index index, Id value) {
    auto* entry = view.EditLayerIndexEntry(own, plot, index);
    if (!entry || *entry == value) return false;
    *entry = static_cast<Count>(value);
    return true;
}
} // namespace

}

namespace GameCore::Map::Player::Visibility {

// Linux XP2 RVA 0x2bc1880
Simulation::Visibility::Id Manager::GetRevealedImprovementType(Simulation::Visibility::Id player, Simulation::Visibility::Id plot) const {
    return Simulation::Visibility::read_content(GetVisibility(player), plot, content_indices_[0]);
}

// Linux XP2 RVA 0x2bc1910
bool Manager::SetRevealedImprovementType(Simulation::Visibility::Id player, Simulation::Visibility::Id plot, Simulation::Visibility::Id value) {
    return Simulation::Visibility::write_content(EditVisibility(player), plot, content_indices_[0], value);
}

// Linux XP2 RVA 0x2bc1990
Simulation::Visibility::Id Manager::GetRevealedResourceType(Simulation::Visibility::Id player, Simulation::Visibility::Id plot) const {
    return Simulation::Visibility::read_content(GetVisibility(player), plot, content_indices_[1]);
}

// Linux XP2 RVA 0x2bc19d0
bool Manager::SetRevealedResourceType(Simulation::Visibility::Id player, Simulation::Visibility::Id plot, Simulation::Visibility::Id value) {
    return Simulation::Visibility::write_content(EditVisibility(player), plot, content_indices_[1], value);
}

// Linux XP2 RVA 0x2bc1a20
Simulation::Visibility::Id Manager::GetRevealedRouteType(Simulation::Visibility::Id player, Simulation::Visibility::Id plot) const {
    return Simulation::Visibility::read_content(GetVisibility(player), plot, content_indices_[2]);
}

// Linux XP2 RVA 0x2bc1a60
bool Manager::SetRevealedRouteType(Simulation::Visibility::Id player, Simulation::Visibility::Id plot, Simulation::Visibility::Id value) {
    return Simulation::Visibility::write_content(EditVisibility(player), plot, content_indices_[2], value);
}

// Linux XP2 RVA 0x2bc3030
bool Manager::SetGroupRevealed(Simulation::Visibility::Group group, Simulation::Visibility::Id player, Simulation::Visibility::Id plot, bool value) {
    auto& view = EditVisibility(player);
    if (view.IsRevealedToGroup(group, plot) == value) return false;
    view.SetGroupRevealed(group, plot, value);
    return true;
}

// Linux XP2 RVA 0x2bc3080
bool Manager::ChangeGroupHiddenVisibilityCount(Simulation::Visibility::Group group, Simulation::Visibility::Id player, Simulation::Visibility::Id plot, Simulation::Visibility::Id type, Simulation::Visibility::Id delta) {
    if (!delta) return false;
    auto* entry = EditVisibility(player).EditLayerEntry(group, plot, GetHiddenVisibilityLayerID(type));
    if (!entry) return false;
    const bool before = *entry > 0;
    // Hidden counts compare the widened sum before narrowing it for storage.
    const Simulation::Visibility::Id sum = *entry + static_cast<Simulation::Visibility::Count>(delta);
    *entry = sum > 0 ? static_cast<Simulation::Visibility::Count>(sum) : 0;
    return before != (sum > 0);
}

// Linux XP2 RVA 0x26b0d00
bool Manager::AreVisibilityUpdateMessagesDisabled() const {
    return game_.visibility_disabled;
}

// Linux XP2 RVA 0x2bc1b20
void Manager::PropagateVisibilityChanges(Simulation::Visibility::Id player, Simulation::Visibility::Id index, Simulation::Visibility::State state, Simulation::Visibility::Index mask, bool first,
                                         Simulation::Visibility::Id origin, Simulation::Visibility::Id range, GameCore::Player::ComponentID source) {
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
    constexpr Simulation::Visibility::Index plot_event = 0x827289e6;
    const auto send = [&](Simulation::Visibility::Index event, Simulation::Visibility::State value, GameCore::Player::ComponentID target = {}, Simulation::Visibility::Id type = -1) {
        if (effects.report)
            effects.report({event, player, location, value, origin, range, source, target, type});
    };

    if (effects.report_block) effects.report_block(plot_event, true);
    if (mask & 1) {
        send(plot_event, state);
        if (map->fallout && map->fallout->HasFallout(index))
            send(0x8cbda9f3, state == Simulation::Visibility::State::visible ? Simulation::Visibility::State::visible : Simulation::Visibility::State::unknown);
    }
    if ((mask & 2) && tile.feature != -1) {
        send(0x878cd252, state);
        if (state != Simulation::Visibility::State::unknown && first && tile.IsNaturalWonder(rules.defs) &&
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
        const Simulation::Combat::HealingWorld cities{rules, map->GetCities()};
        if (const auto* city = cities.GetPurchasedByCity(location)) {
            std::vector<Simulation::Visibility::Id> buildings;
            city->GetBuildings().GetBuildingsAtLocation(index, buildings);
            for (Simulation::Visibility::Id i = 0; i < city->GetBuildings().GetNumBuildingsAtLocation(index); ++i)
                send(0x037a1bee, state, {}, buildings.at(i));
            std::vector<Simulation::Visibility::Id> construction;
            Simulation::Harvest::GetConstructionsAtLocation(city->GetBuildQueue(), index, construction);
            for (Simulation::Visibility::Id type : construction) send(0x037a1bee, state, {}, type);
        }
    }
    if ((mask & 0x40) && tile.IsCity(rules.defs)) send(0x1d355e83, state, map->GetCity(index));
    if (mask & 0x80) {
        const auto& visibility = GetVisibility(player);
        const auto& units = map->GetUnits();
        Simulation::Visibility::Discovery lookup{map->build.game.grants, rules, 0};
        for (Simulation::Visibility::Id layer = 0; layer < units.GetLayerCount(); ++layer) {
            const auto list = units.GetUnits(location, units.GetLayerIndexID(layer));
            // One copy per layer. Listeners may move or remove occupants.
            const std::vector<Simulation::Initialization::Occupant> snapshot(list.begin(), list.end());
            for (const auto& entry : snapshot) {
                const GameCore::Player::ComponentID id{static_cast<std::int16_t>(entry.owner), 1, entry.id};
                if (const auto unit = lookup.GetUnit(id))
                    send(0xc1300ee7, visibility.GetRevealedState(&*unit), id);
            }
        }
    }
    if (effects.report_block) effects.report_block(plot_event, false);
}

// Linux XP2 RVA 0x2bc1ab0
void Manager::RefreshVisibility(Simulation::Visibility::Id player, Simulation::Visibility::Id plot, Simulation::Visibility::State state, Simulation::Visibility::Index mask) {
    if (!AreVisibilityUpdateMessagesDisabled() && player == game_.local_observer)
        PropagateVisibilityChanges(player, plot, state, mask, false, -1, 1, Simulation::Visibility::no_source);
}

// Linux XP2 RVA 0x2bc30f0
Simulation::Visibility::State Manager::ChangeVisibilityCount(Simulation::Visibility::Id player, Simulation::Visibility::Id plot, Simulation::Visibility::Id delta, Simulation::Visibility::Id hidden, bool, bool all_hidden,
                                     Simulation::Visibility::Id origin, Simulation::Visibility::Id range, GameCore::Player::ComponentID source) {
    Simulation::Visibility::State result = Simulation::Visibility::State::unknown;
    if (!IsValid(player)) return result;
    const auto& recipients = GetOutgoingVisibility(player);
    const auto& from = EditVisibility(player);
    for (const auto& recipient : recipients) {
        const Simulation::Visibility::Id id = recipient.player;
        if (from.HasOutgoingVisibilityBlocker(id)) continue;
        auto& view = EditVisibility(id);
        if (id == player && view.ChangeGroupVisibilityCount(Simulation::Visibility::own, plot, delta) < 0)
            view.SetGroupVisibilityCount(Simulation::Visibility::own, plot, 0);
        const bool was_visible = view.GetGroupVisibilityCount(Simulation::Visibility::combined, plot) > 0;
        Simulation::Visibility::Count count = view.ChangeGroupVisibilityCount(Simulation::Visibility::combined, plot, delta);
        if (count < 0) {
            count = 0;
            view.SetGroupVisibilityCount(Simulation::Visibility::combined, plot, 0);
        }
        bool hidden_changed = false;
        const Simulation::Visibility::Id type = all_hidden ? 0 : hidden;
        if (type != -1) {
            if (id == player) hidden_changed = ChangeGroupHiddenVisibilityCount(Simulation::Visibility::own, id, plot, type, delta);
            hidden_changed |= ChangeGroupHiddenVisibilityCount(Simulation::Visibility::combined, id, plot, type, delta);
        }
        const bool first = !view.IsRevealed(plot);
        if (origin < 0) origin = plot;
        const auto propagate = [&](Simulation::Visibility::State state, Simulation::Visibility::Index mask, bool first_reveal) {
            if (!AreVisibilityUpdateMessagesDisabled() && id == game_.local_observer)
                PropagateVisibilityChanges(id, plot, state, mask, first_reveal, origin, range, source);
        };

        if (was_visible == (count > 0)) {
            if (hidden_changed) propagate(view.GetRevealedState(plot), 0x80, first);
            // A zero-delta discovery leaves the plot out of sight.
            if (count != 0 || delta != 0 || !first) continue;
        } else if (count == 0) {
            result = Simulation::Visibility::State::revealed;
            propagate(view.GetRevealedState(plot), 0xff, false);
            continue;
        }

        if (first) {
            if (id == player) SetGroupRevealed(Simulation::Visibility::own, id, plot, true);
            SetGroupRevealed(Simulation::Visibility::combined, id, plot, true);
        }
        if (count > 0 && resources) resources->UpdateRevealedAt(game_.map->GetPlot(plot), id);
        else if (count > 0 && effects.update_revealed_at)
            effects.update_revealed_at(game_.map->GetPlot(plot), id);
        result = count > 0 ? Simulation::Visibility::State::visible : view.GetRevealedState(plot);
        propagate(result, 0xff, first);
        if (discovery) ViewPlotContents(id, plot, count > 0 ? origin : -1, first, result, source);
        else if (effects.view_plot_contents)
            effects.view_plot_contents(id, plot, count > 0 ? origin : -1, first, result, source);
    }
    return result;
}

// Linux XP2 RVA 0x2bc5330
void Manager::ChangeRadiusPlot(Simulation::Visibility::Id player, Simulation::Visibility::Id delta, const GameCore::Map::IInstance::Plot* plot) {
    if (plot) ChangeVisibilityCount(player, plot->index, delta, -1, false, false, -1, 1, Simulation::Visibility::no_source);
}

// Linux XP2 RVA 0x2bc50b0
void Manager::ChangeRadiusVisibilityCount(Simulation::Visibility::Id player, Simulation::Visibility::Id plot, Simulation::Visibility::Id radius, Simulation::Visibility::Id delta) {
    if (radius < 0 || !game_.map) return;
    const auto* center = game_.map->GetPlot(plot);
    if (!center) return;
    game_.map->IterateNeighbors(center->location.x, center->location.y, radius,
        [&](const GameCore::Map::IInstance::Plot* neighbor) { ChangeRadiusPlot(player, delta, neighbor); });
}

// Linux XP2 RVA 0x2bc5170
void Manager::RevealAllPlots(Simulation::Visibility::Id player) {
    if (!game_.map) return;
    const auto count = game_.map->GetPlotCount();
    for (Simulation::Visibility::Index i = 0; i < count; ++i) {
        if (const auto* plot = game_.map->GetPlot(i))
            ChangeVisibilityCount(player, plot->index, 0, -1, false, false, -1, 1, Simulation::Visibility::no_source);
    }
}

// Linux XP2 RVA 0x2bc4ea0
bool Manager::IsVisibleToAnyPlayer(Simulation::Visibility::Id plot) const {
    for (Simulation::Visibility::Id player : game_.lists.alive)
        if (GetVisibility(player).GetVisibilityCount(plot) > 0) return true;
    return false;
}

// Linux XP2 RVA 0x2c91f40
bool Manager::IsVisibleToAnyPlayer(Simulation::Visibility::Id x, Simulation::Visibility::Id y) const {
    return IsVisibleToAnyPlayer(static_cast<Simulation::Visibility::Id>(Simulation::Visibility::linear(width_, {x, y})));
}

} // namespace GameCore::Map::Player::Visibility

namespace Simulation::Visibility {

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

}

namespace GameCore::Map::Player::Visibility {

// XP2 pending 0x2bba740
AutoVariableString Instance::toString() const {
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
    ::xp2::unimplemented(0x2bba740);
}

// XP2 pending 0x2bba5f0
bool Instance::Layer::ReadCountData(Serialization::IStream & loadFrom) {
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
    ::xp2::unimplemented(0x2bba5f0);
}

// XP2 pending 0x2bba830
AutoVariableString Instance::Layer::toString() const {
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
    ::xp2::unimplemented(0x2bba830);
}

// XP2 pending 0x2bba970
bool Instance::Layer::Write(Serialization::OStream & writeTo) const {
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
    ::xp2::unimplemented(0x2bba970);
}

// XP2 pending 0x2bba9e0
bool Instance::Layer::Read(Serialization::IStream & loadFrom) {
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
    ::xp2::unimplemented(0x2bba9e0);
}

// XP2 pending 0x2bbab20
bool Instance::Layer::WriteCountData(Serialization::OStream & writeTo) const {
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
    ::xp2::unimplemented(0x2bbab20);
}

// XP2 pending 0x2bc1430
AutoVariableString Manager::toString() const {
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
    ::xp2::unimplemented(0x2bc1430);
}

} // namespace GameCore::Map::Player::Visibility

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a59a0
const char* AdjustPlayerAllAlliancesProvideSharedVis::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALL_ALLIANCES_PROVIDE_SHARED_VIS"; }

// Linux XP2 RVA 0x23a59b0
void AdjustPlayerAllAlliancesProvideSharedVis::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2585ab0
void AdjustPlayerAllAlliancesProvideSharedVis::Construct() {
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
    ::xp2::unimplemented(0x2585ab0);
}

// Linux XP2 RVA 0x23aa050
const char* AllianceGrantSharedVis::GetTypeName() { return "EFFECT_ALLIANCE_GRANT_SHARED_VIS"; }

// Linux XP2 RVA 0x23aa060
void AllianceGrantSharedVis::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2597910
void AllianceGrantSharedVis::Construct() {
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
    ::xp2::unimplemented(0x2597910);
}

} // namespace GameEffects::Effects
