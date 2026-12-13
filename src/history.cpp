#include "c6/history.hpp"

#include "c6/capabilities.hpp"
#include "c6/building_overrides.hpp"
#include "c6/player_events.hpp"
#include "c6/relation_requirements.hpp"
#include "c6/relations.hpp"
#include "c6/teleport_operations.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::history {

// Linux XP2 RVA 0x29dfa60
Moment::Moment() = default;

// Linux XP2 RVA 0x29dfb00
Moment::Moment(Hash type, Id actor, PlotCoord plot) : type(type), actor(actor), location(plot) {}

// Linux XP2 RVA 0x2961170
Hash Moment::GetType() const { return type; }

// Linux XP2 RVA 0x29613e0
Id Moment::GetActingPlayerID() const { return actor; }

// Linux XP2 RVA 0x2961180
PlotCoord Moment::GetActionPlot() const { return location; }

// Linux XP2 RVA 0x29dfd90
Id Moment::GetExtraData(Hash key) const {
    for (auto [type, value] : extra)
        if (type == key) return value;
    return -1;
}

// Linux XP2 RVA 0x29dfa10
void Moment::SetExtraData(Hash key, Id value) {
    if (key != UINT32_MAX && GetExtraData(key) == -1) extra.emplace_back(key, value);
}

// Linux XP2 RVA 0x29dfd30
void Moment::SetGameData(const eras::GameEras* world) {
    if (!world) return;
    turn = world->game.GetCurrentGameTurn();
    era = world->GetCurrentEra();
}

// Linux XP2 RVA 0x29dfd60
void Moment::SetID(Id value) { id = value; }

// Linux XP2 RVA 0x29db620
Id Moment::GetID() const { return id; }

// Linux XP2 RVA 0x29dfd70
void Moment::SetEraScore(Id value) { era_score = value; }

// Linux XP2 RVA 0x299e4c0
Id Moment::GetTurn() const { return turn; }

// Linux XP2 RVA 0x29dddd0
Id Moment::GetGameEra() const { return era; }

// Linux XP2 RVA 0x29dfd80
void Moment::SetHasEverBeenCommemorated(bool value) { commemorated = value; }

// Linux XP2 RVA 0x29dfe40
void Moment::SetCityName(const std::string& value) { city_name = value; }

// Linux XP2 RVA 0x29db750
std::string Moment::GetCityName() const { return city_name; }

Manager::Manager(eras::GameEras& world, const teleport_operations::World& map,
                 const requirements::RelationQueries& relations)
    : eras(world), cities(map), diplomacy(relations),
      same_or_replacement(city_transfer::BuildingOverrides::AreSameOrReplacement) {}

Manager::~Manager() {
    for (auto& disconnect : dispatcher_listeners) disconnect();
    clear_handles();
    if (eras.live_history == this) eras.live_history = nullptr;
}

void Manager::clear_handles() {
    for (auto& disconnect : listeners) disconnect();
    listeners.clear();
}

// Linux XP2 RVA 0x29da1d0
void Manager::Initialize(VariantKeys& keys) {
    eras.live_history = this;
    keys.emplace_back(0xa63970dd, std::nullopt);
    keys.emplace_back(0x68081e66, std::nullopt);
    Reset();
    SubscribeToSignals();
}

// Partial. Three of the twelve direct subscribers and the building dispatcher.
// Linux XP2 RVA 0x29da220
void Manager::SubscribeToSignals() {
    auto& game = eras.game;
    if (!game.game_attached || !game.capability_manager ||
        !game.capability_manager->HasCapability(subscription_capability)) return;
    listeners.push_back(SubscribeImprovementDestroyedByUnit());
    listeners.push_back(SubscribePlayerLevyMilitary());
    listeners.push_back(SubscribePlayersMet());
    BuildingConstructedMomentDispatcher{{*this}}.Initialize();
}

// Linux XP2 RVA 0x29da450
void Manager::Uninitialize() {
    UnsubscribeFromSignals();
    Reset();
}

// Linux XP2 RVA 0x29da470
void Manager::UnsubscribeFromSignals() {
    const auto* capabilities = eras.game.capability_manager;
    if (!capabilities || !capabilities->HasCapability(subscription_capability)) return;
    for (auto& disconnect : dispatcher_listeners) disconnect();
    dispatcher_listeners.clear();
    clear_handles();
}

// Linux XP2 RVA 0x29dafd0
void Manager::Reset() {
    moments.clear();
    next_id = 0;
    clear_handles();
}

// Linux XP2 RVA 0x29da520
const std::vector<Moment>& Manager::GetMomentList() const { return moments; }

namespace {
template<class List>
auto find_moment(List& list, Id id) -> decltype(&list.front()) {
    if (Hash(id) < list.size() && list[id].GetID() == id) return &list[id];
    for (auto& entry : list)
        if (entry.GetID() == id) return &entry;
    return nullptr;
}

// Era definitions accept a collection index or type hash. GetMaxEra returns
// the original argument, including when two different rows tie.
Hash later_era(const initialization::Configuration& config, Hash first, Hash second) {
    const auto index = [&](Hash key) -> Id {
        if (key < config.eras.size()) return Id(key);
        const auto row = std::ranges::find(config.eras, key, &initialization::Era::type);
        return row == config.eras.end() ? -1 : Id(row - config.eras.begin());
    };
    const Id a = index(first), b = index(second);
    const auto later = great_people::GetMaxEra(config.eras, a, b);
    return later == -1 ? UINT32_MAX : later == a ? first : second;
}
} // namespace

// Linux XP2 RVA 0x29da530
const Moment* Manager::GetMomentByID(Id id) const { return find_moment(moments, id); }

// Linux XP2 RVA 0x29db020
Moment* Manager::EditMomentByID(Id id) { return find_moment(moments, id); }

// Linux XP2 RVA 0x29da5d0
Id Manager::GetEraScore(Hash type, Id player) const {
    const auto row = definitions.find(type);
    if (row == definitions.end() || !row->second.era_score) return 0;
    const Id base = *row->second.era_score;
    const Id bonus = eras.scores.GetExtraScorePerPrideMoment(player);
    if (bonus > 0 && base >= eras.scores.GetMinScoreForExtraEraScore(player))
        return Id(Hash(base) + Hash(bonus));
    return base;
}

// Linux XP2 RVA 0x29da970
void Manager::HandleMoment(Moment& moment) {
    auto& game = eras.game;
    if (!game.capability_manager || !game.capability_manager->HasCapability(capability) ||
        !game.IsMajor(moment.GetActingPlayerID()) || !game.game_attached) return;
    const Id turn = game.GetCurrentGameTurn();
    const auto row = definitions.find(moment.GetType());
    if (row == definitions.end()) return;
    const auto& def = row->second;
    const Id current = eras.GetCurrentEra();
    if (!eras.configuration_present) return;
    const auto& config = game.config;
    if (def.minimum != -1 && def.minimum != current &&
        later_era(config, def.minimum, current) == Hash(def.minimum)) return;
    if (def.maximum != -1 && def.maximum != current &&
        later_era(config, def.maximum, current) == Hash(current)) return;
    if (def.obsolete != UINT32_MAX && (def.obsolete == config.start_era ||
        later_era(config, def.obsolete, config.start_era) == config.start_era)) return;

    if (def.repeat_turn_cooldown.value_or(0) > 0) {
        const Id cooldown = eras.people.AdjustForGameSpeed(*def.repeat_turn_cooldown);
        const Id earliest = Id(Hash(turn) - Hash(cooldown));
        for (auto it = moments.rbegin(); it != moments.rend(); ++it) {
            if (it->GetTurn() < earliest) break;
            if (it->GetType() == moment.GetType() &&
                it->GetActingPlayerID() == moment.GetActingPlayerID()) return;
        }
    }

    if (moment.GetCityName().empty() && moment.GetActionPlot().IsValid()) {
        if (const auto* city = cities.GetCityAt(moment.GetActionPlot())) moment.SetCityName(city->name);
    }
    const Id score = GetEraScore(moment.GetType(), moment.GetActingPlayerID());
    moment.SetEraScore(score);
    moment.SetGameData(&eras);
    const Id id = next_id;
    next_id = Id(Hash(next_id) + 1u);
    moment.SetID(id);
    moments.push_back(moment);
    game.GetSignals().moment_recorded.Emit(id, moment.GetType(), moment.GetActingPlayerID());
    if (report) report(0x4710f1a4, moment.GetID(), moment.GetType());
    if (score > 0) eras.scores.ChangeEraScore(moment.GetActingPlayerID(), score, 0);
}

// Linux XP2 RVA 0x29e1730
void Dispatcher::HandleMoment(Moment& moment) const {
    if (manager.eras.game.game_attached) manager.HandleMoment(moment);
}

// Linux XP2 RVA 0x29e1760
bool Dispatcher::HasMoment(Hash type, Id player) const {
    for (const auto& entry : manager.GetMomentList())
        if (entry.GetType() == type && (player == -1 || entry.GetActingPlayerID() == player)) return true;
    return false;
}

// Linux XP2 RVA 0x29e17e0
bool Dispatcher::HasMomentWithData(Hash type, Hash key, Id value, Id player) const {
    for (const auto& entry : manager.GetMomentList())
        if (entry.GetType() == type && (player == -1 || entry.GetActingPlayerID() == player)
            && entry.GetExtraData(key) == value) return true;
    return false;
}

// Linux XP2 RVA 0x29e1880
bool Dispatcher::HasMomentWithActionPlot(Hash type, PlotCoord plot, Id player) const {
    for (const auto& entry : manager.GetMomentList())
        if (entry.GetType() == type && (player == -1 || entry.GetActingPlayerID() == player)
            && entry.GetActionPlot().IsValid() && entry.GetActionPlot() == plot) return true;
    return false;
}

// Linux XP2 RVA 0x29e2990
requirements::Unsubscribe Manager::SubscribePlayersMet() {
    return eras.game.GetSignals().players_met.Subscribe(
        [this](Id first, Id second) { OnPlayersMet(first, second); });
}

// Linux XP2 RVA 0x29e2a00
void Manager::OnPlayersMet(Id first, Id second) {
    auto& game = eras.game;
    if (game.config.IsWorldBuilderEditor() || world_builder_generating || !game.game_attached ||
        !game.IsMajor(first) || !game.IsMajor(second)) return;

    const auto& relations = diplomacy.relations;
    bool first_all = false, second_all = false, other_all = false;
    for (Id player : game.GetAliveMajors()) {
        if (!game.GetPlayer(player)) continue;
        const auto met = [&](Id other) {
            return other == player || relations.player(player).HasMet(other, relations);
        };
        if (!std::ranges::all_of(game.GetAliveMajorIDs(), met)) continue;
        if (player == first) first_all = true;
        else if (player == second) second_all = true;
        else other_all = true;
    }
    // Both actors can receive the world first on the same contact.
    const auto record = [&](Id actor, Id other, bool all) {
        const Hash type = !all ? 0x30a05382 : other_all ? 0x3cf13636 : 0xca271f14;
        Moment moment(type, actor, PlotCoord::Default());
        moment.SetExtraData(other_player, other);
        HandleMoment(moment);
    };
    record(first, second, first_all);
    record(second, first, second_all);
}

// Linux XP2 RVA 0x29e1f50
requirements::Unsubscribe Manager::SubscribeImprovementDestroyedByUnit() {
    return eras.game.GetSignals().improvement_destroyed_by_unit.Subscribe(
        [this](Id type, const initialization::StartingUnit* unit) { OnImprovementDestroyedByUnit(type, unit); });
}

// Linux XP2 RVA 0x29e84f0
void Manager::VisitCampNeighbor(const Map::Plot* plot, Id owner, NotificationTarget& result) const {
    if (!plot) return;
    const auto& rules = cities.terrain.builder.yields;
    const auto& tile = rules.plots.at(plot->index);
    if (tile.IsCity(rules.defs) && tile.GetOwner() == owner && result.IsInvalid())
        result = teleport_operations::GetOwningCity(tile);
}

// Linux XP2 RVA 0x29e1fc0
void Manager::OnImprovementDestroyedByUnit(Id type, const initialization::StartingUnit* unit) {
    auto& game = eras.game;
    if (!game.game_attached) return;
    const auto& improvements = cities.terrain.builder.definitions;
    if (Hash(type) >= improvements.size() || !improvements[type].IsBarbarianCamp() || !unit) return;
    const Id owner = unit->GetOwner();
    if (Hash(owner) >= game.players.size()) return;
    const auto* player = game.GetPlayer(owner);
    if (!player) return;
    NotificationTarget nearby;
    if (game.map) game.map->IterateNeighbors(unit->GetLocation(), 6,
        [&](const Map::Plot* plot) { VisitCampNeighbor(plot, owner, nearby); });
    Moment moment(nearby.IsValid() ? 0xcc33031a : 0xe1a9060b, owner, unit->GetLocation());
    moment.SetExtraData(player_era, player->GetEra());
    if (nearby.IsValid()) {
        if (const auto* city = cities.GetCity(nearby.owner, nearby.id)) moment.SetCityName(city->name);
    }
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e2730
requirements::Unsubscribe Manager::SubscribePlayerLevyMilitary() {
    return eras.game.GetSignals().player_levy_military.Subscribe(
        [this](Id owner, Id target) { OnPlayerLevyMilitary(owner, target); });
}

// Linux XP2 RVA 0x29e8620
void Manager::VisitLevyNeighbor(const Map::Plot* plot, Id owner, Id& result) const {
    if (!plot) return;
    const auto& rules = cities.terrain.builder.yields;
    const auto& tile = rules.plots.at(plot->index);
    if (tile.IsCity(rules.defs) && diplomacy.IsAtWarWith(owner, tile.GetOwner()) &&
        eras.game.IsMajor(tile.GetOwner())) result = tile.GetOwner();
}

// Linux XP2 RVA 0x29e27a0
void Manager::OnPlayerLevyMilitary(Id owner, Id target) {
    auto& game = eras.game;
    if (!game.game_attached || owner == -1 || target == -1) return;
    const auto* city = capital ? capital(target) : nullptr;
    if (!capital) {
        const auto& players = cities.terrain.builder.game.players;
        if (const auto it = players.find(target); it != players.end()) {
            for (const auto& [key, record] : it->second.cities) {
                if (!record.IsCapital()) continue;
                city = &record;
                break;
            }
        }
    }
    if (!city || !game.map) return;
    Id enemy = -1;
    game.map->IterateNeighbors(city->GetLocation(), 6,
        [&](const Map::Plot* plot) { VisitLevyNeighbor(plot, owner, enemy); });
    Moment moment(enemy == -1 ? 0x607c613f : 0x34484989, owner, city->GetLocation());
    moment.SetExtraData(city_state, target);
    if (enemy != -1) moment.SetExtraData(other_player, enemy);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e3ce0
bool BuildingConstructedMomentDispatcher::Initialize() {
    auto& game = manager.eras.game;
    auto& signals = game.GetSignals();
    const auto& districts = manager.cities.terrain.builder.yields.defs.districts;
    constexpr const char* buildings[] = {"BUILDING_AIRPORT", "BUILDING_MILITARY_ACADEMY",
                                        "BUILDING_STADIUM", "BUILDING_AQUATICS_CENTER"};
    constexpr const char* names[] = {"DISTRICT_AERODROME", "DISTRICT_ENCAMPMENT",
        "DISTRICT_ENTERTAINMENT_COMPLEX", "DISTRICT_WATER_ENTERTAINMENT_COMPLEX"};
    for (std::size_t i = 0; i < pairs.size(); ++i) {
        const auto hash = initialization::MakeHash(buildings[i]);
        const auto row = std::ranges::find_if(signals.buildings,
            [hash](const auto& def) { return def.rules.type_hash == hash; });
        pairs[i].building = row == signals.buildings.end() ? -1 : Id(row - signals.buildings.begin());
    }
    for (std::size_t i = 0; i < pairs.size(); ++i) {
        const auto row = std::ranges::find(districts, initialization::MakeHash(names[i]),
                                            &plot_yield::District::hash);
        pairs[i].district = row == districts.end() ? -1 : Id(row - districts.begin());
    }
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(signals.building_constructed.Subscribe(
            [dispatcher = *this](const found_city::Record* city, Id type, Id plot, bool built) {
                dispatcher.OnBuildingConstructed(city, type, plot, built);
            }));
    return true;
}

// Linux XP2 RVA 0x29e87d0
void BuildingConstructedMomentDispatcher::OnBuildingConstructed(
    const found_city::Record* city, Id building, Id plot, bool constructed) const {
    auto& game = manager.eras.game;
    if (!game.game_attached || !city || !game.map) return;
    const auto& signals = game.GetSignals();
    if (Hash(building) >= signals.buildings.size() || !constructed) return;
    const auto& def = signals.buildings[building];
    const Id owner = city->GetOwner();
    const auto location = [&] {
        const auto* tile = game.map->GetPlot(plot);
        return tile ? tile->GetLocation() : PlotCoord::Default();
    };
    if (def.rules.wonder) {
        const Id era = signals.GetEraOfPrereqs(building, game.config);
        const bool current = era != -1 && great_people::GetMaxEra(
            game.config.eras, manager.eras.GetCurrentEra(), era) == era;
        Moment moment(current ? 0xd26a4edd : 0xd455d571, owner, city->GetLocation());
        moment.SetExtraData(building_type, building);
        HandleMoment(moment);
    }
    if (def.trait != -1) {
        const auto& traits = manager.traits.at(owner);
        const auto contains = [&](auto rows) { return std::ranges::find(rows, def.trait) != rows.end(); };
        if (traits.civilization && traits.leader &&
            (contains(*traits.civilization) || contains(*traits.leader)) &&
            !HasMomentWithData(0x79fff832, building_type, building, owner)) {
            Moment moment(0x79fff832, owner, location());
            moment.SetExtraData(building_type, building);
            HandleMoment(moment);
        }
    }
    constexpr Hash types[] = {0x9376f9e6, 0x64f5cebf, 0xe749e024, 0xb7bfa65c};
    const auto& defs = manager.cities.terrain.builder.yields.defs;
    for (std::size_t i = 0; i < pairs.size(); ++i) {
        if (!city->plot_state.HasDistrict(defs, pairs[i].district, true, true)) continue;
        if (!manager.same_or_replacement) throw std::logic_error("missing building replacement rules");
        if (!manager.same_or_replacement(signals.buildings, building, pairs[i].building)) continue;
        if (!HasMoment(types[i], owner)) {
            Moment moment(types[i], owner, location());
            moment.SetExtraData(building_type, building);
            moment.SetCityName(city->name);
            HandleMoment(moment);
        }
        break;
    }
}

} // namespace c6::history
