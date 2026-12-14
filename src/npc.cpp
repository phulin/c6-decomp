#include "c6/npc.hpp"
#include "c6/tribe_conversion.hpp"
#include "c6/turn.hpp"
#include "c6/starting_grants.hpp"
#include "c6/clan_actions.hpp"
#include "c6/builder.hpp"
#include "c6/unit_lifetime.hpp"
#include "c6/visibility.hpp"
#include "c6/player_events.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>
#include <type_traits>

namespace c6 {
namespace {

using Int = std::int32_t;
using UInt = std::uint32_t;
using Signal = NpcGame::Signal;

void disconnect(NpcGame::Handle& handle) {
    if (handle) std::exchange(handle, {})();
}

bool clans_active(const BarbarianManager& manager) {
    if (manager.game && manager.game->conversion)
        return manager.game->conversion->lifecycle.rules.active();
    return manager.clans != nullptr;
}

Int last_owner(const NpcGame& game, PlotCoord location) {
    if (!game.occupants) throw std::invalid_argument("missing unit occupancy");
    const auto units = game.occupants->GetUnits(location, 0);
    return units.empty() ? -1 : units.back().owner;
}

constexpr UInt none = 0xffffffff;
constexpr PlotCoord invalid{-9999, -9999};

Int add(Int a, Int b) {
    return static_cast<Int>(static_cast<UInt>(a) + b);
}

Int multiply(Int a, Int b) {
    return static_cast<Int>(static_cast<UInt>(a) * b);
}

Int scaled(const BarbarianManager& m, Int turns) {
    return m.economic.AdjustForGameSpeed(multiply(turns, 256)) >> 8;
}

bool flag(const std::vector<bool>& flags, Int index) {
    return static_cast<UInt>(index) < flags.size() && flags[index];
}

const TribeType& type_of(const BarbarianManager& m, Int name) {
    return m.types.at(m.names.at(name).type);
}

void refresh_tree(const NpcPlayer& player, UInt& tree) {
    if (tree != none && !player.tree_exists(tree)) tree = none;
}

bool tagged(const NpcUnitDefinition& unit, std::string_view tag) {
    return std::ranges::find(unit.tags, tag) != unit.tags.end();
}

bool valid_site(const NpcPlayer& player, const Map::Plot& plot, Int domain) {
    const auto& data = player.world.plots.at(plot.index);
    return !data.impassable && data.GetDistrictType() == -1 && !player.occupied(plot.index)
        && data.IsWater(player.world.defs) == (domain == 0);
}

} // namespace

// Linux XP2 RVA 0x282de30
BarbarianManager::BarbarianManager() = default;

// Linux XP2 RVA 0x282dd00
const BarbarianManager* BarbarianManager::Get(const components::Game& instance) {
    return dynamic_cast<const BarbarianManager*>(instance.GetComponentByIndex(instance.barbarian_index));
}

// Linux XP2 RVA 0x282dd20
BarbarianManager* BarbarianManager::Edit(components::Game& instance) {
    return dynamic_cast<BarbarianManager*>(instance.EditComponentByIndex(instance.barbarian_index));
}

// Linux XP2 RVA 0x282dd40
void BarbarianManager::RegisterComponent(components::Game& instance, const char* name, components::Factory factory) {
    instance.barbarian_index = instance.RegisterComponent(name, std::move(factory));
    instance.barbarian_hash = initialization::MakeHash(name);
}

// Linux XP2 RVA 0x282ddc0
std::unique_ptr<BarbarianManager> BarbarianManager::CreateComponent() {
    return std::make_unique<BarbarianManager>();
}

// Linux XP2 RVA 0x282e920
void BarbarianManager::InitializePostLoad() {
    if (clans_active(*this) && game && game->conversion) game->conversion->InitializePostLoad();
}

// Linux XP2 RVA 0x263d3e0
const std::vector<BarbarianTribe>& BarbarianManager::GetTribes() const { return tribes; }

// Linux XP2 RVA 0x263cdd0
std::vector<BarbarianTribe>& BarbarianManager::EditTribes() { return tribes; }

// Linux XP2 RVA 0x21a36b0
const Clans* BarbarianManager::GetClansManager() const { return clans; }

// Linux XP2 RVA 0x263d2d0
Clans* BarbarianManager::EditClansManager() { return clans; }

// Linux XP2 RVA 0x28255d0
BarbarianTribe::BarbarianTribe() = default;

// Linux XP2 RVA 0x2837fb0
BarbarianTribe::BarbarianTribe(BarbarianTribe&& t)
    : ClanProperties(std::move(t)), index(t.index), name(t.name), camp(t.camp), alive(t.alive),
      rampage_target(t.rampage_target), turns_in_enemy_territory(t.turns_in_enemy_territory),
      boldness(t.boldness), max_scouts(t.max_scouts), scouts(t.scouts),
      turns_since_scout_death(t.turns_since_scout_death), max_military(t.max_military),
      military(t.military), scouting_tree(t.scouting_tree), raiding_tree(t.raiding_tree),
      attack_tree(t.attack_tree), scouted(std::move(t.scouted)), raided(std::move(t.raided)),
      raid_score(t.raid_score), turns_since_spawn(t.turns_since_spawn),
      percent_ranged(t.percent_ranged), interval(t.interval), needed(std::move(t.needed)),
      melee(t.melee), ranged(t.ranged), siege(t.siege), support(t.support),
      clan_techs(std::move(t.clan_techs)), bribes(std::move(t.bribes)), stats(std::move(t.stats)),
      incite_targets(t.incite_targets), steal_cooldown(t.steal_cooldown),
      conversion(t.conversion), local_food(t.local_food) {}

// Linux XP2 RVA 0x2825220
void BarbarianTribe::InitializeSignals() {}

// Linux XP2 RVA 0x263e010
const ClanProperties& BarbarianTribe::GetDynamicProperties() const { return *this; }

// Linux XP2 RVA 0x26a4d50
ClanProperties& BarbarianTribe::EditDynamicProperties() { return *this; }

// Linux XP2 RVA 0x263e070
Int BarbarianTribe::GetLocalFoodYield() const { return local_food; }

// Linux XP2 RVA 0x28326e0
Int BarbarianTribe::GetRaidScore() const { return add(raid_score, turns_in_enemy_territory); }

// Linux XP2 RVA 0x28326f0
Int BarbarianTribe::GetRampageTarget() const { return rampage_target; }

// Linux XP2 RVA 0x2827580
void BarbarianTribe::SetRequiredSpawn(const std::vector<std::string>& tags) { needed = tags; }

// Linux XP2 RVA 0x2827830
bool BarbarianTribe::HasUnit(const BarbarianManager& m, std::string_view tag) const {
    if (tag.empty()) return false;
    for (const auto& def : m.player->definitions) {
        if (!tagged(def, tag) || !def.can_ever_train) continue;
        if (def.tech != -1 && !m.knowledge->techs.HasTech(m.knowledge->technologies, def.tech)) continue;
        if (def.civic == -1 || m.knowledge->culture.HasCivic(m.knowledge->civics, def.civic)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x282e950
Int BarbarianManager::GetTribeType(Int index) const {
    // XP2 reads the name definition index, even for dead slots.
    return index >= 0 && index < std::ssize(tribes) ? tribes[index].name : -1;
}

// Linux XP2 RVA 0x282e990
void BarbarianManager::ChangeSpawnRate(Int index, Int turns) {
    if (index >= 0 && index < std::ssize(tribes)) tribes[index].SetWarriorSpawnRate(*this, turns);
}

// Linux XP2 RVA 0x282e9e0
void BarbarianManager::SetNeededSpawns(Int index, const std::vector<std::string>& tags) {
    if (index >= 0 && index < std::ssize(tribes)) tribes[index].SetRequiredSpawn(tags);
}

// Linux XP2 RVA 0x282eaa0
Int BarbarianManager::GetRaidScoreForTribe(Int index) const { return tribes.at(index).GetRaidScore(); }

// Linux XP2 RVA 0x282eac0
void BarbarianManager::IncrementTurnsInTerritory(Int index, bool reset) {
    auto& turns = tribes.at(index).turns_in_enemy_territory;
    turns = reset ? 0 : add(turns, 1);
}

// Linux XP2 RVA 0x282eb60
void BarbarianManager::GetRampagingTribes(std::vector<Int>& out) const {
    out.clear();
    out.reserve(tribes.size());
    for (const auto& tribe : tribes)
        if (!tribe.IsAlive() && tribe.GetRampageTarget() != -1) out.push_back(tribe.GetTribeIndex());
}

// Linux XP2 RVA 0x282ec00
Int BarbarianManager::GetRampageTarget(Int index) const {
    return index >= 0 && index < std::ssize(tribes) ? tribes[index].GetRampageTarget() : -1;
}

// Linux XP2 RVA 0x282ec50
bool BarbarianManager::IsDefender(Int type) const {
    return std::ranges::find(defender_types, type) != defender_types.end();
}

// Linux XP2 RVA 0x201f2c0
void AIControl::GetMyUnits(UInt controller, std::vector<UInt>& result) const {
    result.clear();
    for (const auto* unit : units) {
        if (unit->controller != controller) continue;
        if (!unit->record) throw std::logic_error("controller needs a live unit");
        if (!unit->record->operations.IsDelayedDeath()) result.push_back(unit->record->GetID());
    }
}

// Local adapter. The views stay valid through delayed death, like the roster.
void NpcPlayer::BindUnits(unit_lifetime::Manager& lifetime, std::map<UInt, NpcUnit>& views) {
    auto& grants = lifetime.world.grants;
    occupied = [&grants, this](Int plot) {
        return initialization::GetUnitCount(grants, *world.map.GetPlot(plot)) != 0;
    };
    create = [&grants, &views, this](Int type, PlotCoord location) -> NpcUnit* {
        auto* live = grants.InitUnit(id, type, location);
        if (!live) return nullptr;
        auto& view = views[live->GetID()];
        view = {none, live->GetBarbarianTribeIndex(), live->build_charges, -1, live->GetLocation(), live};
        units.push_back(&view);
        return &view;
    };
    valid = [&grants](NpcUnit& unit, PlotCoord at, UInt flags, PlotCoord& out, UInt range) {
        return grants.IsValidLocation(*unit.record, at, flags, &out, range) != 0;
    };
    place = [&grants](NpcUnit& unit, PlotCoord at, UInt options, UInt flags) {
        grants.Set(*unit.record, at, options, flags);
        unit.location = unit.record->GetLocation();
    };
    destroy = [&lifetime](NpcUnit& unit, bool delay, Int killer) {
        lifetime.Kill(unit.record, delay, killer);
    };
}

// Linux XP2 RVA 0x200df60
UInt AIController::GetID() const noexcept { return id; }

// Linux XP2 RVA 0x2020dc0
bool AIController::IsValid() const noexcept { return has_callbacks; }

// Linux XP2 RVA 0x2020dd0
void AIController::MarkForDestroy() noexcept { destroy = true; }

// Linux XP2 RVA 0x2020df0
bool AIController::ShouldDestroy() const noexcept { return destroy; }

// Linux XP2 RVA 0x201f2b0
Int AIControl::GetPlayer() const noexcept { return player; }

// Linux XP2 RVA 0x201e5e0
bool AIControl::Find(UInt id) {
    return std::ranges::find(controllers, id, &AIController::id) != controllers.end();
}

// Linux XP2 RVA 0x201e620
bool AIControl::Find(UInt id) const {
    return std::ranges::find(controllers, id, &AIController::id) != controllers.end();
}

// Linux XP2 RVA 0x201e4d0
void AIControl::FreeUnits(UInt id) {
    for (auto* unit : units) {
        if (unit->controller == id) unit->controller = none;
    }
}

// Linux XP2 RVA 0x201e480
void AIControl::DestroyController(UInt id) {
    if (id == removing) return;
    FreeUnits(id);
    std::erase_if(controllers, [id](const auto& item) { return item.id == id; });
}

// Linux XP2 RVA 0x201e590
void AIControl::DestroyController(AIController& controller) {
    DestroyController(controller.GetID());
}

static void remove_marked(AIControl& ai) {
    for (auto it = ai.controllers.begin(); it != ai.controllers.end();) {
        if (!it->ShouldDestroy()) {
            ++it;
            continue;
        }
        ai.removing = it->GetID();
        ai.FreeUnits(ai.removing);
        it = ai.controllers.erase(it);
        ai.removing = none;
    }
}

// Linux XP2 RVA 0x201e660
void AIControl::BeginTurn() {
    if (run) run(Step::process_ai);
    has_out_of_turn_processing = false;
    has_out_of_turn_processing = begin_signal && begin_signal(-1);
    for (auto& notify : begin) has_out_of_turn_processing |= notify(-1);
    for (auto& controller : controllers) {
        if (!controller.IsValid()) controller.MarkForDestroy();
    }
    remove_marked(*this);
    if (run) run(Step::end_processing);
}

// Linux XP2 RVA 0x2a0d560
bool AIControl::HasOutOfTurnProcessing() const noexcept { return has_out_of_turn_processing; }

// Linux XP2 RVA 0x201f020
bool AIControl::IsDoneTurn() const noexcept { return priority == -1; }

// Both active paths poll all listeners, including those after a false result.
// A finish signal at -1 is separate from completion of a numbered priority.
static void poll_priority(AIControl& ai) {
    bool done = true;
    for (auto& poll : ai.update) done &= poll(ai.priority);
    if (done && ai.priority >= 0) {
        for (auto& finish : ai.finish) finish(ai.priority);
        ai.priority = add(ai.priority, -1);
    }
}

// The player collector remembers any non-idle reply. Stop also ends the
// dispatch, while a manager still processes all its own cities.
bool AIControl::DispatchOffTurn() {
    bool more = off_turn_signal && off_turn_signal();
    for (auto& notify : off_turn) {
        auto status = notify(check_time);
        more |= status != OffTurnStatus::idle;
        if (status == OffTurnStatus::stop) break;
    }
    return more;
}

// Linux XP2 RVA 0x201eb70
void AIControl::DoTurn(bool active, Random& gameplay) {
    if (!active) {
        if (!suppress_off_turn) {
            has_out_of_turn_processing = DispatchOffTurn();
            if (run) run(Step::wait);
        }
        return;
    }
    if (running_as_human && !human) {
        DoTurnDeactivate(false);
        DoTurnActivate(false, gameplay);
    }
    while (priority >= 0) {
        poll_priority(*this);
        if (run) run(Step::wait);
        if (human && IsDoneTurn() && run) run(Step::end_processing);
    }
}

// Linux XP2 RVA 0x201edb0
void AIControl::DoTurnDeactivate(bool final) {
    if (final) {
        while (priority >= 0) poll_priority(*this);
    }
    for (auto& notify : finish) notify(-1);
    if (final) remove_marked(*this);
    if (!running_as_human && !human && run) run(Step::end_processing);
    if (timing) timing->TurnComplete(elapsed_seconds ? elapsed_seconds() : 0.0);
}

// Linux XP2 RVA 0x201e880
void AIControl::DoTurnActivate(bool first, Random& gameplay) {
    auto step = [&](Step value) { if (run) run(value); };
    step(Step::start_timer);
    step(Step::lock);
    running_as_human = human;
    if (!running_as_human && !human) step(Step::process_ai);
    step(Step::wait);
    // The native retry counter starts at -1 and stops on reaching 25.
    for (Int pass = 0; pass < 26; ++pass) {
        bool more = DispatchOffTurn();
        step(Step::wait);
        if (!more) break;
    }
    has_out_of_turn_processing = false;
    step(Step::unlock);
    for (auto* unit : units) {
        if (unit->controller != none && !Find(unit->controller)) unit->controller = none;
    }
    for (priority = 4; priority >= 0; --priority) {
        for (auto& listener : listeners) {
            std::visit([&](auto& bound) {
                if constexpr (std::is_same_v<std::decay_t<decltype(bound)>, Listener>) {
                    bound(priority, first, gameplay);
                } else {
                    bound->DoTurnActivate(priority, first, gameplay);
                }
            }, listener);
        }
    }
    priority = 4;
    step(Step::report);
}

// Linux XP2 RVA 0x294bc80
FreeCity::FreeCity() = default;

// Linux XP2 RVA 0x2950920
FreeCity::FreeCity(FreeCity&&) noexcept = default;

// Linux XP2 RVA 0x294de80
FreeCitiesManager::FreeCitiesManager() = default;

// Linux XP2 RVA 0x294dd50
const FreeCitiesManager* FreeCitiesManager::Get(const components::Game& game) {
    return dynamic_cast<const FreeCitiesManager*>(game.GetComponentByIndex(game.free_cities_index));
}

// Linux XP2 RVA 0x294dd70
FreeCitiesManager* FreeCitiesManager::Edit(components::Game& game) {
    return dynamic_cast<FreeCitiesManager*>(game.EditComponentByIndex(game.free_cities_index));
}

// Linux XP2 RVA 0x294e0b0
void FreeCitiesManager::Initialize(NpcGame& instance) {
    game = &instance;
}

// Linux XP2 RVA 0x294e100
void FreeCitiesManager::UninitializeSignals() {
    for (auto& handle : handles) disconnect(handle);
}

// Linux XP2 RVA 0x294da20
void FreeCitiesManager::InitializeSignals() {
    UninitializeSignals();
    if (!player) return;
    if (!game) throw std::invalid_argument("missing Free Cities game");
    constexpr std::array order{Signal::city_transferred, Signal::improvement_pillaged,
        Signal::building_pillaged, Signal::district_pillaged, Signal::combat, Signal::location};
    for (std::size_t i = 0; i < order.size(); ++i)
        handles[i] = game->subscribe(order[i], this);
}

// Linux XP2 RVA 0x294e0c0
void FreeCitiesManager::Reset() {
    UninitializeSignals();
    player = nullptr;
}

// Linux XP2 RVA 0x294e150
void FreeCitiesManager::Uninitialize() {
    Reset();
    archive_id = none;
}

// Linux XP2 RVA 0x294e7f0
PlotCoord FreeCitiesManager::GetFreeCityLocation(Int owner, Int index) const {
    if (owner != player->id || index < 0 || index >= std::ssize(cities)) return invalid;
    return cities[index].location;
}

// Linux XP2 RVA 0x294e8f0
const FreeCity* FreeCitiesManager::GetFreeCityAt(PlotCoord location) const {
    if (!location.IsValid()) return nullptr;
    for (const auto& city : cities)
        if (city.alive && city.location == location) return &city;
    return nullptr;
}

// Linux XP2 RVA 0x294e870
void FreeCitiesManager::RetaliateForCityAt(PlotCoord location, Int target) {
    for (auto& city : cities) {
        if (city.alive && city.location == location) {
            start_retaliation(city, target);
            return;
        }
    }
}

// Linux XP2 RVA 0x294e400
void FreeCitiesManager::OnImprovementPillaged(const Map::Plot& tile) {
    const auto& world = player->world;
    const auto& plot = world.plots.at(tile.index);
    if (plot.owner != player->id) return;
    const auto target = last_owner(*game, tile.location);
    const auto* city = world.FindCity(plot.owner, plot.city_id);
    if (target != -1 && city) RetaliateForCityAt(world.map.GetPlotXY(city->center), target);
}

// Linux XP2 RVA 0x294e530
void FreeCitiesManager::OnBuildingPillaged(const plot_yield::CityState* city, bool pillaged) {
    if (!city || !pillaged || city->key.owner != player->id) return;
    const auto location = player->world.map.GetPlotXY(city->center);
    const auto target = last_owner(*game, location);
    if (target != -1) RetaliateForCityAt(location, target);
}

// Linux XP2 RVA 0x294e630
void FreeCitiesManager::OnDistrictPillaged(const Map::Plot* district) {
    if (!district) return;
    const auto& world = player->world;
    const auto& plot = world.plots.at(district->index);
    if (plot.owner != player->id) return;
    const auto target = last_owner(*game, district->location);
    if (target == -1) return;
    const auto* city = world.FindCity(plot.owner, plot.city_id);
    if (!city) throw std::invalid_argument("missing pillaged district city");
    RetaliateForCityAt(world.map.GetPlotXY(city->center), target);
}

// Linux XP2 RVA 0x294e740
void FreeCitiesManager::OnCombatOccurred(Int attacker, Int defender, const Map::Plot* district) {
    if (defender != player->id || !district) return;
    const auto& world = player->world;
    const auto& plot = world.plots.at(district->index);
    if (const auto* city = world.FindCity(plot.owner, plot.city_id))
        RetaliateForCityAt(world.map.GetPlotXY(city->center), attacker);
}

// Linux XP2 RVA 0x2167860
Int FreeCity::GetUrbanDefenses() const { return urban_defenses; }

// Linux XP2 RVA 0x294c230
void FreeCity::Reset(NpcPlayer& player) {
    alive = false;
    turns_since_unit = urban_defenses = 0;
    retaliation_target = -1;
    player.remove_tree(retaliation_tree);
    retaliation_tree = none;
    buildable_units.assign(player.definitions.size(), false);
    buildable_walls.assign(player.world.defs.buildings.size(), false);
}

// Linux XP2 RVA 0x294c2a0
void FreeCity::Uninitialize(NpcPlayer& player) {
    Reset(player);
}

// Linux XP2 RVA 0x294e170
void FreeCitiesManager::InitializePlayer(NpcPlayer& candidate, const initialization::Slot& slot,
    const std::function<void(Int)>& reveal_all, const std::function<void()>& initialize_signals) {
    if (slot.level != initialization::free_cities) return;
    player = &candidate;
    reveal_all(player->id);
    if (initialize_signals) initialize_signals();
    else InitializeSignals();
}

// Linux XP2 RVA 0x294e290
void FreeCitiesManager::OnCityTransferred(const FreeCityTransfer& city, Int new_owner) {
    if (city.owner != player->id && new_owner == player->id) {
        Int index = static_cast<Int>(cities.size());
        cities.emplace_back().Initialize(*player, city, index);
    } else if (city.owner == player->id && new_owner != player->id) {
        for (auto& entry : cities) {
            if (entry.location == city.location) entry.SetAlive(*player, false);
        }
    }
}

// Linux XP2 RVA 0x294bce0
void FreeCity::Initialize(NpcPlayer& player, const FreeCityTransfer& city, Int id) {
    parent = &player;
    index = id;
    location = city.location;
    alive = true;
    turns_since_unit = urban_defenses = 0;
    retaliation_target = -1;
    retaliation_tree = none;
    const auto& defs = player.definitions;
    buildable_units.assign(defs.size(), false);
    buildable_walls.assign(city.outer_defense_hp.size(), false);
    for (Int i = 0; i < static_cast<Int>(defs.size()); ++i) {
        const auto& def = defs[i];
        if (def.enabled_by_religion || def.religious_strength > 0 ||
            (def.formation_class == 2 && !def.build_charges) || def.major_only || !city.can_train(i))
            continue;
        if (!def.has_trait) {
            buildable_units[i] = true;
        } else {
            for (Int base : def.replaces) {
                if (base != -1 && !defs.at(base).has_trait) buildable_units[base] = true;
            }
        }
    }
    for (Int i = 0; i < static_cast<Int>(city.outer_defense_hp.size()); ++i) {
        if (city.outer_defense_hp[i] > 0 && city.can_construct(i)) buildable_walls[i] = true;
    }
    if (city.urban_defenses > 0) urban_defenses = city.urban_defenses;
    CreateUnits(player, "CLASS_MELEE", location, 3, 2);
}

// Linux XP2 RVA 0x294c2b0
void FreeCity::SetAlive(NpcPlayer& player, bool value) {
    alive = value;
    if (alive) return;
    std::vector<NpcUnit*> remove;
    for (auto* unit : player.units) {
        if ((unit->record ? unit->record->GetBarbarianTribeIndex() : unit->tribe) == index) remove.push_back(unit);
    }
    for (auto* unit : remove) player.destroy(*unit, true, -1);
    if (retaliation_tree != none) {
        player.destroy_tree(retaliation_tree, none);
        retaliation_tree = none;
    }
}

// Linux XP2 RVA 0x294e1f0
void FreeCitiesManager::DoTurnActivate(Int priority, bool first, Random& gameplay) {
    if (!first || priority != control_priority || !player) return;
    for (auto& city : cities) city.OnTurnActivate(*this, gameplay);
}

// Linux XP2 RVA 0x294cdb0
bool FreeCity::NearbyTarget(const Map& map, FreeCityTarget target) const {
    if (!target.high_priority_unit || !target.unit) return false;
    const auto at = target.unit->record ? target.unit->record->GetLocation() : target.unit->location;
    return map.GetPlotDistance(at, location) < 6;
}

// Linux XP2 RVA 0x294c040
std::vector<NpcUnit*> FreeCity::CreateUnits(NpcPlayer& player, std::string_view tag,
                                             PlotCoord center, Int radius, Int count) {
    std::vector<NpcUnit*> created;
    if (tag.empty()) return created;
    Int best = -1;
    const auto& defs = player.definitions;
    for (Int i = 0; i < static_cast<Int>(defs.size()); ++i) {
        if (flag(buildable_units, i) && tagged(defs[i], tag) &&
            (best == -1 || defs[i].combat > defs[best].combat)) best = i;
    }
    if (best == -1) return created;
    player.world.map.IterateNeighbors(center.x, center.y, radius, [&](const Map::Plot* plot) {
        VisitUnitSite(player, *plot, best, count, created);
    });
    return created;
}

// Linux XP2 RVA 0x294cf00
void FreeCity::VisitUnitSite(NpcPlayer& player, const Map::Plot& plot, Int type, Int count,
                             std::vector<NpcUnit*>& created) {
    // The caller captures domain -1 even for a water unit.
    if (std::ssize(created) >= count || !valid_site(player, plot, -1)) return;
    auto* unit = player.create(type, plot.location);
    if (!(unit->record ? unit->record->GetLocation() : unit->location).IsValid()) {
        player.destroy(*unit, true, -1);
        return;
    }
    unit->SetBarbarianTribeIndex(index);
    created.push_back(unit);
}

// Linux XP2 RVA 0x294c420
void FreeCity::OnTurnActivate(FreeCitiesManager& m, Random& gameplay) {
    if (!alive) return;
    auto& player = *m.player;
    refresh_tree(player, retaliation_tree);
    const Int elapsed = turns_since_unit;
    turns_since_unit = add(elapsed, 1);
    if (elapsed >= 4) {
        Int standing = 0;
        bool builder = false;
        for (auto* unit : player.units) {
            const Int site = unit->record ? unit->record->GetBarbarianTribeIndex() : unit->tribe;
            if (site != index || unit->controller != none) continue;
            if ((unit->record ? unit->record->build_charges : unit->build_charges) > 0) builder = true;
            else ++standing;
        }
        if (standing < 6) {
            bool repair = false;
            if (!builder) {
                if (auto* city = m.city_at(location)) {
                    const auto& world = player.world;
                    const bool threatened = std::ranges::any_of(m.targets,
                        [&](auto target) { return NearbyTarget(world.map, target); });
                    if (!threatened) {
                        repair = std::ranges::any_of(city->city_plots, [&](Int i) {
                            if (i == -1) return false;
                            const auto& plot = world.plots.at(i);
                            return plot.improvement != -1 && plot.pillaged;
                        });
                    }
                }
            }
            constexpr std::array classes{"CLASS_MELEE", "CLASS_RANGED", "CLASS_LIGHT_CAVALRY"};
            CreateUnits(player, repair ? "CLASS_BUILDER" : classes[gameplay.Get(3)], location, 3, 1);
            turns_since_unit = 0;
        }
    }
    auto* city = m.city_at(location);
    if (!city || city->queue.GetSize() != 0) return;
    auto request = [&](ProductionItem item, PlotCoord plot) {
        if (!city->can_request(item, plot)) return false;
        city->request(item, plot);
        return true;
    };
    for (Int i = 0; i < static_cast<Int>(city->all_pillaged.size()); ++i) {
        const auto& site = city->all_pillaged[i];
        const ProductionItem district{ProductionKind::district, i};
        if (site && city->can_build(district) && request(district, *site)) return;
    }
    Int wall = -1;
    for (Int i = 0; i < static_cast<Int>(city->buildings.entries.size()); ++i) {
        const ProductionItem building{ProductionKind::building, i};
        if (city->buildings.IsPillaged(i) && city->can_build(building)) {
            if (request(building, invalid)) return;
        } else if (flag(buildable_walls, i) && city->can_build(building)) {
            wall = i;
        }
    }
    if (wall != -1) request({ProductionKind::building, wall}, invalid);
}

// Linux XP2 RVA 0x2637070
void Clans::SubscribeToSignals() {
    if (!clans_active(*manager)) return;
    constexpr std::array order{Signal::tribe_created, Signal::tribe_destroyed, Signal::tech_stolen,
        Signal::unique_unit_claimed, Signal::converted, Signal::raided, Signal::hired, Signal::bribed,
        Signal::bribe_expired, Signal::ransomed, Signal::incited, Signal::turn_ended, Signal::city_built};
    for (std::size_t i = 0; i < order.size(); ++i)
        handles[i] = manager->game->subscribe(order[i], this);
}

// Linux XP2 RVA 0x26377b0
void Clans::UnsubscribeFromSignals() {
    for (auto& handle : handles) disconnect(handle);
}

// Linux XP2 RVA 0x2637020
void Clans::Initialize(BarbarianManager& parent) {
    manager = &parent;
    if (manager->game->conversion) manager->game->conversion->Reset();
    SubscribeToSignals();
}

// Linux XP2 RVA 0x26377a0
void Clans::Uninitialize() {
    UnsubscribeFromSignals();
}

// Linux XP2 RVA 0x282e610
void BarbarianManager::Initialize(NpcGame& instance) {
    game = &instance;
    if (clans) clans->Initialize(*this);
    else if (game->conversion) game->conversion->Reset();
}

// Linux XP2 RVA 0x282d5a0
void BarbarianManager::InitializeSignals() {
    if (!game || !player) throw std::invalid_argument("missing barbarian game or player");
    archive_id = 0x440000u | static_cast<std::uint16_t>(player->id);
    constexpr std::array order{Signal::tree_notice, Signal::location, Signal::combat,
        Signal::game_started, Signal::improvement_created, Signal::improvement_destroyed,
        Signal::city_spotted, Signal::pillage, Signal::turn_activate};
    for (std::size_t i = 0; i < order.size(); ++i)
        handles[i] = game->subscribe(order[i], this);
    for (Int i = 0; i < std::ssize(player->definitions); ++i)
        if (tagged(player->definitions[i], "CLASS_ANTI_CAVALRY")) defender_types.push_back(i);
}

// Linux XP2 RVA 0x2825e70
void BarbarianTribe::Reset(NpcPlayer& player) {
    for (auto* tree : {&scouting_tree, &raiding_tree, &attack_tree}) {
        player.remove_tree(*tree);
        *tree = none;
    }
    bribes.assign(64, 0);
    stats.clear();
    stats.resize(64);
    incite_targets.clear();
    local_food = 0;
}

// Linux XP2 RVA 0x2825f10
void BarbarianTribe::Uninitialize(NpcPlayer& player) {
    Reset(player);
    bribes.clear();
    stats.clear();
    incite_targets.clear();
}

// Linux XP2 RVA 0x282e720
void BarbarianManager::Reset() {
    if (game && game->signals_available) {
        // Pillage is disconnected before city spotting.
        for (int i : {2, 3, 4, 5, 7, 6}) disconnect(handles[i]);
    }
    if (build) {
        disconnect(handles[4]);
        build = nullptr;
        set_improvement = {};
    }
    const bool connected = player && player->initialized;
    for (int i : {0, 1, 8}) {
        if (connected) disconnect(handles[i]);
        else handles[i] = {};
    }
    for (auto& tribe : tribes) tribe.Uninitialize(*player);
    tribes.clear();
    if (game && game->conversion) game->conversion->Reset();
    regions.clear();
    previous_camps.clear();
    defender_types.clear();
    num_camps = total_camps_placed = 0;
    improvement = -1;
    player = nullptr;
}

// Linux XP2 RVA 0x282e8e0
void BarbarianManager::Uninitialize() {
    if (clans) clans->Uninitialize();
    Reset();
    archive_id = none;
}

// Local adapter for unit_sight::Manager::unit_saw_plot.
void BarbarianManager::UnitSawPlot(const initialization::StartingUnit& unit, const Map::Plot& tile) {
    if (!player || unit.owner != player->id || unit.GetBarbarianTribeIndex() < 0) return;
    const auto view = std::ranges::find(player->units, &unit, &NpcUnit::record);
    if (view == player->units.end()) throw std::logic_error("missing affiliated unit");
    OnCitySpotted(**view, tile);
}

// Linux XP2 RVA 0x2827260
void BarbarianTribe::OnCitySpotted(BarbarianManager& m, const NpcUnit& unit, const plot_yield::CityState* city) {
    if (!city || scouting_tree != none) return;
    const auto owner = std::ranges::find(m.alive_majors, city->key.owner, &NpcMajor::id);
    if (owner == m.alive_majors.end()) return;
    const auto difficulty = owner->human ? owner->handicap : 3;
    const auto& row = m.names.at(name);
    const auto& request = row.scouting_request ? *row.scouting_request : m.types.at(row.type).scouting_request;
    if (m.scouting_order) scouting_tree = m.scouting_order(request, 3, *this, unit, *city, difficulty);
    // Both the target and notifications are written even if the request failed.
    unit.record->SetBarbarianTargetPlayer(city->key.owner);
    if (m.spotted_signal) m.spotted_signal(name, *city);
    if (m.spotted_report) m.spotted_report(0xb19dd18b, city->key, *unit.record);
}

// Linux XP2 RVA 0x2826f00
void BarbarianTribe::OnBehaviorTreeNotice(BarbarianManager& m, UInt tree) {
    // The host resolves the original trigger, including a missing tree or city.
    const auto* city = m.notice_city(tree);
    if (!city) return;
    const TribeTarget target{m.player->world.map.GetPlotXY(city->center), city->key.owner,
                             m.handicap(city->key.owner)};
    const bool scouting = scouting_tree != none && tree == scouting_tree;
    const bool raiding = !scouting && raiding_tree != none && tree == raiding_tree;
    Int threshold = -1;
    bool available = true;
    if (scouting) {
        threshold = m.names.at(name).raid_boldness.value_or(type_of(m, name).raid_boldness);
        available = raiding_tree == none;
        std::vector<UInt> ids;
        m.control->GetMyUnits(tree, ids);
        for (const auto id : ids) {
            const auto unit = std::ranges::find_if(m.player->units, [id](const NpcUnit* view) {
                return view->record && view->record->GetID() == id;
            });
            if (unit == m.player->units.end()) throw std::logic_error("missing controlled unit");
            (*unit)->record->SetBarbarianTargetPlayer(-1);
        }
    } else if (raiding) {
        threshold = type_of(m, name).attack_boldness;
    }
    if (GetPlayerBribeTurnsRemaining(target.owner) <= 0 && boldness >= threshold && available) {
        if (scouting) {
            if (StartRaidingBehaviorTree(m, target)) return;
        } else if (!raiding || StartCityAttackBehaviorTree(m, target)) return;
    }
    (raiding ? raided : scouted).push_back({city->key.owner, city->key.id});
}

// Linux XP2 RVA 0x2830c30
bool BarbarianManager::StartOperationWithCityTarget(Int index, const char* operation, Int owner, UInt city_id) {
    if (index < 0 || index >= std::ssize(tribes)) return false;
    const auto* target = player->world.FindCity(owner, city_id);
    if (!target) return false;
    const UInt hash = initialization::MakeHash(operation);
    auto location = [&] { return player->world.map.GetPlotXY(target->center); };
    auto* op = start(hash, location(), true);
    if (!op && !forces_analyzed()) {
        evaluate_operations();
        wait_for_jobs();
        op = start(hash, location(), true);
    }
    if (!op) return false;
    op->target = location();
    op->rally = tribes[index].camp;
    op->enemy = target->key.owner;
    if (player->tree_exists(op->tree)) {
        const auto major = std::ranges::find(alive_majors, op->enemy, &NpcMajor::id);
        const Int difficulty = major != alive_majors.end() && major->human ? major->handicap : 3;
        assign(op->tree, tribes[index], {op->target, op->enemy, difficulty});
    }
    return true;
}

// Linux XP2 RVA 0x282f740
void BarbarianManager::OnCitySpotted(const NpcUnit& unit, const Map::Plot& tile) {
    if (!unit.record) throw std::invalid_argument("city spotting requires live unit");
    const auto& record = *unit.record;
    if (record.owner != player->id || record.GetBarbarianTribeIndex() < 0) return;
    const auto& world = player->world;
    const auto& plot = world.plots.at(tile.index);
    if (plot.owner == -1) return;
    auto& tribe = tribes.at(record.GetBarbarianTribeIndex());
    if (clans_active(*this)) tribe.AddInciteTarget(plot.owner);
    if (unit.GetAIType() != 2 || current_turn < allowed_raid_turn.at(plot.owner)) return;
    if (plot.GetImprovementType() == -1 && plot.GetDistrictType() == -1) return;
    const auto* target = world.FindCity(plot.owner, plot.city_id);
    if (city_spotted) city_spotted(tribe, unit, target);
    else tribe.OnCitySpotted(*this, unit, target);
    const auto difficulty = handicap(plot.owner);
    const auto reduction = multiply(lower_throttle_per_difficulty, difficulty);
    const auto wait = static_cast<Int>(static_cast<UInt>(max_throttle_per_raid) - reduction);
    allowed_raid_turn.at(plot.owner) = add(current_turn, std::max(0, wait));
}

// Linux XP2 RVA 0x282eee0
void BarbarianManager::OnBehaviorTreeNotice(UInt tree, Int index) {
    if (index < 0 || index >= std::ssize(tribes)) return;
    if (tree_notice) tree_notice(tribes[index], tree);
    else tribes[index].OnBehaviorTreeNotice(*this, tree);
}

// Linux XP2 RVA 0x282ee00
const BarbarianTribe* BarbarianManager::GetRaidingTribe(Int target) const {
    for (const auto& tribe : tribes)
        if (tribe.GetRaidingTarget(*player) == target) return &tribe;
    return nullptr;
}

// Linux XP2 RVA 0x282ee60
const BarbarianTribe* BarbarianManager::GetAttackingTribe(Int target) const {
    for (const auto& tribe : tribes)
        if (tribe.GetAttackTarget(*player) == target) return &tribe;
    return nullptr;
}

// Linux XP2 RVA 0x282e4b0
void BarbarianManager::InitializePlayer(NpcPlayer& candidate, const initialization::Slot& slot,
    UInt agenda, std::span<const Int> camp_improvements, Int max_per_major,
    const std::function<void()>& initialize_signals) {
    if (slot.level != initialization::barbarian) return;
    player = &candidate;
    total_camps_placed = 0;
    allowed_raid_turn.assign(64, 0);
    for (Int id : camp_improvements) improvement = id;
    desired_camps = static_cast<UInt>(alive_majors.size()) * max_per_major;
    if (agenda == initialization::MakeHash("NO_BARBARIAN_TRIBES")) desired_camps = 0;
    if (initialize_signals) initialize_signals();
    else InitializeSignals();
}

// Linux XP2 RVA 0x282f160
void BarbarianManager::OnGameStarted(std::span<const Int> region_order) {
    InitializeCampEvaluators(region_order);
    if (clans_active(*this)) EditClansManager()->game_started();
}

// Linux XP2 RVA 0x282f980
void BarbarianManager::DoTurnActivate(Int priority, bool first, Random& gameplay) {
    if (!first || priority != control_priority || !player) return;
    AcquireTechsAndCivics();
    CreateCamps(gameplay);
    for (auto& tribe : tribes) tribe.OnTurnActivate(*this, gameplay);
    if (clans) clans->activate(first);
}

// Linux XP2 RVA 0x282fa50
void BarbarianManager::AcquireTechsAndCivics() {
    if (!knowledge) throw std::invalid_argument("missing barbarian research and culture");
    auto& k = *knowledge;
    Int required = add(multiply(static_cast<Int>(alive_majors.size()), k.tech_percent), 50) / 100;
    required = std::max(1, required);
    for (Int id = 0; id < static_cast<Int>(k.technologies.definitions.size()); ++id) {
        if (k.techs.HasTech(k.technologies, id)) continue;
        const auto owners = std::ranges::count_if(alive_majors, [&](const NpcMajor& major) {
            return major.techs.HasTech(k.technologies, id);
        });
        if (owners >= required || flag(k.free_techs, id))
            k.techs.SetTech(k.technologies, id, true, k.effects);
    }
    for (Int id = 0; id < static_cast<Int>(k.civics.definitions.size()); ++id) {
        if (k.culture.HasCivic(k.civics, id)) continue;
        const auto owners = std::ranges::count_if(alive_majors, [&](const NpcMajor& major) {
            return major.culture.HasCivic(k.civics, id);
        });
        if (owners >= required || flag(k.free_civics, id))
            k.culture.SetCivic(k.civics, id, true);
    }
}

// Linux XP2 RVA 0x282eca0
bool BarbarianManager::CanTribeTrainUnitNow(Int tribe, Int unit) const {
    if (static_cast<UInt>(tribe) >= tribes.size() ||
        static_cast<UInt>(unit) >= player->definitions.size()) return false;
    const auto& def = player->definitions[unit];
    if (!def.can_ever_train || def.major_only) return false;
    if (!knowledge && (def.tech != -1 || def.civic != -1))
        throw std::invalid_argument("missing barbarian unit prerequisites");
    if (def.tech != -1 && !knowledge->techs.HasTech(knowledge->technologies, def.tech) &&
        (!clans_active(*this) || !tribes[tribe].HasClanTech(def.tech))) return false;
    return def.civic == -1 || knowledge->culture.HasCivic(knowledge->civics, def.civic);
}

// Linux XP2 RVA 0x2825fb0
Int BarbarianTribe::FindBestAvailableUnit(const BarbarianManager& m, std::string_view tag) const {
    if (tag.empty()) return -1;
    const auto& defs = m.player->definitions;
    Int best = -1;
    for (Int i = 0; i < static_cast<Int>(defs.size()); ++i) {
        if (!tagged(defs[i], tag)) continue;
        bool available = m.CanTribeTrainUnitNow(index, i);
        if (clans_active(m)) available |= m.GetClansManager()->can_train(*this, i);
        if (available && (best == -1 || defs[i].combat > defs[best].combat)) best = i;
    }
    return best;
}

// Linux XP2 RVA 0x2826820
std::vector<NpcUnit*> BarbarianTribe::CreateUnits(BarbarianManager& m, std::string_view tag,
                                                   PlotCoord center, Int radius, Int count, bool exact) {
    std::vector<NpcUnit*> created;
    if (tag.empty()) return created;
    auto& player = *m.player;
    const auto& defs = player.definitions;
    Int type = -1;
    if (exact) {
        auto it = std::ranges::find(defs, tag, &NpcUnitDefinition::name);
        if (it == defs.end()) return created;
        type = static_cast<Int>(it - defs.begin());
    } else {
        type = FindBestAvailableUnit(m, tag);
        if (type == -1) return created;
    }
    player.world.map.IterateNeighbors(center.x, center.y, radius, [&](const Map::Plot* plot) {
        VisitUnitSite(player, *plot, type, count, created);
    });
    return created;
}

// Linux XP2 RVA 0x2828c30
void BarbarianTribe::VisitUnitSite(NpcPlayer& player, const Map::Plot& plot, Int type, Int count,
                                   std::vector<NpcUnit*>& created) {
    if (std::ssize(created) >= count || !valid_site(player, plot, player.definitions.at(type).domain)) return;
    auto* unit = player.create(type, invalid);
    if (!unit) return;
    unit->SetBarbarianTribeIndex(index);
    PlotCoord destination = invalid;
    if (!player.valid(*unit, plot.location, 16, destination, 2)) {
        player.destroy(*unit, true, -1);
        return;
    }
    player.place(*unit, destination, 1, 0);
    created.push_back(unit);
    if (player.unit_created) player.unit_created(*unit);
}

// Linux XP2 RVA 0x2825a00
bool BarbarianTribe::CreateDefender(BarbarianManager& m, PlotCoord center) {
    auto units = CreateUnits(m, type_of(m, name).defender, center, 0, 1);
    for (auto* unit : units) unit->SetAIType(4);
    return !units.empty();
}

// Linux XP2 RVA 0x2825bc0
bool BarbarianTribe::CreateScouts(BarbarianManager& m, PlotCoord center, Int radius, Int count) {
    auto units = CreateUnits(m, type_of(m, name).scout, center, radius, count);
    for (auto* unit : units) unit->SetAIType(2);
    scouts = add(scouts, static_cast<Int>(units.size()));
    return !units.empty();
}

// Linux XP2 RVA 0x2825cd0
bool BarbarianTribe::CreateBonusUnits(BarbarianManager& m, PlotCoord center, Int radius) {
    UInt total = 0;
    for (const auto& [type, count] : type_of(m, name).bonus)
        total += CreateUnits(m, type, center, radius, count, true).size();
    return total != 0;
}

// Linux XP2 RVA 0x2826980
bool BarbarianTribe::CreateMeleeUnit(BarbarianManager& m, PlotCoord center, Int radius) {
    auto units = CreateUnits(m, type_of(m, name).melee, center, radius, 1);
    military = add(military, static_cast<Int>(units.size()));
    return !units.empty();
}

// Linux XP2 RVA 0x2826a20
bool BarbarianTribe::CreateRangedUnit(BarbarianManager& m, PlotCoord center, Int radius) {
    auto units = CreateUnits(m, type_of(m, name).ranged, center, radius, 1);
    military = add(military, static_cast<Int>(units.size()));
    return !units.empty();
}

// Linux XP2 RVA 0x2826ac0
bool BarbarianTribe::CreateSiegeUnit(BarbarianManager& m, PlotCoord center, Int radius) {
    return !CreateUnits(m, type_of(m, name).siege, center, radius, 1).empty();
}

// Linux XP2 RVA 0x2826b60
bool BarbarianTribe::CreateSupportUnit(BarbarianManager& m, PlotCoord center, Int radius) {
    const auto& tag = type_of(m, name).support;
    return !tag.empty() && !CreateUnits(m, tag, center, radius, 1).empty();
}

// Linux XP2 RVA 0x2825de0
void BarbarianTribe::RecalculateLocalFoodYield(const plot_yield::Rules& world) {
    local_food = 0;
    world.map.IterateNeighbors(camp.x, camp.y, 1, [&](const Map::Plot* plot) {
        VisitFoodPlot(world, plot);
    });
    local_food = std::max(1, local_food);
}

// Linux XP2 RVA 0x2828f20
void BarbarianTribe::VisitFoodPlot(const plot_yield::Rules& world, const Map::Plot* plot) {
    if (plot && world.plots.at(plot->index).owner == -1)
        local_food = add(local_food, world.GetPlotYield(*plot, world.defs.types.food));
}

// Linux XP2 RVA 0x2825950
void BarbarianTribe::SetWarriorSpawnRate(const BarbarianManager& m, Int turns) {
    if (turns <= 0) turns = m.names.at(name).interval.value_or(type_of(m, name).spawn_interval);
    interval = scaled(m, turns);
}

// Linux XP2 RVA 0x282b3b0
ClanPlayerStats::ClanPlayerStats() : counts{}, last_turns{-1, -1, -1, -1, -1} {}

// Linux XP2 RVA 0x28256e0
void BarbarianTribe::Initialize(BarbarianManager& m, Int id, Int tribe_name, PlotCoord location) {
    index = id;
    name = tribe_name;
    camp = location;
    alive = true;
    rampage_target = -1;
    turns_in_enemy_territory = 0;
    boldness = scouts = turns_since_scout_death = military = turns_since_spawn = 0;
    melee = ranged = siege = support = 0;
    needed.clear();
    steal_cooldown = -1;
    conversion = 0;
    bribes.assign(64, 0);
    stats.clear();
    stats.resize(64);
    incite_targets.clear();
    scouting_tree = raiding_tree = attack_tree = none;
    raid_score = 0;
    const auto& row = m.names.at(name);
    max_scouts = row.scouts.value_or(1);
    max_military = row.military.value_or(5);
    SetWarriorSpawnRate(m, -1);
    percent_ranged = row.ranged_percent.value_or(type_of(m, name).ranged_percent);
    if (camp.IsValid() && m.create_initial_units) {
        CreateDefender(m, camp);
        CreateScouts(m, camp, 3, max_scouts);
        CreateBonusUnits(m, camp, 3);
    }
    RecalculateLocalFoodYield(m.player->world);
}

// Linux XP2 RVA 0x28267b0
bool BarbarianTribe::IsConversionEnabled() const {
    return conversion >= 0;
}

// Linux XP2 RVA 0x28282e0
bool BarbarianTribe::HasClanTech(Int tech) const {
    return std::ranges::find(clan_techs, tech) != clan_techs.end();
}

// Linux XP2 RVA 0x2828330
void BarbarianTribe::SetHasClanTech(Int tech, bool value) {
    if (!value) std::erase(clan_techs, tech);
    else if (!HasClanTech(tech)) clan_techs.push_back(tech);
}

// Linux XP2 RVA 0x28267c0
void BarbarianTribe::StealTech(BarbarianManager& m, Int tech) {
    if (HasClanTech(tech)) return;
    SetHasClanTech(tech, true);
    steal_cooldown = m.current_turn;
    if (m.clans && m.clans->stolen) m.clans->stolen(*this, tech);
}

// Linux XP2 RVA 0x2829930
void BarbarianTribe::ResetRaidScore() {
    raid_score = 0;
}

// Linux XP2 RVA 0x2826d80
bool BarbarianTribe::StartRaidingBehaviorTree(BarbarianManager& m, const TribeTarget& target) {
    if (raiding_tree != none || attack_tree != none) return false;
    const auto operation = m.names.at(name).raid_operation.value_or(type_of(m, name).raid_operation);
    auto* op = m.start(operation, target.location, true);
    if (!op) return false;
    op->target = target.location;
    op->rally = camp;
    if (m.player->tree_exists(op->tree)) raiding_tree = m.assign(op->tree, *this, target);
    ResetRaidScore();
    if (m.operation_started) m.operation_started(false, name, target);
    return true;
}

// Linux XP2 RVA 0x2826c10
bool BarbarianTribe::StartCityAttackBehaviorTree(BarbarianManager& m, const TribeTarget& target) {
    if (raiding_tree != none || attack_tree != none) return false;
    auto* op = m.start(type_of(m, name).attack_operation, target.location, true);
    if (!op) return false;
    op->target = target.location;
    op->rally = camp;
    op->enemy = target.owner;
    if (m.player->tree_exists(op->tree)) attack_tree = m.assign(op->tree, *this, target);
    if (m.operation_started) m.operation_started(true, name, target);
    return true;
}

// Linux XP2 RVA 0x2826130
void BarbarianTribe::OnTurnActivate(BarbarianManager& m, Random& gameplay) {
    if (!IsAlive() || !camp.IsValid()) return;
    RecalculateLocalFoodYield(m.player->world);
    if (clans_active(m)) {
        auto* clans = m.EditClansManager();
        if (IsConversionEnabled() && gameplay.Get(100) > clans->increment_chance) {
            // XP2 uses trunc(logf(points)), clamped to one even at zero.
            Int delta = conversion > 0 ? static_cast<Int>(std::log(static_cast<float>(conversion))) : 0;
            conversion = add(conversion, std::max(1, delta));
        }
        for (Int i = 0; i < static_cast<Int>(bribes.size()); ++i) {
            if (bribes[i] > 0 && --bribes[i] == 0) {
                if (clans->reports) clans->reports->OnTribeBribeExpired(this, i);
                if (clans->expired) clans->expired(*this, i);
            }
        }
        if (steal_cooldown <= 0 || --steal_cooldown == 0) {
            if (Int tech = clans->best_tech(*this); tech != -1) {
                StealTech(m, tech);
                Int interval = scaled(m, clans->interval);
                Int variance = scaled(m, clans->variance);
                steal_cooldown = add(add(interval, -(variance / 2)), gameplay.Get(variance));
            }
        }
    }
    turns_since_spawn = add(turns_since_spawn, 1);
    if (turns_since_spawn >= interval) {
        turns_since_spawn = 0;
        if (!needed.empty()) {
            CreateUnits(m, needed.front(), camp, 1, 1);
            needed.erase(needed.begin());
        } else if (melee > 0 && CreateMeleeUnit(m, camp, 1)) {
            --melee;
        } else if (ranged > 0 && CreateRangedUnit(m, camp, 1)) {
            --ranged;
        } else if (siege > 0 && CreateSiegeUnit(m, camp, 1)) {
            --siege;
        } else if (support > 0 && CreateSupportUnit(m, camp, 1)) {
            --support;
        } else if (military < max_military) {
            if (gameplay.Get(100) < percent_ranged) CreateRangedUnit(m, camp, 1);
            else CreateMeleeUnit(m, camp, 1);
        }
    } else if (scouts < max_scouts) {
        Int elapsed = turns_since_scout_death;
        turns_since_scout_death = add(elapsed, 1);
        if (elapsed >= 4) {
            CreateScouts(m, camp, 2, 1);
            turns_since_scout_death = 0;
        }
    }
    refresh_tree(*m.player, scouting_tree);
    refresh_tree(*m.player, raiding_tree);
    refresh_tree(*m.player, attack_tree);
    boldness = add(boldness, m.boldness_per_turn);
    if (!raided.empty() && attack_tree == none) {
        if (boldness < type_of(m, name).attack_boldness) return;
        auto target = m.city(raided.back());
        if (!target || StartCityAttackBehaviorTree(m, *target)) raided.pop_back();
    } else if (!scouted.empty() && raiding_tree == none) {
        if (boldness < m.names.at(name).raid_boldness.value_or(type_of(m, name).raid_boldness)) return;
        auto target = m.city(scouted.back());
        if (!target || StartRaidingBehaviorTree(m, *target)) scouted.pop_back();
    }
}

// Linux XP2 RVA 0x2832ce0
CampLocation::CampLocation() : index(-1) {}

// Linux XP2 RVA 0x2831ce0
Int CampLocation::GetPlotIndex() const { return index; }

// Linux XP2 RVA 0x2831cf0
void CampLocation::SetPlotIndex(Int value) { index = value; }

// Linux XP2 RVA 0x283cd90
CampSite::CampSite() = default;

// Linux XP2 RVA 0x2831ac0
bool CampSite::LowerScore(const CampSite& a, const CampSite& b) {
    return a.score_q8 < b.score_q8;
}

// Linux XP2 RVA 0x283d580
bool CampSite::operator<(const CampSite& other) const {
    return score_q8 < other.score_q8;
}

// Linux XP2 RVA 0x282dae0
void BarbarianManager::InitializeCampEvaluators(std::span<const Int> region_order) {
    regions.reserve(region_order.size());
    for (Int id : region_order) {
        const auto size = std::ranges::count(plots, id, &CampPlot::region);
        const auto first = std::ranges::find(plots, id, &CampPlot::region);
        if (size > 10 || (first != plots.end() && first->area_size > 10))
            regions.push_back({id, std::vector<CampSite>(size)});
    }
}

// Linux XP2 RVA 0x283c780
void CampRegion::Execute(const BarbarianManager& manager) {
    has_location = false;
    std::ranges::fill(sites, CampSite{});
    if (id != -1) {
        std::size_t filled = 0;
        Int scratch = 0;
        for (Int i = 0; i < static_cast<Int>(manager.plots.size()); ++i) {
            if (manager.plots[i].region != id) continue;
            if (filled == sites.size()) break;
            has_location |= manager.EvaluateRegionPlot(*manager.player->world.map.GetPlot(i),
                                                       sites[filled++], scratch);
        }
    }
    std::stable_sort(sites.begin(), sites.end());
    complete = true;
}

// Linux XP2 RVA 0x2831640
Int BarbarianManager::GetPreviousCampDistanceFromPlot(Int plot) const {
    Int distance = 0;
    bool found = false;
    for (const auto& entry : previous_camps) {
        const Int previous = entry.GetPlotIndex();
        if (previous < 0) continue;
        const Int current = player->world.map.GetPlotDistance(plot, previous);
        if (!found || current < distance) distance = current;
        found = true;
    }
    return distance;
}

// Linux XP2 RVA 0x28317f0
bool BarbarianManager::EvaluateRegionPlot(const Map::Plot& plot, CampSite& site, Int&) const {
    return EvaluateCampLocation(plot.index, site);
}

// Linux XP2 RVA 0x2831be0
void BarbarianManager::VisitCampNeighbor(Int center, const Map::Plot& plot, Int human_limit,
                                          Int& farthest, bool& blocked) const {
    const auto& world = player->world;
    const auto& data = world.plots.at(plot.index);
    const Int d = world.map.GetPlotDistance(world.map.GetPlotXY(center), plot.location);
    if (data.IsCity(world.defs)) {
        const auto owner = std::ranges::find(alive_majors, data.owner, &NpcMajor::id);
        if (owner != alive_majors.end()) {
            farthest = std::max(farthest, d);
            blocked |= d < min_city;
            if (!blocked && human_limit > min_city && owner->human) blocked |= d < human_limit;
        }
    }
    if (d <= min_camp && data.GetImprovementType() == improvement) blocked = true;
}

// Linux XP2 RVA 0x28312a0
bool BarbarianManager::EvaluateCampLocation(Int plot, CampSite& result) const {
    const auto& world = player->world;
    const auto& map = world.map;
    result.index = plot;
    if (world.plots.at(plot).owner != -1) return false;
    const auto* sight = build ? build->game.grants.game.visibility : nullptr;
    if (sight ? sight->IsVisibleToAnyPlayer(plot) : plots.at(plot).visible) return false;
    if (build ? !build->CanHaveImprovement(*map.GetPlot(plot), improvement, -1, false)
              : !plots.at(plot).can_have_camp) return false;
    Int lowest = -1;
    for (const auto& major : alive_majors) {
        if (major.human && (lowest == -1 || major.handicap < lowest)) lowest = major.handicap;
    }
    Int human_limit = min_city;
    if (lowest != -1 && lowest < 3) human_limit = add(human_limit, multiply(3 - lowest, extra_distance));
    Int farthest = 0;
    bool blocked = false;
    auto center = map.GetPlotXY(plot);
    map.IterateNeighbors(center.x, center.y, std::max(human_limit, min_camp), [&](const Map::Plot* p) {
        VisitCampNeighbor(plot, *p, human_limit, farthest, blocked);
    });
    if (blocked) return false;
    Int nearest = -1, second = -1;
    for (const auto& tribe : tribes) {
        const Int d = map.GetPlotDistance(center, tribe.camp);
        if (nearest < 0 || d < nearest) {
            second = nearest;
            nearest = d;
        } else if (second < 0 || d < second) second = d;
    }
    const Int total = add(add(nearest, second), GetPreviousCampDistanceFromPlot(plot));
    result.score_q8 = multiply(add(std::max(0, total), farthest), 256);
    return true;
}

// Linux XP2 RVA 0x2831180
bool BarbarianManager::IsCoastalPlot(Int plot) const {
    const auto& data = plots.at(plot);
    if (data.area_size < 0) return false;
    if (data.area_size < 15) return true;
    if (!data.coastal_land) return false;
    Int count = 0;
    bool sea = false;
    auto center = player->world.map.GetPlotXY(plot);
    player->world.map.IterateRing(center.x, center.y, 1, [&](const Map::Plot* p) {
        VisitCoast(*p, count, sea);
    });
    return count > 3 && sea;
}

// Linux XP2 RVA 0x28319e0
void BarbarianManager::VisitCoast(const Map::Plot& plot, Int& count, bool& sea) const {
    const auto& state = player->world.plots.at(plot.index);
    if (!state.IsWater(player->world.defs) || state.impassable) return;
    count = add(count, 1);
    sea |= !plots.at(plot.index).lake;
}

// Linux XP2 RVA 0x28318d0
void BarbarianManager::VisitResource(const Map::Plot& plot, Int resource, bool& found,
                                    const Map::Plot*& last) const {
    const auto& data = player->world.plots.at(plot.index);
    if (data.resource == resource && data.owner == -1) {
        found = true;
        last = &plot;
    }
}

// Linux XP2 RVA 0x2830640
Int BarbarianManager::FindTribeOfType(Int type, bool allow_reuse, Random& gameplay) const {
    if (type == -1) return -1;
    const auto& all = types.at(type).names;
    auto unused = all;
    std::vector<Int> living, dead;
    for (const auto& tribe : tribes) {
        const auto name = tribe.GetTribeNameType();
        if (names.at(name).type != type) continue;
        std::erase(unused, name);
        (tribe.IsAlive() ? living : dead).push_back(name);
    }
    auto choose = [&](const auto& pool) { return pool[gameplay.Get(pool.size())]; };
    if (!unused.empty()) return choose(unused);
    for (Int name : living) std::erase(dead, name);
    if (!dead.empty()) return choose(dead);
    return allow_reuse && !all.empty() ? choose(all) : -1;
}

// Local binding for a manager with stable lifetime. The shared builder
// signals run during construction, before the caller notifies revealed majors.
void BarbarianManager::BindCamps(builder::World& world) {
    if (!player || &player->world != &world.yields) throw std::invalid_argument("different camp map");
    auto& instance = world.game.grants.game;
    auto& signals = instance.GetSignals();
    if (signals.build != &world) throw std::invalid_argument("missing improvement signal producer");
    build = &world;
    disconnect(handles[4]);
    handles[4] = signals.improvement_constructed.Subscribe(
        [this, &instance](const Map::Plot* plot, const builder::Parameters& params) {
            OnImprovementCreated(plot->index, params.type, instance.gameplay);
        });
    set_improvement = [&world](Int index, Int type, Int owner) {
        world.SetImprovementType(world.yields.map.GetPlot(index), type, owner, -1, false);
        return false; // The signal was already delivered inside SetImprovementType.
    };
}

namespace {
// Shared prefix of the two explicit creation requests. Placement happens
// before name resolution and does not contribute to the automatic history.
bool prepare_camp(BarbarianManager& m, Int index, PlotCoord& at) {
    if (index < 0) return true;
    const auto& world = m.player->world;
    const auto* plot = world.map.GetPlot(index);
    if (!plot || world.plots.at(index).GetImprovementType() != -1) return false;
    at = plot->location;
    m.ignore_improvement = true;
    m.set_improvement(index, m.improvement, m.player->id);
    m.ignore_improvement = false;
    return true;
}

Int append_tribe(BarbarianManager& m, Int name, PlotCoord location) {
    const Int id = static_cast<Int>(m.tribes.size());
    m.tribes.emplace_back().Initialize(m, id, name, location);
    if (m.tribe_created) m.tribe_created(m.tribes.at(id));
    return id;
}
} // namespace

// Linux XP2 RVA 0x28304b0
Int BarbarianManager::CreateTribeOfType(Int type, Int plot, Random& gameplay) {
    PlotCoord at = invalid;
    if (!prepare_camp(*this, plot, at)) return -1;
    const Int name = FindTribeOfType(type, true, gameplay);
    return name == -1 ? -1 : append_tribe(*this, name, at);
}

// Linux XP2 RVA 0x2830990
Int BarbarianManager::CreateSpecificTribe(Int name, Int plot) {
    PlotCoord at = invalid;
    if (!prepare_camp(*this, plot, at)) return -1;
    return append_tribe(*this, name, at);
}

// Linux XP2 RVA 0x2830b00
bool BarbarianManager::CreateTribeUnits(Int index, std::string_view tag, Int count, Int plot, Int radius) {
    auto* tribe = EditTribe(index);
    if (!tribe) return false;
    const auto& map = player->world.map;
    const auto* site = map.GetPlot(plot);
    if (!site && tribe->camp.IsValid()) site = map.GetPlot(tribe->camp);
    if (!site) return false;
    const auto created = tribe->CreateUnits(*this, tag, site->location, radius, count);
    return std::ssize(created) == count;
}

// Linux XP2 RVA 0x282f190
void BarbarianManager::OnImprovementCreated(Int plot, Int type, Random& gameplay) {
    if (ignore_improvement || type != improvement) return;
    const auto& world = player->world;
    const auto location = world.map.GetPlotXY(plot);
    const bool active = clans_active(*this);
    Int selected = active ? GetClansManager()->select_type(plot) : -1;
    if (selected == -1) {
        for (Int i = 0; i < static_cast<Int>(types.size()); ++i) {
            const auto& def = types[i];
            if (def.coastal && !IsCoastalPlot(plot)) continue;
            if (def.resource != -1) {
                bool found = false;
                const Map::Plot* last = nullptr;
                world.map.IterateNeighbors(location, def.resource_range, [&](const Map::Plot* p) {
                    VisitResource(*p, def.resource, found, last);
                });
                if (!found || !last || world.plots.at(last->index).owner != -1) continue;
            }
            selected = i;
            break;
        }
    }
    Int name = FindTribeOfType(selected, !active, gameplay);
    if (name == -1) {
        ignore_improvement = true;
        set_improvement(plot, -1, -1);
        ignore_improvement = false;
        return;
    }
    ++num_camps;
    ++total_camps_placed;
    CampLocation history;
    history.SetPlotIndex(plot);
    previous_camps.push_back(history);
    append_tribe(*this, name, location);
}

// Linux XP2 RVA 0x282fcb0
void BarbarianManager::CreateCamps(Random& gameplay) {
    if (improvement == -1 || num_camps >= desired_camps) return;
    const auto& world = player->world;
    const auto& map = world.map;
    // The engine submits independent region jobs and waits before reading results.
    for (auto& region : regions) region.Execute(*this);
    const auto* sight = build ? build->game.grants.game.visibility : nullptr;
    UInt land = 0, hidden = 0;
    for (UInt i = 0; i < map.GetPlotCount(); ++i) {
        if (world.plots.at(i).IsWater(world.defs)) continue;
        ++land;
        if (!(sight ? sight->IsVisibleToPlayerOfCivLevel(i, initialization::major)
                    : plots.at(i).visible_to_major)) ++hidden;
    }
    Int missing = static_cast<Int>(desired_camps * hidden / std::max(1u, land) - num_camps);
    if (missing <= 0) return;
    Int attempts = total_camps_placed ? 1 : multiply(missing, first_percent) / 100;
    if (attempts <= 0) return;
    Int best = -256;
    for (const auto& region : regions) {
        if (region.has_location) best = std::max(best, region.sites.back().score_q8);
    }
    if (best < 0) return;
    struct Choice {
        std::span<const CampSite> sites;
        Int weight;
    };
    std::vector<Choice> choices;
    Int total = 0;
    for (const auto& region : regions) {
        if (region.sites.empty() || region.sites.back().score_q8 != best) continue;
        auto first = std::lower_bound(region.sites.begin(), region.sites.end(), region.sites.back(), CampSite::LowerScore);
        std::span<const CampSite> ties(first, region.sites.end());
        auto weight = static_cast<Int>(ties.size());
        choices.push_back({ties, weight});
        total += weight;
    }
    for (Int i = 0; i < attempts && total > 0; ++i) {
        Int draw = gameplay.Get(total);
        auto selected = choices.begin();
        while (draw >= selected->weight) {
            draw -= selected->weight;
            ++selected;
        }
        auto& choice = *selected;
        total -= choice.weight;
        choice.weight = 0;
        auto site = choice.sites[gameplay.Get(choice.sites.size())].index;
        if (attempts >= 2 && std::ranges::any_of(tribes, [&](const BarbarianTribe& tribe) {
            return map.GetPlotDistance(map.GetPlotXY(site), tribe.camp) <= min_camp;
        })) continue;
        if (set_improvement(site, improvement, player->id))
            OnImprovementCreated(site, improvement, gameplay);
        auto location = map.GetPlotXY(site);
        for (const auto& major : alive_majors) {
            const bool revealed = sight ? sight->GetVisibility(major.id).IsRevealed(location)
                                        : major.revealed && major.revealed(location);
            if (revealed && notify) notify(major.id, location);
        }
    }
}

} // namespace c6

#if 0 // XP2 scaffold
// GameCore::AI::Control::Instance
// XP2 pending 0x201cee0
c6::AIController::AIController() {
    /* XP2 assembly
    0x201cee0: movabs rax,0x1ffffffff
    0x201ceea: mov    QWORD PTR [rdi],rax
    0x201ceed: mov    DWORD PTR [rdi+0x8],0x1
    0x201cef4: mov    BYTE PTR [rdi+0xc],0x0
    0x201cef8: mov    QWORD PTR [rdi+0x10],0x0
    0x201cf00: ret
    */
    throw "TODO: reconstruct 0x201cee0";
}
// XP2 pending 0x201cf10
c6::AIController::~AIController() {
    /* XP2 assembly
    0x201cf10: ret
    */
    throw "TODO: reconstruct 0x201cf10";
}
// XP2 pending 0x201cf20
bool c6::AIController::Initialize(GameCore::IDType id, GameCore::AI::Control::Callbacks * functionoid) {
    /* XP2 assembly
    0x201cf20: xor    eax,eax
    0x201cf22: cmp    esi,0xffffffff
    0x201cf25: je     201cf34
    0x201cf27: test   rdx,rdx
    0x201cf2a: je     201cf34
    0x201cf2c: mov    DWORD PTR [rdi],esi
    0x201cf2e: mov    QWORD PTR [rdi+0x10],rdx
    0x201cf32: mov    al,0x1
    0x201cf34: ret
    */
    throw "TODO: reconstruct 0x201cf20";
}
// XP2 pending 0x2021440
GameCore::AI::Control::ControlPriority c6::AIController::GetRecruitPriority() const {
    /* XP2 assembly
    0x2021440: mov    eax,DWORD PTR [rdi+0x8]
    0x2021443: ret
    */
    throw "TODO: reconstruct 0x2021440";
}
// XP2 pending 0x200dc90
GameCore::AI::Control::Callbacks & c6::AIController::GetCallbacks() const {
    /* XP2 assembly
    0x200dc90: mov    rax,QWORD PTR [rdi+0x10]
    0x200dc94: ret
    */
    throw "TODO: reconstruct 0x200dc90";
}
// XP2 pending 0x213c870
void c6::AIController::SetRunPriority(GameCore::AI::Control::ControlPriority priority) {
    /* XP2 assembly
    0x213c870: mov    DWORD PTR [rdi+0x4],esi
    0x213c873: mov    DWORD PTR [rdi+0x8],esi
    0x213c876: ret
    */
    throw "TODO: reconstruct 0x213c870";
}
// XP2 pending 0x201ce70
void c6::AIController::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x201ce70: push   r14
    0x201ce72: push   rbx
    0x201ce73: sub    rsp,0x18
    0x201ce77: mov    rbx,rsi
    0x201ce7a: mov    r14,rdi
    0x201ce7d: lea    rsi,[rsp+0x14]
    0x201ce82: mov    rdi,rbx
    0x201ce85: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x201ce8a: mov    rdi,rbx
    0x201ce8d: mov    rsi,r14
    0x201ce90: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x201ce95: lea    rsi,[rsp+0x10]
    0x201ce9a: mov    rdi,rbx
    0x201ce9d: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x201cea2: mov    eax,DWORD PTR [rsp+0x10]
    0x201cea6: mov    DWORD PTR [r14+0x4],eax
    0x201ceaa: lea    rsi,[r14+0x8]
    0x201ceae: mov    edx,DWORD PTR [rsp+0x14]
    0x201ceb2: mov    DWORD PTR [rsp+0xc],0x2
    0x201ceba: mov    DWORD PTR [rsp+0x8],0x2
    0x201cec2: lea    rcx,[rsp+0xc]
    0x201cec7: lea    r8,[rsp+0x8]
    0x201cecc: mov    rdi,rbx
    0x201cecf: call   1ec3860 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::ControlPriority>(Serialization::IStream&, GameCore::AI::Control::ControlPriority&, int, int&&, GameCore::AI::Control::ControlPriority&&)@plt>
    0x201ced4: add    rsp,0x18
    0x201ced8: pop    rbx
    0x201ced9: pop    r14
    0x201cedb: ret
    */
    throw "TODO: reconstruct 0x201ce70";
}
// XP2 pending 0x201ce00
void c6::AIController::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x201ce00: push   r14
    0x201ce02: push   rbx
    0x201ce03: push   rax
    0x201ce04: mov    rbx,rsi
    0x201ce07: mov    r14,rdi
    0x201ce0a: mov    DWORD PTR [rsp+0x4],0x2
    0x201ce12: lea    rsi,[rsp+0x4]
    0x201ce17: mov    rdi,rbx
    0x201ce1a: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x201ce1f: mov    rdi,rbx
    0x201ce22: mov    rsi,r14
    0x201ce25: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x201ce2a: lea    rsi,[r14+0x4]
    0x201ce2e: mov    rdi,rbx
    0x201ce31: call   1f2d330 <Serialization::operator<<(Serialization::OStream&, GameCore::AI::Control::ControlPriority const&)@plt>
    0x201ce36: lea    rsi,[r14+0x8]
    0x201ce3a: mov    rdi,rbx
    0x201ce3d: call   1f2d330 <Serialization::operator<<(Serialization::OStream&, GameCore::AI::Control::ControlPriority const&)@plt>
    0x201ce42: add    rsp,0x8
    0x201ce46: pop    rbx
    0x201ce47: pop    r14
    0x201ce49: ret
    */
    throw "TODO: reconstruct 0x201ce00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Control::Manager
// XP2 pending 0x201d2b0
c6::AIControl::AIControl() {
    /* XP2 assembly
    0x201d2b0: push   rbp
    0x201d2b1: push   r15
    0x201d2b3: push   r14
    0x201d2b5: push   r13
    0x201d2b7: push   r12
    0x201d2b9: push   rbx
    0x201d2ba: sub    rsp,0x78
    0x201d2be: mov    rbx,rdi
    0x201d2c1: lea    rsi,[rip+0xde1d1a]        # 2dfefe2 <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0xb2>
    0x201d2c8: lea    rdi,[rsp+0x10]
    0x201d2cd: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x201d2d2: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x201d2d7: lea    rdx,[rsp+0x10]
    0x201d2dc: mov    rdi,rbx
    0x201d2df: mov    rsi,rbx
    0x201d2e2: mov    rcx,rax
    0x201d2e5: call   1eb8490 <FAutoArchiveClassContainer<GameCore::AI::Control::Manager>::FAutoArchiveClassContainer(GameCore::AI::Control::Manager&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x201d2ea: lea    rdi,[rsp+0x10]
    0x201d2ef: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d2f4: mov    QWORD PTR [rbx+0x98],0x0
    0x201d2ff: lea    rsi,[rip+0xde1cf1]        # 2dfeff7 <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0xc7>
    0x201d306: lea    rdi,[rsp+0x10]
    0x201d30b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x201d310: lea    r14,[rbx+0xa0]
    0x201d317: mov    BYTE PTR [rsp+0xc],0x0
    0x201d31c: lea    rsi,[rsp+0x10]
    0x201d321: lea    rcx,[rsp+0xc]
    0x201d326: xor    r8d,r8d
    0x201d329: mov    rdi,r14
    0x201d32c: mov    rdx,rbx
    0x201d32f: call   1f02750 <FAutoVariable<bool, GameCore::AI::Control::Manager>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x201d334: lea    rdi,[rsp+0x10]
    0x201d339: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d33e: lea    rsi,[rip+0xde1ccb]        # 2dff010 <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0xe0>
    0x201d345: lea    rdi,[rsp+0x10]
    0x201d34a: mov    QWORD PTR [rsp+0x70],r14
    0x201d34f: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x201d354: lea    r13,[rbx+0xb8]
    0x201d35b: mov    BYTE PTR [rsp+0xc],0x0
    0x201d360: lea    rsi,[rsp+0x10]
    0x201d365: lea    rcx,[rsp+0xc]
    0x201d36a: xor    r8d,r8d
    0x201d36d: mov    rdi,r13
    0x201d370: mov    rdx,rbx
    0x201d373: call   1f02750 <FAutoVariable<bool, GameCore::AI::Control::Manager>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x201d378: lea    rdi,[rsp+0x10]
    0x201d37d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d382: lea    rsi,[rip+0xde1c96]        # 2dff01f <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0xef>
    0x201d389: lea    rdi,[rsp+0x10]
    0x201d38e: mov    QWORD PTR [rsp+0x68],r13
    0x201d393: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x201d398: lea    r15,[rbx+0xd0]
    0x201d39f: mov    BYTE PTR [rsp+0xc],0x0
    0x201d3a4: lea    rsi,[rsp+0x10]
    0x201d3a9: lea    rcx,[rsp+0xc]
    0x201d3ae: xor    r8d,r8d
    0x201d3b1: mov    rdi,r15
    0x201d3b4: mov    rdx,rbx
    0x201d3b7: call   1f02750 <FAutoVariable<bool, GameCore::AI::Control::Manager>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x201d3bc: lea    rdi,[rsp+0x10]
    0x201d3c1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d3c6: lea    rsi,[rip+0xde1c5f]        # 2dff02c <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0xfc>
    0x201d3cd: lea    rdi,[rsp+0x10]
    0x201d3d2: mov    QWORD PTR [rsp+0x60],r15
    0x201d3d7: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x201d3dc: lea    r12,[rbx+0xe8]
    0x201d3e3: mov    BYTE PTR [rsp+0xc],0x0
    0x201d3e8: lea    rsi,[rsp+0x10]
    0x201d3ed: lea    rcx,[rsp+0xc]
    0x201d3f2: xor    r8d,r8d
    0x201d3f5: mov    rdi,r12
    0x201d3f8: mov    rdx,rbx
    0x201d3fb: call   1f02750 <FAutoVariable<bool, GameCore::AI::Control::Manager>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x201d400: lea    rdi,[rsp+0x10]
    0x201d405: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d40a: lea    rsi,[rip+0xde1c2d]        # 2dff03e <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0x10e>
    0x201d411: lea    rdi,[rsp+0x10]
    0x201d416: mov    QWORD PTR [rsp+0x58],r12
    0x201d41b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x201d420: lea    rbp,[rbx+0x100]
    0x201d427: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x201d42f: lea    rsi,[rsp+0x10]
    0x201d434: lea    rcx,[rsp+0xc]
    0x201d439: xor    r8d,r8d
    0x201d43c: mov    rdi,rbp
    0x201d43f: mov    rdx,rbx
    0x201d442: call   1f95920 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x201d447: lea    rdi,[rsp+0x10]
    0x201d44c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d451: lea    rdi,[rbx+0x118]
    0x201d458: mov    QWORD PTR [rsp+0x48],rdi
    0x201d45d: mov    QWORD PTR [rsp+0x50],rbp
    0x201d462: call   1ef1bc0 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::RecycledIDContainer()@plt>
    0x201d467: lea    rsi,[rip+0xde1be2]        # 2dff050 <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0x120>
    0x201d46e: lea    rdi,[rsp+0x10]
    0x201d473: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x201d478: lea    rdi,[rbx+0x160]
    0x201d47f: lea    rcx,[rip+0xde1bda]        # 2dff060 <GameCore::INVALID_ID>
    0x201d486: lea    rsi,[rsp+0x10]
    0x201d48b: xor    r8d,r8d
    0x201d48e: mov    QWORD PTR [rsp+0x40],rdi
    0x201d493: mov    rdx,rbx
    0x201d496: call   1e32ea0 <FAutoVariable<unsigned int, GameCore::AI::Control::Manager>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int const&, bool)@plt>
    0x201d49b: lea    rdi,[rsp+0x10]
    0x201d4a0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d4a5: lea    rdi,[rbx+0x178]
    0x201d4ac: mov    QWORD PTR [rsp+0x38],rdi
    0x201d4b1: call   1fade90 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x201d4b6: lea    rbp,[rbx+0x190]
    0x201d4bd: mov    rdi,rbp
    0x201d4c0: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x201d4c5: lea    r13,[rbx+0x1a0]
    0x201d4cc: mov    rdi,r13
    0x201d4cf: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x201d4d4: lea    r14,[rbx+0x1b0]
    0x201d4db: mov    rdi,r14
    0x201d4de: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x201d4e3: lea    r15,[rbx+0x1c0]
    0x201d4ea: mov    rdi,r15
    0x201d4ed: call   1e78570 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x201d4f2: lea    r12,[rbx+0x1d8]
    0x201d4f9: mov    rdi,r12
    0x201d4fc: call   1f90fe0 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x201d501: lea    rdi,[rbx+0x1f0]
    0x201d508: call   1e5e8d0 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x201d50d: add    rsp,0x78
    0x201d511: pop    rbx
    0x201d512: pop    r12
    0x201d514: pop    r13
    0x201d516: pop    r14
    0x201d518: pop    r15
    0x201d51a: pop    rbp
    0x201d51b: ret
    0x201d51c: mov    QWORD PTR [rsp+0x30],rbp
    0x201d521: mov    rbp,rax
    0x201d524: mov    rdi,r12
    0x201d527: call   1e66d80 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201d52c: jmp    201d536
    0x201d52e: mov    QWORD PTR [rsp+0x30],rbp
    0x201d533: mov    rbp,rax
    0x201d536: mov    rdi,r15
    0x201d539: call   1f2ebc0 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201d53e: jmp    201d548
    0x201d540: mov    QWORD PTR [rsp+0x30],rbp
    0x201d545: mov    rbp,rax
    0x201d548: mov    rdi,r14
    0x201d54b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201d550: jmp    201d55a
    0x201d552: mov    QWORD PTR [rsp+0x30],rbp
    0x201d557: mov    rbp,rax
    0x201d55a: mov    rdi,r13
    0x201d55d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201d562: jmp    201d56c
    0x201d564: mov    QWORD PTR [rsp+0x30],rbp
    0x201d569: mov    rbp,rax
    0x201d56c: mov    rdi,QWORD PTR [rsp+0x30]
    0x201d571: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201d576: mov    rdi,QWORD PTR [rsp+0x38]
    0x201d57b: call   1efd5f0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201d580: mov    rdi,QWORD PTR [rsp+0x40]
    0x201d585: call   1e12030 <FAutoVariable<unsigned int, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d58a: mov    rdi,QWORD PTR [rsp+0x48]
    0x201d58f: call   1eea440 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    0x201d594: mov    rdi,QWORD PTR [rsp+0x50]
    0x201d599: call   1e25360 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d59e: mov    rdi,QWORD PTR [rsp+0x58]
    0x201d5a3: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d5a8: mov    rdi,QWORD PTR [rsp+0x60]
    0x201d5ad: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d5b2: mov    rdi,QWORD PTR [rsp+0x68]
    0x201d5b7: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d5bc: mov    rdi,QWORD PTR [rsp+0x70]
    0x201d5c1: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d5c6: mov    rdi,rbx
    0x201d5c9: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x201d5ce: mov    rdi,rbp
    0x201d5d1: call   1f76d40 <_Unwind_Resume@plt>
    0x201d5d6: mov    rbp,rax
    0x201d5d9: jmp    201d576
    0x201d5db: mov    rbp,rax
    0x201d5de: jmp    201d580
    0x201d5e0: mov    rbp,rax
    0x201d5e3: lea    rdi,[rsp+0x10]
    0x201d5e8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d5ed: jmp    201d58a
    0x201d5ef: mov    rbp,rax
    0x201d5f2: jmp    201d58a
    0x201d5f4: mov    rbp,rax
    0x201d5f7: jmp    201d594
    0x201d5f9: mov    rbp,rax
    0x201d5fc: lea    rdi,[rsp+0x10]
    0x201d601: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d606: jmp    201d59e
    0x201d608: mov    rbp,rax
    0x201d60b: jmp    201d59e
    0x201d60d: mov    rbp,rax
    0x201d610: lea    rdi,[rsp+0x10]
    0x201d615: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d61a: jmp    201d5a8
    0x201d61c: mov    rbp,rax
    0x201d61f: jmp    201d5a8
    0x201d621: mov    rbp,rax
    0x201d624: lea    rdi,[rsp+0x10]
    0x201d629: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d62e: jmp    201d5b2
    0x201d630: mov    rbp,rax
    0x201d633: jmp    201d5b2
    0x201d638: mov    rbp,rax
    0x201d63b: lea    rdi,[rsp+0x10]
    0x201d640: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d645: jmp    201d5bc
    0x201d64a: mov    rbp,rax
    0x201d64d: jmp    201d5bc
    0x201d652: mov    rbp,rax
    0x201d655: lea    rdi,[rsp+0x10]
    0x201d65a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d65f: jmp    201d5c6
    0x201d664: mov    rbp,rax
    0x201d667: jmp    201d5c6
    0x201d66c: mov    rbp,rax
    0x201d66f: lea    rdi,[rsp+0x10]
    0x201d674: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d679: mov    rdi,rbp
    0x201d67c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x201d2b0";
}
// XP2 pending 0x201d690
c6::AIControl::~AIControl() {
    /* XP2 assembly
    0x201d690: push   r14
    0x201d692: push   rbx
    0x201d693: push   rax
    0x201d694: mov    rbx,rdi
    0x201d697: call   1ee45d0 <GameCore::AI::Control::Manager::Uninitialize()@plt>
    0x201d69c: lea    rdi,[rbx+0x1f0]
    0x201d6a3: call   1ea9c70 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201d6a8: lea    rdi,[rbx+0x1d8]
    0x201d6af: call   1e66d80 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201d6b4: lea    rdi,[rbx+0x1c0]
    0x201d6bb: call   1f2ebc0 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201d6c0: lea    rdi,[rbx+0x1b0]
    0x201d6c7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201d6cc: lea    rdi,[rbx+0x1a0]
    0x201d6d3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201d6d8: lea    rdi,[rbx+0x190]
    0x201d6df: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201d6e4: lea    rdi,[rbx+0x178]
    0x201d6eb: call   1efd5f0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201d6f0: lea    rdi,[rbx+0x160]
    0x201d6f7: call   1e12030 <FAutoVariable<unsigned int, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d6fc: lea    rdi,[rbx+0x118]
    0x201d703: call   1eea440 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    0x201d708: lea    rdi,[rbx+0x100]
    0x201d70f: call   1e25360 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d714: lea    rdi,[rbx+0xe8]
    0x201d71b: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d720: lea    rdi,[rbx+0xd0]
    0x201d727: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d72c: lea    rdi,[rbx+0xb8]
    0x201d733: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d738: lea    rdi,[rbx+0xa0]
    0x201d73f: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d744: mov    rdi,rbx
    0x201d747: add    rsp,0x8
    0x201d74b: pop    rbx
    0x201d74c: pop    r14
    0x201d74e: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x201d753: mov    r14,rax
    0x201d756: lea    rdi,[rbx+0x1f0]
    0x201d75d: call   1ea9c70 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201d762: lea    rdi,[rbx+0x1d8]
    0x201d769: call   1e66d80 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201d76e: lea    rdi,[rbx+0x1c0]
    0x201d775: call   1f2ebc0 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201d77a: lea    rdi,[rbx+0x1b0]
    0x201d781: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201d786: lea    rdi,[rbx+0x1a0]
    0x201d78d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201d792: lea    rdi,[rbx+0x190]
    0x201d799: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201d79e: lea    rdi,[rbx+0x178]
    0x201d7a5: call   1efd5f0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201d7aa: lea    rdi,[rbx+0x160]
    0x201d7b1: call   1e12030 <FAutoVariable<unsigned int, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d7b6: lea    rdi,[rbx+0x118]
    0x201d7bd: call   1eea440 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    0x201d7c2: lea    rdi,[rbx+0x100]
    0x201d7c9: call   1e25360 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d7ce: lea    rdi,[rbx+0xe8]
    0x201d7d5: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d7da: lea    rdi,[rbx+0xd0]
    0x201d7e1: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d7e6: lea    rdi,[rbx+0xb8]
    0x201d7ed: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d7f2: lea    rdi,[rbx+0xa0]
    0x201d7f9: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d7fe: mov    rdi,rbx
    0x201d801: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x201d806: mov    rdi,r14
    0x201d809: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x201d690";
}
// XP2 pending 0x201d9a0
void c6::AIControl::Initialize(GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x201d9a0: push   r15
    0x201d9a2: push   r14
    0x201d9a4: push   rbx
    0x201d9a5: sub    rsp,0xa0
    0x201d9ac: mov    r14,rsi
    0x201d9af: mov    rbx,rdi
    0x201d9b2: lea    rdi,[rbx+0x118]
    0x201d9b9: call   1f57d90 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::Clear()@plt>
    0x201d9be: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x201d9c3: mov    rdi,rax
    0x201d9c6: call   1f4b370 <GameCore::Configuration::Game::Instance::IsNetworkMultiplayer() const@plt>
    0x201d9cb: mov    BYTE PTR [rsp],al
    0x201d9ce: lea    rdi,[rbx+0xd0]
    0x201d9d5: mov    rsi,rsp
    0x201d9d8: call   1ef8910 <FAutoVariable<bool, GameCore::AI::Control::Manager>::operator=(bool&&)@plt>
    0x201d9dd: mov    QWORD PTR [rbx+0x98],r14
    0x201d9e4: mov    BYTE PTR [rsp],0x1
    0x201d9e8: lea    rdi,[rbx+0xb8]
    0x201d9ef: mov    rsi,rsp
    0x201d9f2: call   1ef8910 <FAutoVariable<bool, GameCore::AI::Control::Manager>::operator=(bool&&)@plt>
    0x201d9f7: mov    BYTE PTR [rsp],0x0
    0x201d9fb: lea    rdi,[rbx+0xa0]
    0x201da02: mov    rsi,rsp
    0x201da05: call   1ef8910 <FAutoVariable<bool, GameCore::AI::Control::Manager>::operator=(bool&&)@plt>
    0x201da0a: mov    BYTE PTR [rsp],0x0
    0x201da0e: lea    rdi,[rbx+0xe8]
    0x201da15: mov    rsi,rsp
    0x201da18: call   1ef8910 <FAutoVariable<bool, GameCore::AI::Control::Manager>::operator=(bool&&)@plt>
    0x201da1d: mov    DWORD PTR [rsp],0xffffffff
    0x201da24: lea    rdi,[rbx+0x100]
    0x201da2b: mov    rsi,rsp
    0x201da2e: call   1f09150 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>::operator=(GameCore::AI::Control::ControlPriority&&)@plt>
    0x201da33: lea    rdi,[rbx+0x160]
    0x201da3a: lea    rsi,[rip+0xde161f]        # 2dff060 <GameCore::INVALID_ID>
    0x201da41: call   1e813e0 <void CopyAssignment<unsigned int, FAutoVariable<unsigned int, GameCore::AI::Control::Manager> >(FAutoVariable<unsigned int, GameCore::AI::Control::Manager>&, unsigned int const&)@plt>
    0x201da46: mov    rdi,rbx
    0x201da49: call   1eca8a0 <GameCore::AI::Control::Manager::InitArchive()@plt>
    0x201da4e: mov    rdi,r14
    0x201da51: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x201da56: lea    r14,[rax+0x60]
    0x201da5a: mov    rdx,QWORD PTR [rip+0x1af6a9f]        # 3b14500 <GameCore::AI::Control::Manager::OnUnitCreated(GameCore::Unit::Instance*)+0x1af68a0>
    0x201da61: lea    r15,[rsp+0x70]
    0x201da66: xor    ecx,ecx
    0x201da68: mov    rdi,r15
    0x201da6b: mov    rsi,rbx
    0x201da6e: call   1fb5000 <std::__1::function<void (GameCore::Unit::Instance*)> GameCore::Message::Slot<GameCore::AI::Control::Manager, void, GameCore::Unit::Instance*>(GameCore::AI::Control::Manager*, void (GameCore::AI::Control::Manager::*)(GameCore::Unit::Instance*))@plt>
    0x201da73: mov    rdi,rsp
    0x201da76: mov    rsi,r14
    0x201da79: mov    rdx,r15
    0x201da7c: call   1ea2e20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*)>)@plt>
    0x201da81: lea    rdi,[rbx+0x190]
    0x201da88: mov    rsi,rsp
    0x201da8b: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x201da90: mov    rdi,rsp
    0x201da93: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201da98: lea    rdi,[rsp+0x70]
    0x201da9d: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x201daa2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x201daa7: mov    rdi,rax
    0x201daaa: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x201daaf: lea    r14,[rax+0x1878]
    0x201dab6: mov    rdx,QWORD PTR [rip+0x1afef23]        # 3b1c9e0 <GameCore::AI::Control::Manager::OnPlayerConnectionChange(GameCore::PlayerTypes)+0x1afec70>
    0x201dabd: lea    r15,[rsp+0x40]
    0x201dac2: xor    ecx,ecx
    0x201dac4: mov    rdi,r15
    0x201dac7: mov    rsi,rbx
    0x201daca: call   1f4cf10 <std::__1::function<void (GameCore::PlayerTypes)> GameCore::Message::Slot<GameCore::AI::Control::Manager, void, GameCore::PlayerTypes>(GameCore::AI::Control::Manager*, void (GameCore::AI::Control::Manager::*)(GameCore::PlayerTypes))@plt>
    0x201dacf: mov    rdi,rsp
    0x201dad2: mov    rsi,r14
    0x201dad5: mov    rdx,r15
    0x201dad8: call   1e6d6e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes)>)@plt>
    0x201dadd: lea    rdi,[rbx+0x1a0]
    0x201dae4: mov    rsi,rsp
    0x201dae7: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x201daec: mov    rdi,rsp
    0x201daef: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201daf4: lea    rdi,[rsp+0x40]
    0x201daf9: call   1f141e0 <std::__1::function<void (GameCore::PlayerTypes)>::~function()@plt>
    0x201dafe: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x201db03: mov    rdi,rax
    0x201db06: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x201db0b: lea    r14,[rax+0x1890]
    0x201db12: mov    rdx,QWORD PTR [rip+0x1afeec7]        # 3b1c9e0 <GameCore::AI::Control::Manager::OnPlayerConnectionChange(GameCore::PlayerTypes)+0x1afec70>
    0x201db19: lea    r15,[rsp+0x10]
    0x201db1e: xor    ecx,ecx
    0x201db20: mov    rdi,r15
    0x201db23: mov    rsi,rbx
    0x201db26: call   1f4cf10 <std::__1::function<void (GameCore::PlayerTypes)> GameCore::Message::Slot<GameCore::AI::Control::Manager, void, GameCore::PlayerTypes>(GameCore::AI::Control::Manager*, void (GameCore::AI::Control::Manager::*)(GameCore::PlayerTypes))@plt>
    0x201db2b: mov    rdi,rsp
    0x201db2e: mov    rsi,r14
    0x201db31: mov    rdx,r15
    0x201db34: call   1e6d6e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes)>)@plt>
    0x201db39: add    rbx,0x1b0
    0x201db40: mov    rsi,rsp
    0x201db43: mov    rdi,rbx
    0x201db46: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x201db4b: mov    rdi,rsp
    0x201db4e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201db53: lea    rdi,[rsp+0x10]
    0x201db58: call   1f141e0 <std::__1::function<void (GameCore::PlayerTypes)>::~function()@plt>
    0x201db5d: add    rsp,0xa0
    0x201db64: pop    rbx
    0x201db65: pop    r14
    0x201db67: pop    r15
    0x201db69: ret
    0x201db6a: mov    rbx,rax
    0x201db6d: mov    rdi,rsp
    0x201db70: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201db75: jmp    201db7a
    0x201db77: mov    rbx,rax
    0x201db7a: lea    rdi,[rsp+0x10]
    0x201db7f: jmp    201db96
    0x201db81: mov    rbx,rax
    0x201db84: mov    rdi,rsp
    0x201db87: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201db8c: jmp    201db91
    0x201db8e: mov    rbx,rax
    0x201db91: lea    rdi,[rsp+0x40]
    0x201db96: call   1f141e0 <std::__1::function<void (GameCore::PlayerTypes)>::~function()@plt>
    0x201db9b: mov    rdi,rbx
    0x201db9e: call   1f76d40 <_Unwind_Resume@plt>
    0x201dba3: mov    rbx,rax
    0x201dba6: mov    rdi,rsp
    0x201dba9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201dbae: jmp    201dbb3
    0x201dbb0: mov    rbx,rax
    0x201dbb3: lea    rdi,[rsp+0x70]
    0x201dbb8: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x201dbbd: mov    rdi,rbx
    0x201dbc0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x201d9a0";
}
// XP2 pending 0x201dde0
void c6::AIControl::InitializePostLoad() {
    /* XP2 assembly
    0x201dde0: push   r15
    0x201dde2: push   r14
    0x201dde4: push   r12
    0x201dde6: push   rbx
    0x201dde7: sub    rsp,0x38
    0x201ddeb: mov    r14,rdi
    0x201ddee: mov    rdi,QWORD PTR [r14+0x98]
    0x201ddf5: test   rdi,rdi
    0x201ddf8: je     201e397
    0x201ddfe: lea    r15,[r14+0x1c0]
    0x201de05: call   1ed8c40 <GameCore::Player::Instance::GetCityManager()@plt>
    0x201de0a: mov    rdx,QWORD PTR [rip+0x1b00497]        # 3b1e2a8 <GameCore::AI::CityManager::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1b4e8b8>
    0x201de11: mov    rbx,rsp
    0x201de14: xor    ecx,ecx
    0x201de16: mov    rdi,rbx
    0x201de19: mov    rsi,rax
    0x201de1c: call   1e35a50 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::CityManager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::CityManager&, void (GameCore::AI::CityManager::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201de21: mov    rdi,r15
    0x201de24: mov    rsi,rbx
    0x201de27: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201de2c: lea    r12,[r14+0x98]
    0x201de33: mov    rdi,rsp
    0x201de36: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201de3b: mov    rdi,QWORD PTR [r12]
    0x201de3f: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x201de44: test   al,al
    0x201de46: je     201de71
    0x201de48: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x201de4d: mov    rdx,QWORD PTR [rip+0x1af9a0c]        # 3b17860 <GameCore::Barbarian::Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x12e7ee0>
    0x201de54: mov    rbx,rsp
    0x201de57: xor    ecx,ecx
    0x201de59: mov    rdi,rbx
    0x201de5c: mov    rsi,rax
    0x201de5f: call   1e89eb0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::Barbarian::Manager, GameCore::Barbarian::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::Barbarian::Manager&, void (GameCore::Barbarian::Manager::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201de64: mov    rdi,r15
    0x201de67: mov    rsi,rbx
    0x201de6a: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201de6f: jmp    201dea5
    0x201de71: mov    rdi,QWORD PTR [r12]
    0x201de75: call   1f2c450 <GameCore::Player::Instance::IsFreeCities() const@plt>
    0x201de7a: test   al,al
    0x201de7c: je     201dead
    0x201de7e: call   1e42900 <GameCore::FreeCities::Manager::Edit()@plt>
    0x201de83: mov    rdx,QWORD PTR [rip+0x1aee6ee]        # 3b0c578 <GameCore::FreeCities::Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x11be388>
    0x201de8a: mov    rbx,rsp
    0x201de8d: xor    ecx,ecx
    0x201de8f: mov    rdi,rbx
    0x201de92: mov    rsi,rax
    0x201de95: call   1f6a810 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::FreeCities::Manager, GameCore::FreeCities::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::FreeCities::Manager&, void (GameCore::FreeCities::Manager::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201de9a: mov    rdi,r15
    0x201de9d: mov    rsi,rbx
    0x201dea0: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201dea5: mov    rdi,rsp
    0x201dea8: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201dead: mov    rdi,QWORD PTR [r12]
    0x201deb1: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x201deb6: mov    rdx,QWORD PTR [rip+0x1af7253]        # 3b15110 <GameCore::AI::BehaviorTree::Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1430310>
    0x201debd: mov    rbx,rsp
    0x201dec0: xor    ecx,ecx
    0x201dec2: mov    rdi,rbx
    0x201dec5: mov    rsi,rax
    0x201dec8: call   1f936c0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201decd: mov    rdi,r15
    0x201ded0: mov    rsi,rbx
    0x201ded3: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201ded8: mov    rdi,rsp
    0x201dedb: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201dee0: mov    rdi,QWORD PTR [r12]
    0x201dee4: call   1ec35a0 <GameCore::Player::Instance::EditUnitPlanning()@plt>
    0x201dee9: mov    rdx,QWORD PTR [rip+0x1aeedb8]        # 3b0cca8 <GameCore::AI::Planning::Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1953a28>
    0x201def0: mov    rbx,rsp
    0x201def3: xor    ecx,ecx
    0x201def5: mov    rdi,rbx
    0x201def8: mov    rsi,rax
    0x201defb: call   1e3d360 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Planning::Manager, GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Planning::Manager&, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201df00: mov    rdi,r15
    0x201df03: mov    rsi,rbx
    0x201df06: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201df0b: mov    rdi,rsp
    0x201df0e: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201df13: mov    rdi,QWORD PTR [r12]
    0x201df17: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x201df1c: mov    rdx,QWORD PTR [rip+0x1b02985]        # 3b208a8 <GameCore::AI::Diplomatic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1ac1948>
    0x201df23: mov    rbx,rsp
    0x201df26: xor    ecx,ecx
    0x201df28: mov    rdi,rbx
    0x201df2b: mov    rsi,rax
    0x201df2e: call   1ec6420 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Diplomatic, GameCore::AI::Diplomatic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Diplomatic&, void (GameCore::AI::Diplomatic::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201df33: mov    rdi,r15
    0x201df36: mov    rsi,rbx
    0x201df39: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201df3e: mov    rdi,rsp
    0x201df41: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201df46: mov    rdi,QWORD PTR [r12]
    0x201df4a: call   1e21140 <GameCore::Player::Instance::GetReligiousAI()@plt>
    0x201df4f: mov    rdx,QWORD PTR [rip+0x1af716a]        # 3b150c0 <GameCore::AI::Religious::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19a1730>
    0x201df56: mov    rbx,rsp
    0x201df59: xor    ecx,ecx
    0x201df5b: mov    rdi,rbx
    0x201df5e: mov    rsi,rax
    0x201df61: call   1ea2dc0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::Religious, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Religious&, void (GameCore::AI::Religious::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201df66: mov    rdi,r15
    0x201df69: mov    rsi,rbx
    0x201df6c: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201df71: mov    rdi,rsp
    0x201df74: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201df79: mov    rdi,QWORD PTR [r12]
    0x201df7d: call   1f84000 <GameCore::Player::Instance::EditTargets()@plt>
    0x201df82: mov    rdx,QWORD PTR [rip+0x1b00707]        # 3b1e690 <GameCore::AI::Targets::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19737e0>
    0x201df89: mov    rbx,rsp
    0x201df8c: xor    ecx,ecx
    0x201df8e: mov    rdi,rbx
    0x201df91: mov    rsi,rax
    0x201df94: call   1f74320 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Targets, GameCore::AI::Targets, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Targets&, void (GameCore::AI::Targets::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201df99: mov    rdi,r15
    0x201df9c: mov    rsi,rbx
    0x201df9f: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201dfa4: mov    rdi,rsp
    0x201dfa7: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201dfac: mov    rdi,QWORD PTR [r12]
    0x201dfb0: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x201dfb5: mov    rdx,QWORD PTR [rip+0x1af35a4]        # 3b11560 <GameCore::AI::GrandStrategic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19efdc0>
    0x201dfbc: mov    rbx,rsp
    0x201dfbf: xor    ecx,ecx
    0x201dfc1: mov    rdi,rbx
    0x201dfc4: mov    rsi,rax
    0x201dfc7: call   1ee33e0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::GrandStrategic, GameCore::AI::GrandStrategic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::GrandStrategic&, void (GameCore::AI::GrandStrategic::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201dfcc: mov    rdi,r15
    0x201dfcf: mov    rsi,rbx
    0x201dfd2: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201dfd7: mov    rdi,rsp
    0x201dfda: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201dfdf: mov    rdi,QWORD PTR [r12]
    0x201dfe3: call   1e8f930 <GameCore::AI::Governors::Edit(GameCore::Player::IInstance*)@plt>
    0x201dfe8: mov    rdx,QWORD PTR [rip+0x1af6ea9]        # 3b14e98 <GameCore::AI::Governors::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19fdd78>
    0x201dfef: mov    rbx,rsp
    0x201dff2: xor    ecx,ecx
    0x201dff4: mov    rdi,rbx
    0x201dff7: mov    rsi,rax
    0x201dffa: call   1fb0dc0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Governors, GameCore::AI::Governors, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Governors&, void (GameCore::AI::Governors::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201dfff: mov    rdi,r15
    0x201e002: mov    rsi,rbx
    0x201e005: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e00a: mov    rdi,rsp
    0x201e00d: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e012: mov    rdi,QWORD PTR [r12]
    0x201e016: call   1ed0390 <GameCore::Player::Instance::GetResearchAI()@plt>
    0x201e01b: mov    rdx,QWORD PTR [rip+0x1b015e6]        # 3b1f608 <GameCore::AI::Research::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1999b98>
    0x201e022: mov    rbx,rsp
    0x201e025: xor    ecx,ecx
    0x201e027: mov    rdi,rbx
    0x201e02a: mov    rsi,rax
    0x201e02d: call   1f20630 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::Research, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Research&, void (GameCore::AI::Research::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201e032: mov    rdi,r15
    0x201e035: mov    rsi,rbx
    0x201e038: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e03d: mov    rdi,rsp
    0x201e040: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e045: mov    rdi,QWORD PTR [r12]
    0x201e049: call   1f3b350 <GameCore::Player::Instance::GetEconomicAI()@plt>
    0x201e04e: mov    rdx,QWORD PTR [rip+0x1aefc0b]        # 3b0dc60 <GameCore::AI::Economic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1a681d0>
    0x201e055: mov    rbx,rsp
    0x201e058: xor    ecx,ecx
    0x201e05a: mov    rdi,rbx
    0x201e05d: mov    rsi,rax
    0x201e060: call   1f64960 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Economic, GameCore::AI::Economic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Economic&, void (GameCore::AI::Economic::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201e065: mov    rdi,r15
    0x201e068: mov    rsi,rbx
    0x201e06b: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e070: mov    rdi,rsp
    0x201e073: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e078: mov    rdi,QWORD PTR [r12]
    0x201e07c: call   1e48680 <GameCore::Player::Instance::GetEspionageAI()@plt>
    0x201e081: mov    rdx,QWORD PTR [rip+0x1afce88]        # 3b1af10 <GameCore::AI::Espionage::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1a68ed0>
    0x201e088: mov    rbx,rsp
    0x201e08b: xor    ecx,ecx
    0x201e08d: mov    rdi,rbx
    0x201e090: mov    rsi,rax
    0x201e093: call   1e3b4e0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Espionage, GameCore::AI::Espionage, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Espionage&, void (GameCore::AI::Espionage::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201e098: mov    rdi,r15
    0x201e09b: mov    rsi,rbx
    0x201e09e: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e0a3: mov    rdi,rsp
    0x201e0a6: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e0ab: mov    rdi,QWORD PTR [r12]
    0x201e0af: call   1e47de0 <GameCore::Player::Instance::GetHomelandAI()@plt>
    0x201e0b4: mov    rdx,QWORD PTR [rip+0x1af6f65]        # 3b15020 <GameCore::AI::Homeland::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19dfdf0>
    0x201e0bb: mov    rbx,rsp
    0x201e0be: xor    ecx,ecx
    0x201e0c0: mov    rdi,rbx
    0x201e0c3: mov    rsi,rax
    0x201e0c6: call   1f580b0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Homeland, GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Homeland&, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201e0cb: mov    rdi,r15
    0x201e0ce: mov    rsi,rbx
    0x201e0d1: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e0d6: mov    rdi,rsp
    0x201e0d9: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e0de: mov    rdi,QWORD PTR [r12]
    0x201e0e2: call   1f0a220 <GameCore::Player::Instance::GetCultureAI()@plt>
    0x201e0e7: mov    rdx,QWORD PTR [rip+0x1af4f1a]        # 3b13008 <GameCore::AI::CultureAi::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1ae4088>
    0x201e0ee: mov    rbx,rsp
    0x201e0f1: xor    ecx,ecx
    0x201e0f3: mov    rdi,rbx
    0x201e0f6: mov    rsi,rax
    0x201e0f9: call   1e3bea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::CultureAi, GameCore::AI::CultureAi, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::CultureAi&, void (GameCore::AI::CultureAi::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201e0fe: mov    rdi,r15
    0x201e101: mov    rsi,rbx
    0x201e104: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e109: mov    rdi,rsp
    0x201e10c: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e111: mov    rdi,QWORD PTR [r12]
    0x201e115: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x201e11a: mov    rdx,QWORD PTR [rip+0x1b02837]        # 3b20958 <GameCore::AI::Military::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19d6c58>
    0x201e121: mov    rbx,rsp
    0x201e124: xor    ecx,ecx
    0x201e126: mov    rdi,rbx
    0x201e129: mov    rsi,rax
    0x201e12c: call   1e9f8d0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Military, GameCore::AI::Military, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Military&, void (GameCore::AI::Military::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201e131: mov    rdi,r15
    0x201e134: mov    rsi,rbx
    0x201e137: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e13c: mov    rdi,rsp
    0x201e13f: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e144: mov    rdi,QWORD PTR [r12]
    0x201e148: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x201e14d: mov    rdx,QWORD PTR [rip+0x1afb6b4]        # 3b19808 <GameCore::AI::Tactical::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19838c8>
    0x201e154: mov    rbx,rsp
    0x201e157: xor    ecx,ecx
    0x201e159: mov    rdi,rbx
    0x201e15c: mov    rsi,rax
    0x201e15f: call   1f5f970 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Tactical, GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Tactical&, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201e164: mov    rdi,r15
    0x201e167: mov    rsi,rbx
    0x201e16a: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e16f: mov    rdi,rsp
    0x201e172: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e177: lea    r15,[r14+0x1d8]
    0x201e17e: mov    rdi,QWORD PTR [r14+0x98]
    0x201e185: call   1f84000 <GameCore::Player::Instance::EditTargets()@plt>
    0x201e18a: mov    rdx,QWORD PTR [rip+0x1af8787]        # 3b16918 <GameCore::AI::Targets::DoTurn(GameCore::AI::Control::ControlPriority)+0x196b9f8>
    0x201e191: mov    rbx,rsp
    0x201e194: xor    ecx,ecx
    0x201e196: mov    rdi,rbx
    0x201e199: mov    rsi,rax
    0x201e19c: call   1eed350 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Targets, GameCore::AI::Targets, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Targets&, bool (GameCore::AI::Targets::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e1a1: mov    rdi,r15
    0x201e1a4: mov    rsi,rbx
    0x201e1a7: call   1f46f40 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e1ac: mov    rdi,rsp
    0x201e1af: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e1b4: mov    rdi,QWORD PTR [r12]
    0x201e1b8: call   1ed8c40 <GameCore::Player::Instance::GetCityManager()@plt>
    0x201e1bd: mov    rdx,QWORD PTR [rip+0x1affaf4]        # 3b1dcb8 <GameCore::AI::CityManager::DoTurn(GameCore::AI::Control::ControlPriority)+0x1b4e228>
    0x201e1c4: mov    rbx,rsp
    0x201e1c7: xor    ecx,ecx
    0x201e1c9: mov    rdi,rbx
    0x201e1cc: mov    rsi,rax
    0x201e1cf: call   1e21c30 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::CityManager, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::CityManager&, bool (GameCore::AI::CityManager::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e1d4: mov    rdi,r15
    0x201e1d7: mov    rsi,rbx
    0x201e1da: call   1f46f40 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e1df: mov    rdi,rsp
    0x201e1e2: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e1e7: mov    rdi,QWORD PTR [r12]
    0x201e1eb: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x201e1f0: mov    rdx,QWORD PTR [rip+0x1aede41]        # 3b0c038 <GameCore::AI::BehaviorTree::Manager::DoTurn(GameCore::AI::Control::ControlPriority)+0x1427198>
    0x201e1f7: mov    rbx,rsp
    0x201e1fa: xor    ecx,ecx
    0x201e1fc: mov    rdi,rbx
    0x201e1ff: mov    rsi,rax
    0x201e202: call   1fa7260 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, bool (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e207: mov    rdi,r15
    0x201e20a: mov    rsi,rbx
    0x201e20d: call   1f46f40 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e212: mov    rdi,rsp
    0x201e215: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e21a: mov    rdi,QWORD PTR [r12]
    0x201e21e: call   1e21140 <GameCore::Player::Instance::GetReligiousAI()@plt>
    0x201e223: mov    rdx,QWORD PTR [rip+0x1aeb136]        # 3b09360 <GameCore::AI::Religious::DoTurn(GameCore::AI::Control::ControlPriority)+0x1995480>
    0x201e22a: mov    rbx,rsp
    0x201e22d: xor    ecx,ecx
    0x201e22f: mov    rdi,rbx
    0x201e232: mov    rsi,rax
    0x201e235: call   1f9ee30 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::Religious, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Religious&, bool (GameCore::AI::Religious::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e23a: mov    rdi,r15
    0x201e23d: mov    rsi,rbx
    0x201e240: call   1f46f40 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e245: mov    rdi,rsp
    0x201e248: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e24d: mov    rdi,QWORD PTR [r12]
    0x201e251: call   1e47de0 <GameCore::Player::Instance::GetHomelandAI()@plt>
    0x201e256: mov    rdx,QWORD PTR [rip+0x1af90ab]        # 3b17308 <GameCore::AI::Homeland::DoTurn(GameCore::AI::Control::ControlPriority)+0x19e1fd8>
    0x201e25d: mov    rbx,rsp
    0x201e260: xor    ecx,ecx
    0x201e262: mov    rdi,rbx
    0x201e265: mov    rsi,rax
    0x201e268: call   1e430a0 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Homeland, GameCore::AI::Homeland, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland&, bool (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e26d: mov    rdi,r15
    0x201e270: mov    rsi,rbx
    0x201e273: call   1f46f40 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e278: mov    rdi,rsp
    0x201e27b: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e280: mov    rdi,QWORD PTR [r12]
    0x201e284: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x201e289: mov    rdx,QWORD PTR [rip+0x1b019e8]        # 3b1fc78 <GameCore::AI::Tactical::DoTurn(GameCore::AI::Control::ControlPriority)+0x1989d18>
    0x201e290: mov    rbx,rsp
    0x201e293: xor    ecx,ecx
    0x201e295: mov    rdi,rbx
    0x201e298: mov    rsi,rax
    0x201e29b: call   1f340c0 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Tactical, GameCore::AI::Tactical, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical&, bool (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e2a0: mov    rdi,r15
    0x201e2a3: mov    rsi,rbx
    0x201e2a6: call   1f46f40 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e2ab: mov    rdi,rsp
    0x201e2ae: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e2b3: lea    r15,[r14+0x1f0]
    0x201e2ba: mov    rdi,QWORD PTR [r14+0x98]
    0x201e2c1: call   1e47de0 <GameCore::Player::Instance::GetHomelandAI()@plt>
    0x201e2c6: mov    rdx,QWORD PTR [rip+0x1b00f53]        # 3b1f220 <GameCore::AI::Homeland::DoTurnEnd(GameCore::AI::Control::ControlPriority)+0x19e9e90>
    0x201e2cd: mov    rbx,rsp
    0x201e2d0: xor    ecx,ecx
    0x201e2d2: mov    rdi,rbx
    0x201e2d5: mov    rsi,rax
    0x201e2d8: call   1f0fac0 <std::__1::function<void (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Homeland, GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland&, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e2dd: mov    rdi,r15
    0x201e2e0: mov    rsi,rbx
    0x201e2e3: call   1f44800 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e2e8: mov    rdi,rsp
    0x201e2eb: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e2f0: mov    rdi,QWORD PTR [r12]
    0x201e2f4: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x201e2f9: mov    rdx,QWORD PTR [rip+0x1afa308]        # 3b18608 <GameCore::AI::Tactical::DoTurnEnd(GameCore::AI::Control::ControlPriority)+0x1982678>
    0x201e300: mov    rbx,rsp
    0x201e303: xor    ecx,ecx
    0x201e305: mov    rdi,rbx
    0x201e308: mov    rsi,rax
    0x201e30b: call   1fb8180 <std::__1::function<void (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Tactical, GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical&, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e310: mov    rdi,r15
    0x201e313: mov    rsi,rbx
    0x201e316: call   1f44800 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e31b: mov    rdi,rsp
    0x201e31e: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e323: mov    rdi,QWORD PTR [r12]
    0x201e327: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x201e32c: mov    rdx,QWORD PTR [rip+0x1af52fd]        # 3b13630 <GameCore::AI::BehaviorTree::Manager::DoTurnEnd(GameCore::AI::Control::ControlPriority)+0x142e290>
    0x201e333: mov    rbx,rsp
    0x201e336: xor    ecx,ecx
    0x201e338: mov    rdi,rbx
    0x201e33b: mov    rsi,rax
    0x201e33e: call   1ece7b0 <std::__1::function<void (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e343: mov    rdi,r15
    0x201e346: mov    rsi,rbx
    0x201e349: call   1f44800 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e34e: mov    rdi,rsp
    0x201e351: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e356: add    r14,0x178
    0x201e35d: mov    rdi,r14
    0x201e360: call   1e036d0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x201e365: mov    rbx,rax
    0x201e368: mov    rdi,r14
    0x201e36b: call   1f2dc90 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x201e370: mov    r14,rax
    0x201e373: cmp    rbx,r14
    0x201e376: je     201e397
    0x201e378: nop    DWORD PTR [rax+rax*1+0x0]
    0x201e380: mov    rdi,QWORD PTR [rbx]
    0x201e383: test   rdi,rdi
    0x201e386: je     201e38e
    0x201e388: mov    rax,QWORD PTR [rdi]
    0x201e38b: call   QWORD PTR [rax+0x10]
    0x201e38e: add    rbx,0x8
    0x201e392: cmp    r14,rbx
    0x201e395: jne    201e380
    0x201e397: add    rsp,0x38
    0x201e39b: pop    rbx
    0x201e39c: pop    r12
    0x201e39e: pop    r14
    0x201e3a0: pop    r15
    0x201e3a2: ret
    0x201e3a3: jmp    201e3f7
    0x201e3a5: jmp    201e3f7
    0x201e3a7: jmp    201e3ab
    0x201e3a9: jmp    201e3ab
    0x201e3ab: mov    rbx,rax
    0x201e3ae: mov    rdi,rsp
    0x201e3b1: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e3b6: mov    rdi,rbx
    0x201e3b9: call   1f76d40 <_Unwind_Resume@plt>
    0x201e3be: jmp    201e3c8
    0x201e3c0: jmp    201e3c8
    0x201e3c2: jmp    201e3c8
    0x201e3c4: jmp    201e3c8
    0x201e3c6: jmp    201e3c8
    0x201e3c8: mov    rbx,rax
    0x201e3cb: mov    rdi,rsp
    0x201e3ce: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e3d3: mov    rdi,rbx
    0x201e3d6: call   1f76d40 <_Unwind_Resume@plt>
    0x201e3db: jmp    201e3f7
    0x201e3dd: jmp    201e3f7
    0x201e3df: jmp    201e3f7
    0x201e3e1: jmp    201e3f7
    0x201e3e3: jmp    201e3f7
    0x201e3e5: jmp    201e3f7
    0x201e3e7: jmp    201e3f7
    0x201e3e9: jmp    201e3f7
    0x201e3eb: jmp    201e3f7
    0x201e3ed: jmp    201e3f7
    0x201e3ef: jmp    201e3f7
    0x201e3f1: jmp    201e3f7
    0x201e3f3: jmp    201e3f7
    0x201e3f5: jmp    201e3f7
    0x201e3f7: mov    rbx,rax
    0x201e3fa: mov    rdi,rsp
    0x201e3fd: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e402: mov    rdi,rbx
    0x201e405: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x201dde0";
}
// XP2 pending 0x201d810
void c6::AIControl::Uninitialize() {
    /* XP2 assembly
    0x201d810: push   r15
    0x201d812: push   r14
    0x201d814: push   rbx
    0x201d815: sub    rsp,0x10
    0x201d819: mov    r14,rdi
    0x201d81c: mov    esi,0xffffffff
    0x201d821: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x201d826: lea    rbx,[r14+0x118]
    0x201d82d: mov    rdi,rbx
    0x201d830: call   1e86b40 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::Size() const@plt>
    0x201d835: test   eax,eax
    0x201d837: je     201d873
    0x201d839: lea    r15,[rsp+0x8]
    0x201d83e: xchg   ax,ax
    0x201d840: mov    rdi,rbx
    0x201d843: call   1f5f160 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::Begin()@plt>
    0x201d848: mov    QWORD PTR [rsp+0x8],rax
    0x201d84d: mov    rdi,r15
    0x201d850: call   1ee9230 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x201d855: mov    rdi,rax
    0x201d858: call   1f91f40 <GameCore::AI::Control::Instance::GetID() const@plt>
    0x201d85d: mov    rdi,rbx
    0x201d860: mov    esi,eax
    0x201d862: call   1f835b0 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::Remove(unsigned int)@plt>
    0x201d867: mov    rdi,rbx
    0x201d86a: call   1e86b40 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::Size() const@plt>
    0x201d86f: test   eax,eax
    0x201d871: jne    201d840
    0x201d873: mov    rdi,QWORD PTR [r14+0x98]
    0x201d87a: test   rdi,rdi
    0x201d87d: je     201d8d4
    0x201d87f: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x201d884: lea    rdi,[rax+0x60]
    0x201d888: lea    rsi,[r14+0x190]
    0x201d88f: call   1e459e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x201d894: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x201d899: mov    rdi,rax
    0x201d89c: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x201d8a1: lea    rdi,[rax+0x1878]
    0x201d8a8: lea    rsi,[r14+0x1a0]
    0x201d8af: call   1ee52a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x201d8b4: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x201d8b9: mov    rdi,rax
    0x201d8bc: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x201d8c1: lea    rdi,[rax+0x1890]
    0x201d8c8: lea    rsi,[r14+0x1b0]
    0x201d8cf: call   1ee52a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x201d8d4: mov    QWORD PTR [r14+0x98],0x0
    0x201d8df: mov    BYTE PTR [rsp+0x3],0x0
    0x201d8e4: lea    rdi,[r14+0xa0]
    0x201d8eb: lea    rsi,[rsp+0x3]
    0x201d8f0: call   1ef8910 <FAutoVariable<bool, GameCore::AI::Control::Manager>::operator=(bool&&)@plt>
    0x201d8f5: mov    BYTE PTR [rsp+0x2],0x0
    0x201d8fa: lea    rdi,[r14+0xb8]
    0x201d901: lea    rsi,[rsp+0x2]
    0x201d906: call   1ef8910 <FAutoVariable<bool, GameCore::AI::Control::Manager>::operator=(bool&&)@plt>
    0x201d90b: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x201d913: lea    rdi,[r14+0x100]
    0x201d91a: lea    rsi,[rsp+0x4]
    0x201d91f: call   1f09150 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>::operator=(GameCore::AI::Control::ControlPriority&&)@plt>
    0x201d924: lea    rdi,[r14+0x160]
    0x201d92b: lea    rsi,[rip+0xde172e]        # 2dff060 <GameCore::INVALID_ID>
    0x201d932: call   1e813e0 <void CopyAssignment<unsigned int, FAutoVariable<unsigned int, GameCore::AI::Control::Manager> >(FAutoVariable<unsigned int, GameCore::AI::Control::Manager>&, unsigned int const&)@plt>
    0x201d937: add    r14,0x178
    0x201d93e: jmp    201d946
    0x201d940: mov    rax,QWORD PTR [rdi]
    0x201d943: call   QWORD PTR [rax+0x8]
    0x201d946: mov    rdi,r14
    0x201d949: call   1e01000 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x201d94e: test   eax,eax
    0x201d950: je     201d989
    0x201d952: mov    rdi,r14
    0x201d955: call   1e036d0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x201d95a: mov    rbx,rax
    0x201d95d: mov    rdi,r14
    0x201d960: call   1f2dc90 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x201d965: cmp    rbx,rax
    0x201d968: je     201d981
    0x201d96a: nop    WORD PTR [rax+rax*1+0x0]
    0x201d970: mov    rdi,QWORD PTR [rbx]
    0x201d973: test   rdi,rdi
    0x201d976: jne    201d940
    0x201d978: add    rbx,0x8
    0x201d97c: cmp    rax,rbx
    0x201d97f: jne    201d970
    0x201d981: mov    rdi,r14
    0x201d984: call   1e01000 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x201d989: mov    rdi,r14
    0x201d98c: call   1f65330 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x201d991: add    rsp,0x10
    0x201d995: pop    rbx
    0x201d996: pop    r14
    0x201d998: pop    r15
    0x201d99a: ret
    */
    throw "TODO: reconstruct 0x201d810";
}
// XP2 pending 0x2018e10
bool c6::AIControl::IsInitialized() const {
    /* XP2 assembly
    0x2018e10: mov    al,BYTE PTR [rdi+0xc8]
    0x2018e16: ret
    */
    throw "TODO: reconstruct 0x2018e10";
}
// XP2 pending 0x201e410
GameCore::AI::Control::Instance * c6::AIControl::CreateController(GameCore::AI::Control::Callbacks * functionoid) {
    /* XP2 assembly
    0x201e410: push   rbp
    0x201e411: push   r14
    0x201e413: push   rbx
    0x201e414: sub    rsp,0x10
    0x201e418: mov    r14,rsi
    0x201e41b: mov    rbx,rdi
    0x201e41e: cmp    BYTE PTR [rbx+0xc8],0x0
    0x201e425: je     201e46a
    0x201e427: add    rbx,0x118
    0x201e42e: lea    rsi,[rsp+0x8]
    0x201e433: mov    rdi,rbx
    0x201e436: call   1f4c130 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::Add(GameCore::AI::Control::Instance**)@plt>
    0x201e43b: mov    ebp,eax
    0x201e43d: mov    rdi,QWORD PTR [rsp+0x8]
    0x201e442: mov    esi,ebp
    0x201e444: mov    rdx,r14
    0x201e447: call   1e8be50 <GameCore::AI::Control::Instance::Initialize(unsigned int, GameCore::AI::Control::Callbacks*)@plt>
    0x201e44c: test   al,al
    0x201e44e: jne    201e463
    0x201e450: mov    rdi,rbx
    0x201e453: mov    esi,ebp
    0x201e455: call   1f835b0 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::Remove(unsigned int)@plt>
    0x201e45a: mov    QWORD PTR [rsp+0x8],0x0
    0x201e463: mov    rax,QWORD PTR [rsp+0x8]
    0x201e468: jmp    201e46c
    0x201e46a: xor    eax,eax
    0x201e46c: add    rsp,0x10
    0x201e470: pop    rbx
    0x201e471: pop    r14
    0x201e473: pop    rbp
    0x201e474: ret
    */
    throw "TODO: reconstruct 0x201e410";
}
// XP2 pending 0x201f040
void c6::AIControl::SubmitContract(GameCore::AI::Control::Handle & contract) {
    /* XP2 assembly
    0x201f040: push   r15
    0x201f042: push   r14
    0x201f044: push   rbx
    0x201f045: sub    rsp,0x10
    0x201f049: mov    rbx,rsi
    0x201f04c: mov    r14,rdi
    0x201f04f: xor    esi,esi
    0x201f051: mov    rdi,rbx
    0x201f054: call   1e859f0 <GameCore::AI::Control::Handle::operator!=(GameCore::AI::Control::Contract const*) const@plt>
    0x201f059: test   al,al
    0x201f05b: je     201f0d2
    0x201f05d: mov    rdi,rbx
    0x201f060: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x201f065: mov    rdi,rax
    0x201f068: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x201f06d: cmp    eax,0x1
    0x201f070: jg     201f0d2
    0x201f072: mov    rdi,rbx
    0x201f075: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x201f07a: mov    rdi,rax
    0x201f07d: call   1e1ec60 <GameCore::AI::Control::Contract::SubmitContract()@plt>
    0x201f082: lea    r15,[r14+0x178]
    0x201f089: mov    rdi,rbx
    0x201f08c: call   1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    0x201f091: mov    QWORD PTR [rsp+0x8],rax
    0x201f096: lea    rsi,[rsp+0x8]
    0x201f09b: mov    rdi,r15
    0x201f09e: call   1ead760 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Control::Contract*&&)@plt>
    0x201f0a3: mov    rdi,QWORD PTR [r14+0x98]
    0x201f0aa: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x201f0af: lea    rdi,[rax+0x270]
    0x201f0b6: mov    rsi,rbx
    0x201f0b9: call   1f1bcf0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle&), GameCore::Message::CollectorOr<bool> >::Dispatch(GameCore::AI::Control::Handle&)@plt>
    0x201f0be: test   al,al
    0x201f0c0: je     201f0d2
    0x201f0c2: mov    rdi,rbx
    0x201f0c5: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x201f0ca: mov    rdi,rax
    0x201f0cd: call   1ebd900 <GameCore::AI::Control::Contract::MarkContractAccepted()@plt>
    0x201f0d2: add    rsp,0x10
    0x201f0d6: pop    rbx
    0x201f0d7: pop    r14
    0x201f0d9: pop    r15
    0x201f0db: ret
    */
    throw "TODO: reconstruct 0x201f040";
}
// XP2 pending 0x201f0e0
void c6::AIControl::DirectlyAddContract(GameCore::AI::Control::Contract * contract) {
    /* XP2 assembly
    0x201f0e0: push   rax
    0x201f0e1: mov    QWORD PTR [rsp],rsi
    0x201f0e5: test   rsi,rsi
    0x201f0e8: je     201f0f9
    0x201f0ea: add    rdi,0x178
    0x201f0f1: mov    rsi,rsp
    0x201f0f4: call   1f717a0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Control::Contract* const&)@plt>
    0x201f0f9: pop    rax
    0x201f0fa: ret
    */
    throw "TODO: reconstruct 0x201f0e0";
}
// XP2 pending 0x201f100
void c6::AIControl::RemoveContract(GameCore::IDType id) {
    /* XP2 assembly
    0x201f100: push   rbp
    0x201f101: push   r14
    0x201f103: push   rbx
    0x201f104: mov    r14d,esi
    0x201f107: mov    rbx,rdi
    0x201f10a: add    rbx,0x178
    0x201f111: mov    rdi,rbx
    0x201f114: call   1e036d0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x201f119: mov    rbp,rax
    0x201f11c: mov    rdi,rbx
    0x201f11f: call   1f2dc90 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x201f124: mov    rdi,rbp
    0x201f127: mov    rsi,rax
    0x201f12a: mov    edx,r14d
    0x201f12d: call   201f150 <GameCore::AI::Control::Contract** std::__1::remove_if<GameCore::AI::Control::Contract**, GameCore::AI::Control::Manager::RemoveContract(unsigned int)::$_2>(GameCore::AI::Control::Contract**, GameCore::AI::Control::Contract**, GameCore::AI::Control::Manager::RemoveContract(unsigned int)::$_2)>
    0x201f132: mov    rdi,rbx
    0x201f135: mov    rsi,rax
    0x201f138: pop    rbx
    0x201f139: pop    r14
    0x201f13b: pop    rbp
    0x201f13c: jmp    1f2edc0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::Control::Contract**)@plt>
    */
    throw "TODO: reconstruct 0x201f100";
}
// XP2 pending 0x201f1e0
GameCore::AI::Control::Contract * c6::AIControl::FindContract(GameCore::IDType id) {
    /* XP2 assembly
    0x201f1e0: push   rbp
    0x201f1e1: push   r15
    0x201f1e3: push   r14
    0x201f1e5: push   rbx
    0x201f1e6: push   rax
    0x201f1e7: mov    r15d,esi
    0x201f1ea: mov    rbp,rdi
    0x201f1ed: add    rbp,0x178
    0x201f1f4: mov    rdi,rbp
    0x201f1f7: call   1e036d0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x201f1fc: mov    rbx,rax
    0x201f1ff: mov    rdi,rbp
    0x201f202: call   1f2dc90 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x201f207: mov    rbp,rax
    0x201f20a: xor    r14d,r14d
    0x201f20d: cmp    rbx,rbp
    0x201f210: je     201f240
    0x201f212: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x201f220: mov    rdi,QWORD PTR [rbx]
    0x201f223: test   rdi,rdi
    0x201f226: je     201f232
    0x201f228: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x201f22d: cmp    eax,r15d
    0x201f230: je     201f23d
    0x201f232: add    rbx,0x8
    0x201f236: cmp    rbp,rbx
    0x201f239: jne    201f220
    0x201f23b: jmp    201f240
    0x201f23d: mov    r14,QWORD PTR [rbx]
    0x201f240: mov    rax,r14
    0x201f243: add    rsp,0x8
    0x201f247: pop    rbx
    0x201f248: pop    r14
    0x201f24a: pop    r15
    0x201f24c: pop    rbp
    0x201f24d: ret
    */
    throw "TODO: reconstruct 0x201f1e0";
}
// XP2 pending 0x201f250
bool c6::AIControl::CheckContract(GameCore::IDType id) const {
    /* XP2 assembly
    0x201f250: push   rbp
    0x201f251: push   r14
    0x201f253: push   rbx
    0x201f254: mov    r14d,esi
    0x201f257: mov    rbp,rdi
    0x201f25a: add    rbp,0x178
    0x201f261: mov    rdi,rbp
    0x201f264: call   1ec62b0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x201f269: mov    rbx,rax
    0x201f26c: mov    rdi,rbp
    0x201f26f: call   1e07950 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x201f274: mov    rbp,rax
    0x201f277: cmp    rbx,rbp
    0x201f27a: je     201f29b
    0x201f27c: nop    DWORD PTR [rax+0x0]
    0x201f280: mov    rdi,QWORD PTR [rbx]
    0x201f283: test   rdi,rdi
    0x201f286: je     201f292
    0x201f288: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x201f28d: cmp    eax,r14d
    0x201f290: je     201f29f
    0x201f292: add    rbx,0x8
    0x201f296: cmp    rbp,rbx
    0x201f299: jne    201f280
    0x201f29b: xor    eax,eax
    0x201f29d: jmp    201f2a1
    0x201f29f: mov    al,0x1
    0x201f2a1: pop    rbx
    0x201f2a2: pop    r14
    0x201f2a4: pop    rbp
    0x201f2a5: ret
    */
    throw "TODO: reconstruct 0x201f250";
}
// XP2 pending 0x201dc60
void c6::AIControl::OnUnitCreated(GameCore::Unit::Instance * unit) {
    /* XP2 assembly
    0x201dc60: push   r15
    0x201dc62: push   r14
    0x201dc64: push   r13
    0x201dc66: push   r12
    0x201dc68: push   rbx
    0x201dc69: sub    rsp,0x10
    0x201dc6d: mov    r14,rsi
    0x201dc70: mov    r15,rdi
    0x201dc73: mov    rdi,QWORD PTR [r15+0x98]
    0x201dc7a: call   1e317a0 <GameCore::Player::Instance::IsTurnActive() const@plt>
    0x201dc7f: test   al,al
    0x201dc81: je     201dd5e
    0x201dc87: mov    rdi,QWORD PTR [r15+0x98]
    0x201dc8e: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x201dc93: test   al,al
    0x201dc95: jne    201dd5e
    0x201dc9b: lea    r12,[r15+0x118]
    0x201dca2: mov    rdi,r12
    0x201dca5: call   1f5f160 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::Begin()@plt>
    0x201dcaa: mov    QWORD PTR [rsp],rax
    0x201dcae: mov    rdi,r12
    0x201dcb1: call   1eaf420 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::End()@plt>
    0x201dcb6: mov    QWORD PTR [rsp+0x8],rax
    0x201dcbb: mov    rdi,rsp
    0x201dcbe: lea    rsi,[rsp+0x8]
    0x201dcc3: call   1edd7b0 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::iterator const&)@plt>
    0x201dcc8: test   al,al
    0x201dcca: je     201dd2f
    0x201dccc: mov    rbx,rsp
    0x201dccf: lea    r13,[rsp+0x8]
    0x201dcd4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x201dce0: mov    rdi,rbx
    0x201dce3: call   1ee9230 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x201dce8: mov    rdi,rax
    0x201dceb: call   1f9d070 <GameCore::AI::Control::Instance::GetRecruitPriority() const@plt>
    0x201dcf0: test   eax,eax
    0x201dcf2: je     201dd1a
    0x201dcf4: mov    rdi,rbx
    0x201dcf7: call   1e0f580 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x201dcfc: mov    rdi,r12
    0x201dcff: call   1eaf420 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::End()@plt>
    0x201dd04: mov    QWORD PTR [rsp+0x8],rax
    0x201dd09: mov    rdi,rbx
    0x201dd0c: mov    rsi,r13
    0x201dd0f: call   1edd7b0 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::iterator const&)@plt>
    0x201dd14: test   al,al
    0x201dd16: jne    201dce0
    0x201dd18: jmp    201dd2f
    0x201dd1a: mov    esi,0x1
    0x201dd1f: mov    rdi,r14
    0x201dd22: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x201dd27: mov    rdi,r14
    0x201dd2a: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x201dd2f: add    r15,0x100
    0x201dd36: mov    DWORD PTR [rsp],0xffffffff
    0x201dd3d: mov    rsi,rsp
    0x201dd40: mov    rdi,r15
    0x201dd43: call   1e9cc70 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>::operator==(GameCore::AI::Control::ControlPriority const&) const@plt>
    0x201dd48: test   al,al
    0x201dd4a: je     201dd5e
    0x201dd4c: mov    DWORD PTR [rsp],0x0
    0x201dd53: mov    rsi,rsp
    0x201dd56: mov    rdi,r15
    0x201dd59: call   1f09150 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>::operator=(GameCore::AI::Control::ControlPriority&&)@plt>
    0x201dd5e: add    rsp,0x10
    0x201dd62: pop    rbx
    0x201dd63: pop    r12
    0x201dd65: pop    r13
    0x201dd67: pop    r14
    0x201dd69: pop    r15
    0x201dd6b: ret
    */
    throw "TODO: reconstruct 0x201dc60";
}
// XP2 pending 0x201dd70
void c6::AIControl::OnPlayerConnectionChange(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x201dd70: push   r14
    0x201dd72: push   rbx
    0x201dd73: push   rax
    0x201dd74: mov    ebx,esi
    0x201dd76: mov    r14,rdi
    0x201dd79: mov    rdi,QWORD PTR [r14+0x98]
    0x201dd80: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x201dd85: cmp    eax,ebx
    0x201dd87: jne    201ddd1
    0x201dd89: mov    rdi,QWORD PTR [r14+0x98]
    0x201dd90: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x201dd95: test   al,al
    0x201dd97: je     201ddd1
    0x201dd99: add    r14,0x178
    0x201dda0: mov    rdi,r14
    0x201dda3: call   1e036d0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x201dda8: mov    rbx,rax
    0x201ddab: mov    rdi,r14
    0x201ddae: call   1f2dc90 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x201ddb3: mov    r14,rax
    0x201ddb6: cmp    rbx,r14
    0x201ddb9: je     201ddd1
    0x201ddbb: nop    DWORD PTR [rax+rax*1+0x0]
    0x201ddc0: mov    rdi,QWORD PTR [rbx]
    0x201ddc3: call   1e3f170 <GameCore::AI::Control::Contract::CancelContract()@plt>
    0x201ddc8: add    rbx,0x8
    0x201ddcc: cmp    r14,rbx
    0x201ddcf: jne    201ddc0
    0x201ddd1: add    rsp,0x8
    0x201ddd5: pop    rbx
    0x201ddd6: pop    r14
    0x201ddd8: ret
    */
    throw "TODO: reconstruct 0x201dd70";
}
// XP2 pending 0x201f3a0
void c6::AIControl::GetMyCities(GameCore::IDType id, GameCore::IdList & cityList) const {
    /* XP2 assembly
    0x201f3a0: push   rbp
    0x201f3a1: push   r15
    0x201f3a3: push   r14
    0x201f3a5: push   r12
    0x201f3a7: push   rbx
    0x201f3a8: sub    rsp,0x10
    0x201f3ac: mov    r14,rdx
    0x201f3af: mov    r15d,esi
    0x201f3b2: mov    rbx,rdi
    0x201f3b5: mov    rdi,r14
    0x201f3b8: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x201f3bd: mov    rdi,QWORD PTR [rbx+0x98]
    0x201f3c4: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x201f3c9: mov    rbx,rax
    0x201f3cc: mov    rdi,rbx
    0x201f3cf: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x201f3d4: mov    QWORD PTR [rsp+0x8],rax
    0x201f3d9: mov    rdi,rbx
    0x201f3dc: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x201f3e1: mov    QWORD PTR [rsp],rax
    0x201f3e5: lea    rdi,[rsp+0x8]
    0x201f3ea: mov    rsi,rsp
    0x201f3ed: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x201f3f2: test   al,al
    0x201f3f4: je     201f456
    0x201f3f6: lea    rbp,[rsp+0x8]
    0x201f3fb: mov    r12,rsp
    0x201f3fe: xchg   ax,ax
    0x201f400: mov    rdi,rbp
    0x201f403: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x201f408: mov    rdi,rax
    0x201f40b: call   1ef4380 <GameCore::City::Instance::GetAiController() const@plt>
    0x201f410: cmp    eax,r15d
    0x201f413: jne    201f433
    0x201f415: mov    rdi,rbp
    0x201f418: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x201f41d: mov    rdi,rax
    0x201f420: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x201f425: mov    DWORD PTR [rsp],eax
    0x201f428: mov    rdi,r14
    0x201f42b: mov    rsi,r12
    0x201f42e: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x201f433: mov    rdi,rbp
    0x201f436: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x201f43b: mov    rdi,rbx
    0x201f43e: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x201f443: mov    QWORD PTR [rsp],rax
    0x201f447: mov    rdi,rbp
    0x201f44a: mov    rsi,r12
    0x201f44d: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x201f452: test   al,al
    0x201f454: jne    201f400
    0x201f456: add    rsp,0x10
    0x201f45a: pop    rbx
    0x201f45b: pop    r12
    0x201f45d: pop    r14
    0x201f45f: pop    r15
    0x201f461: pop    rbp
    0x201f462: ret
    */
    throw "TODO: reconstruct 0x201f3a0";
}
// XP2 pending 0x201f470
void c6::AIControl::RecruitUnits(GameCore::AI::Control::ControlPriority priority, GameCore::IDType id, GameCore::AI::Control::UnitEvaluator * evaluator, int value, bool overrideLocks) const {
    /* XP2 assembly
    0x201f470: push   rbp
    0x201f471: push   r15
    0x201f473: push   r14
    0x201f475: push   r13
    0x201f477: push   r12
    0x201f479: push   rbx
    0x201f47a: sub    rsp,0x98
    0x201f481: mov    r12,rcx
    0x201f484: mov    r13d,edx
    0x201f487: mov    rbx,rdi
    0x201f48a: test   r12,r12
    0x201f48d: je     201f8ba
    0x201f493: mov    DWORD PTR [rsp+0xc],r9d
    0x201f498: mov    DWORD PTR [rsp+0x10],esi
    0x201f49c: mov    DWORD PTR [rsp+0x14],r8d
    0x201f4a1: lea    rdi,[rsp+0x30]
    0x201f4a6: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x201f4ab: mov    QWORD PTR [rsp+0x48],rbx
    0x201f4b0: mov    rdi,QWORD PTR [rbx+0x98]
    0x201f4b7: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x201f4bc: mov    r14,rax
    0x201f4bf: mov    rdi,r14
    0x201f4c2: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x201f4c7: mov    QWORD PTR [rsp+0x68],rax
    0x201f4cc: lea    rbp,[rsp+0x68]
    0x201f4d1: lea    rbx,[rsp+0x18]
    0x201f4d6: lea    r15,[rsp+0x30]
    0x201f4db: jmp    201f4e8
    0x201f4dd: nop    DWORD PTR [rax]
    0x201f4e0: mov    rdi,rbp
    0x201f4e3: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x201f4e8: mov    rdi,r14
    0x201f4eb: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x201f4f0: mov    QWORD PTR [rsp+0x18],rax
    0x201f4f5: mov    rdi,rbp
    0x201f4f8: mov    rsi,rbx
    0x201f4fb: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x201f500: test   al,al
    0x201f502: je     201f55b
    0x201f504: mov    rdi,rbp
    0x201f507: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x201f50c: mov    rdi,rax
    0x201f50f: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x201f514: cmp    eax,0xffffffff
    0x201f517: jne    201f4e0
    0x201f519: mov    rdi,rbp
    0x201f51c: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x201f521: mov    rdi,rax
    0x201f524: call   1e07700 <GameCore::Unit::IInstance::HasProcessedTurn() const@plt>
    0x201f529: test   al,al
    0x201f52b: jne    201f4e0
    0x201f52d: mov    rdi,rbp
    0x201f530: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x201f535: mov    rdi,rax
    0x201f538: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x201f53d: test   al,al
    0x201f53f: jne    201f4e0
    0x201f541: mov    rdi,rbp
    0x201f544: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x201f549: mov    QWORD PTR [rsp+0x18],rax
    0x201f54e: mov    rdi,r15
    0x201f551: mov    rsi,rbx
    0x201f554: call   1f56bb0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance*&&)@plt>
    0x201f559: jmp    201f4e0
    0x201f55b: lea    rdi,[rsp+0x68]
    0x201f560: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x201f565: lea    rdi,[rsp+0x68]
    0x201f56a: call   1ebccf0 <GameCore::Unit::Commands::ExitFormation::MakeRequests(GameCore::Unit::Commands::Request*)@plt>
    0x201f56f: mov    rax,QWORD PTR [r12]
    0x201f573: lea    rsi,[rsp+0x30]
    0x201f578: mov    rdi,r12
    0x201f57b: call   QWORD PTR [rax]
    0x201f57d: mov    QWORD PTR [rsp+0x90],r12
    0x201f585: test   al,al
    0x201f587: je     201f6b0
    0x201f58d: lea    rbx,[rsp+0x30]
    0x201f592: mov    rdi,rbx
    0x201f595: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x201f59a: mov    r15,rax
    0x201f59d: mov    rdi,rbx
    0x201f5a0: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x201f5a5: mov    QWORD PTR [rsp+0x88],rax
    0x201f5ad: cmp    r15,rax
    0x201f5b0: je     201f6b0
    0x201f5b6: mov    DWORD PTR [rsp+0x8],r13d
    0x201f5bb: mov    r12,QWORD PTR [r15]
    0x201f5be: mov    rdi,r12
    0x201f5c1: mov    esi,r13d
    0x201f5c4: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x201f5c9: mov    rdi,r12
    0x201f5cc: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x201f5d1: mov    rdi,rax
    0x201f5d4: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x201f5d9: cmp    eax,0x2
    0x201f5dc: jb     201f699
    0x201f5e2: mov    rdi,r12
    0x201f5e5: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x201f5ea: mov    rdi,rax
    0x201f5ed: call   1f1a390 <GameCore::Formation::Instance::GetUnits() const@plt>
    0x201f5f2: mov    rbx,rax
    0x201f5f5: mov    rdi,rbx
    0x201f5f8: call   1fb20f0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::begin() const@plt>
    0x201f5fd: mov    r13,rax
    0x201f600: mov    rdi,rbx
    0x201f603: call   1e4bad0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::end() const@plt>
    0x201f608: mov    rbp,rax
    0x201f60b: cmp    r13,rbp
    0x201f60e: je     201f699
    0x201f614: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x201f620: mov    ebx,DWORD PTR [r13+0x0]
    0x201f624: mov    rdi,r12
    0x201f627: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x201f62c: cmp    ebx,eax
    0x201f62e: je     201f690
    0x201f630: mov    rdi,r14
    0x201f633: mov    esi,ebx
    0x201f635: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x201f63a: test   rax,rax
    0x201f63d: je     201f690
    0x201f63f: mov    rdi,rax
    0x201f642: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x201f647: cmp    eax,0xffffffff
    0x201f64a: je     201f690
    0x201f64c: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x201f651: mov    rbx,QWORD PTR [rax]
    0x201f654: xor    ecx,ecx
    0x201f656: xor    r8d,r8d
    0x201f659: mov    rdi,rax
    0x201f65c: mov    rsi,r12
    0x201f65f: lea    rdx,[rsp+0x68]
    0x201f664: call   QWORD PTR [rbx+0x50]
    0x201f667: test   al,al
    0x201f669: je     201f690
    0x201f66b: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x201f670: mov    rcx,QWORD PTR [rax]
    0x201f673: mov    rdi,rax
    0x201f676: mov    rsi,r12
    0x201f679: lea    rdx,[rsp+0x68]
    0x201f67e: call   QWORD PTR [rcx+0x60]
    0x201f681: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x201f690: add    r13,0x4
    0x201f694: cmp    rbp,r13
    0x201f697: jne    201f620
    0x201f699: add    r15,0x8
    0x201f69d: cmp    r15,QWORD PTR [rsp+0x88]
    0x201f6a5: mov    r13d,DWORD PTR [rsp+0x8]
    0x201f6aa: jne    201f5bb
    0x201f6b0: mov    r12,QWORD PTR [rsp+0x90]
    0x201f6b8: mov    rax,QWORD PTR [r12]
    0x201f6bc: mov    rdi,r12
    0x201f6bf: call   QWORD PTR [rax+0x8]
    0x201f6c2: test   al,al
    0x201f6c4: jne    201f8a6
    0x201f6ca: lea    rdi,[rsp+0x18]
    0x201f6cf: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x201f6d4: lea    rdi,[rsp+0x18]
    0x201f6d9: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x201f6de: lea    rdi,[rsp+0x30]
    0x201f6e3: call   1ed3450 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x201f6e8: mov    rax,QWORD PTR [rsp+0x48]
    0x201f6ed: mov    rdi,QWORD PTR [rax+0x98]
    0x201f6f4: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x201f6f9: lea    rsi,[rax+0x1c8]
    0x201f700: movzx  r8d,BYTE PTR [rsp+0xc]
    0x201f706: lea    rdi,[rsp+0x50]
    0x201f70b: mov    edx,DWORD PTR [rsp+0x10]
    0x201f70f: mov    ecx,DWORD PTR [rsp+0x14]
    0x201f713: mov    r9d,r13d
    0x201f716: call   1f7e3d0 <GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > > >::Dispatch(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)@plt>
    0x201f71b: lea    rdi,[rsp+0x18]
    0x201f720: lea    rsi,[rsp+0x50]
    0x201f725: call   1e97d60 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x201f72a: lea    rdi,[rsp+0x50]
    0x201f72f: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201f734: lea    rbx,[rsp+0x18]
    0x201f739: mov    rdi,rbx
    0x201f73c: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x201f741: mov    rbp,rax
    0x201f744: mov    rdi,rbx
    0x201f747: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x201f74c: mov    rdi,rbp
    0x201f74f: mov    rsi,rax
    0x201f752: call   1ed6f90 <void ASL::StdLib::Sort::sort<unsigned int*>(unsigned int*, unsigned int*)@plt>
    0x201f757: lea    rbp,[rsp+0x18]
    0x201f75c: mov    rdi,rbp
    0x201f75f: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x201f764: mov    rbx,rax
    0x201f767: mov    rdi,rbp
    0x201f76a: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x201f76f: cmp    rbx,rax
    0x201f772: je     201f7f1
    0x201f774: lea    rbp,[rsp+0x18]
    0x201f779: lea    r14,[rsp+0x30]
    0x201f77e: lea    r15,[rsp+0x50]
    0x201f783: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x201f790: mov    rax,QWORD PTR [rsp+0x48]
    0x201f795: mov    rdi,QWORD PTR [rax+0x98]
    0x201f79c: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x201f7a1: mov    esi,DWORD PTR [rbx]
    0x201f7a3: mov    rdi,rax
    0x201f7a6: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x201f7ab: mov    QWORD PTR [rsp+0x50],rax
    0x201f7b0: test   rax,rax
    0x201f7b3: je     201f7e0
    0x201f7b5: mov    rdi,rax
    0x201f7b8: call   1e07700 <GameCore::Unit::IInstance::HasProcessedTurn() const@plt>
    0x201f7bd: test   al,al
    0x201f7bf: jne    201f7e0
    0x201f7c1: mov    rdi,QWORD PTR [rsp+0x50]
    0x201f7c6: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x201f7cb: test   al,al
    0x201f7cd: jne    201f7e0
    0x201f7cf: mov    rdi,r14
    0x201f7d2: mov    rsi,r15
    0x201f7d5: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x201f7da: nop    WORD PTR [rax+rax*1+0x0]
    0x201f7e0: add    rbx,0x4
    0x201f7e4: mov    rdi,rbp
    0x201f7e7: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x201f7ec: cmp    rbx,rax
    0x201f7ef: jne    201f790
    0x201f7f1: lea    rdi,[rsp+0x30]
    0x201f7f6: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x201f7fb: test   eax,eax
    0x201f7fd: je     201f89c
    0x201f803: mov    rax,QWORD PTR [r12]
    0x201f807: lea    rsi,[rsp+0x30]
    0x201f80c: mov    rdi,r12
    0x201f80f: call   QWORD PTR [rax]
    0x201f811: test   al,al
    0x201f813: je     201f89c
    0x201f819: lea    rbp,[rsp+0x30]
    0x201f81e: mov    rdi,rbp
    0x201f821: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x201f826: mov    rbx,rax
    0x201f829: mov    rdi,rbp
    0x201f82c: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x201f831: mov    r15,rax
    0x201f834: cmp    rbx,r15
    0x201f837: je     201f89c
    0x201f839: lea    r14,[rsp+0x68]
    0x201f83e: mov    rbp,QWORD PTR [rbx]
    0x201f841: mov    rdi,rbp
    0x201f844: mov    esi,r13d
    0x201f847: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x201f84c: mov    rdi,rbp
    0x201f84f: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x201f854: mov    rdi,rax
    0x201f857: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x201f85c: cmp    eax,0x2
    0x201f85f: jb     201f893
    0x201f861: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x201f866: mov    r9,QWORD PTR [rax]
    0x201f869: xor    ecx,ecx
    0x201f86b: xor    r8d,r8d
    0x201f86e: mov    rdi,rax
    0x201f871: mov    rsi,rbp
    0x201f874: mov    rdx,r14
    0x201f877: call   QWORD PTR [r9+0x50]
    0x201f87b: test   al,al
    0x201f87d: je     201f893
    0x201f87f: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x201f884: mov    rcx,QWORD PTR [rax]
    0x201f887: mov    rdi,rax
    0x201f88a: mov    rsi,rbp
    0x201f88d: mov    rdx,r14
    0x201f890: call   QWORD PTR [rcx+0x60]
    0x201f893: add    rbx,0x8
    0x201f897: cmp    r15,rbx
    0x201f89a: jne    201f83e
    0x201f89c: lea    rdi,[rsp+0x18]
    0x201f8a1: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201f8a6: lea    rdi,[rsp+0x68]
    0x201f8ab: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x201f8b0: lea    rdi,[rsp+0x30]
    0x201f8b5: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201f8ba: add    rsp,0x98
    0x201f8c1: pop    rbx
    0x201f8c2: pop    r12
    0x201f8c4: pop    r13
    0x201f8c6: pop    r14
    0x201f8c8: pop    r15
    0x201f8ca: pop    rbp
    0x201f8cb: ret
    0x201f8cc: mov    rbx,rax
    0x201f8cf: lea    rdi,[rsp+0x50]
    0x201f8d4: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201f8d9: jmp    201f903
    0x201f8db: jmp    201f900
    0x201f8dd: mov    rbx,rax
    0x201f8e0: jmp    201f90d
    0x201f8e2: jmp    201f900
    0x201f8e4: jmp    201f91b
    0x201f8e6: mov    rbx,rax
    0x201f8e9: jmp    201f90d
    0x201f8eb: jmp    201f91b
    0x201f8ed: jmp    201f900
    0x201f8ef: mov    rbx,rax
    0x201f8f2: jmp    201f90d
    0x201f8f4: jmp    201f91b
    0x201f8f6: mov    rbx,rax
    0x201f8f9: jmp    201f90d
    0x201f8fb: mov    rbx,rax
    0x201f8fe: jmp    201f90d
    0x201f900: mov    rbx,rax
    0x201f903: lea    rdi,[rsp+0x18]
    0x201f908: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201f90d: lea    rdi,[rsp+0x68]
    0x201f912: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x201f917: jmp    201f91e
    0x201f919: jmp    201f91b
    0x201f91b: mov    rbx,rax
    0x201f91e: lea    rdi,[rsp+0x30]
    0x201f923: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201f928: mov    rdi,rbx
    0x201f92b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x201f470";
}
// XP2 pending 0x201f930
void c6::AIControl::AssignCity(GameCore::IDType cityId, GameCore::IDType controlId) const {
    /* XP2 assembly
    0x201f930: push   rbp
    0x201f931: push   r14
    0x201f933: push   rbx
    0x201f934: sub    rsp,0x10
    0x201f938: mov    r14d,edx
    0x201f93b: mov    ebp,esi
    0x201f93d: mov    rdi,QWORD PTR [rdi+0x98]
    0x201f944: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x201f949: lea    rbx,[rsp+0x8]
    0x201f94e: mov    ecx,0x2
    0x201f953: mov    rdi,rbx
    0x201f956: mov    esi,eax
    0x201f958: mov    edx,ebp
    0x201f95a: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x201f95f: mov    rdi,rbx
    0x201f962: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x201f967: test   rax,rax
    0x201f96a: je     201f977
    0x201f96c: mov    rdi,rax
    0x201f96f: mov    esi,r14d
    0x201f972: call   1f67800 <GameCore::City::Instance::SetAiController(unsigned int)@plt>
    0x201f977: add    rsp,0x10
    0x201f97b: pop    rbx
    0x201f97c: pop    r14
    0x201f97e: pop    rbp
    0x201f97f: ret
    */
    throw "TODO: reconstruct 0x201f930";
}
// XP2 pending 0x201dbd0
void c6::AIControl::InitArchive() {
    /* XP2 assembly
    0x201dbd0: push   r14
    0x201dbd2: push   rbx
    0x201dbd3: push   rax
    0x201dbd4: mov    rbx,rdi
    0x201dbd7: mov    rdi,QWORD PTR [rbx+0x98]
    0x201dbde: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x201dbe3: test   al,al
    0x201dbe5: je     201dc17
    0x201dbe7: mov    rdi,QWORD PTR [rbx+0x98]
    0x201dbee: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x201dbf3: mov    r14,rsp
    0x201dbf6: xor    edx,edx
    0x201dbf8: mov    ecx,0x40
    0x201dbfd: mov    rdi,r14
    0x201dc00: mov    esi,eax
    0x201dc02: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x201dc07: mov    rdi,r14
    0x201dc0a: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x201dc0f: mov    rdi,rbx
    0x201dc12: mov    rsi,rax
    0x201dc15: jmp    201dc1f
    0x201dc17: mov    esi,0xffffffff
    0x201dc1c: mov    rdi,rbx
    0x201dc1f: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x201dc24: lea    rdi,[rbx+0x1c0]
    0x201dc2b: call   1f78320 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x201dc30: lea    rdi,[rbx+0x1d8]
    0x201dc37: call   1eb0f00 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x201dc3c: add    rbx,0x1f0
    0x201dc43: mov    rdi,rbx
    0x201dc46: call   1ed0d00 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x201dc4b: add    rsp,0x8
    0x201dc4f: pop    rbx
    0x201dc50: pop    r14
    0x201dc52: ret
    */
    throw "TODO: reconstruct 0x201dbd0";
}
// XP2 pending 0x201d0c0
void c6::AIControl::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x201d0c0: push   rbp
    0x201d0c1: push   r15
    0x201d0c3: push   r14
    0x201d0c5: push   r13
    0x201d0c7: push   r12
    0x201d0c9: push   rbx
    0x201d0ca: sub    rsp,0x28
    0x201d0ce: mov    rbx,rsi
    0x201d0d1: mov    r14,rdi
    0x201d0d4: lea    rsi,[rsp+0x24]
    0x201d0d9: mov    rdi,rbx
    0x201d0dc: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x201d0e1: lea    rsi,[rsp+0x20]
    0x201d0e6: mov    rdi,rbx
    0x201d0e9: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x201d0ee: mov    edi,DWORD PTR [rsp+0x20]
    0x201d0f2: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x201d0f7: mov    QWORD PTR [r14+0x98],rax
    0x201d0fe: mov    rdi,r14
    0x201d101: mov    rsi,rax
    0x201d104: call   1ef3fe0 <GameCore::AI::Control::Manager::Initialize(GameCore::Player::Instance*)@plt>
    0x201d109: mov    rdi,r14
    0x201d10c: call   1eca8a0 <GameCore::AI::Control::Manager::InitArchive()@plt>
    0x201d111: lea    rsi,[r14+0x100]
    0x201d118: mov    rdi,rbx
    0x201d11b: call   1eb8550 <Serialization::IStream& operator>><GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>(Serialization::IStream&, FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>&)@plt>
    0x201d120: lea    rsi,[r14+0x118]
    0x201d127: mov    rdi,rbx
    0x201d12a: call   1ea5da0 <Serialization::IStream& Serialization::operator>><GameCore::AI::Control::Instance, 8u, 16u>(Serialization::IStream&, RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>&)@plt>
    0x201d12f: lea    rsi,[r14+0xa0]
    0x201d136: mov    rdi,rbx
    0x201d139: call   1f1c040 <Serialization::IStream& operator>><bool, GameCore::AI::Control::Manager>(Serialization::IStream&, FAutoVariable<bool, GameCore::AI::Control::Manager>&)@plt>
    0x201d13e: lea    rdi,[r14+0xe8]
    0x201d145: call   1e6f730 <FAutoVariable<bool, GameCore::AI::Control::Manager>::edit()@plt>
    0x201d14a: mov    edx,DWORD PTR [rsp+0x24]
    0x201d14e: mov    DWORD PTR [rsp+0x10],0x2
    0x201d156: mov    BYTE PTR [rsp+0xc],0x0
    0x201d15b: lea    rcx,[rsp+0x10]
    0x201d160: lea    r8,[rsp+0xc]
    0x201d165: mov    rdi,rbx
    0x201d168: mov    rsi,rax
    0x201d16b: call   1e5ab10 <Serialization::IStream& Serialization::ReadVersioned<bool, bool>(Serialization::IStream&, bool&, int, int&&, bool&&)@plt>
    0x201d170: lea    rsi,[rsp+0xc]
    0x201d175: mov    rdi,rbx
    0x201d178: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x201d17d: lea    r15,[r14+0x178]
    0x201d184: movsxd rsi,DWORD PTR [rsp+0xc]
    0x201d189: mov    rdi,r15
    0x201d18c: call   1f85d90 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x201d191: cmp    DWORD PTR [rsp+0xc],0x0
    0x201d196: jle    201d207
    0x201d198: xor    ebp,ebp
    0x201d19a: lea    r12,[rsp+0x1c]
    0x201d19f: lea    r13,[rsp+0x10]
    0x201d1a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x201d1b0: mov    rdi,rbx
    0x201d1b3: mov    rsi,r12
    0x201d1b6: call   1fa8ff0 <void Serialization::EnumFromStream<GameCore::AI::Control::ContractType>(Serialization::IStream&, GameCore::AI::Control::ContractType&)@plt>
    0x201d1bb: cmp    DWORD PTR [rsp+0x1c],0xffffffff
    0x201d1c0: je     201d1fe
    0x201d1c2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x201d1c7: mov    rdi,rax
    0x201d1ca: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x201d1cf: mov    rdi,rax
    0x201d1d2: call   1ea3c40 <GameCore::AI::GlobalAi::GetControlFactory()@plt>
    0x201d1d7: mov    esi,DWORD PTR [rsp+0x1c]
    0x201d1db: mov    rdi,rax
    0x201d1de: call   1f88480 <GameCore::AI::Control::Factory::CreateRawContract(GameCore::AI::Control::ContractType)@plt>
    0x201d1e3: mov    QWORD PTR [rsp+0x10],rax
    0x201d1e8: mov    rdi,rbx
    0x201d1eb: mov    rsi,rax
    0x201d1ee: call   1e5dba0 <Serialization::operator>>(Serialization::IStream&, GameCore::AI::Control::Contract&)@plt>
    0x201d1f3: mov    rdi,r15
    0x201d1f6: mov    rsi,r13
    0x201d1f9: call   1f717a0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Control::Contract* const&)@plt>
    0x201d1fe: add    ebp,0x1
    0x201d201: cmp    ebp,DWORD PTR [rsp+0xc]
    0x201d205: jl     201d1b0
    0x201d207: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x201d20c: mov    rdi,rax
    0x201d20f: call   1f4b370 <GameCore::Configuration::Game::Instance::IsNetworkMultiplayer() const@plt>
    0x201d214: mov    BYTE PTR [rsp+0x10],al
    0x201d218: lea    rdi,[r14+0xd0]
    0x201d21f: lea    rsi,[rsp+0x10]
    0x201d224: call   1ef8910 <FAutoVariable<bool, GameCore::AI::Control::Manager>::operator=(bool&&)@plt>
    0x201d229: mov    BYTE PTR [rsp+0x10],0x1
    0x201d22e: add    r14,0xb8
    0x201d235: lea    rsi,[rsp+0x10]
    0x201d23a: mov    rdi,r14
    0x201d23d: call   1ef8910 <FAutoVariable<bool, GameCore::AI::Control::Manager>::operator=(bool&&)@plt>
    0x201d242: add    rsp,0x28
    0x201d246: pop    rbx
    0x201d247: pop    r12
    0x201d249: pop    r13
    0x201d24b: pop    r14
    0x201d24d: pop    r15
    0x201d24f: pop    rbp
    0x201d250: ret
    */
    throw "TODO: reconstruct 0x201d0c0";
}
// XP2 pending 0x201cf80
void c6::AIControl::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x201cf80: push   r15
    0x201cf82: push   r14
    0x201cf84: push   r12
    0x201cf86: push   rbx
    0x201cf87: push   rax
    0x201cf88: mov    r15,rsi
    0x201cf8b: mov    r14,rdi
    0x201cf8e: mov    DWORD PTR [rsp+0x4],0x2
    0x201cf96: lea    rsi,[rsp+0x4]
    0x201cf9b: mov    rdi,r15
    0x201cf9e: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x201cfa3: mov    rdi,QWORD PTR [r14+0x98]
    0x201cfaa: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x201cfaf: mov    DWORD PTR [rsp],eax
    0x201cfb2: mov    rsi,rsp
    0x201cfb5: mov    rdi,r15
    0x201cfb8: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x201cfbd: lea    rsi,[r14+0x100]
    0x201cfc4: mov    rdi,r15
    0x201cfc7: call   1e72370 <Serialization::OStream& operator<< <GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>(Serialization::OStream&, FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager> const&)@plt>
    0x201cfcc: lea    rsi,[r14+0x118]
    0x201cfd3: mov    rdi,r15
    0x201cfd6: call   1f9e0c0 <Serialization::OStream& Serialization::operator<< <GameCore::AI::Control::Instance, 8u, 16u>(Serialization::OStream&, RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u> const&)@plt>
    0x201cfdb: lea    rsi,[r14+0xa0]
    0x201cfe2: mov    rdi,r15
    0x201cfe5: call   1f293b0 <Serialization::OStream& operator<< <bool, GameCore::AI::Control::Manager>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::Control::Manager> const&)@plt>
    0x201cfea: lea    rsi,[r14+0xe8]
    0x201cff1: mov    rdi,r15
    0x201cff4: call   1f293b0 <Serialization::OStream& operator<< <bool, GameCore::AI::Control::Manager>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::Control::Manager> const&)@plt>
    0x201cff9: add    r14,0x178
    0x201d000: mov    rdi,r14
    0x201d003: call   1e01000 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x201d008: mov    DWORD PTR [rsp],eax
    0x201d00b: mov    rsi,rsp
    0x201d00e: mov    rdi,r15
    0x201d011: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x201d016: mov    rdi,r14
    0x201d019: call   1ec62b0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x201d01e: mov    rbx,rax
    0x201d021: mov    rdi,r14
    0x201d024: call   1e07950 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x201d029: mov    r14,rax
    0x201d02c: cmp    rbx,r14
    0x201d02f: je     201d08b
    0x201d031: mov    r12,rsp
    0x201d034: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x201d040: mov    rsi,QWORD PTR [rbx]
    0x201d043: test   rsi,rsi
    0x201d046: je     201d070
    0x201d048: add    rsi,0xa0
    0x201d04f: mov    rdi,r15
    0x201d052: call   1e89ad0 <void Serialization::EnumToStream<GameCore::AI::Control::ContractType>(Serialization::OStream&, GameCore::AI::Control::ContractType const&)@plt>
    0x201d057: mov    rsi,QWORD PTR [rbx]
    0x201d05a: mov    rdi,r15
    0x201d05d: call   1f02160 <Serialization::operator<<(Serialization::OStream&, GameCore::AI::Control::Contract const&)@plt>
    0x201d062: jmp    201d082
    0x201d064: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x201d070: mov    DWORD PTR [rsp],0xffffffff
    0x201d077: mov    rdi,r15
    0x201d07a: mov    rsi,r12
    0x201d07d: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x201d082: add    rbx,0x8
    0x201d086: cmp    r14,rbx
    0x201d089: jne    201d040
    0x201d08b: add    rsp,0x8
    0x201d08f: pop    rbx
    0x201d090: pop    r12
    0x201d092: pop    r14
    0x201d094: pop    r15
    0x201d096: ret
    */
    throw "TODO: reconstruct 0x201cf80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>
// XP2 pending 0x283c600
c6::CampRegion::RegionEvaluator(GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> &&) {
    /* XP2 assembly
    0x283c600: push   r14
    0x283c602: push   rbx
    0x283c603: push   rax
    0x283c604: mov    r14,rsi
    0x283c607: mov    rbx,rdi
    0x283c60a: call   1ea7950 <Platform::Job::Job(Platform::Job const&)@plt>
    0x283c60f: mov    rax,QWORD PTR [rip+0x12e375a]        # 3b1fd70 <vtable for GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>+0x64378>
    0x283c616: add    rax,0x10
    0x283c61a: mov    QWORD PTR [rbx],rax
    0x283c61d: mov    rax,QWORD PTR [r14+0x28]
    0x283c621: mov    QWORD PTR [rbx+0x28],rax
    0x283c625: lea    rdi,[rbx+0x30]
    0x283c629: lea    rsi,[r14+0x30]
    0x283c62d: call   1fabb90 <Types::Vector<GameCore::Barbarian::CampLocationEvaluation, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::Barbarian::CampLocationEvaluation, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x283c632: lea    rdi,[rbx+0x50]
    0x283c636: lea    rsi,[r14+0x50]
    0x283c63a: call   1e67260 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Barbarian::CampLocationEvaluation&, int&)>::function(std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Barbarian::CampLocationEvaluation&, int&)>&&)@plt>
    0x283c63f: movzx  eax,WORD PTR [r14+0x84]
    0x283c647: mov    WORD PTR [rbx+0x84],ax
    0x283c64e: mov    eax,DWORD PTR [r14+0x80]
    0x283c655: mov    DWORD PTR [rbx+0x80],eax
    0x283c65b: add    rsp,0x8
    0x283c65f: pop    rbx
    0x283c660: pop    r14
    0x283c662: ret
    0x283c663: mov    r14,rax
    0x283c666: mov    rdi,rbx
    0x283c669: call   1e147b0 <Platform::Job::~Job()@plt>
    0x283c66e: mov    rdi,r14
    0x283c671: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x283c600";
}
// XP2 pending 0x283c730
c6::CampRegion::~RegionEvaluator() {
    /* XP2 assembly
    0x283c730: push   rbx
    0x283c731: mov    rbx,rdi
    0x283c734: mov    rax,QWORD PTR [rip+0x12e3635]        # 3b1fd70 <vtable for GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>+0x64378>
    0x283c73b: add    rax,0x10
    0x283c73f: mov    QWORD PTR [rbx],rax
    0x283c742: lea    rdi,[rbx+0x50]
    0x283c746: call   1f5d020 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Barbarian::CampLocationEvaluation&, int&)>::~function()@plt>
    0x283c74b: lea    rdi,[rbx+0x30]
    0x283c74f: call   1f63500 <Types::Vector<GameCore::Barbarian::CampLocationEvaluation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x283c754: mov    rdi,rbx
    0x283c757: pop    rbx
    0x283c758: jmp    1e147b0 <Platform::Job::~Job()@plt>
    */
    throw "TODO: reconstruct 0x283c730";
}
// XP2 pending 0x283c760
c6::CampRegion::~RegionEvaluator() {
    /* XP2 assembly
    0x283c760: push   rbx
    0x283c761: mov    rbx,rdi
    0x283c764: call   1f19cf0 <GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>::~RegionEvaluator()@plt>
    0x283c769: mov    rdi,rbx
    0x283c76c: pop    rbx
    0x283c76d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x283c760";
}
// XP2 pending 0x283dc10
c6::CampRegion::RegionEvaluator() {
    /* XP2 assembly
    0x283dc10: push   r14
    0x283dc12: push   rbx
    0x283dc13: push   rax
    0x283dc14: mov    rbx,rdi
    0x283dc17: call   1f4b010 <Platform::Job::Job()@plt>
    0x283dc1c: mov    rax,QWORD PTR [rip+0x12e214d]        # 3b1fd70 <vtable for GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>+0x64378>
    0x283dc23: add    rax,0x10
    0x283dc27: mov    QWORD PTR [rbx],rax
    0x283dc2a: mov    QWORD PTR [rbx+0x28],0xffffffffffffffff
    0x283dc32: lea    rdi,[rbx+0x30]
    0x283dc36: call   1f832d0 <Types::Vector<GameCore::Barbarian::CampLocationEvaluation, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x283dc3b: mov    QWORD PTR [rbx+0x70],0x0
    0x283dc43: mov    DWORD PTR [rbx+0x80],0x0
    0x283dc4d: mov    WORD PTR [rbx+0x84],0x0
    0x283dc56: add    rsp,0x8
    0x283dc5a: pop    rbx
    0x283dc5b: pop    r14
    0x283dc5d: ret
    0x283dc5e: mov    r14,rax
    0x283dc61: mov    rdi,rbx
    0x283dc64: call   1e147b0 <Platform::Job::~Job()@plt>
    0x283dc69: mov    rdi,r14
    0x283dc6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x283dc10";
}
// XP2 pending 0x2832ad0
void c6::CampRegion::Initialize(GameCore::PlayerTypes player, GameCore::IDType region, c6::CampRegion::EvalFcn evaluator, c6::CampRegion::InitFcn initializor) {
    /* XP2 assembly
    0x2832ad0: push   rbp
    0x2832ad1: push   r14
    0x2832ad3: push   rbx
    0x2832ad4: mov    rbx,rdi
    0x2832ad7: mov    DWORD PTR [rbx+0x28],esi
    0x2832ada: mov    r14,r8
    0x2832add: mov    ebp,edx
    0x2832adf: mov    DWORD PTR [rbx+0x2c],ebp
    0x2832ae2: lea    rdi,[rbx+0x50]
    0x2832ae6: mov    rsi,rcx
    0x2832ae9: call   1efed60 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Barbarian::CampLocationEvaluation&, int&)>::operator=(std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Barbarian::CampLocationEvaluation&, int&)> const&)@plt>
    0x2832aee: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2832af3: mov    rcx,QWORD PTR [rax]
    0x2832af6: mov    rdi,rax
    0x2832af9: call   QWORD PTR [rcx+0x110]
    0x2832aff: mov    rdi,rax
    0x2832b02: mov    esi,ebp
    0x2832b04: call   1f8a410 <GameCore::Map::Region::Container::Get(int) const@plt>
    0x2832b09: test   rax,rax
    0x2832b0c: je     2832b3f
    0x2832b0e: lea    rbp,[rbx+0x30]
    0x2832b12: mov    rdi,rax
    0x2832b15: call   1f6a2d0 <GameCore::Map::Region::Instance::GetPlotCount() const@plt>
    0x2832b1a: movsxd rsi,eax
    0x2832b1d: mov    rdi,rbp
    0x2832b20: call   1e56360 <Types::Vector<GameCore::Barbarian::CampLocationEvaluation, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2832b25: cmp    QWORD PTR [r14+0x20],0x0
    0x2832b2a: je     2832b3f
    0x2832b2c: mov    rdi,rbx
    0x2832b2f: call   1eb21a0 <GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>::Scratchpad()@plt>
    0x2832b34: mov    rdi,r14
    0x2832b37: mov    rsi,rax
    0x2832b3a: call   1ec8dc0 <std::__1::function<void (int&)>::operator()(int&) const@plt>
    0x2832b3f: mov    WORD PTR [rbx+0x84],0x0
    0x2832b48: pop    rbx
    0x2832b49: pop    r14
    0x2832b4b: pop    rbp
    0x2832b4c: ret
    */
    throw "TODO: reconstruct 0x2832ad0";
}
// XP2 pending 0x2832db0
bool c6::CampRegion::HasLocation() const {
    /* XP2 assembly
    0x2832db0: mov    al,BYTE PTR [rdi+0x84]
    0x2832db6: ret
    */
    throw "TODO: reconstruct 0x2832db0";
}
// XP2 pending 0x2832e10
c6::CampRegion::iterator c6::CampRegion::begin() {
    /* XP2 assembly
    0x2832e10: add    rdi,0x30
    0x2832e14: jmp    1f7fa80 <Types::Vector<GameCore::Barbarian::CampLocationEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    */
    throw "TODO: reconstruct 0x2832e10";
}
// XP2 pending 0x2832e00
c6::CampRegion::iterator c6::CampRegion::end() {
    /* XP2 assembly
    0x2832e00: add    rdi,0x30
    0x2832e04: jmp    1ef7a90 <Types::Vector<GameCore::Barbarian::CampLocationEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    */
    throw "TODO: reconstruct 0x2832e00";
}
// XP2 pending 0x2832df0
GameCore::Barbarian::CampLocationEvaluation & c6::CampRegion::back() {
    /* XP2 assembly
    0x2832df0: add    rdi,0x30
    0x2832df4: jmp    1f66250 <Types::Vector<GameCore::Barbarian::CampLocationEvaluation, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    */
    throw "TODO: reconstruct 0x2832df0";
}
// XP2 pending 0x2832dc0
const GameCore::Barbarian::CampLocationEvaluation & c6::CampRegion::back() const {
    /* XP2 assembly
    0x2832dc0: add    rdi,0x30
    0x2832dc4: jmp    1f41f90 <Types::Vector<GameCore::Barbarian::CampLocationEvaluation, Types::LinearAlloc::Default<1u, 0u> >::back() const@plt>
    */
    throw "TODO: reconstruct 0x2832dc0";
}
// XP2 pending 0x283ce30
int & c6::CampRegion::Scratchpad() {
    /* XP2 assembly
    0x283ce30: sub    rdi,0xffffffffffffff80
    0x283ce34: mov    rax,rdi
    0x283ce37: ret
    */
    throw "TODO: reconstruct 0x283ce30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Barbarian::CampLocation
// XP2 pending 0x2833270
AutoVariableString c6::CampLocation::toString() const {
    /* XP2 assembly
    0x2833270: push   r14
    0x2833272: push   rbx
    0x2833273: push   rax
    0x2833274: mov    r14,rsi
    0x2833277: mov    rbx,rdi
    0x283327a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x283327f: mov    esi,0x100
    0x2833284: mov    rdi,rbx
    0x2833287: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x283328c: mov    edx,DWORD PTR [r14]
    0x283328f: lea    rsi,[rip+0x6e6ba9]        # 2f19e3f <typeinfo name for std::__1::__function::__base<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>+0x2cf>
    0x2833296: xor    eax,eax
    0x2833298: mov    rdi,rbx
    0x283329b: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28332a0: mov    rax,rbx
    0x28332a3: add    rsp,0x8
    0x28332a7: pop    rbx
    0x28332a8: pop    r14
    0x28332aa: ret
    0x28332ab: mov    r14,rax
    0x28332ae: mov    rdi,rbx
    0x28332b1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28332b6: mov    rdi,r14
    0x28332b9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2833270";
}
// XP2 pending 0x28337f0
GameCore::Barbarian::CampLocation & c6::CampLocation::operator=(const GameCore::Barbarian::CampLocation & rhs) {
    /* XP2 assembly
    0x28337f0: mov    eax,DWORD PTR [rsi]
    0x28337f2: mov    DWORD PTR [rdi],eax
    0x28337f4: mov    rax,rdi
    0x28337f7: ret
    */
    throw "TODO: reconstruct 0x28337f0";
}
// XP2 pending 0x2839610
GameCore::Barbarian::CampLocation & c6::CampLocation::operator=(GameCore::Barbarian::CampLocation && rhs) {
    /* XP2 assembly
    0x2839610: mov    eax,DWORD PTR [rsi]
    0x2839612: mov    DWORD PTR [rdi],eax
    0x2839614: mov    rax,rdi
    0x2839617: ret
    */
    throw "TODO: reconstruct 0x2839610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Barbarian::CampLocationEvaluation
// XP2 pending 0x283cc80
c6::CampSite::CampSite(GameCore::Barbarian::CampLocationEvaluation &&) {
    /* XP2 assembly
    0x283cc80: push   r14
    0x283cc82: push   rbx
    0x283cc83: push   rax
    0x283cc84: mov    r14,rsi
    0x283cc87: mov    rbx,rdi
    0x283cc8a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x283cc8f: add    rbx,0x8
    0x283cc93: add    r14,0x8
    0x283cc97: mov    rdi,rbx
    0x283cc9a: mov    rsi,r14
    0x283cc9d: add    rsp,0x8
    0x283cca1: pop    rbx
    0x283cca2: pop    r14
    0x283cca4: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x283cc80";
}
// XP2 pending 0x283ce40
GameCore::Barbarian::CampLocationEvaluation & c6::CampSite::operator=(const GameCore::Barbarian::CampLocationEvaluation &) {
    /* XP2 assembly
    0x283ce40: push   rbx
    0x283ce41: mov    rbx,rdi
    0x283ce44: mov    rax,QWORD PTR [rsi]
    0x283ce47: mov    QWORD PTR [rbx],rax
    0x283ce4a: lea    rdi,[rbx+0x8]
    0x283ce4e: add    rsi,0x8
    0x283ce52: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x283ce57: mov    rax,rbx
    0x283ce5a: pop    rbx
    0x283ce5b: ret
    */
    throw "TODO: reconstruct 0x283ce40";
}
// XP2 pending 0x283d590
GameCore::Barbarian::CampLocationEvaluation & c6::CampSite::operator=(GameCore::Barbarian::CampLocationEvaluation &&) {
    /* XP2 assembly
    0x283d590: push   rbx
    0x283d591: mov    rbx,rdi
    0x283d594: mov    rax,QWORD PTR [rsi]
    0x283d597: mov    QWORD PTR [rbx],rax
    0x283d59a: lea    rdi,[rbx+0x8]
    0x283d59e: add    rsi,0x8
    0x283d5a2: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x283d5a7: mov    rax,rbx
    0x283d5aa: pop    rbx
    0x283d5ab: ret
    */
    throw "TODO: reconstruct 0x283d590";
}
// XP2 pending 0x2831f50
AutoVariableString c6::CampSite::toString() const {
    /* XP2 assembly
    0x2831f50: push   rbx
    0x2831f51: mov    rbx,rdi
    0x2831f54: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2831f59: mov    rax,rbx
    0x2831f5c: pop    rbx
    0x2831f5d: ret
    */
    throw "TODO: reconstruct 0x2831f50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Barbarian::Instance
// XP2 pending 0x2838390
c6::BarbarianTribe::~BarbarianTribe() {
    /* XP2 assembly
    0x2838390: push   rbx
    0x2838391: mov    rbx,rdi
    0x2838394: lea    rdi,[rbx+0x178]
    0x283839b: call   1effb10 <GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::~WeightedVector()@plt>
    0x28383a0: lea    rdi,[rbx+0x158]
    0x28383a7: call   1e5e720 <eastl::vector<GameCore::Barbarian::Instance::ClanPlayerStats, eastl::allocator>::~vector()@plt>
    0x28383ac: lea    rdi,[rbx+0x138]
    0x28383b3: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x28383b8: lea    rdi,[rbx+0x110]
    0x28383bf: call   1f88920 <eastl::vector<GameCore::TechTypes, eastl::allocator>::~vector()@plt>
    0x28383c4: lea    rdi,[rbx+0xb8]
    0x28383cb: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x28383d0: lea    rdi,[rbx+0x90]
    0x28383d7: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28383dc: lea    rdi,[rbx+0x60]
    0x28383e0: call   1f312c0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28383e5: add    rbx,0x48
    0x28383e9: mov    rdi,rbx
    0x28383ec: pop    rbx
    0x28383ed: jmp    1f312c0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2838390";
}
// XP2 pending 0x2827970
const GameCore::City::Instance * c6::BarbarianTribe::GetNearestPlayerCity(int iMaxDistance, GameCore::PlayerTypes eOwner) const {
    /* XP2 assembly
    0x2827970: push   rbp
    0x2827971: push   r15
    0x2827973: push   r14
    0x2827975: push   r13
    0x2827977: push   r12
    0x2827979: push   rbx
    0x282797a: sub    rsp,0x48
    0x282797e: mov    r14d,edx
    0x2827981: mov    r15,rdi
    0x2827984: mov    QWORD PTR [rsp+0x30],rsi
    0x2827989: lea    eax,[rsi+0x1]
    0x282798c: mov    DWORD PTR [rsp+0x4],eax
    0x2827990: lea    rbp,[r15+0x48]
    0x2827994: mov    rdi,rbp
    0x2827997: call   1fae680 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x282799c: mov    rbx,rax
    0x282799f: mov    rdi,rbp
    0x28279a2: call   1ea0b40 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x28279a7: mov    r13,rax
    0x28279aa: cmp    rbx,r13
    0x28279ad: mov    QWORD PTR [rsp+0x20],r15
    0x28279b2: je     2827a77
    0x28279b8: lea    rax,[r15+0x10]
    0x28279bc: mov    QWORD PTR [rsp+0x10],rax
    0x28279c1: xor    eax,eax
    0x28279c3: mov    QWORD PTR [rsp+0x8],rax
    0x28279c8: lea    r15,[rsp+0x28]
    0x28279cd: mov    DWORD PTR [rsp+0x1c],r14d
    0x28279d2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x28279e0: mov    rdi,r15
    0x28279e3: mov    rsi,rbx
    0x28279e6: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x28279eb: cmp    r14d,0xffffffff
    0x28279ef: je     28279fe
    0x28279f1: mov    rdi,r15
    0x28279f4: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x28279f9: cmp    eax,r14d
    0x28279fc: jne    2827a68
    0x28279fe: mov    rdi,r15
    0x2827a01: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2827a06: mov    r12,rax
    0x2827a09: test   r12,r12
    0x2827a0c: je     2827a68
    0x2827a0e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2827a13: mov    rbp,rax
    0x2827a16: mov    rdi,r12
    0x2827a19: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2827a1e: mov    rdi,rbp
    0x2827a21: mov    rsi,rax
    0x2827a24: mov    rdx,QWORD PTR [rsp+0x10]
    0x2827a29: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2827a2e: mov    ebp,eax
    0x2827a30: cmp    ebp,DWORD PTR [rsp+0x4]
    0x2827a34: jge    2827a68
    0x2827a36: mov    r14,r15
    0x2827a39: mov    r15,r13
    0x2827a3c: lea    r13,[rsp+0x38]
    0x2827a41: mov    rdi,r13
    0x2827a44: mov    rsi,r12
    0x2827a47: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2827a4c: mov    rdi,r13
    0x2827a4f: mov    r13,r15
    0x2827a52: mov    r15,r14
    0x2827a55: mov    r14d,DWORD PTR [rsp+0x1c]
    0x2827a5a: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2827a5f: mov    QWORD PTR [rsp+0x8],rax
    0x2827a64: mov    DWORD PTR [rsp+0x4],ebp
    0x2827a68: add    rbx,0x8
    0x2827a6c: cmp    r13,rbx
    0x2827a6f: jne    28279e0
    0x2827a75: jmp    2827a7e
    0x2827a77: xor    eax,eax
    0x2827a79: mov    QWORD PTR [rsp+0x8],rax
    0x2827a7e: mov    r15,QWORD PTR [rsp+0x20]
    0x2827a83: lea    rbp,[r15+0x60]
    0x2827a87: mov    rdi,rbp
    0x2827a8a: call   1fae680 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2827a8f: mov    rbx,rax
    0x2827a92: mov    rdi,rbp
    0x2827a95: call   1ea0b40 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2827a9a: mov    r13,rax
    0x2827a9d: cmp    rbx,r13
    0x2827aa0: je     2827b52
    0x2827aa6: lea    rax,[r15+0x10]
    0x2827aaa: mov    QWORD PTR [rsp+0x10],rax
    0x2827aaf: lea    r15,[rsp+0x28]
    0x2827ab4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2827ac0: mov    rdi,r15
    0x2827ac3: mov    rsi,rbx
    0x2827ac6: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2827acb: cmp    r14d,0xffffffff
    0x2827acf: je     2827ade
    0x2827ad1: mov    rdi,r15
    0x2827ad4: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2827ad9: cmp    eax,r14d
    0x2827adc: jne    2827b45
    0x2827ade: mov    rdi,r15
    0x2827ae1: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2827ae6: mov    rbp,rax
    0x2827ae9: test   rbp,rbp
    0x2827aec: je     2827b45
    0x2827aee: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2827af3: mov    r12,rax
    0x2827af6: mov    rdi,rbp
    0x2827af9: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2827afe: mov    rdi,r12
    0x2827b01: mov    rsi,rax
    0x2827b04: mov    rdx,QWORD PTR [rsp+0x10]
    0x2827b09: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2827b0e: mov    r12d,eax
    0x2827b11: cmp    r12d,DWORD PTR [rsp+0x4]
    0x2827b16: jge    2827b45
    0x2827b18: mov    r15,r13
    0x2827b1b: lea    r13,[rsp+0x38]
    0x2827b20: mov    rdi,r13
    0x2827b23: mov    rsi,rbp
    0x2827b26: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2827b2b: mov    rdi,r13
    0x2827b2e: mov    r13,r15
    0x2827b31: lea    r15,[rsp+0x28]
    0x2827b36: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2827b3b: mov    QWORD PTR [rsp+0x8],rax
    0x2827b40: mov    DWORD PTR [rsp+0x4],r12d
    0x2827b45: add    rbx,0x8
    0x2827b49: cmp    r13,rbx
    0x2827b4c: jne    2827ac0
    0x2827b52: mov    rax,QWORD PTR [rsp+0x8]
    0x2827b57: test   rax,rax
    0x2827b5a: jne    2827b82
    0x2827b5c: mov    rsi,QWORD PTR [rsp+0x20]
    0x2827b61: add    rsi,0x10
    0x2827b65: lea    rbx,[rsp+0x40]
    0x2827b6a: mov    rdi,rbx
    0x2827b6d: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2827b72: mov    edi,r14d
    0x2827b75: mov    rsi,rbx
    0x2827b78: mov    rdx,QWORD PTR [rsp+0x30]
    0x2827b7d: call   1e2b6f0 <GameCore::Rules::Cities::Shared::Instance::GetNearestPlayerCity(GameCore::PlayerTypes, GameCore::PlotCoord, int)@plt>
    0x2827b82: add    rsp,0x48
    0x2827b86: pop    rbx
    0x2827b87: pop    r12
    0x2827b89: pop    r13
    0x2827b8b: pop    r14
    0x2827b8d: pop    r15
    0x2827b8f: pop    rbp
    0x2827b90: ret
    */
    throw "TODO: reconstruct 0x2827970";
}
// XP2 pending 0x2825470
AutoVariableString c6::BarbarianTribe::toString() const {
    /* XP2 assembly
    0x2825470: push   rbp
    0x2825471: push   r15
    0x2825473: push   r14
    0x2825475: push   r13
    0x2825477: push   r12
    0x2825479: push   rbx
    0x282547a: push   rax
    0x282547b: mov    rbx,rsi
    0x282547e: mov    r14,rdi
    0x2825481: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2825486: mov    esi,0x100
    0x282548b: mov    rdi,r14
    0x282548e: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2825493: mov    eax,DWORD PTR [rbx+0xc]
    0x2825496: mov    DWORD PTR [rsp+0x4],eax
    0x282549a: call   1e476f0 <GameCore::Definitions::GetBarbarianTribeNameDefinitions()@plt>
    0x282549f: mov    esi,DWORD PTR [rbx+0x8]
    0x28254a2: mov    rdi,rax
    0x28254a5: call   1f2dcc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::At(unsigned int) const@plt>
    0x28254aa: mov    rdi,rax
    0x28254ad: call   1f485a0 <GameCore::Definition::BarbarianTribeName::GetTribeNameType() const@plt>
    0x28254b2: mov    rcx,rax
    0x28254b5: cmp    BYTE PTR [rbx+0x18],0x0
    0x28254b9: lea    rax,[rip+0x67539e]        # 2e9a85e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x512e>
    0x28254c0: lea    r8,[rip+0x6f41eb]        # 2f196b2 <typeinfo name for GameCore::Barbarian::Instance::RecalculateLocalFoodYield()::$_2+0xa2>
    0x28254c7: cmove  r8,rax
    0x28254cb: mov    r9d,DWORD PTR [rbx+0x10]
    0x28254cf: mov    r10d,DWORD PTR [rbx+0x14]
    0x28254d3: mov    r11d,DWORD PTR [rbx+0x20]
    0x28254d7: mov    r12d,DWORD PTR [rbx+0x28]
    0x28254db: mov    r13d,DWORD PTR [rbx+0x24]
    0x28254df: mov    ebp,DWORD PTR [rbx+0x80]
    0x28254e5: mov    r15d,DWORD PTR [rbx+0x88]
    0x28254ec: lea    rsi,[rip+0x6f415e]        # 2f19651 <typeinfo name for GameCore::Barbarian::Instance::RecalculateLocalFoodYield()::$_2+0x41>
    0x28254f3: mov    eax,0x0
    0x28254f8: mov    rdi,r14
    0x28254fb: mov    edx,DWORD PTR [rsp+0x4]
    0x28254ff: push   r15
    0x2825501: push   rbp
    0x2825502: push   r13
    0x2825504: push   r12
    0x2825506: push   r11
    0x2825508: push   r10
    0x282550a: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x282550f: add    rsp,0x30
    0x2825513: mov    ecx,DWORD PTR [rbx+0x30]
    0x2825516: mov    edx,DWORD PTR [rbx+0x34]
    0x2825519: lea    rsi,[rip+0x6f4199]        # 2f196b9 <typeinfo name for GameCore::Barbarian::Instance::RecalculateLocalFoodYield()::$_2+0xa9>
    0x2825520: xor    eax,eax
    0x2825522: mov    rdi,r14
    0x2825525: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x282552a: mov    ecx,DWORD PTR [rbx+0x78]
    0x282552d: mov    r8d,DWORD PTR [rbx+0x7c]
    0x2825531: mov    edx,DWORD PTR [rbx+0x2c]
    0x2825534: mov    r9d,DWORD PTR [rbx+0x38]
    0x2825538: mov    ebp,DWORD PTR [rbx+0x3c]
    0x282553b: sub    rsp,0x8
    0x282553f: lea    rsi,[rip+0x6f4187]        # 2f196cd <typeinfo name for GameCore::Barbarian::Instance::RecalculateLocalFoodYield()::$_2+0xbd>
    0x2825546: xor    eax,eax
    0x2825548: mov    rdi,r14
    0x282554b: push   rbp
    0x282554c: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2825551: add    rsp,0x10
    0x2825555: lea    rsi,[rbx+0x48]
    0x2825559: mov    rdi,r14
    0x282555c: call   1f1fa20 <AutoVariableString& operator<< <GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2825561: lea    rsi,[rbx+0x60]
    0x2825565: mov    rdi,r14
    0x2825568: call   1f1fa20 <AutoVariableString& operator<< <GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x282556d: mov    edx,DWORD PTR [rbx+0x130]
    0x2825573: mov    ecx,DWORD PTR [rbx+0x134]
    0x2825579: lea    rsi,[rip+0x6f418d]        # 2f1970d <typeinfo name for GameCore::Barbarian::Instance::RecalculateLocalFoodYield()::$_2+0xfd>
    0x2825580: xor    eax,eax
    0x2825582: mov    rdi,r14
    0x2825585: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x282558a: add    rbx,0x110
    0x2825591: mov    rdi,r14
    0x2825594: mov    rsi,rbx
    0x2825597: call   1e7e370 <AutoVariableString& operator<< <GameCore::TechTypes, eastl::allocator>(AutoVariableString&, eastl::vector<GameCore::TechTypes, eastl::allocator> const&)@plt>
    0x282559c: mov    rax,r14
    0x282559f: add    rsp,0x8
    0x28255a3: pop    rbx
    0x28255a4: pop    r12
    0x28255a6: pop    r13
    0x28255a8: pop    r14
    0x28255aa: pop    r15
    0x28255ac: pop    rbp
    0x28255ad: ret
    0x28255ae: mov    rbx,rax
    0x28255b1: mov    rdi,r14
    0x28255b4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28255b9: mov    rdi,rbx
    0x28255bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2825470";
}
// XP2 pending 0x2827590
void c6::BarbarianTribe::AdjustForceNeeded(uint & numMelee, uint & numRanged, uint & numSiege, uint & numSupport, GameCore::HandicapTypes handicap, bool raidingForce) const {
    /* XP2 assembly
    0x2827590: push   rbp
    0x2827591: push   r15
    0x2827593: push   r14
    0x2827595: push   r13
    0x2827597: push   r12
    0x2827599: push   rbx
    0x282759a: push   rax
    0x282759b: mov    r14,r8
    0x282759e: mov    r15,rcx
    0x28275a1: mov    r13,rdx
    0x28275a4: mov    rbp,rsi
    0x28275a7: mov    r12,rdi
    0x28275aa: movzx  edx,BYTE PTR [rsp+0x40]
    0x28275af: mov    esi,r9d
    0x28275b2: call   1f8be50 <GameCore::Barbarian::Instance::GetAttackForceForTribe(GameCore::HandicapTypes, bool) const@plt>
    0x28275b7: mov    rbx,rax
    0x28275ba: test   rbx,rbx
    0x28275bd: je     2827682
    0x28275c3: mov    rdi,rbx
    0x28275c6: call   1e05780 <GameCore::Definition::BarbarianAttackForce::GetNumMeleeUnits() const@plt>
    0x28275cb: mov    DWORD PTR [rbp+0x0],eax
    0x28275ce: mov    rdi,rbx
    0x28275d1: call   1faf880 <GameCore::Definition::BarbarianAttackForce::GetNumRangeUnits() const@plt>
    0x28275d6: mov    DWORD PTR [r13+0x0],eax
    0x28275da: mov    rdi,rbx
    0x28275dd: call   1e68de0 <GameCore::Definition::BarbarianAttackForce::GetNumSiegeUnits() const@plt>
    0x28275e2: mov    DWORD PTR [r15],eax
    0x28275e5: mov    rdi,rbx
    0x28275e8: call   1fb7f50 <GameCore::Definition::BarbarianAttackForce::GetNumSupportUnits() const@plt>
    0x28275ed: mov    DWORD PTR [r14],eax
    0x28275f0: cmp    DWORD PTR [rbp+0x0],0x0
    0x28275f4: je     2827614
    0x28275f6: mov    rdi,rbx
    0x28275f9: call   1f4fc10 <GameCore::Definition::BarbarianAttackForce::GetMeleeTag() const@plt>
    0x28275fe: mov    rdi,r12
    0x2827601: mov    rsi,rax
    0x2827604: call   1f3b750 <GameCore::Barbarian::Instance::HasUnit(char const*) const@plt>
    0x2827609: test   al,al
    0x282760b: jne    2827614
    0x282760d: mov    DWORD PTR [rbp+0x0],0x0
    0x2827614: cmp    DWORD PTR [r13+0x0],0x0
    0x2827619: je     282763a
    0x282761b: mov    rdi,rbx
    0x282761e: call   1e30430 <GameCore::Definition::BarbarianAttackForce::GetRangeTag() const@plt>
    0x2827623: mov    rdi,r12
    0x2827626: mov    rsi,rax
    0x2827629: call   1f3b750 <GameCore::Barbarian::Instance::HasUnit(char const*) const@plt>
    0x282762e: test   al,al
    0x2827630: jne    282763a
    0x2827632: mov    DWORD PTR [r13+0x0],0x0
    0x282763a: cmp    DWORD PTR [r15],0x0
    0x282763e: je     282765e
    0x2827640: mov    rdi,rbx
    0x2827643: call   1f74810 <GameCore::Definition::BarbarianAttackForce::GetSiegeTag() const@plt>
    0x2827648: mov    rdi,r12
    0x282764b: mov    rsi,rax
    0x282764e: call   1f3b750 <GameCore::Barbarian::Instance::HasUnit(char const*) const@plt>
    0x2827653: test   al,al
    0x2827655: jne    282765e
    0x2827657: mov    DWORD PTR [r15],0x0
    0x282765e: cmp    DWORD PTR [r14],0x0
    0x2827662: je     2827682
    0x2827664: mov    rdi,rbx
    0x2827667: call   1e91a20 <GameCore::Definition::BarbarianAttackForce::GetSupportTag() const@plt>
    0x282766c: mov    rdi,r12
    0x282766f: mov    rsi,rax
    0x2827672: call   1f3b750 <GameCore::Barbarian::Instance::HasUnit(char const*) const@plt>
    0x2827677: test   al,al
    0x2827679: jne    2827682
    0x282767b: mov    DWORD PTR [r14],0x0
    0x2827682: add    rsp,0x8
    0x2827686: pop    rbx
    0x2827687: pop    r12
    0x2827689: pop    r13
    0x282768b: pop    r14
    0x282768d: pop    r15
    0x282768f: pop    rbp
    0x2827690: ret
    */
    throw "TODO: reconstruct 0x2827590";
}
// XP2 pending 0x28276a0
const GameCore::Definition::BarbarianAttackForce * c6::BarbarianTribe::GetAttackForceForTribe(GameCore::HandicapTypes targetHandicap, bool raidingForce) const {
    /* XP2 assembly
    0x28276a0: push   rbp
    0x28276a1: push   r15
    0x28276a3: push   r14
    0x28276a5: push   r12
    0x28276a7: push   rbx
    0x28276a8: mov    r15d,edx
    0x28276ab: mov    r12d,esi
    0x28276ae: mov    r14,rdi
    0x28276b1: call   1e476f0 <GameCore::Definitions::GetBarbarianTribeNameDefinitions()@plt>
    0x28276b6: mov    esi,DWORD PTR [r14+0x8]
    0x28276ba: mov    rdi,rax
    0x28276bd: call   1f2dcc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::At(unsigned int) const@plt>
    0x28276c2: mov    rdi,rax
    0x28276c5: call   1fb71e0 <GameCore::Definition::BarbarianTribeName::GetAttackCollection() const@plt>
    0x28276ca: mov    rbp,rax
    0x28276cd: mov    rdi,rbp
    0x28276d0: call   1f028b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::begin() const@plt>
    0x28276d5: mov    rbx,rax
    0x28276d8: mov    rdi,rbp
    0x28276db: call   1e767c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::end() const@plt>
    0x28276e0: mov    rbp,rax
    0x28276e3: cmp    rbx,rbp
    0x28276e6: je     2827769
    0x28276ec: nop    DWORD PTR [rax+0x0]
    0x28276f0: mov    rdi,QWORD PTR [rbx]
    0x28276f3: test   rdi,rdi
    0x28276f6: je     2827760
    0x28276f8: call   1e42ff0 <GameCore::Definition::BarbarianAttackForce::IsRaidingForce() const@plt>
    0x28276fd: cmp    al,r15b
    0x2827700: jne    2827760
    0x2827702: cmp    r12d,0xffffffff
    0x2827706: je     282781b
    0x282770c: mov    rdi,QWORD PTR [rbx]
    0x282770f: call   1f501e0 <GameCore::Definition::BarbarianAttackForce::GetMinDifficultyReference() const@plt>
    0x2827714: test   rax,rax
    0x2827717: je     282772e
    0x2827719: mov    rdi,QWORD PTR [rbx]
    0x282771c: call   1f501e0 <GameCore::Definition::BarbarianAttackForce::GetMinDifficultyReference() const@plt>
    0x2827721: mov    rdi,rax
    0x2827724: call   1e411d0 <GameCore::Definition::Difficulty::GetCollectionIndex() const@plt>
    0x2827729: cmp    eax,r12d
    0x282772c: jg     2827760
    0x282772e: mov    rdi,QWORD PTR [rbx]
    0x2827731: call   1f6c360 <GameCore::Definition::BarbarianAttackForce::GetMaxDifficultyReference() const@plt>
    0x2827736: test   rax,rax
    0x2827739: je     282781b
    0x282773f: mov    rdi,QWORD PTR [rbx]
    0x2827742: call   1f6c360 <GameCore::Definition::BarbarianAttackForce::GetMaxDifficultyReference() const@plt>
    0x2827747: mov    rdi,rax
    0x282774a: call   1e411d0 <GameCore::Definition::Difficulty::GetCollectionIndex() const@plt>
    0x282774f: cmp    eax,r12d
    0x2827752: jge    282781b
    0x2827758: nop    DWORD PTR [rax+rax*1+0x0]
    0x2827760: add    rbx,0x8
    0x2827764: cmp    rbp,rbx
    0x2827767: jne    28276f0
    0x2827769: call   1e476f0 <GameCore::Definitions::GetBarbarianTribeNameDefinitions()@plt>
    0x282776e: mov    esi,DWORD PTR [r14+0x8]
    0x2827772: mov    rdi,rax
    0x2827775: call   1f2dcc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::At(unsigned int) const@plt>
    0x282777a: mov    rdi,rax
    0x282777d: call   1e1b4d0 <GameCore::Definition::BarbarianTribeName::GetTribeTypeReference() const@plt>
    0x2827782: mov    rdi,rax
    0x2827785: call   1f63480 <GameCore::Definition::BarbarianTribe::GetAttackCollection() const@plt>
    0x282778a: mov    rbp,rax
    0x282778d: mov    rdi,rbp
    0x2827790: call   1f028b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::begin() const@plt>
    0x2827795: mov    rbx,rax
    0x2827798: mov    rdi,rbp
    0x282779b: call   1e767c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::end() const@plt>
    0x28277a0: mov    rbp,rax
    0x28277a3: xor    r14d,r14d
    0x28277a6: cmp    rbx,rbp
    0x28277a9: je     2827823
    0x28277ab: nop    DWORD PTR [rax+rax*1+0x0]
    0x28277b0: mov    rdi,QWORD PTR [rbx]
    0x28277b3: test   rdi,rdi
    0x28277b6: je     2827810
    0x28277b8: call   1e42ff0 <GameCore::Definition::BarbarianAttackForce::IsRaidingForce() const@plt>
    0x28277bd: cmp    al,r15b
    0x28277c0: jne    2827810
    0x28277c2: cmp    r12d,0xffffffff
    0x28277c6: je     2827820
    0x28277c8: mov    rdi,QWORD PTR [rbx]
    0x28277cb: call   1f501e0 <GameCore::Definition::BarbarianAttackForce::GetMinDifficultyReference() const@plt>
    0x28277d0: test   rax,rax
    0x28277d3: je     28277ea
    0x28277d5: mov    rdi,QWORD PTR [rbx]
    0x28277d8: call   1f501e0 <GameCore::Definition::BarbarianAttackForce::GetMinDifficultyReference() const@plt>
    0x28277dd: mov    rdi,rax
    0x28277e0: call   1e411d0 <GameCore::Definition::Difficulty::GetCollectionIndex() const@plt>
    0x28277e5: cmp    eax,r12d
    0x28277e8: jg     2827810
    0x28277ea: mov    rdi,QWORD PTR [rbx]
    0x28277ed: call   1f6c360 <GameCore::Definition::BarbarianAttackForce::GetMaxDifficultyReference() const@plt>
    0x28277f2: test   rax,rax
    0x28277f5: je     2827820
    0x28277f7: mov    rdi,QWORD PTR [rbx]
    0x28277fa: call   1f6c360 <GameCore::Definition::BarbarianAttackForce::GetMaxDifficultyReference() const@plt>
    0x28277ff: mov    rdi,rax
    0x2827802: call   1e411d0 <GameCore::Definition::Difficulty::GetCollectionIndex() const@plt>
    0x2827807: cmp    eax,r12d
    0x282780a: jge    2827820
    0x282780c: nop    DWORD PTR [rax+0x0]
    0x2827810: add    rbx,0x8
    0x2827814: cmp    rbp,rbx
    0x2827817: jne    28277b0
    0x2827819: jmp    2827823
    0x282781b: mov    rax,QWORD PTR [rbx]
    0x282781e: jmp    2827826
    0x2827820: mov    r14,QWORD PTR [rbx]
    0x2827823: mov    rax,r14
    0x2827826: pop    rbx
    0x2827827: pop    r12
    0x2827829: pop    r14
    0x282782b: pop    r15
    0x282782d: pop    rbp
    0x282782e: ret
    */
    throw "TODO: reconstruct 0x28276a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Barbarian::Instance::ClanPlayerStats
// XP2 pending 0x282a970
c6::ClanPlayerStats::~ClanPlayerStats() {
    /* XP2 assembly
    0x282a970: add    rdi,0x28
    0x282a974: jmp    1ec90f0 <eastl::vector<GameCore::UnitTypes, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x282a970";
}
// XP2 pending 0x282a9f0
GameCore::Barbarian::Instance::ClanPlayerStats & c6::ClanPlayerStats::operator=(const GameCore::Barbarian::Instance::ClanPlayerStats &) {
    /* XP2 assembly
    0x282a9f0: push   rbx
    0x282a9f1: mov    rbx,rdi
    0x282a9f4: mov    rax,QWORD PTR [rsi+0x20]
    0x282a9f8: mov    QWORD PTR [rbx+0x20],rax
    0x282a9fc: movups xmm0,XMMWORD PTR [rsi]
    0x282a9ff: movups xmm1,XMMWORD PTR [rsi+0x10]
    0x282aa03: movups XMMWORD PTR [rbx+0x10],xmm1
    0x282aa07: movups XMMWORD PTR [rbx],xmm0
    0x282aa0a: lea    rdi,[rbx+0x28]
    0x282aa0e: add    rsi,0x28
    0x282aa12: call   1e7a540 <eastl::vector<GameCore::UnitTypes, eastl::allocator>::operator=(eastl::vector<GameCore::UnitTypes, eastl::allocator> const&)@plt>
    0x282aa17: mov    rax,rbx
    0x282aa1a: pop    rbx
    0x282aa1b: ret
    */
    throw "TODO: reconstruct 0x282a9f0";
}
// XP2 pending 0x282ad90
c6::ClanPlayerStats::ClanPlayerStats(const GameCore::Barbarian::Instance::ClanPlayerStats &) {
    /* XP2 assembly
    0x282ad90: mov    rax,QWORD PTR [rsi+0x20]
    0x282ad94: mov    QWORD PTR [rdi+0x20],rax
    0x282ad98: movups xmm0,XMMWORD PTR [rsi]
    0x282ad9b: movups xmm1,XMMWORD PTR [rsi+0x10]
    0x282ad9f: movups XMMWORD PTR [rdi+0x10],xmm1
    0x282ada3: movups XMMWORD PTR [rdi],xmm0
    0x282ada6: add    rdi,0x28
    0x282adaa: add    rsi,0x28
    0x282adae: jmp    1e885d0 <eastl::vector<GameCore::UnitTypes, eastl::allocator>::vector(eastl::vector<GameCore::UnitTypes, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x282ad90";
}
// XP2 pending 0x282b140
c6::ClanPlayerStats::ClanPlayerStats(GameCore::Barbarian::Instance::ClanPlayerStats &&) {
    /* XP2 assembly
    0x282b140: mov    rax,QWORD PTR [rsi+0x20]
    0x282b144: mov    QWORD PTR [rdi+0x20],rax
    0x282b148: movups xmm0,XMMWORD PTR [rsi]
    0x282b14b: movups xmm1,XMMWORD PTR [rsi+0x10]
    0x282b14f: movups XMMWORD PTR [rdi+0x10],xmm1
    0x282b153: movups XMMWORD PTR [rdi],xmm0
    0x282b156: add    rdi,0x28
    0x282b15a: add    rsi,0x28
    0x282b15e: jmp    1e90ba0 <eastl::vector<GameCore::UnitTypes, eastl::allocator>::vector(eastl::vector<GameCore::UnitTypes, eastl::allocator>&&)@plt>
    */
    throw "TODO: reconstruct 0x282b140";
}
// XP2 pending 0x282b510
GameCore::Barbarian::Instance::ClanPlayerStats & c6::ClanPlayerStats::operator=(GameCore::Barbarian::Instance::ClanPlayerStats &&) {
    /* XP2 assembly
    0x282b510: push   rbx
    0x282b511: mov    rbx,rdi
    0x282b514: mov    rax,QWORD PTR [rsi+0x20]
    0x282b518: mov    QWORD PTR [rbx+0x20],rax
    0x282b51c: movups xmm0,XMMWORD PTR [rsi]
    0x282b51f: movups xmm1,XMMWORD PTR [rsi+0x10]
    0x282b523: movups XMMWORD PTR [rbx+0x10],xmm1
    0x282b527: movups XMMWORD PTR [rbx],xmm0
    0x282b52a: lea    rdi,[rbx+0x28]
    0x282b52e: add    rsi,0x28
    0x282b532: call   1f58700 <eastl::vector<GameCore::UnitTypes, eastl::allocator>::operator=(eastl::vector<GameCore::UnitTypes, eastl::allocator>&&)@plt>
    0x282b537: mov    rax,rbx
    0x282b53a: pop    rbx
    0x282b53b: ret
    */
    throw "TODO: reconstruct 0x282b510";
}
// XP2 pending 0x2829cf0
AutoVariableString c6::ClanPlayerStats::toString() const {
    /* XP2 assembly
    0x2829cf0: push   rbp
    0x2829cf1: push   r15
    0x2829cf3: push   r14
    0x2829cf5: push   r13
    0x2829cf7: push   r12
    0x2829cf9: push   rbx
    0x2829cfa: sub    rsp,0x28
    0x2829cfe: mov    rbx,rsi
    0x2829d01: mov    r14,rdi
    0x2829d04: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2829d09: mov    esi,0x100
    0x2829d0e: mov    rdi,r14
    0x2829d11: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2829d16: mov    eax,DWORD PTR [rbx]
    0x2829d18: mov    DWORD PTR [rsp+0xc],eax
    0x2829d1c: mov    r12d,DWORD PTR [rbx+0x4]
    0x2829d20: mov    r13d,DWORD PTR [rbx+0x8]
    0x2829d24: mov    ebp,DWORD PTR [rbx+0xc]
    0x2829d27: mov    eax,DWORD PTR [rbx+0x10]
    0x2829d2a: mov    QWORD PTR [rsp+0x20],rax
    0x2829d2f: lea    rdi,[rbx+0x28]
    0x2829d33: call   1eefee0 <eastl::vector<GameCore::UnitTypes, eastl::allocator>::size() const@plt>
    0x2829d38: mov    QWORD PTR [rsp+0x18],rax
    0x2829d3d: mov    eax,DWORD PTR [rbx+0x14]
    0x2829d40: mov    QWORD PTR [rsp+0x10],rax
    0x2829d45: mov    r10d,DWORD PTR [rbx+0x18]
    0x2829d49: mov    r11d,DWORD PTR [rbx+0x1c]
    0x2829d4d: mov    r15d,DWORD PTR [rbx+0x20]
    0x2829d51: mov    ebx,DWORD PTR [rbx+0x24]
    0x2829d54: sub    rsp,0x8
    0x2829d58: lea    rsi,[rip+0x6efb8c]        # 2f198eb <typeinfo name for GameCore::Barbarian::Instance::RecalculateLocalFoodYield()::$_2+0x2db>
    0x2829d5f: mov    eax,0x0
    0x2829d64: mov    rdi,r14
    0x2829d67: mov    edx,DWORD PTR [rsp+0x14]
    0x2829d6b: mov    ecx,r12d
    0x2829d6e: mov    r8d,r13d
    0x2829d71: mov    r9d,ebp
    0x2829d74: push   rbx
    0x2829d75: push   r15
    0x2829d77: push   r11
    0x2829d79: push   r10
    0x2829d7b: push   QWORD PTR [rsp+0x38]
    0x2829d7f: push   QWORD PTR [rsp+0x48]
    0x2829d83: push   QWORD PTR [rsp+0x58]
    0x2829d87: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2829d8c: add    rsp,0x40
    0x2829d90: mov    rax,r14
    0x2829d93: add    rsp,0x28
    0x2829d97: pop    rbx
    0x2829d98: pop    r12
    0x2829d9a: pop    r13
    0x2829d9c: pop    r14
    0x2829d9e: pop    r15
    0x2829da0: pop    rbp
    0x2829da1: ret
    0x2829da2: mov    rbx,rax
    0x2829da5: mov    rdi,r14
    0x2829da8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2829dad: mov    rdi,rbx
    0x2829db0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2829cf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Barbarian::Manager
// XP2 pending 0x28332c0
c6::BarbarianManager::~BarbarianManager() {
    /* XP2 assembly
    0x28332c0: push   rbx
    0x28332c1: mov    rbx,rdi
    0x28332c4: mov    rax,QWORD PTR [rip+0x12e268d]        # 3b15958 <vtable for GameCore::Barbarian::Manager+0x5ae08>
    0x28332cb: add    rax,0x10
    0x28332cf: mov    QWORD PTR [rbx],rax
    0x28332d2: lea    rdi,[rbx+0x3a0]
    0x28332d9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x28332de: lea    rdi,[rbx+0x390]
    0x28332e5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x28332ea: lea    rdi,[rbx+0x380]
    0x28332f1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x28332f6: lea    rdi,[rbx+0x370]
    0x28332fd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2833302: lea    rdi,[rbx+0x360]
    0x2833309: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283330e: lea    rdi,[rbx+0x350]
    0x2833315: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283331a: lea    rdi,[rbx+0x340]
    0x2833321: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2833326: lea    rdi,[rbx+0x330]
    0x283332d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2833332: lea    rdi,[rbx+0x320]
    0x2833339: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283333e: lea    rdi,[rbx+0x308]
    0x2833345: call   1f14ab0 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x283334a: lea    rdi,[rbx+0x1f0]
    0x2833351: call   1f61b50 <FAutoVariable<GameCore::Barbarian::ClansManager, GameCore::Barbarian::Manager>::~FAutoVariable()@plt>
    0x2833356: lea    rdi,[rbx+0x1c0]
    0x283335d: call   1f4c7d0 <FAutoVariable<eastl::vector<GameCore::Barbarian::CampLocation, eastl::allocator>, GameCore::Barbarian::Manager>::~FAutoVariable()@plt>
    0x2833362: lea    rdi,[rbx+0x198]
    0x2833369: call   1eca1b0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Barbarian::Manager>::~FAutoVariable()@plt>
    0x283336e: lea    rdi,[rbx+0x170]
    0x2833375: call   1e54710 <FAutoVariable<Types::Vector<GameCore::Barbarian::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Barbarian::Manager>::~FAutoVariable()@plt>
    0x283337a: lea    rdi,[rbx+0x158]
    0x2833381: call   1f9b1b0 <FAutoVariable<bool, GameCore::Barbarian::Manager>::~FAutoVariable()@plt>
    0x2833386: lea    rdi,[rbx+0x130]
    0x283338d: call   1e471a0 <FAutoVariable<Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Barbarian::Manager>::~FAutoVariable()@plt>
    0x2833392: lea    rdi,[rbx+0x118]
    0x2833399: call   1f55a10 <FAutoVariable<GameCore::ImprovementTypes, GameCore::Barbarian::Manager>::~FAutoVariable()@plt>
    0x283339e: lea    rdi,[rbx+0x100]
    0x28333a5: call   1f44ae0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::Barbarian::Manager>::~FAutoVariable()@plt>
    0x28333aa: lea    rdi,[rbx+0xe8]
    0x28333b1: call   1f66c00 <FAutoVariable<unsigned int, GameCore::Barbarian::Manager>::~FAutoVariable()@plt>
    0x28333b6: lea    rdi,[rbx+0xd0]
    0x28333bd: call   1f66c00 <FAutoVariable<unsigned int, GameCore::Barbarian::Manager>::~FAutoVariable()@plt>
    0x28333c2: lea    rdi,[rbx+0xb8]
    0x28333c9: call   1f66c00 <FAutoVariable<unsigned int, GameCore::Barbarian::Manager>::~FAutoVariable()@plt>
    0x28333ce: lea    rdi,[rbx+0x18]
    0x28333d2: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x28333d7: mov    rdi,rbx
    0x28333da: pop    rbx
    0x28333db: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    throw "TODO: reconstruct 0x28332c0";
}
// XP2 pending 0x28333e0
c6::BarbarianManager::~BarbarianManager() {
    /* XP2 assembly
    0x28333e0: push   rbx
    0x28333e1: mov    rbx,rdi
    0x28333e4: call   1e89980 <GameCore::Barbarian::Manager::~Manager()@plt>
    0x28333e9: mov    rdi,rbx
    0x28333ec: pop    rbx
    0x28333ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x28333e0";
}
// XP2 pending 0x282ea30
void c6::BarbarianManager::AdjustForceNeeded(int tribe, uint & numMelee, uint & numRanged, uint & numSiege, uint & numSupport, GameCore::HandicapTypes handicap, bool raidingForce) const {
    /* XP2 assembly
    0x282ea30: push   rbp
    0x282ea31: push   r15
    0x282ea33: push   r14
    0x282ea35: push   r13
    0x282ea37: push   r12
    0x282ea39: push   rbx
    0x282ea3a: push   rax
    0x282ea3b: mov    r14,r9
    0x282ea3e: mov    r15,r8
    0x282ea41: mov    r12,rcx
    0x282ea44: mov    r13,rdx
    0x282ea47: mov    ebp,esi
    0x282ea49: mov    rbx,rdi
    0x282ea4c: test   ebp,ebp
    0x282ea4e: js     282ea8f
    0x282ea50: add    rbx,0x180
    0x282ea57: mov    rdi,rbx
    0x282ea5a: call   1ee6ed0 <Types::Vector<GameCore::Barbarian::Instance, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x282ea5f: cmp    eax,ebp
    0x282ea61: jle    282ea8f
    0x282ea63: movsxd rsi,ebp
    0x282ea66: mov    rdi,rbx
    0x282ea69: call   1eea3b0 <Types::Vector<GameCore::Barbarian::Instance, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x282ea6e: movzx  ecx,BYTE PTR [rsp+0x48]
    0x282ea73: mov    DWORD PTR [rsp],ecx
    0x282ea76: mov    rdi,rax
    0x282ea79: mov    rsi,r13
    0x282ea7c: mov    rdx,r12
    0x282ea7f: mov    rcx,r15
    0x282ea82: mov    r8,r14
    0x282ea85: mov    r9d,DWORD PTR [rsp+0x40]
    0x282ea8a: call   1f31b90 <GameCore::Barbarian::Instance::AdjustForceNeeded(unsigned int&, unsigned int&, unsigned int&, unsigned int&, GameCore::HandicapTypes, bool) const@plt>
    0x282ea8f: add    rsp,0x8
    0x282ea93: pop    rbx
    0x282ea94: pop    r12
    0x282ea96: pop    r13
    0x282ea98: pop    r14
    0x282ea9a: pop    r15
    0x282ea9c: pop    rbp
    0x282ea9d: ret
    */
    throw "TODO: reconstruct 0x282ea30";
}
// XP2 pending 0x282eb00
GameCore::Definition::BarbarianAttackForceReference c6::BarbarianManager::GetAttackForceForTribe(int tribe, GameCore::HandicapTypes targetHandicap, bool raidingForce) const {
    /* XP2 assembly
    0x282eb00: push   rbp
    0x282eb01: push   r15
    0x282eb03: push   r14
    0x282eb05: push   rbx
    0x282eb06: push   rax
    0x282eb07: mov    r15d,ecx
    0x282eb0a: mov    r14d,edx
    0x282eb0d: mov    ebp,esi
    0x282eb0f: mov    rbx,rdi
    0x282eb12: test   ebp,ebp
    0x282eb14: js     282eb4d
    0x282eb16: add    rbx,0x180
    0x282eb1d: mov    rdi,rbx
    0x282eb20: call   1ee6ed0 <Types::Vector<GameCore::Barbarian::Instance, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x282eb25: cmp    eax,ebp
    0x282eb27: jle    282eb4d
    0x282eb29: movsxd rsi,ebp
    0x282eb2c: mov    rdi,rbx
    0x282eb2f: call   1eea3b0 <Types::Vector<GameCore::Barbarian::Instance, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x282eb34: movzx  edx,r15b
    0x282eb38: mov    rdi,rax
    0x282eb3b: mov    esi,r14d
    0x282eb3e: add    rsp,0x8
    0x282eb42: pop    rbx
    0x282eb43: pop    r14
    0x282eb45: pop    r15
    0x282eb47: pop    rbp
    0x282eb48: jmp    1f8be50 <GameCore::Barbarian::Instance::GetAttackForceForTribe(GameCore::HandicapTypes, bool) const@plt>
    0x282eb4d: xor    eax,eax
    0x282eb4f: add    rsp,0x8
    0x282eb53: pop    rbx
    0x282eb54: pop    r14
    0x282eb56: pop    r15
    0x282eb58: pop    rbp
    0x282eb59: ret
    */
    throw "TODO: reconstruct 0x282eb00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::FreeCities::Instance
// XP2 pending 0x29507b0
c6::FreeCity::~FreeCity() {
    /* XP2 assembly
    0x29507b0: push   rbx
    0x29507b1: mov    rbx,rdi
    0x29507b4: lea    rdi,[rbx+0x48]
    0x29507b8: call   1f76770 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void>::~IndexList()@plt>
    0x29507bd: lea    rdi,[rbx+0x28]
    0x29507c1: call   1e6e060 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>::~IndexList()@plt>
    0x29507c6: mov    rdi,rbx
    0x29507c9: pop    rbx
    0x29507ca: jmp    1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    */
    throw "TODO: reconstruct 0x29507b0";
}
// XP2 pending 0x2cb2690
int c6::FreeCity::GetIndex() const {
    /* XP2 assembly
    0x2cb2690: mov    eax,DWORD PTR [rdi+0x8]
    0x2cb2693: ret
    */
    throw "TODO: reconstruct 0x2cb2690";
}
// XP2 pending 0x2cb2630
const GameCore::PlotCoord & c6::FreeCity::GetLocation() const {
    /* XP2 assembly
    0x2cb2630: lea    rax,[rdi+0xc]
    0x2cb2634: ret
    */
    throw "TODO: reconstruct 0x2cb2630";
}
// XP2 pending 0x2cb26a0
int c6::FreeCity::GetX() const {
    /* XP2 assembly
    0x2cb26a0: mov    eax,DWORD PTR [rdi+0xc]
    0x2cb26a3: ret
    */
    throw "TODO: reconstruct 0x2cb26a0";
}
// XP2 pending 0x2cb26b0
int c6::FreeCity::GetY() const {
    /* XP2 assembly
    0x2cb26b0: mov    eax,DWORD PTR [rdi+0x10]
    0x2cb26b3: ret
    */
    throw "TODO: reconstruct 0x2cb26b0";
}
// XP2 pending 0x294bc20
AutoVariableString c6::FreeCity::toString() const {
    /* XP2 assembly
    0x294bc20: push   r14
    0x294bc22: push   rbx
    0x294bc23: push   rax
    0x294bc24: mov    r14,rsi
    0x294bc27: mov    rbx,rdi
    0x294bc2a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x294bc2f: mov    esi,0x100
    0x294bc34: mov    rdi,rbx
    0x294bc37: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x294bc3c: mov    edx,DWORD PTR [r14+0x8]
    0x294bc40: mov    ecx,DWORD PTR [r14+0x1c]
    0x294bc44: lea    rsi,[rip+0x5e946a]        # 2f350b5 <typeinfo name for GameCore::FreeCities::Instance::CreateUnits(char const*, GameCore::PlotCoord const&, int, int)::$_1+0x55>
    0x294bc4b: xor    eax,eax
    0x294bc4d: mov    rdi,rbx
    0x294bc50: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x294bc55: mov    rax,rbx
    0x294bc58: add    rsp,0x8
    0x294bc5c: pop    rbx
    0x294bc5d: pop    r14
    0x294bc5f: ret
    0x294bc60: mov    r14,rax
    0x294bc63: mov    rdi,rbx
    0x294bc66: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x294bc6b: mov    rdi,r14
    0x294bc6e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x294bc20";
}
// XP2 pending 0x294bbc0
void c6::FreeCity::InitializeSignals() {
    /* XP2 assembly
    0x294bbc0: ret
    */
    throw "TODO: reconstruct 0x294bbc0";
}
// XP2 pending 0x294cbd0
bool c6::FreeCity::StartRetaliationBehaviorTree(GameCore::PlayerTypes target) {
    /* XP2 assembly
    0x294cbd0: push   rbp
    0x294cbd1: push   r15
    0x294cbd3: push   r14
    0x294cbd5: push   r12
    0x294cbd7: push   rbx
    0x294cbd8: sub    rsp,0x20
    0x294cbdc: mov    r14d,esi
    0x294cbdf: mov    rbx,rdi
    0x294cbe2: cmp    DWORD PTR [rbx+0x24],0xffffffff
    0x294cbe6: jne    294cbee
    0x294cbe8: cmp    DWORD PTR [rbx+0x20],0xffffffff
    0x294cbec: je     294cbff
    0x294cbee: xor    ebp,ebp
    0x294cbf0: mov    eax,ebp
    0x294cbf2: add    rsp,0x20
    0x294cbf6: pop    rbx
    0x294cbf7: pop    r12
    0x294cbf9: pop    r14
    0x294cbfb: pop    r15
    0x294cbfd: pop    rbp
    0x294cbfe: ret
    0x294cbff: mov    rdi,rbx
    0x294cc02: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x294cc07: mov    rdi,rax
    0x294cc0a: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x294cc0f: mov    r15,rax
    0x294cc12: lea    rdi,[rip+0x5e8504]        # 2f3511d <typeinfo name for GameCore::FreeCities::Instance::CreateUnits(char const*, GameCore::PlotCoord const&, int, int)::$_1+0xbd>
    0x294cc19: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x294cc1e: mov    r12d,eax
    0x294cc21: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x294cc26: mov    rdi,rax
    0x294cc29: mov    esi,r14d
    0x294cc2c: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x294cc31: mov    rdi,rax
    0x294cc34: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x294cc39: mov    rbp,rax
    0x294cc3c: lea    rdi,[rsp+0x8]
    0x294cc41: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x294cc46: mov    rdi,rbp
    0x294cc49: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x294cc4e: test   eax,eax
    0x294cc50: je     294cc81
    0x294cc52: mov    rdi,rbp
    0x294cc55: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x294cc5a: mov    rdi,rax
    0x294cc5d: call   1f5b8a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::cbegin() const@plt>
    0x294cc62: mov    QWORD PTR [rsp+0x10],rax
    0x294cc67: lea    rdi,[rsp+0x10]
    0x294cc6c: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x294cc71: mov    rdi,rax
    0x294cc74: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x294cc79: mov    rax,QWORD PTR [rax]
    0x294cc7c: mov    QWORD PTR [rsp+0x8],rax
    0x294cc81: lea    rbp,[rsp+0x18]
    0x294cc86: lea    rsi,[rsp+0x8]
    0x294cc8b: mov    rdi,rbp
    0x294cc8e: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x294cc93: mov    ecx,0x1
    0x294cc98: mov    rdi,r15
    0x294cc9b: mov    esi,r12d
    0x294cc9e: mov    rdx,rbp
    0x294cca1: call   1f5b0d0 <GameCore::AI::Military::StartMilitaryOperation(unsigned int, GameCore::PlotCoord, bool)@plt>
    0x294cca6: mov    r15,rax
    0x294cca9: test   r15,r15
    0x294ccac: setne  bpl
    0x294ccb0: je     294cbf0
    0x294ccb6: lea    rdx,[rbx+0xc]
    0x294ccba: lea    rsi,[rsp+0x8]
    0x294ccbf: mov    rdi,r15
    0x294ccc2: call   1efebb0 <GameCore::AI::Operation::Operation::SetTargetAndRallyPoints(GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x294ccc7: mov    rdi,rbx
    0x294ccca: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x294cccf: mov    rdi,rax
    0x294ccd2: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x294ccd7: mov    r12,rax
    0x294ccda: mov    rdi,r15
    0x294ccdd: call   1e654a0 <GameCore::AI::Operation::Operation::GetTreeManagerId() const@plt>
    0x294cce2: mov    rdi,r12
    0x294cce5: mov    esi,eax
    0x294cce7: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x294ccec: mov    r15,rax
    0x294ccef: test   r15,r15
    0x294ccf2: je     294cbf0
    0x294ccf8: mov    r12,rsp
    0x294ccfb: mov    rdi,r12
    0x294ccfe: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x294cd03: mov    edx,DWORD PTR [rbx+0x8]
    0x294cd06: lea    rsi,[rip+0x5e8421]        # 2f3512e <typeinfo name for GameCore::FreeCities::Instance::CreateUnits(char const*, GameCore::PlotCoord const&, int, int)::$_1+0xce>
    0x294cd0d: xor    eax,eax
    0x294cd0f: mov    rdi,r12
    0x294cd12: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x294cd17: mov    rsi,rsp
    0x294cd1a: mov    rdi,r15
    0x294cd1d: call   1eb44c0 <GameCore::AI::BehaviorTree::BehaviorTree::ChangeOwnerName(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x294cd22: mov    rdi,r15
    0x294cd25: call   1e6dd90 <GameCore::AI::BehaviorTree::BehaviorTree::GetTreeId() const@plt>
    0x294cd2a: mov    DWORD PTR [rbx+0x24],eax
    0x294cd2d: mov    DWORD PTR [rbx+0x20],r14d
    0x294cd31: mov    rdi,rsp
    0x294cd34: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x294cd39: jmp    294cbf0
    0x294cd3e: mov    rbx,rax
    0x294cd41: mov    rdi,rsp
    0x294cd44: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x294cd49: mov    rdi,rbx
    0x294cd4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x294cbd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::FreeCities::Manager
// XP2 pending 0x294ede0
c6::FreeCitiesManager::~FreeCitiesManager() {
    /* XP2 assembly
    0x294ede0: push   rbx
    0x294ede1: mov    rbx,rdi
    0x294ede4: mov    rax,QWORD PTR [rip+0x11bccf5]        # 3b0bae0 <vtable for GameCore::FreeCities::Manager+0x44240>
    0x294edeb: add    rax,0x10
    0x294edef: mov    QWORD PTR [rbx],rax
    0x294edf2: lea    rdi,[rbx+0x148]
    0x294edf9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x294edfe: lea    rdi,[rbx+0x138]
    0x294ee05: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x294ee0a: lea    rdi,[rbx+0x128]
    0x294ee11: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x294ee16: lea    rdi,[rbx+0x118]
    0x294ee1d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x294ee22: lea    rdi,[rbx+0x108]
    0x294ee29: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x294ee2e: lea    rdi,[rbx+0xf8]
    0x294ee35: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x294ee3a: lea    rdi,[rbx+0xf0]
    0x294ee41: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x294ee46: lea    rdi,[rbx+0xc8]
    0x294ee4d: call   1e969e0 <FAutoVariable<Types::Vector<GameCore::FreeCities::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::FreeCities::Manager>::~FAutoVariable()@plt>
    0x294ee52: lea    rdi,[rbx+0xb0]
    0x294ee59: call   1e95290 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::FreeCities::Manager>::~FAutoVariable()@plt>
    0x294ee5e: lea    rdi,[rbx+0x18]
    0x294ee62: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x294ee67: mov    rdi,rbx
    0x294ee6a: pop    rbx
    0x294ee6b: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    throw "TODO: reconstruct 0x294ede0";
}
// XP2 pending 0x294ee70
c6::FreeCitiesManager::~FreeCitiesManager() {
    /* XP2 assembly
    0x294ee70: push   rbx
    0x294ee71: mov    rbx,rdi
    0x294ee74: call   1f69740 <GameCore::FreeCities::Manager::~Manager()@plt>
    0x294ee79: mov    rdi,rbx
    0x294ee7c: pop    rbx
    0x294ee7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x294ee70";
}
// XP2 pending 0x294dd90
void c6::FreeCitiesManager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x294dd90: push   r15
    0x294dd92: push   r14
    0x294dd94: push   r12
    0x294dd96: push   rbx
    0x294dd97: sub    rsp,0x38
    0x294dd9b: mov    rbx,rsi
    0x294dd9e: mov    r14,rdi
    0x294dda1: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x294dda6: mov    r15,rax
    0x294dda9: mov    r12,rsp
    0x294ddac: mov    rdi,r12
    0x294ddaf: mov    rsi,rbx
    0x294ddb2: call   1efb520 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()> const&)@plt>
    0x294ddb7: mov    rdi,r15
    0x294ddba: mov    rsi,r14
    0x294ddbd: mov    rdx,r12
    0x294ddc0: call   1eac6d0 <GameCore::Game::Instance::RegisterComponent(char const*, std::__1::function<GameCore::Game::Component::IInstance* ()>)@plt>
    0x294ddc5: mov    rcx,QWORD PTR [rip+0x11bba6c]        # 3b09838 <GameCore::FreeCities::Manager::ms_uiComponentIndex-0xf6bfc>
    0x294ddcc: mov    DWORD PTR [rcx],eax
    0x294ddce: mov    rdi,rsp
    0x294ddd1: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x294ddd6: mov    rdi,r14
    0x294ddd9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x294ddde: mov    rcx,QWORD PTR [rip+0x11cb3db]        # 3b191c0 <GameCore::FreeCities::Manager::ms_uiComponentID-0xec248>
    0x294dde5: mov    DWORD PTR [rcx],eax
    0x294dde7: add    rsp,0x38
    0x294ddeb: pop    rbx
    0x294ddec: pop    r12
    0x294ddee: pop    r14
    0x294ddf0: pop    r15
    0x294ddf2: ret
    0x294ddf3: mov    rbx,rax
    0x294ddf6: mov    rdi,rsp
    0x294ddf9: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x294ddfe: mov    rdi,rbx
    0x294de01: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x294dd90";
}
// XP2 pending 0x294de10
GameCore::FreeCities::Manager * c6::FreeCitiesManager::CreateComponent() {
    /* XP2 assembly
    0x294de10: push   rbp
    0x294de11: push   r14
    0x294de13: push   rbx
    0x294de14: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x294de19: mov    ebp,eax
    0x294de1b: lea    rdx,[rip+0x5e7319]        # 2f3513b <typeinfo name for GameCore::FreeCities::Instance::CreateUnits(char const*, GameCore::PlotCoord const&, int, int)::$_1+0xdb>
    0x294de22: mov    edi,0x158
    0x294de27: mov    ecx,0x49
    0x294de2c: mov    r8d,0x33
    0x294de32: xor    r9d,r9d
    0x294de35: mov    esi,ebp
    0x294de37: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x294de3c: mov    rbx,rax
    0x294de3f: mov    rdi,rbx
    0x294de42: call   1ead7f0 <GameCore::FreeCities::Manager::Manager()@plt>
    0x294de47: mov    rax,rbx
    0x294de4a: pop    rbx
    0x294de4b: pop    r14
    0x294de4d: pop    rbp
    0x294de4e: ret
    0x294de4f: mov    r14,rax
    0x294de52: lea    rdx,[rip+0x5e72e2]        # 2f3513b <typeinfo name for GameCore::FreeCities::Instance::CreateUnits(char const*, GameCore::PlotCoord const&, int, int)::$_1+0xdb>
    0x294de59: mov    ecx,0x49
    0x294de5e: mov    r8d,0x33
    0x294de64: xor    r9d,r9d
    0x294de67: mov    rdi,rbx
    0x294de6a: mov    esi,ebp
    0x294de6c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x294de71: mov    rdi,r14
    0x294de74: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x294de10";
}
// XP2 pending 0x2cead50
const GameCore::Player::Instance & c6::FreeCitiesManager::GetPlayer() const {
    /* XP2 assembly
    0x2cead50: add    rdi,0xf0
    0x2cead57: jmp    1f17a90 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*() const@plt>
    */
    throw "TODO: reconstruct 0x2cead50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Barbarian::ClansManager
// XP2 pending 0x283b040
c6::Clans::~Clans() {
    /* XP2 assembly
    0x283b040: push   rbx
    0x283b041: mov    rbx,rdi
    0x283b044: mov    rax,QWORD PTR [rip+0x12e69f5]        # 3b21a40 <vtable for GameCore::Barbarian::ClansManager+0x78d80>
    0x283b04b: add    rax,0x10
    0x283b04f: mov    QWORD PTR [rbx],rax
    0x283b052: lea    rdi,[rbx+0xe0]
    0x283b059: call   1ee7020 <eastl::vector<GameCore::Barbarian::UniqueUnitClaimData, eastl::allocator>::~vector()@plt>
    0x283b05e: lea    rdi,[rbx+0xd8]
    0x283b065: call   1ed2c30 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::~ParentPtr()@plt>
    0x283b06a: lea    rdi,[rbx+0xc8]
    0x283b071: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b076: lea    rdi,[rbx+0xb8]
    0x283b07d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b082: lea    rdi,[rbx+0xa8]
    0x283b089: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b08e: lea    rdi,[rbx+0x98]
    0x283b095: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b09a: lea    rdi,[rbx+0x88]
    0x283b0a1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b0a6: lea    rdi,[rbx+0x78]
    0x283b0aa: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b0af: lea    rdi,[rbx+0x68]
    0x283b0b3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b0b8: lea    rdi,[rbx+0x58]
    0x283b0bc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b0c1: lea    rdi,[rbx+0x48]
    0x283b0c5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b0ca: lea    rdi,[rbx+0x38]
    0x283b0ce: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b0d3: lea    rdi,[rbx+0x28]
    0x283b0d7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b0dc: lea    rdi,[rbx+0x18]
    0x283b0e0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x283b0e5: add    rbx,0x8
    0x283b0e9: mov    rdi,rbx
    0x283b0ec: pop    rbx
    0x283b0ed: jmp    1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    */
    throw "TODO: reconstruct 0x283b040";
}
// XP2 pending 0x283b160
GameCore::Barbarian::ClansManager & c6::Clans::operator=(GameCore::Barbarian::ClansManager &&) {
    /* XP2 assembly
    0x283b160: push   r14
    0x283b162: push   rbx
    0x283b163: push   rax
    0x283b164: mov    r14,rsi
    0x283b167: mov    rbx,rdi
    0x283b16a: lea    rdi,[rbx+0x8]
    0x283b16e: lea    rsi,[r14+0x8]
    0x283b172: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b177: lea    rdi,[rbx+0x18]
    0x283b17b: lea    rsi,[r14+0x18]
    0x283b17f: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b184: lea    rdi,[rbx+0x28]
    0x283b188: lea    rsi,[r14+0x28]
    0x283b18c: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b191: lea    rdi,[rbx+0x38]
    0x283b195: lea    rsi,[r14+0x38]
    0x283b199: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b19e: lea    rdi,[rbx+0x48]
    0x283b1a2: lea    rsi,[r14+0x48]
    0x283b1a6: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b1ab: lea    rdi,[rbx+0x58]
    0x283b1af: lea    rsi,[r14+0x58]
    0x283b1b3: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b1b8: lea    rdi,[rbx+0x68]
    0x283b1bc: lea    rsi,[r14+0x68]
    0x283b1c0: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b1c5: lea    rdi,[rbx+0x78]
    0x283b1c9: lea    rsi,[r14+0x78]
    0x283b1cd: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b1d2: lea    rdi,[rbx+0x88]
    0x283b1d9: lea    rsi,[r14+0x88]
    0x283b1e0: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b1e5: lea    rdi,[rbx+0x98]
    0x283b1ec: lea    rsi,[r14+0x98]
    0x283b1f3: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b1f8: lea    rdi,[rbx+0xa8]
    0x283b1ff: lea    rsi,[r14+0xa8]
    0x283b206: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b20b: lea    rdi,[rbx+0xb8]
    0x283b212: lea    rsi,[r14+0xb8]
    0x283b219: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b21e: lea    rdi,[rbx+0xc8]
    0x283b225: lea    rsi,[r14+0xc8]
    0x283b22c: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x283b231: lea    rdi,[rbx+0xd8]
    0x283b238: lea    rsi,[r14+0xd8]
    0x283b23f: call   1f18f70 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::operator=(GameCore::ParentPtr<GameCore::Barbarian::Manager> const&)@plt>
    0x283b244: lea    rdi,[rbx+0xe0]
    0x283b24b: lea    rsi,[r14+0xe0]
    0x283b252: call   1edbda0 <eastl::vector<GameCore::Barbarian::UniqueUnitClaimData, eastl::allocator>::operator=(eastl::vector<GameCore::Barbarian::UniqueUnitClaimData, eastl::allocator>&&)@plt>
    0x283b257: mov    rax,QWORD PTR [r14+0x100]
    0x283b25e: mov    QWORD PTR [rbx+0x100],rax
    0x283b265: mov    rax,rbx
    0x283b268: add    rsp,0x8
    0x283b26c: pop    rbx
    0x283b26d: pop    r14
    0x283b26f: ret
    */
    throw "TODO: reconstruct 0x283b160";
}
// XP2 pending 0x2636e20
c6::Clans::Clans() {
    /* XP2 assembly
    0x2636e20: push   rbp
    0x2636e21: push   r15
    0x2636e23: push   r14
    0x2636e25: push   r13
    0x2636e27: push   r12
    0x2636e29: push   rbx
    0x2636e2a: sub    rsp,0x58
    0x2636e2e: mov    r12,rdi
    0x2636e31: mov    rax,QWORD PTR [rip+0x14eac08]        # 3b21a40 <vtable for GameCore::Barbarian::ClansManager+0x78d80>
    0x2636e38: add    rax,0x10
    0x2636e3c: mov    QWORD PTR [r12],rax
    0x2636e40: lea    rdi,[r12+0x8]
    0x2636e45: mov    QWORD PTR [rsp+0x50],rdi
    0x2636e4a: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636e4f: lea    r14,[r12+0x18]
    0x2636e54: mov    rdi,r14
    0x2636e57: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636e5c: lea    r13,[r12+0x28]
    0x2636e61: mov    rdi,r13
    0x2636e64: mov    QWORD PTR [rsp+0x48],r14
    0x2636e69: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636e6e: lea    r15,[r12+0x38]
    0x2636e73: mov    rdi,r15
    0x2636e76: mov    QWORD PTR [rsp+0x40],r13
    0x2636e7b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636e80: lea    rbx,[r12+0x48]
    0x2636e85: mov    rdi,rbx
    0x2636e88: mov    QWORD PTR [rsp+0x38],r15
    0x2636e8d: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636e92: lea    rbp,[r12+0x58]
    0x2636e97: mov    rdi,rbp
    0x2636e9a: mov    QWORD PTR [rsp+0x30],rbx
    0x2636e9f: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636ea4: lea    rdi,[r12+0x68]
    0x2636ea9: mov    QWORD PTR [rsp+0x20],rdi
    0x2636eae: mov    QWORD PTR [rsp+0x28],rbp
    0x2636eb3: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636eb8: lea    rdi,[r12+0x78]
    0x2636ebd: mov    QWORD PTR [rsp+0x18],rdi
    0x2636ec2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636ec7: lea    r14,[r12+0x88]
    0x2636ecf: mov    rdi,r14
    0x2636ed2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636ed7: lea    rbp,[r12+0x98]
    0x2636edf: mov    rdi,rbp
    0x2636ee2: mov    QWORD PTR [rsp+0x10],r14
    0x2636ee7: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636eec: lea    rbx,[r12+0xa8]
    0x2636ef4: mov    rdi,rbx
    0x2636ef7: mov    QWORD PTR [rsp+0x8],rbp
    0x2636efc: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636f01: mov    QWORD PTR [rsp],rbx
    0x2636f05: lea    r14,[r12+0xb8]
    0x2636f0d: mov    rdi,r14
    0x2636f10: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636f15: lea    r15,[r12+0xc8]
    0x2636f1d: mov    rdi,r15
    0x2636f20: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2636f25: lea    r13,[r12+0xd8]
    0x2636f2d: mov    rdi,r13
    0x2636f30: call   1f8d7c0 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::ParentPtr()@plt>
    0x2636f35: add    r12,0xe0
    0x2636f3c: mov    rdi,r12
    0x2636f3f: call   1f29480 <eastl::vector<GameCore::Barbarian::UniqueUnitClaimData, eastl::allocator>::vector()@plt>
    0x2636f44: add    rsp,0x58
    0x2636f48: pop    rbx
    0x2636f49: pop    r12
    0x2636f4b: pop    r13
    0x2636f4d: pop    r14
    0x2636f4f: pop    r15
    0x2636f51: pop    rbp
    0x2636f52: ret
    0x2636f53: mov    rbx,rax
    0x2636f56: mov    rdi,r13
    0x2636f59: call   1ed2c30 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::~ParentPtr()@plt>
    0x2636f5e: mov    rdi,r15
    0x2636f61: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636f66: jmp    2636f6b
    0x2636f68: mov    rbx,rax
    0x2636f6b: mov    rdi,r14
    0x2636f6e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636f73: jmp    2636f78
    0x2636f75: mov    rbx,rax
    0x2636f78: mov    rdi,QWORD PTR [rsp]
    0x2636f7c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636f81: jmp    2636f86
    0x2636f83: mov    rbx,rax
    0x2636f86: mov    rdi,QWORD PTR [rsp+0x8]
    0x2636f8b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636f90: jmp    2636f95
    0x2636f92: mov    rbx,rax
    0x2636f95: mov    rdi,QWORD PTR [rsp+0x10]
    0x2636f9a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636f9f: mov    rdi,QWORD PTR [rsp+0x18]
    0x2636fa4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636fa9: mov    rdi,QWORD PTR [rsp+0x20]
    0x2636fae: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636fb3: mov    rdi,QWORD PTR [rsp+0x28]
    0x2636fb8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636fbd: mov    rdi,QWORD PTR [rsp+0x30]
    0x2636fc2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636fc7: mov    rdi,QWORD PTR [rsp+0x38]
    0x2636fcc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636fd1: mov    rdi,QWORD PTR [rsp+0x40]
    0x2636fd6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636fdb: mov    rdi,QWORD PTR [rsp+0x48]
    0x2636fe0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636fe5: mov    rdi,QWORD PTR [rsp+0x50]
    0x2636fea: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2636fef: mov    rdi,rbx
    0x2636ff2: call   1f76d40 <_Unwind_Resume@plt>
    0x2636ff7: mov    rbx,rax
    0x2636ffa: jmp    2636f9f
    0x2636ffc: mov    rbx,rax
    0x2636fff: jmp    2636fa9
    0x2637001: mov    rbx,rax
    0x2637004: jmp    2636fb3
    0x2637006: mov    rbx,rax
    0x2637009: jmp    2636fbd
    0x263700b: mov    rbx,rax
    0x263700e: jmp    2636fc7
    0x2637010: mov    rbx,rax
    0x2637013: jmp    2636fd1
    0x2637015: mov    rbx,rax
    0x2637018: jmp    2636fdb
    0x263701a: mov    rbx,rax
    0x263701d: jmp    2636fe5
    */
    throw "TODO: reconstruct 0x2636e20";
}
// XP2 pending 0x263c5c0
void c6::Clans::LogEvent(int iTribeIndex, String::Basic sEvent) {
    /* XP2 assembly
    0x263c5c0: push   rbp
    0x263c5c1: push   r15
    0x263c5c3: push   r14
    0x263c5c5: push   r13
    0x263c5c7: push   r12
    0x263c5c9: push   rbx
    0x263c5ca: sub    rsp,0x88
    0x263c5d1: mov    r14,rdx
    0x263c5d4: mov    r12d,esi
    0x263c5d7: mov    rbp,rdi
    0x263c5da: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x263c5df: mov    rcx,QWORD PTR [rax]
    0x263c5e2: mov    esi,0xcd7a5a71
    0x263c5e7: mov    rdi,rax
    0x263c5ea: call   QWORD PTR [rcx+0x48]
    0x263c5ed: mov    rbx,rax
    0x263c5f0: test   rbx,rbx
    0x263c5f3: je     263c6d4
    0x263c5f9: mov    rax,QWORD PTR [rbx]
    0x263c5fc: mov    rdi,rbx
    0x263c5ff: call   QWORD PTR [rax+0x38]
    0x263c602: test   al,al
    0x263c604: je     263c6d4
    0x263c60a: add    rbp,0xd8
    0x263c611: mov    rdi,rbp
    0x263c614: call   1f70d10 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::operator->()@plt>
    0x263c619: mov    rdi,rax
    0x263c61c: mov    esi,r12d
    0x263c61f: call   1ed9b60 <GameCore::Barbarian::Manager::GetTribe(int)@plt>
    0x263c624: mov    rdi,rax
    0x263c627: call   1f95550 <GameCore::Barbarian::Instance::GetTribeNameReference() const@plt>
    0x263c62c: test   rax,rax
    0x263c62f: je     263c63e
    0x263c631: mov    rdi,rax
    0x263c634: call   1e3b520 <GameCore::Definition::BarbarianTribeName::GetTribeDisplayName() const@plt>
    0x263c639: mov    rbp,rax
    0x263c63c: jmp    263c645
    0x263c63e: lea    rbp,[rip+0x8b0808]        # 2eece4d <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x5ed>
    0x263c645: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x263c64a: mov    rdi,rax
    0x263c64d: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x263c652: mov    r15d,eax
    0x263c655: lea    rsi,[rip+0x7c06f6]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x263c65c: mov    rdi,rsp
    0x263c65f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x263c664: lea    rdi,[rsp+0x8]
    0x263c669: mov    rsi,rbp
    0x263c66c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x263c671: lea    rdi,[rsp+0x8]
    0x263c676: call   1e68110 <Localization::String::toUTF8()@plt>
    0x263c67b: mov    r13,rax
    0x263c67e: mov    rdi,r14
    0x263c681: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x263c686: mov    rbp,rax
    0x263c689: lea    rsi,[rip+0x8b07cb]        # 2eece5b <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x5fb>
    0x263c690: mov    rdi,rsp
    0x263c693: xor    eax,eax
    0x263c695: mov    edx,r15d
    0x263c698: mov    ecx,r12d
    0x263c69b: mov    r8,r13
    0x263c69e: mov    r9,rbp
    0x263c6a1: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x263c6a6: lea    rdi,[rsp+0x8]
    0x263c6ab: call   1e2f960 <Localization::String::~String()@plt>
    0x263c6b0: mov    rax,QWORD PTR [rbx]
    0x263c6b3: mov    rbp,QWORD PTR [rax+0x20]
    0x263c6b7: mov    rdi,rsp
    0x263c6ba: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x263c6bf: mov    rcx,rax
    0x263c6c2: xor    eax,eax
    0x263c6c4: mov    rdi,rbx
    0x263c6c7: mov    rsi,rcx
    0x263c6ca: call   rbp
    0x263c6cc: mov    rdi,rsp
    0x263c6cf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263c6d4: add    rsp,0x88
    0x263c6db: pop    rbx
    0x263c6dc: pop    r12
    0x263c6de: pop    r13
    0x263c6e0: pop    r14
    0x263c6e2: pop    r15
    0x263c6e4: pop    rbp
    0x263c6e5: ret
    0x263c6e6: jmp    263c6e8
    0x263c6e8: mov    rbx,rax
    0x263c6eb: jmp    263c6fa
    0x263c6ed: mov    rbx,rax
    0x263c6f0: lea    rdi,[rsp+0x8]
    0x263c6f5: call   1e2f960 <Localization::String::~String()@plt>
    0x263c6fa: mov    rdi,rsp
    0x263c6fd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263c702: mov    rdi,rbx
    0x263c705: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x263c5c0";
}
// XP2 pending 0x2638c40
GameCore::BarbarianTribeTypes c6::Clans::SelectTribeTypeForPlot(GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2638c40: push   rbp
    0x2638c41: push   r15
    0x2638c43: push   r14
    0x2638c45: push   r13
    0x2638c47: push   r12
    0x2638c49: push   rbx
    0x2638c4a: sub    rsp,0x48
    0x2638c4e: mov    r14,rsi
    0x2638c51: mov    r15,rdi
    0x2638c54: test   r14,r14
    0x2638c57: je     2638d2b
    0x2638c5d: lea    rdi,[rsp+0x18]
    0x2638c62: call   1f17850 <GameCore::Utilities::WeightedVector<int, 1>::WeightedVector()@plt>
    0x2638c67: call   1f29f90 <GameCore::Definitions::GetBarbarianTribeDefinitions()@plt>
    0x2638c6c: mov    rbp,rax
    0x2638c6f: mov    rdi,rbp
    0x2638c72: call   1eb7c20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::begin() const@plt>
    0x2638c77: mov    rbx,rax
    0x2638c7a: mov    rdi,rbp
    0x2638c7d: call   1f85110 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::end() const@plt>
    0x2638c82: mov    r12,rax
    0x2638c85: cmp    rbx,r12
    0x2638c88: je     2638cf0
    0x2638c8a: add    r15,0xd8
    0x2638c91: mov    rbp,rsp
    0x2638c94: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2638ca0: mov    rdi,QWORD PTR [rbx]
    0x2638ca3: call   1f77890 <GameCore::Definition::BarbarianTribe::GetCollectionIndex() const@plt>
    0x2638ca8: mov    r13d,eax
    0x2638cab: mov    rdi,r15
    0x2638cae: call   1e1c470 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::operator->() const@plt>
    0x2638cb3: xor    edx,edx
    0x2638cb5: mov    rdi,rax
    0x2638cb8: mov    esi,r13d
    0x2638cbb: call   1edaaa0 <GameCore::Barbarian::Manager::FindTribeOfType(GameCore::BarbarianTribeTypes, bool) const@plt>
    0x2638cc0: cmp    eax,0xffffffff
    0x2638cc3: je     2638ce7
    0x2638cc5: mov    esi,r13d
    0x2638cc8: mov    rdx,r14
    0x2638ccb: call   1ea22d0 <GameCore::Barbarian::ClansManager::GetTribePriorityForPlot(GameCore::BarbarianTribeTypes, GameCore::Map::Plot::Instance*) const@plt>
    0x2638cd0: test   eax,eax
    0x2638cd2: jle    2638ce7
    0x2638cd4: mov    DWORD PTR [rsp],r13d
    0x2638cd8: lea    rdi,[rsp+0x18]
    0x2638cdd: mov    rsi,rbp
    0x2638ce0: mov    edx,eax
    0x2638ce2: call   1f68ea0 <GameCore::Utilities::WeightedVector<int, 1>::push_back(int const&, int)@plt>
    0x2638ce7: add    rbx,0x8
    0x2638ceb: cmp    r12,rbx
    0x2638cee: jne    2638ca0
    0x2638cf0: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2638cf5: mov    rdx,QWORD PTR [rip+0x14e394c]        # 3b1c648 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)+0x1b37408>
    0x2638cfc: mov    rdi,rsp
    0x2638cff: xor    ecx,ecx
    0x2638d01: mov    rsi,rax
    0x2638d04: call   1f03f80 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> fastdelegate::MakeDelegate<GameCore::Game::Instance, GameCore::Game::Instance, unsigned short, char const*, unsigned short>(GameCore::Game::Instance*, unsigned short (GameCore::Game::Instance::*)(unsigned short, char const*))@plt>
    0x2638d09: lea    rdx,[rip+0x8b3bc8]        # 2eec8d8 <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x78>
    0x2638d10: lea    rdi,[rsp+0x18]
    0x2638d15: mov    rsi,rsp
    0x2638d18: call   1e40ee0 <GameCore::Utilities::WeightedVector<int, 1>::ChooseByWeight(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)@plt>
    0x2638d1d: mov    ebx,eax
    0x2638d1f: lea    rdi,[rsp+0x18]
    0x2638d24: call   1f27690 <GameCore::Utilities::WeightedVector<int, 1>::~WeightedVector()@plt>
    0x2638d29: jmp    2638d30
    0x2638d2b: mov    ebx,0xffffffff
    0x2638d30: mov    eax,ebx
    0x2638d32: add    rsp,0x48
    0x2638d36: pop    rbx
    0x2638d37: pop    r12
    0x2638d39: pop    r13
    0x2638d3b: pop    r14
    0x2638d3d: pop    r15
    0x2638d3f: pop    rbp
    0x2638d40: ret
    0x2638d41: jmp    2638d4b
    0x2638d43: jmp    2638d4b
    0x2638d45: jmp    2638d4b
    0x2638d47: jmp    2638d4b
    0x2638d49: jmp    2638d4b
    0x2638d4b: mov    rbx,rax
    0x2638d4e: lea    rdi,[rsp+0x18]
    0x2638d53: call   1f27690 <GameCore::Utilities::WeightedVector<int, 1>::~WeightedVector()@plt>
    0x2638d58: mov    rdi,rbx
    0x2638d5b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2638c40";
}
// XP2 pending 0x2638d60
int c6::Clans::GetTribePriorityForPlot(GameCore::BarbarianTribeTypes eTribeType, GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2638d60: push   rbp
    0x2638d61: push   r15
    0x2638d63: push   r14
    0x2638d65: push   r13
    0x2638d67: push   r12
    0x2638d69: push   rbx
    0x2638d6a: sub    rsp,0x18
    0x2638d6e: mov    r14,rdx
    0x2638d71: mov    ebp,esi
    0x2638d73: xor    ebx,ebx
    0x2638d75: cmp    ebp,0xffffffff
    0x2638d78: je     2638ea0
    0x2638d7e: test   r14,r14
    0x2638d81: je     2638ea0
    0x2638d87: call   1f29f90 <GameCore::Definitions::GetBarbarianTribeDefinitions()@plt>
    0x2638d8c: mov    rdi,rax
    0x2638d8f: mov    esi,ebp
    0x2638d91: call   1e077b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::At(unsigned int) const@plt>
    0x2638d96: mov    r12,rax
    0x2638d99: test   r12,r12
    0x2638d9c: je     2638ea0
    0x2638da2: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2638da7: mov    esi,0xffffffff
    0x2638dac: mov    rdi,r14
    0x2638daf: call   1fb8ea8 <GameCore::Map::Plot::Instance::IsCoastalLand(int) const@plt>
    0x2638db4: mov    ebp,eax
    0x2638db6: mov    rdi,r12
    0x2638db9: call   1e0a8c0 <GameCore::Definition::BarbarianTribe::IsIsCoastal() const@plt>
    0x2638dbe: test   bpl,bpl
    0x2638dc1: jne    2638dcb
    0x2638dc3: test   al,al
    0x2638dc5: jne    2638ea0
    0x2638dcb: mov    BYTE PTR [rsp+0xf],bpl
    0x2638dd0: call   1ef2950 <GameCore::Definitions::GetBarbarianTribe_MapConditionSetDefinitions()@plt>
    0x2638dd5: mov    rbx,rax
    0x2638dd8: mov    rdi,rbx
    0x2638ddb: call   1e55580 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::begin() const@plt>
    0x2638de0: mov    rbp,rax
    0x2638de3: mov    rdi,rbx
    0x2638de6: call   1ecf110 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::end() const@plt>
    0x2638deb: mov    rbx,rax
    0x2638dee: cmp    rbp,rbx
    0x2638df1: je     2638e68
    0x2638df3: mov    DWORD PTR [rsp+0x14],0x0
    0x2638dfb: mov    al,0x1
    0x2638dfd: mov    DWORD PTR [rsp+0x10],eax
    0x2638e01: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2638e10: mov    r15,QWORD PTR [rbp+0x0]
    0x2638e14: mov    rdi,r15
    0x2638e17: call   1e55eb0 <GameCore::Definition::BarbarianTribe_MapConditionSet::GetTribeTypeHash() const@plt>
    0x2638e1c: mov    r13d,eax
    0x2638e1f: mov    rdi,r12
    0x2638e22: call   1f9afc0 <GameCore::Definition::BarbarianTribe::GetTypeHash() const@plt>
    0x2638e27: cmp    r13d,eax
    0x2638e2a: jne    2638e5d
    0x2638e2c: mov    rdi,r15
    0x2638e2f: mov    rsi,r14
    0x2638e32: call   1e99710 <GameCore::Barbarian::ClansManager::TestBarbarianTribeMapCondition(GameCore::Definition::BarbarianTribe_MapConditionSet*, GameCore::Map::Plot::Instance*)@plt>
    0x2638e37: test   al,al
    0x2638e39: je     2638e55
    0x2638e3b: mov    rdi,r15
    0x2638e3e: call   1e98320 <GameCore::Definition::BarbarianTribe_MapConditionSet::GetPriority() const@plt>
    0x2638e43: cmp    eax,DWORD PTR [rsp+0x14]
    0x2638e47: jle    2638e55
    0x2638e49: mov    rdi,r15
    0x2638e4c: call   1e98320 <GameCore::Definition::BarbarianTribe_MapConditionSet::GetPriority() const@plt>
    0x2638e51: mov    DWORD PTR [rsp+0x14],eax
    0x2638e55: mov    DWORD PTR [rsp+0x10],0x0
    0x2638e5d: add    rbp,0x8
    0x2638e61: cmp    rbx,rbp
    0x2638e64: jne    2638e10
    0x2638e66: jmp    2638e76
    0x2638e68: mov    al,0x1
    0x2638e6a: mov    DWORD PTR [rsp+0x10],eax
    0x2638e6e: mov    DWORD PTR [rsp+0x14],0x0
    0x2638e76: test   BYTE PTR [rsp+0x10],0x1
    0x2638e7b: mov    ebx,0x1
    0x2638e80: cmove  ebx,DWORD PTR [rsp+0x14]
    0x2638e85: cmp    BYTE PTR [rsp+0xf],0x0
    0x2638e8a: je     2638ea0
    0x2638e8c: mov    rdi,r12
    0x2638e8f: call   1e0a8c0 <GameCore::Definition::BarbarianTribe::IsIsCoastal() const@plt>
    0x2638e94: lea    ecx,[rbx+rbx*2]
    0x2638e97: test   al,al
    0x2638e99: cmove  ecx,ebx
    0x2638e9c: mov    eax,ecx
    0x2638e9e: jmp    2638ea2
    0x2638ea0: mov    eax,ebx
    0x2638ea2: add    rsp,0x18
    0x2638ea6: pop    rbx
    0x2638ea7: pop    r12
    0x2638ea9: pop    r13
    0x2638eab: pop    r14
    0x2638ead: pop    r15
    0x2638eaf: pop    rbp
    0x2638eb0: ret
    */
    throw "TODO: reconstruct 0x2638d60";
}
// XP2 pending 0x2638ec0
bool c6::Clans::TestBarbarianTribeMapCondition(GameCore::Definition::BarbarianTribe_MapConditionSet * pkSetInfo, GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2638ec0: push   rbp
    0x2638ec1: push   r15
    0x2638ec3: push   r14
    0x2638ec5: push   r13
    0x2638ec7: push   r12
    0x2638ec9: push   rbx
    0x2638eca: sub    rsp,0xc8
    0x2638ed1: mov    QWORD PTR [rsp+0x10],rsi
    0x2638ed6: mov    r15,rdi
    0x2638ed9: xor    eax,eax
    0x2638edb: test   r15,r15
    0x2638ede: je     263918c
    0x2638ee4: cmp    QWORD PTR [rsp+0x10],0x0
    0x2638eea: je     263918c
    0x2638ef0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2638ef5: mov    QWORD PTR [rsp+0x18],rax
    0x2638efa: call   1f9b910 <GameCore::Definitions::GetBarbarianTribe_MapConditionDefinitions()@plt>
    0x2638eff: mov    rbp,rax
    0x2638f02: mov    rdi,rbp
    0x2638f05: call   1e33160 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>::begin() const@plt>
    0x2638f0a: mov    r12,rax
    0x2638f0d: mov    rdi,rbp
    0x2638f10: call   1f85d50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>::end() const@plt>
    0x2638f15: mov    rbx,rax
    0x2638f18: cmp    r12,rbx
    0x2638f1b: je     263918a
    0x2638f21: mov    QWORD PTR [rsp+0x28],r15
    0x2638f26: mov    QWORD PTR [rsp+0x20],rbx
    0x2638f2b: jmp    2638f90
    0x2638f2d: mov    rdi,rbp
    0x2638f30: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2638f35: cmp    eax,DWORD PTR [rsp+0xc]
    0x2638f39: sete   BYTE PTR [rsp+0xb]
    0x2638f3e: test   bl,bl
    0x2638f40: jne    263904d
    0x2638f46: jmp    2639052
    0x2638f4b: mov    rdi,QWORD PTR [rsp+0x10]
    0x2638f50: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x2638f55: cmp    eax,DWORD PTR [rsp+0xc]
    0x2638f59: sete   BYTE PTR [rsp+0xa]
    0x2638f5e: test   bl,bl
    0x2638f60: jne    26390d0
    0x2638f66: jmp    26390d5
    0x2638f6b: mov    rdi,QWORD PTR [rsp+0x10]
    0x2638f70: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2638f75: cmp    eax,DWORD PTR [rsp+0xc]
    0x2638f79: sete   BYTE PTR [rsp+0x9]
    0x2638f7e: test   bl,bl
    0x2638f80: jne    2639153
    0x2638f86: jmp    2639158
    0x2638f8b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2638f90: mov    r13,QWORD PTR [r12]
    0x2638f94: mov    rdi,r13
    0x2638f97: call   1f33bc0 <GameCore::Definition::BarbarianTribe_MapCondition::GetMapConditionSetTypeHash() const@plt>
    0x2638f9c: mov    ebp,eax
    0x2638f9e: mov    rdi,r15
    0x2638fa1: call   1fb4df0 <GameCore::Definition::BarbarianTribe_MapConditionSet::GetMapConditionSetTypeHash() const@plt>
    0x2638fa6: cmp    ebp,eax
    0x2638fa8: jne    263917d
    0x2638fae: mov    rdi,r13
    0x2638fb1: call   1f32f90 <GameCore::Definition::BarbarianTribe_MapCondition::GetRange() const@plt>
    0x2638fb6: mov    r15d,eax
    0x2638fb9: mov    rdi,r13
    0x2638fbc: call   1fa1ea0 <GameCore::Definition::BarbarianTribe_MapCondition::IsInvert() const@plt>
    0x2638fc1: mov    ebx,eax
    0x2638fc3: mov    BYTE PTR [rsp+0xb],0x1
    0x2638fc8: mov    rdi,r13
    0x2638fcb: call   1e68130 <GameCore::Definition::BarbarianTribe_MapCondition::GetTerrainType() const@plt>
    0x2638fd0: test   rax,rax
    0x2638fd3: je     2639052
    0x2638fd5: mov    rbp,QWORD PTR [rsp+0x10]
    0x2638fda: mov    BYTE PTR [rsp+0xb],0x0
    0x2638fdf: call   1f96d00 <GameCore::Definitions::GetTerrainDefinitions()@plt>
    0x2638fe4: mov    r14,rax
    0x2638fe7: mov    rdi,r13
    0x2638fea: call   1e23a20 <GameCore::Definition::BarbarianTribe_MapCondition::GetTerrainTypeHash() const@plt>
    0x2638fef: mov    rdi,r14
    0x2638ff2: mov    esi,eax
    0x2638ff4: call   1fb16d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::Find(unsigned int) const@plt>
    0x2638ff9: mov    rdi,rax
    0x2638ffc: call   1f02b10 <GameCore::Definition::Terrain::GetCollectionIndex() const@plt>
    0x2639001: mov    DWORD PTR [rsp+0xc],eax
    0x2639005: test   r15d,r15d
    0x2639008: jle    2638f2d
    0x263900e: mov    r14d,ebx
    0x2639011: lea    rbx,[rsp+0x90]
    0x2639019: mov    rdi,rbx
    0x263901c: lea    rsi,[rsp+0xc]
    0x2639021: lea    rdx,[rsp+0xb]
    0x2639026: call   26391d0 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::Barbarian::ClansManager::TestBarbarianTribeMapCondition(GameCore::Definition::BarbarianTribe_MapConditionSet*, GameCore::Map::Plot::Instance*)::$_0, void>(GameCore::Barbarian::ClansManager::TestBarbarianTribeMapCondition(GameCore::Definition::BarbarianTribe_MapConditionSet*, GameCore::Map::Plot::Instance*)::$_0)>
    0x263902b: mov    rdi,QWORD PTR [rsp+0x18]
    0x2639030: mov    rsi,rbp
    0x2639033: mov    edx,r15d
    0x2639036: mov    rcx,rbx
    0x2639039: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x263903e: mov    rdi,rbx
    0x2639041: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2639046: mov    ebx,r14d
    0x2639049: test   bl,bl
    0x263904b: je     2639052
    0x263904d: xor    BYTE PTR [rsp+0xb],0x1
    0x2639052: mov    BYTE PTR [rsp+0xa],0x1
    0x2639057: mov    rdi,r13
    0x263905a: call   1f62640 <GameCore::Definition::BarbarianTribe_MapCondition::GetFeatureType() const@plt>
    0x263905f: test   rax,rax
    0x2639062: je     26390d5
    0x2639064: mov    BYTE PTR [rsp+0xa],0x0
    0x2639069: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x263906e: mov    rbp,rax
    0x2639071: mov    rdi,r13
    0x2639074: call   1e088d0 <GameCore::Definition::BarbarianTribe_MapCondition::GetFeatureTypeHash() const@plt>
    0x2639079: mov    rdi,rbp
    0x263907c: mov    esi,eax
    0x263907e: call   1e6f930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::Find(unsigned int) const@plt>
    0x2639083: mov    rdi,rax
    0x2639086: call   1f6d570 <GameCore::Definition::Feature::GetCollectionIndex() const@plt>
    0x263908b: mov    DWORD PTR [rsp+0xc],eax
    0x263908f: test   r15d,r15d
    0x2639092: jle    2638f4b
    0x2639098: lea    rbp,[rsp+0x60]
    0x263909d: mov    rdi,rbp
    0x26390a0: lea    rsi,[rsp+0xc]
    0x26390a5: lea    rdx,[rsp+0xa]
    0x26390aa: call   26391f0 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::Barbarian::ClansManager::TestBarbarianTribeMapCondition(GameCore::Definition::BarbarianTribe_MapConditionSet*, GameCore::Map::Plot::Instance*)::$_1, void>(GameCore::Barbarian::ClansManager::TestBarbarianTribeMapCondition(GameCore::Definition::BarbarianTribe_MapConditionSet*, GameCore::Map::Plot::Instance*)::$_1)>
    0x26390af: mov    rdi,QWORD PTR [rsp+0x18]
    0x26390b4: mov    rsi,QWORD PTR [rsp+0x10]
    0x26390b9: mov    edx,r15d
    0x26390bc: mov    rcx,rbp
    0x26390bf: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x26390c4: mov    rdi,rbp
    0x26390c7: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x26390cc: test   bl,bl
    0x26390ce: je     26390d5
    0x26390d0: xor    BYTE PTR [rsp+0xa],0x1
    0x26390d5: mov    BYTE PTR [rsp+0x9],0x1
    0x26390da: mov    rdi,r13
    0x26390dd: call   1e17bd0 <GameCore::Definition::BarbarianTribe_MapCondition::GetResourceType() const@plt>
    0x26390e2: test   rax,rax
    0x26390e5: je     2639158
    0x26390e7: mov    BYTE PTR [rsp+0x9],0x0
    0x26390ec: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x26390f1: mov    rbp,rax
    0x26390f4: mov    rdi,r13
    0x26390f7: call   1e5a1d0 <GameCore::Definition::BarbarianTribe_MapCondition::GetResourceTypeHash() const@plt>
    0x26390fc: mov    rdi,rbp
    0x26390ff: mov    esi,eax
    0x2639101: call   1f88380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::Find(unsigned int) const@plt>
    0x2639106: mov    rdi,rax
    0x2639109: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x263910e: mov    DWORD PTR [rsp+0xc],eax
    0x2639112: test   r15d,r15d
    0x2639115: jle    2638f6b
    0x263911b: lea    rbp,[rsp+0x30]
    0x2639120: mov    rdi,rbp
    0x2639123: lea    rsi,[rsp+0xc]
    0x2639128: lea    rdx,[rsp+0x9]
    0x263912d: call   2639210 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::Barbarian::ClansManager::TestBarbarianTribeMapCondition(GameCore::Definition::BarbarianTribe_MapConditionSet*, GameCore::Map::Plot::Instance*)::$_2, void>(GameCore::Barbarian::ClansManager::TestBarbarianTribeMapCondition(GameCore::Definition::BarbarianTribe_MapConditionSet*, GameCore::Map::Plot::Instance*)::$_2)>
    0x2639132: mov    rdi,QWORD PTR [rsp+0x18]
    0x2639137: mov    rsi,QWORD PTR [rsp+0x10]
    0x263913c: mov    edx,r15d
    0x263913f: mov    rcx,rbp
    0x2639142: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x2639147: mov    rdi,rbp
    0x263914a: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x263914f: test   bl,bl
    0x2639151: je     2639158
    0x2639153: xor    BYTE PTR [rsp+0x9],0x1
    0x2639158: xor    eax,eax
    0x263915a: cmp    BYTE PTR [rsp+0xb],0x0
    0x263915f: je     263918c
    0x2639161: movzx  ecx,BYTE PTR [rsp+0xa]
    0x2639166: test   cl,cl
    0x2639168: je     263918c
    0x263916a: movzx  ecx,BYTE PTR [rsp+0x9]
    0x263916f: test   cl,cl
    0x2639171: mov    r15,QWORD PTR [rsp+0x28]
    0x2639176: mov    rbx,QWORD PTR [rsp+0x20]
    0x263917b: je     263918c
    0x263917d: add    r12,0x8
    0x2639181: cmp    rbx,r12
    0x2639184: jne    2638f90
    0x263918a: mov    al,0x1
    0x263918c: add    rsp,0xc8
    0x2639193: pop    rbx
    0x2639194: pop    r12
    0x2639196: pop    r13
    0x2639198: pop    r14
    0x263919a: pop    r15
    0x263919c: pop    rbp
    0x263919d: ret
    0x263919e: mov    rbx,rax
    0x26391a1: lea    rdi,[rsp+0x30]
    0x26391a6: jmp    26391bd
    0x26391a8: mov    rbx,rax
    0x26391ab: lea    rdi,[rsp+0x60]
    0x26391b0: jmp    26391bd
    0x26391b2: mov    rbx,rax
    0x26391b5: lea    rdi,[rsp+0x90]
    0x26391bd: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x26391c2: mov    rdi,rbx
    0x26391c5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2638ec0";
}
// XP2 pending 0x263a260
GameCore::TechTypes c6::Clans::GetBestTechStealForTribe(GameCore::Barbarian::Instance * pkTribe) const {
    /* XP2 assembly
    0x263a260: push   rbp
    0x263a261: push   r15
    0x263a263: push   r14
    0x263a265: push   r13
    0x263a267: push   r12
    0x263a269: push   rbx
    0x263a26a: sub    rsp,0x68
    0x263a26e: mov    rbx,rdi
    0x263a271: lea    rdi,[rsp+0x38]
    0x263a276: call   1f17850 <GameCore::Utilities::WeightedVector<int, 1>::WeightedVector()@plt>
    0x263a27b: add    rbx,0xd8
    0x263a282: mov    rdi,rbx
    0x263a285: call   1e1c470 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::operator->() const@plt>
    0x263a28a: mov    rdi,rax
    0x263a28d: call   1f3db30 <GameCore::Barbarian::Manager::GetPlayer() const@plt>
    0x263a292: mov    rdi,rax
    0x263a295: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x263a29a: mov    r12,rax
    0x263a29d: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x263a2a2: mov    QWORD PTR [rsp+0x10],rax
    0x263a2a7: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x263a2ac: mov    rbp,rax
    0x263a2af: mov    rdi,rbp
    0x263a2b2: call   1e2f8d0 <GameCore::Game::Techs::begin() const@plt>
    0x263a2b7: mov    rbx,rax
    0x263a2ba: mov    rdi,rbp
    0x263a2bd: call   1ebbc70 <GameCore::Game::Techs::end() const@plt>
    0x263a2c2: mov    r14,rax
    0x263a2c5: jmp    263a2d4
    0x263a2c7: nop    WORD PTR [rax+rax*1+0x0]
    0x263a2d0: add    rbx,0x4
    0x263a2d4: cmp    rbx,r14
    0x263a2d7: je     263a3cd
    0x263a2dd: mov    r13d,DWORD PTR [rbx]
    0x263a2e0: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x263a2e5: mov    rdi,rax
    0x263a2e8: mov    esi,r13d
    0x263a2eb: call   1f4e920 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::Find(unsigned int) const@plt>
    0x263a2f0: mov    rbp,rax
    0x263a2f3: test   rbp,rbp
    0x263a2f6: je     263a2d0
    0x263a2f8: mov    rdi,rbp
    0x263a2fb: call   1f00300 <GameCore::Definition::Technology::IsRepeatable() const@plt>
    0x263a300: test   al,al
    0x263a302: jne    263a2d0
    0x263a304: mov    rdi,r12
    0x263a307: mov    esi,r13d
    0x263a30a: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x263a30f: test   al,al
    0x263a311: jne    263a2d0
    0x263a313: mov    rdi,QWORD PTR [rsp+0x10]
    0x263a318: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x263a31d: mov    QWORD PTR [rsp+0x8],r12
    0x263a322: mov    r12,rax
    0x263a325: mov    rdi,r12
    0x263a328: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x263a32d: mov    r15,rax
    0x263a330: mov    rdi,r12
    0x263a333: mov    r12,QWORD PTR [rsp+0x8]
    0x263a338: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x263a33d: mov    QWORD PTR [rsp+0x18],rax
    0x263a342: cmp    r15,rax
    0x263a345: je     263a2d0
    0x263a347: mov    DWORD PTR [rsp+0x4],0x0
    0x263a34f: nop
    0x263a350: mov    r12,QWORD PTR [r15]
    0x263a353: mov    rdi,r12
    0x263a356: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x263a35b: mov    rdi,rax
    0x263a35e: mov    esi,r13d
    0x263a361: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x263a366: test   al,al
    0x263a368: jne    263a381
    0x263a36a: mov    rdi,r12
    0x263a36d: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x263a372: mov    rdi,rax
    0x263a375: mov    esi,r13d
    0x263a378: call   1fb8978 <GameCore::Player::Techs::HasBoostBeenTriggered(GameCore::TechTypes) const@plt>
    0x263a37d: test   al,al
    0x263a37f: je     263a386
    0x263a381: add    DWORD PTR [rsp+0x4],0x1
    0x263a386: add    r15,0x8
    0x263a38a: cmp    QWORD PTR [rsp+0x18],r15
    0x263a38f: jne    263a350
    0x263a391: mov    r15d,DWORD PTR [rsp+0x4]
    0x263a396: test   r15d,r15d
    0x263a399: mov    r12,QWORD PTR [rsp+0x8]
    0x263a39e: jle    263a2d0
    0x263a3a4: mov    rdi,rbp
    0x263a3a7: call   1f6bcc0 <GameCore::Definition::Technology::IsCritical() const@plt>
    0x263a3ac: mov    ecx,eax
    0x263a3ae: shl    r15d,cl
    0x263a3b1: mov    DWORD PTR [rsp+0x20],r13d
    0x263a3b6: lea    rdi,[rsp+0x38]
    0x263a3bb: lea    rsi,[rsp+0x20]
    0x263a3c0: mov    edx,r15d
    0x263a3c3: call   1f68ea0 <GameCore::Utilities::WeightedVector<int, 1>::push_back(int const&, int)@plt>
    0x263a3c8: jmp    263a2d0
    0x263a3cd: lea    rdi,[rsp+0x38]
    0x263a3d2: call   1f8c8b0 <GameCore::Utilities::WeightedVector<int, 1>::size() const@plt>
    0x263a3d7: test   eax,eax
    0x263a3d9: je     263a410
    0x263a3db: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x263a3e0: mov    rdx,QWORD PTR [rip+0x14e2261]        # 3b1c648 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)+0x1b37408>
    0x263a3e7: lea    rdi,[rsp+0x20]
    0x263a3ec: xor    ecx,ecx
    0x263a3ee: mov    rsi,rax
    0x263a3f1: call   1f03f80 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> fastdelegate::MakeDelegate<GameCore::Game::Instance, GameCore::Game::Instance, unsigned short, char const*, unsigned short>(GameCore::Game::Instance*, unsigned short (GameCore::Game::Instance::*)(unsigned short, char const*))@plt>
    0x263a3f6: lea    rdx,[rip+0x8b25ea]        # 2eec9e7 <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x187>
    0x263a3fd: lea    rdi,[rsp+0x38]
    0x263a402: lea    rsi,[rsp+0x20]
    0x263a407: call   1e40ee0 <GameCore::Utilities::WeightedVector<int, 1>::ChooseByWeight(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)@plt>
    0x263a40c: mov    ebx,eax
    0x263a40e: jmp    263a415
    0x263a410: mov    ebx,0xffffffff
    0x263a415: lea    rdi,[rsp+0x38]
    0x263a41a: call   1f27690 <GameCore::Utilities::WeightedVector<int, 1>::~WeightedVector()@plt>
    0x263a41f: mov    eax,ebx
    0x263a421: add    rsp,0x68
    0x263a425: pop    rbx
    0x263a426: pop    r12
    0x263a428: pop    r13
    0x263a42a: pop    r14
    0x263a42c: pop    r15
    0x263a42e: pop    rbp
    0x263a42f: ret
    0x263a430: jmp    263a440
    0x263a432: jmp    263a440
    0x263a434: jmp    263a440
    0x263a436: jmp    263a440
    0x263a438: jmp    263a440
    0x263a43a: jmp    263a440
    0x263a43c: jmp    263a440
    0x263a43e: jmp    263a440
    0x263a440: mov    rbx,rax
    0x263a443: lea    rdi,[rsp+0x38]
    0x263a448: call   1f27690 <GameCore::Utilities::WeightedVector<int, 1>::~WeightedVector()@plt>
    0x263a44d: mov    rdi,rbx
    0x263a450: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x263a260";
}
// XP2 pending 0x263c7a0
AutoVariableString c6::Clans::toString() const {
    /* XP2 assembly
    0x263c7a0: push   r14
    0x263c7a2: push   rbx
    0x263c7a3: push   rax
    0x263c7a4: mov    r14,rsi
    0x263c7a7: mov    rbx,rdi
    0x263c7aa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x263c7af: mov    esi,0x200
    0x263c7b4: mov    rdi,rbx
    0x263c7b7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x263c7bc: mov    edx,DWORD PTR [r14+0x100]
    0x263c7c3: lea    rsi,[rip+0x8b06e7]        # 2eeceb1 <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x651>
    0x263c7ca: xor    eax,eax
    0x263c7cc: mov    rdi,rbx
    0x263c7cf: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x263c7d4: mov    rax,rbx
    0x263c7d7: add    rsp,0x8
    0x263c7db: pop    rbx
    0x263c7dc: pop    r14
    0x263c7de: ret
    0x263c7df: mov    r14,rax
    0x263c7e2: mov    rdi,rbx
    0x263c7e5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x263c7ea: mov    rdi,r14
    0x263c7ed: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x263c7a0";
}
// XP2 pending 0x263b250
void c6::Clans::OnTribeClaimedUniqueUnit(GameCore::Barbarian::Instance * pkTribe, GameCore::UnitTypes eUnit) {
    /* XP2 assembly
    0x263b250: push   r15
    0x263b252: push   r14
    0x263b254: push   rbx
    0x263b255: sub    rsp,0x90
    0x263b25c: mov    ebx,edx
    0x263b25e: mov    r15,rsi
    0x263b261: mov    r14,rdi
    0x263b264: test   r15,r15
    0x263b267: je     263b31c
    0x263b26d: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x263b272: mov    rdi,rax
    0x263b275: mov    esi,ebx
    0x263b277: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x263b27c: test   rax,rax
    0x263b27f: je     263b28e
    0x263b281: mov    rdi,rax
    0x263b284: call   1ea4a90 <GameCore::Definition::Unit::GetName() const@plt>
    0x263b289: mov    rbx,rax
    0x263b28c: jmp    263b295
    0x263b28e: lea    rbx,[rip+0x86a05a]        # 2ea52ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfbbf>
    0x263b295: lea    rsi,[rip+0x7c1ab6]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x263b29c: mov    rdi,rsp
    0x263b29f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x263b2a4: lea    rdi,[rsp+0x10]
    0x263b2a9: mov    rsi,rbx
    0x263b2ac: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x263b2b1: lea    rdi,[rsp+0x10]
    0x263b2b6: call   1e68110 <Localization::String::toUTF8()@plt>
    0x263b2bb: mov    rcx,rax
    0x263b2be: lea    rsi,[rip+0x8b182e]        # 2eecaf3 <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x293>
    0x263b2c5: mov    rdi,rsp
    0x263b2c8: xor    eax,eax
    0x263b2ca: mov    rdx,rcx
    0x263b2cd: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x263b2d2: lea    rdi,[rsp+0x10]
    0x263b2d7: call   1e2f960 <Localization::String::~String()@plt>
    0x263b2dc: mov    rdi,r15
    0x263b2df: call   1e8b820 <GameCore::Barbarian::Instance::GetTribeIndex() const@plt>
    0x263b2e4: mov    ebx,eax
    0x263b2e6: mov    rdi,rsp
    0x263b2e9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x263b2ee: lea    rdi,[rsp+0x8]
    0x263b2f3: mov    rsi,rax
    0x263b2f6: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x263b2fb: lea    rdx,[rsp+0x8]
    0x263b300: mov    rdi,r14
    0x263b303: mov    esi,ebx
    0x263b305: call   1fa5b90 <GameCore::Barbarian::ClansManager::LogEvent(int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x263b30a: lea    rdi,[rsp+0x8]
    0x263b30f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b314: mov    rdi,rsp
    0x263b317: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b31c: add    rsp,0x90
    0x263b323: pop    rbx
    0x263b324: pop    r14
    0x263b326: pop    r15
    0x263b328: ret
    0x263b329: mov    rbx,rax
    0x263b32c: lea    rdi,[rsp+0x8]
    0x263b331: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b336: jmp    263b34f
    0x263b338: mov    rbx,rax
    0x263b33b: jmp    263b34f
    0x263b33d: mov    rbx,rax
    0x263b340: jmp    263b34f
    0x263b342: mov    rbx,rax
    0x263b345: lea    rdi,[rsp+0x10]
    0x263b34a: call   1e2f960 <Localization::String::~String()@plt>
    0x263b34f: mov    rdi,rsp
    0x263b352: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b357: mov    rdi,rbx
    0x263b35a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x263b250";
}
// XP2 pending 0x263b140
void c6::Clans::OnTribeStoleTech(GameCore::Barbarian::Instance * pkTribe, GameCore::TechTypes eTech) {
    /* XP2 assembly
    0x263b140: push   r15
    0x263b142: push   r14
    0x263b144: push   rbx
    0x263b145: sub    rsp,0x90
    0x263b14c: mov    ebx,edx
    0x263b14e: mov    r15,rsi
    0x263b151: mov    r14,rdi
    0x263b154: test   r15,r15
    0x263b157: je     263b20c
    0x263b15d: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x263b162: mov    rdi,rax
    0x263b165: mov    esi,ebx
    0x263b167: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x263b16c: test   rax,rax
    0x263b16f: je     263b17e
    0x263b171: mov    rdi,rax
    0x263b174: call   1f8af50 <GameCore::Definition::Technology::GetName() const@plt>
    0x263b179: mov    rbx,rax
    0x263b17c: jmp    263b185
    0x263b17e: lea    rbx,[rip+0x8b1986]        # 2eecb0b <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x2ab>
    0x263b185: lea    rsi,[rip+0x7c1bc6]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x263b18c: mov    rdi,rsp
    0x263b18f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x263b194: lea    rdi,[rsp+0x10]
    0x263b199: mov    rsi,rbx
    0x263b19c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x263b1a1: lea    rdi,[rsp+0x10]
    0x263b1a6: call   1e68110 <Localization::String::toUTF8()@plt>
    0x263b1ab: mov    rcx,rax
    0x263b1ae: lea    rsi,[rip+0x8b1963]        # 2eecb18 <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x2b8>
    0x263b1b5: mov    rdi,rsp
    0x263b1b8: xor    eax,eax
    0x263b1ba: mov    rdx,rcx
    0x263b1bd: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x263b1c2: lea    rdi,[rsp+0x10]
    0x263b1c7: call   1e2f960 <Localization::String::~String()@plt>
    0x263b1cc: mov    rdi,r15
    0x263b1cf: call   1e8b820 <GameCore::Barbarian::Instance::GetTribeIndex() const@plt>
    0x263b1d4: mov    ebx,eax
    0x263b1d6: mov    rdi,rsp
    0x263b1d9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x263b1de: lea    rdi,[rsp+0x8]
    0x263b1e3: mov    rsi,rax
    0x263b1e6: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x263b1eb: lea    rdx,[rsp+0x8]
    0x263b1f0: mov    rdi,r14
    0x263b1f3: mov    esi,ebx
    0x263b1f5: call   1fa5b90 <GameCore::Barbarian::ClansManager::LogEvent(int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x263b1fa: lea    rdi,[rsp+0x8]
    0x263b1ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b204: mov    rdi,rsp
    0x263b207: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b20c: add    rsp,0x90
    0x263b213: pop    rbx
    0x263b214: pop    r14
    0x263b216: pop    r15
    0x263b218: ret
    0x263b219: mov    rbx,rax
    0x263b21c: lea    rdi,[rsp+0x8]
    0x263b221: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b226: jmp    263b23f
    0x263b228: mov    rbx,rax
    0x263b22b: jmp    263b23f
    0x263b22d: mov    rbx,rax
    0x263b230: jmp    263b23f
    0x263b232: mov    rbx,rax
    0x263b235: lea    rdi,[rsp+0x10]
    0x263b23a: call   1e2f960 <Localization::String::~String()@plt>
    0x263b23f: mov    rdi,rsp
    0x263b242: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b247: mov    rdi,rbx
    0x263b24a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x263b140";
}
// XP2 pending 0x263b360
void c6::Clans::OnTribeConvertedToCiv(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x263b360: push   rbp
    0x263b361: push   r14
    0x263b363: push   rbx
    0x263b364: sub    rsp,0x90
    0x263b36b: mov    ebp,edx
    0x263b36d: mov    rbx,rsi
    0x263b370: mov    r14,rdi
    0x263b373: test   rbx,rbx
    0x263b376: je     263b425
    0x263b37c: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x263b381: mov    rdi,rax
    0x263b384: mov    esi,ebp
    0x263b386: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x263b38b: mov    rdi,rax
    0x263b38e: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x263b393: mov    rdi,rax
    0x263b396: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x263b39b: mov    rbp,rax
    0x263b39e: lea    rsi,[rip+0x7c19ad]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x263b3a5: mov    rdi,rsp
    0x263b3a8: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x263b3ad: lea    rdi,[rsp+0x10]
    0x263b3b2: mov    rsi,rbp
    0x263b3b5: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x263b3ba: lea    rdi,[rsp+0x10]
    0x263b3bf: call   1e68110 <Localization::String::toUTF8()@plt>
    0x263b3c4: mov    rcx,rax
    0x263b3c7: lea    rsi,[rip+0x8b1759]        # 2eecb27 <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x2c7>
    0x263b3ce: mov    rdi,rsp
    0x263b3d1: xor    eax,eax
    0x263b3d3: mov    rdx,rcx
    0x263b3d6: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x263b3db: lea    rdi,[rsp+0x10]
    0x263b3e0: call   1e2f960 <Localization::String::~String()@plt>
    0x263b3e5: mov    rdi,rbx
    0x263b3e8: call   1e8b820 <GameCore::Barbarian::Instance::GetTribeIndex() const@plt>
    0x263b3ed: mov    ebx,eax
    0x263b3ef: mov    rdi,rsp
    0x263b3f2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x263b3f7: lea    rdi,[rsp+0x8]
    0x263b3fc: mov    rsi,rax
    0x263b3ff: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x263b404: lea    rdx,[rsp+0x8]
    0x263b409: mov    rdi,r14
    0x263b40c: mov    esi,ebx
    0x263b40e: call   1fa5b90 <GameCore::Barbarian::ClansManager::LogEvent(int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x263b413: lea    rdi,[rsp+0x8]
    0x263b418: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b41d: mov    rdi,rsp
    0x263b420: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b425: add    rsp,0x90
    0x263b42c: pop    rbx
    0x263b42d: pop    r14
    0x263b42f: pop    rbp
    0x263b430: ret
    0x263b431: mov    rbx,rax
    0x263b434: lea    rdi,[rsp+0x8]
    0x263b439: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b43e: jmp    263b457
    0x263b440: mov    rbx,rax
    0x263b443: jmp    263b457
    0x263b445: mov    rbx,rax
    0x263b448: jmp    263b457
    0x263b44a: mov    rbx,rax
    0x263b44d: lea    rdi,[rsp+0x10]
    0x263b452: call   1e2f960 <Localization::String::~String()@plt>
    0x263b457: mov    rdi,rsp
    0x263b45a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263b45f: mov    rdi,rbx
    0x263b462: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x263b360";
}
// XP2 pending 0x263c460
void c6::Clans::OnGameTurnEnded(uint uiCurrentTurn) {
    /* XP2 assembly
    0x263c460: push   rbp
    0x263c461: push   r15
    0x263c463: push   r14
    0x263c465: push   r13
    0x263c467: push   r12
    0x263c469: push   rbx
    0x263c46a: sub    rsp,0x18
    0x263c46e: mov    r15d,esi
    0x263c471: add    rdi,0xd8
    0x263c478: mov    QWORD PTR [rsp+0x8],rdi
    0x263c47d: call   1f70d10 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::operator->()@plt>
    0x263c482: mov    rdi,rax
    0x263c485: call   1f2ce90 <GameCore::Barbarian::Manager::GetTribes() const@plt>
    0x263c48a: mov    rbp,rax
    0x263c48d: mov    rdi,rbp
    0x263c490: call   1f95a70 <Types::Vector<GameCore::Barbarian::Instance, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x263c495: mov    rbx,rax
    0x263c498: mov    rdi,rbp
    0x263c49b: call   1ef9d60 <Types::Vector<GameCore::Barbarian::Instance, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x263c4a0: mov    r13,rax
    0x263c4a3: cmp    rbx,r13
    0x263c4a6: je     263c590
    0x263c4ac: lea    r12,[rsp+0x10]
    0x263c4b1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x263c4c0: mov    rdi,rbx
    0x263c4c3: call   1e770c0 <GameCore::Barbarian::Instance::IsAlive() const@plt>
    0x263c4c8: test   al,al
    0x263c4ca: je     263c580
    0x263c4d0: mov    rdi,rbx
    0x263c4d3: call   1e55930 <GameCore::Barbarian::Instance::GetDynamicProperties() const@plt>
    0x263c4d8: mov    rcx,QWORD PTR [rax]
    0x263c4db: mov    esi,0x2e7b14d7
    0x263c4e0: mov    rdi,rax
    0x263c4e3: call   QWORD PTR [rcx+0x60]
    0x263c4e6: test   rax,rax
    0x263c4e9: je     263c580
    0x263c4ef: mov    rdi,rax
    0x263c4f2: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x263c4f7: cmp    eax,r15d
    0x263c4fa: jne    263c580
    0x263c500: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x263c505: mov    rbp,rax
    0x263c508: mov    rax,QWORD PTR [rbp+0x0]
    0x263c50c: mov    r14,QWORD PTR [rax+0xb8]
    0x263c513: mov    rdi,r12
    0x263c516: mov    rsi,rbx
    0x263c519: call   1e37ae0 <GameCore::Barbarian::Instance::GetCampLocation() const@plt>
    0x263c51e: mov    rdi,rbp
    0x263c521: mov    rsi,r12
    0x263c524: call   r14
    0x263c527: test   rax,rax
    0x263c52a: je     263c580
    0x263c52c: mov    rdi,rax
    0x263c52f: call   1fb95c8 <GameCore::Map::Plot::Instance::GetUnitCount() const@plt>
    0x263c534: test   eax,eax
    0x263c536: jle    263c580
    0x263c538: mov    rdi,QWORD PTR [rsp+0x8]
    0x263c53d: call   1f70d10 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::operator->()@plt>
    0x263c542: mov    rbp,rax
    0x263c545: mov    rdi,rbx
    0x263c548: call   1e8b820 <GameCore::Barbarian::Instance::GetTribeIndex() const@plt>
    0x263c54d: mov    rdi,rbp
    0x263c550: mov    esi,eax
    0x263c552: call   1ed9b60 <GameCore::Barbarian::Manager::GetTribe(int)@plt>
    0x263c557: mov    rbp,rax
    0x263c55a: mov    rdi,rbp
    0x263c55d: call   1f4b400 <GameCore::Barbarian::Instance::ExpelForeignUnitsFromCamp()@plt>
    0x263c562: mov    rdi,r12
    0x263c565: mov    rsi,rbx
    0x263c568: call   1e37ae0 <GameCore::Barbarian::Instance::GetCampLocation() const@plt>
    0x263c56d: mov    rdi,rbp
    0x263c570: mov    rsi,r12
    0x263c573: call   1e02100 <GameCore::Barbarian::Instance::CreateDefender(GameCore::PlotCoord const&)@plt>
    0x263c578: nop    DWORD PTR [rax+rax*1+0x0]
    0x263c580: add    rbx,0x1b0
    0x263c587: cmp    r13,rbx
    0x263c58a: jne    263c4c0
    0x263c590: add    rsp,0x18
    0x263c594: pop    rbx
    0x263c595: pop    r12
    0x263c597: pop    r13
    0x263c599: pop    r14
    0x263c59b: pop    r15
    0x263c59d: pop    rbp
    0x263c59e: ret
    */
    throw "TODO: reconstruct 0x263c460";
}
// XP2 pending 0x26376a0
void c6::Clans::InitializeLogging() {
    /* XP2 assembly
    0x26376a0: push   r15
    0x26376a2: push   r14
    0x26376a4: push   rbx
    0x26376a5: sub    rsp,0x10
    0x26376a9: lea    rsi,[rip+0x8b56ef]        # 2eecd9f <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x53f>
    0x26376b0: lea    r14,[rsp+0x8]
    0x26376b5: mov    rdi,r14
    0x26376b8: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26376bd: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26376c2: mov    rbx,rax
    0x26376c5: mov    rax,QWORD PTR [rbx]
    0x26376c8: mov    r15,QWORD PTR [rax+0x40]
    0x26376cc: mov    rdi,r14
    0x26376cf: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26376d4: lea    rdx,[rip+0x8b5831]        # 2eecf0c <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x6ac>
    0x26376db: mov    esi,0xbd83c46c
    0x26376e0: xor    ecx,ecx
    0x26376e2: mov    rdi,rbx
    0x26376e5: mov    r8,rax
    0x26376e8: call   r15
    0x26376eb: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26376f0: mov    rcx,QWORD PTR [rax]
    0x26376f3: mov    esi,0xbd83c46c
    0x26376f8: mov    edx,0x1
    0x26376fd: mov    rdi,rax
    0x2637700: call   QWORD PTR [rcx+0x28]
    0x2637703: lea    rsi,[rip+0x8b572b]        # 2eece35 <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x5d5>
    0x263770a: mov    rdi,rsp
    0x263770d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2637712: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2637717: mov    rbx,rax
    0x263771a: mov    rax,QWORD PTR [rbx]
    0x263771d: mov    r14,QWORD PTR [rax+0x40]
    0x2637721: mov    rdi,rsp
    0x2637724: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2637729: lea    rdx,[rip+0x8b5864]        # 2eecf94 <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x734>
    0x2637730: mov    esi,0xcd7a5a71
    0x2637735: xor    ecx,ecx
    0x2637737: mov    rdi,rbx
    0x263773a: mov    r8,rax
    0x263773d: call   r14
    0x2637740: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2637745: mov    rcx,QWORD PTR [rax]
    0x2637748: mov    esi,0xcd7a5a71
    0x263774d: mov    edx,0x1
    0x2637752: mov    rdi,rax
    0x2637755: call   QWORD PTR [rcx+0x28]
    0x2637758: mov    rdi,rsp
    0x263775b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2637760: lea    rdi,[rsp+0x8]
    0x2637765: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263776a: add    rsp,0x10
    0x263776e: pop    rbx
    0x263776f: pop    r14
    0x2637771: pop    r15
    0x2637773: ret
    0x2637774: jmp    2637783
    0x2637776: mov    rbx,rax
    0x2637779: mov    rdi,rsp
    0x263777c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2637781: jmp    2637786
    0x2637783: mov    rbx,rax
    0x2637786: lea    rdi,[rsp+0x8]
    0x263778b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2637790: mov    rdi,rbx
    0x2637793: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26376a0";
}
// XP2 pending 0x2638560
void c6::Clans::LogStats() {
    /* XP2 assembly
    0x2638560: push   rbp
    0x2638561: push   r15
    0x2638563: push   r14
    0x2638565: push   r13
    0x2638567: push   r12
    0x2638569: push   rbx
    0x263856a: sub    rsp,0xf8
    0x2638571: mov    r15,rdi
    0x2638574: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2638579: mov    rcx,QWORD PTR [rax]
    0x263857c: mov    esi,0xbd83c46c
    0x2638581: mov    rdi,rax
    0x2638584: call   QWORD PTR [rcx+0x48]
    0x2638587: mov    r13,rax
    0x263858a: test   r13,r13
    0x263858d: je     2638911
    0x2638593: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2638598: mov    rdi,rax
    0x263859b: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26385a0: mov    r12d,eax
    0x26385a3: lea    r14,[r15+0xd8]
    0x26385aa: mov    rdi,r14
    0x26385ad: call   1f70d10 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::operator->()@plt>
    0x26385b2: mov    rdi,rax
    0x26385b5: call   1f2ce90 <GameCore::Barbarian::Manager::GetTribes() const@plt>
    0x26385ba: mov    rdi,rax
    0x26385bd: call   1ee6ed0 <Types::Vector<GameCore::Barbarian::Instance, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26385c2: mov    ebx,eax
    0x26385c4: test   ebx,ebx
    0x26385c6: je     26388c0
    0x26385cc: lea    rbp,[rsp+0x58]
    0x26385d1: mov    rdi,rbp
    0x26385d4: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x26385d9: mov    rdi,rbp
    0x26385dc: mov    esi,ebx
    0x26385de: call   1f4f960 <eastl::vector<int, eastl::allocator>::resize(unsigned int)@plt>
    0x26385e3: mov    rdi,r14
    0x26385e6: call   1f70d10 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::operator->()@plt>
    0x26385eb: mov    rdi,rax
    0x26385ee: call   1f3db30 <GameCore::Barbarian::Manager::GetPlayer() const@plt>
    0x26385f3: mov    rdi,rax
    0x26385f6: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26385fb: mov    rbx,rax
    0x26385fe: mov    rdi,rbx
    0x2638601: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x2638606: mov    DWORD PTR [rsp+0xc],r12d
    0x263860b: mov    QWORD PTR [rsp+0x50],r15
    0x2638610: mov    QWORD PTR [rsp+0x78],rax
    0x2638615: mov    rdi,rbx
    0x2638618: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x263861d: mov    QWORD PTR [rsp],rax
    0x2638621: lea    rdi,[rsp+0x78]
    0x2638626: mov    rsi,rsp
    0x2638629: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x263862e: test   al,al
    0x2638630: je     2638686
    0x2638632: lea    rbp,[rsp+0x78]
    0x2638637: lea    r15,[rsp+0x58]
    0x263863c: mov    r12,rsp
    0x263863f: nop
    0x2638640: mov    rdi,rbp
    0x2638643: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2638648: mov    rdi,rax
    0x263864b: call   1f28580 <GameCore::Unit::Instance::GetBarbarianTribeIndex() const@plt>
    0x2638650: mov    ebx,eax
    0x2638652: test   ebx,ebx
    0x2638654: js     263866f
    0x2638656: mov    rdi,r15
    0x2638659: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x263865e: cmp    ebx,eax
    0x2638660: jge    263866f
    0x2638662: mov    rdi,r15
    0x2638665: mov    esi,ebx
    0x2638667: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x263866c: add    DWORD PTR [rax],0x1
    0x263866f: mov    rdi,rbp
    0x2638672: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2638677: mov    rdi,rbp
    0x263867a: mov    rsi,r12
    0x263867d: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2638682: test   al,al
    0x2638684: jne    2638640
    0x2638686: mov    rdi,r14
    0x2638689: call   1f70d10 <GameCore::ParentPtr<GameCore::Barbarian::Manager>::operator->()@plt>
    0x263868e: mov    rdi,rax
    0x2638691: call   1f2ce90 <GameCore::Barbarian::Manager::GetTribes() const@plt>
    0x2638696: mov    rbx,rax
    0x2638699: mov    rdi,rbx
    0x263869c: call   1f95a70 <Types::Vector<GameCore::Barbarian::Instance, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26386a1: mov    rbp,rax
    0x26386a4: mov    rdi,rbx
    0x26386a7: call   1ef9d60 <Types::Vector<GameCore::Barbarian::Instance, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26386ac: mov    rbx,rax
    0x26386af: cmp    rbp,rbx
    0x26386b2: je     26388b4
    0x26386b8: lea    r14,[rip+0x8b478e]        # 2eece4d <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x5ed>
    0x26386bf: lea    r12,[rsp+0x58]
    0x26386c4: mov    QWORD PTR [rsp+0x18],r13
    0x26386c9: mov    QWORD PTR [rsp+0x10],rbx
    0x26386ce: mov    rdi,rbp
    0x26386d1: call   1e770c0 <GameCore::Barbarian::Instance::IsAlive() const@plt>
    0x26386d6: test   al,al
    0x26386d8: je     26388a4
    0x26386de: mov    rdi,rbp
    0x26386e1: call   1f95550 <GameCore::Barbarian::Instance::GetTribeNameReference() const@plt>
    0x26386e6: test   rax,rax
    0x26386e9: je     26386f6
    0x26386eb: mov    rdi,rax
    0x26386ee: call   1e3b520 <GameCore::Definition::BarbarianTribeName::GetTribeDisplayName() const@plt>
    0x26386f3: mov    r14,rax
    0x26386f6: mov    rdi,rbp
    0x26386f9: call   1e8b820 <GameCore::Barbarian::Instance::GetTribeIndex() const@plt>
    0x26386fe: mov    r15d,eax
    0x2638701: mov    rdi,rbp
    0x2638704: call   1f59f10 <GameCore::Barbarian::Instance::GetConversionPoints() const@plt>
    0x2638709: mov    QWORD PTR [rsp+0x48],rax
    0x263870e: mov    rdi,rbp
    0x2638711: call   1f4d370 <GameCore::Barbarian::Instance::GetLocalFoodYield() const@plt>
    0x2638716: mov    DWORD PTR [rsp+0x8],eax
    0x263871a: mov    rdi,r12
    0x263871d: mov    esi,r15d
    0x2638720: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2638725: mov    r12d,DWORD PTR [rax]
    0x2638728: mov    rdi,QWORD PTR [rsp+0x50]
    0x263872d: mov    esi,r15d
    0x2638730: call   1edab40 <GameCore::Barbarian::ClansManager::CountTribeUniqueUnitClaims(int) const@plt>
    0x2638735: mov    ebx,eax
    0x2638737: mov    rdi,rbp
    0x263873a: call   1e55930 <GameCore::Barbarian::Instance::GetDynamicProperties() const@plt>
    0x263873f: mov    rcx,QWORD PTR [rax]
    0x2638742: mov    esi,0xf52acf1
    0x2638747: mov    rdi,rax
    0x263874a: call   QWORD PTR [rcx+0x70]
    0x263874d: mov    rdi,rax
    0x2638750: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2638755: mov    QWORD PTR [rsp+0x40],rax
    0x263875a: mov    rdi,rbp
    0x263875d: call   1e55930 <GameCore::Barbarian::Instance::GetDynamicProperties() const@plt>
    0x2638762: mov    rcx,QWORD PTR [rax]
    0x2638765: mov    esi,0x4bdc643a
    0x263876a: mov    rdi,rax
    0x263876d: call   QWORD PTR [rcx+0x70]
    0x2638770: mov    rdi,rax
    0x2638773: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2638778: mov    QWORD PTR [rsp+0x38],rax
    0x263877d: mov    rdi,rbp
    0x2638780: call   1e55930 <GameCore::Barbarian::Instance::GetDynamicProperties() const@plt>
    0x2638785: mov    rcx,QWORD PTR [rax]
    0x2638788: mov    esi,0x6d0cafa
    0x263878d: mov    rdi,rax
    0x2638790: call   QWORD PTR [rcx+0x70]
    0x2638793: mov    rdi,rax
    0x2638796: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x263879b: mov    QWORD PTR [rsp+0x20],rax
    0x26387a0: mov    QWORD PTR [rsp+0x28],rbx
    0x26387a5: mov    QWORD PTR [rsp+0x30],r12
    0x26387aa: mov    rdi,rbp
    0x26387ad: call   1e55930 <GameCore::Barbarian::Instance::GetDynamicProperties() const@plt>
    0x26387b2: mov    rcx,QWORD PTR [rax]
    0x26387b5: mov    esi,0x5766bce2
    0x26387ba: mov    rdi,rax
    0x26387bd: call   QWORD PTR [rcx+0x70]
    0x26387c0: mov    rdi,rax
    0x26387c3: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x26387c8: mov    r12d,eax
    0x26387cb: mov    rdi,rbp
    0x26387ce: call   1e55930 <GameCore::Barbarian::Instance::GetDynamicProperties() const@plt>
    0x26387d3: mov    rcx,QWORD PTR [rax]
    0x26387d6: mov    esi,0xbe04240d
    0x26387db: mov    rdi,rax
    0x26387de: call   QWORD PTR [rcx+0x70]
    0x26387e1: mov    rdi,rax
    0x26387e4: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x26387e9: mov    r13d,eax
    0x26387ec: mov    rdi,rsp
    0x26387ef: lea    rsi,[rip+0x7c455c]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26387f6: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26387fb: lea    rbx,[rsp+0x78]
    0x2638800: mov    rdi,rbx
    0x2638803: mov    rsi,r14
    0x2638806: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x263880b: mov    rdi,rbx
    0x263880e: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2638813: mov    rbx,rax
    0x2638816: mov    r14,rsp
    0x2638819: mov    eax,0x0
    0x263881e: mov    rdi,r14
    0x2638821: lea    rsi,[rip+0x8b465a]        # 2eece82 <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x622>
    0x2638828: mov    edx,DWORD PTR [rsp+0xc]
    0x263882c: mov    ecx,r15d
    0x263882f: mov    r8,rbx
    0x2638832: mov    r9d,DWORD PTR [rsp+0x8]
    0x2638837: push   r13
    0x2638839: push   r12
    0x263883b: push   QWORD PTR [rsp+0x30]
    0x263883f: push   QWORD PTR [rsp+0x50]
    0x2638843: push   QWORD PTR [rsp+0x60]
    0x2638847: push   QWORD PTR [rsp+0x50]
    0x263884b: push   QWORD PTR [rsp+0x60]
    0x263884f: push   QWORD PTR [rsp+0x80]
    0x2638856: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x263885b: add    rsp,0x40
    0x263885f: lea    rdi,[rsp+0x78]
    0x2638864: call   1e2f960 <Localization::String::~String()@plt>
    0x2638869: mov    r13,QWORD PTR [rsp+0x18]
    0x263886e: mov    rax,QWORD PTR [r13+0x0]
    0x2638872: mov    rbx,QWORD PTR [rax+0x20]
    0x2638876: mov    rdi,r14
    0x2638879: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x263887e: mov    rcx,rax
    0x2638881: xor    eax,eax
    0x2638883: mov    rdi,r13
    0x2638886: mov    rsi,rcx
    0x2638889: call   rbx
    0x263888b: mov    rdi,r14
    0x263888e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2638893: mov    rbx,QWORD PTR [rsp+0x10]
    0x2638898: lea    r14,[rip+0x8b45ae]        # 2eece4d <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x5ed>
    0x263889f: lea    r12,[rsp+0x58]
    0x26388a4: add    rbp,0x1b0
    0x26388ab: cmp    rbx,rbp
    0x26388ae: jne    26386ce
    0x26388b4: lea    rdi,[rsp+0x58]
    0x26388b9: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x26388be: jmp    2638911
    0x26388c0: lea    rsi,[rip+0x7c448b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26388c7: lea    rbx,[rsp+0x78]
    0x26388cc: mov    rdi,rbx
    0x26388cf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26388d4: lea    rsi,[rip+0x8b458f]        # 2eece6a <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x60a>
    0x26388db: xor    eax,eax
    0x26388dd: mov    rdi,rbx
    0x26388e0: mov    edx,r12d
    0x26388e3: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26388e8: mov    rax,QWORD PTR [r13+0x0]
    0x26388ec: mov    rbx,QWORD PTR [rax+0x20]
    0x26388f0: lea    rdi,[rsp+0x78]
    0x26388f5: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26388fa: mov    rcx,rax
    0x26388fd: xor    eax,eax
    0x26388ff: mov    rdi,r13
    0x2638902: mov    rsi,rcx
    0x2638905: call   rbx
    0x2638907: lea    rdi,[rsp+0x78]
    0x263890c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2638911: add    rsp,0xf8
    0x2638918: pop    rbx
    0x2638919: pop    r12
    0x263891b: pop    r13
    0x263891d: pop    r14
    0x263891f: pop    r15
    0x2638921: pop    rbp
    0x2638922: ret
    0x2638923: jmp    2638968
    0x2638925: jmp    2638968
    0x2638927: jmp    2638968
    0x2638929: jmp    2638968
    0x263892b: mov    rbx,rax
    0x263892e: lea    rdi,[rsp+0x78]
    0x2638933: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2638938: jmp    2638975
    0x263893a: jmp    2638968
    0x263893c: jmp    2638942
    0x263893e: jmp    2638968
    0x2638940: jmp    2638968
    0x2638942: mov    rbx,rax
    0x2638945: jmp    2638954
    0x2638947: mov    rbx,rax
    0x263894a: lea    rdi,[rsp+0x78]
    0x263894f: call   1e2f960 <Localization::String::~String()@plt>
    0x2638954: mov    rdi,rsp
    0x2638957: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x263895c: jmp    263896b
    0x263895e: jmp    2638968
    0x2638960: jmp    2638968
    0x2638962: jmp    2638968
    0x2638964: jmp    2638968
    0x2638966: jmp    2638968
    0x2638968: mov    rbx,rax
    0x263896b: lea    rdi,[rsp+0x58]
    0x2638970: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2638975: mov    rdi,rbx
    0x2638978: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2638560";
}
#endif // XP2 scaffold
