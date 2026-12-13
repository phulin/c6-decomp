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
    throw "TODO: reconstruct 0x201cee0";
}
// XP2 pending 0x201cf10
c6::AIController::~AIController() {
    throw "TODO: reconstruct 0x201cf10";
}
// XP2 pending 0x201cf20
bool c6::AIController::Initialize(GameCore::IDType id, GameCore::AI::Control::Callbacks * functionoid) {
    throw "TODO: reconstruct 0x201cf20";
}
// XP2 pending 0x2021440
GameCore::AI::Control::ControlPriority c6::AIController::GetRecruitPriority() const {
    throw "TODO: reconstruct 0x2021440";
}
// XP2 pending 0x200dc90
GameCore::AI::Control::Callbacks & c6::AIController::GetCallbacks() const {
    throw "TODO: reconstruct 0x200dc90";
}
// XP2 pending 0x213c870
void c6::AIController::SetRunPriority(GameCore::AI::Control::ControlPriority priority) {
    throw "TODO: reconstruct 0x213c870";
}
// XP2 pending 0x201ce70
void c6::AIController::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x201ce70";
}
// XP2 pending 0x201ce00
void c6::AIController::Write(Serialization::OStream & stream) const {
    throw "TODO: reconstruct 0x201ce00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Control::Manager
// XP2 pending 0x201d2b0
c6::AIControl::AIControl() {
    throw "TODO: reconstruct 0x201d2b0";
}
// XP2 pending 0x201d690
c6::AIControl::~AIControl() {
    throw "TODO: reconstruct 0x201d690";
}
// XP2 pending 0x201d9a0
void c6::AIControl::Initialize(GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x201d9a0";
}
// XP2 pending 0x201dde0
void c6::AIControl::InitializePostLoad() {
    throw "TODO: reconstruct 0x201dde0";
}
// XP2 pending 0x201d810
void c6::AIControl::Uninitialize() {
    throw "TODO: reconstruct 0x201d810";
}
// XP2 pending 0x2018e10
bool c6::AIControl::IsInitialized() const {
    throw "TODO: reconstruct 0x2018e10";
}
// XP2 pending 0x201e410
GameCore::AI::Control::Instance * c6::AIControl::CreateController(GameCore::AI::Control::Callbacks * functionoid) {
    throw "TODO: reconstruct 0x201e410";
}
// XP2 pending 0x201f040
void c6::AIControl::SubmitContract(GameCore::AI::Control::Handle & contract) {
    throw "TODO: reconstruct 0x201f040";
}
// XP2 pending 0x201f0e0
void c6::AIControl::DirectlyAddContract(GameCore::AI::Control::Contract * contract) {
    throw "TODO: reconstruct 0x201f0e0";
}
// XP2 pending 0x201f100
void c6::AIControl::RemoveContract(GameCore::IDType id) {
    throw "TODO: reconstruct 0x201f100";
}
// XP2 pending 0x201f1e0
GameCore::AI::Control::Contract * c6::AIControl::FindContract(GameCore::IDType id) {
    throw "TODO: reconstruct 0x201f1e0";
}
// XP2 pending 0x201f250
bool c6::AIControl::CheckContract(GameCore::IDType id) const {
    throw "TODO: reconstruct 0x201f250";
}
// XP2 pending 0x201dc60
void c6::AIControl::OnUnitCreated(GameCore::Unit::Instance * unit) {
    throw "TODO: reconstruct 0x201dc60";
}
// XP2 pending 0x201dd70
void c6::AIControl::OnPlayerConnectionChange(GameCore::PlayerTypes player) {
    throw "TODO: reconstruct 0x201dd70";
}
// XP2 pending 0x201f3a0
void c6::AIControl::GetMyCities(GameCore::IDType id, GameCore::IdList & cityList) const {
    throw "TODO: reconstruct 0x201f3a0";
}
// XP2 pending 0x201f470
void c6::AIControl::RecruitUnits(GameCore::AI::Control::ControlPriority priority, GameCore::IDType id, GameCore::AI::Control::UnitEvaluator * evaluator, int value, bool overrideLocks) const {
    throw "TODO: reconstruct 0x201f470";
}
// XP2 pending 0x201f930
void c6::AIControl::AssignCity(GameCore::IDType cityId, GameCore::IDType controlId) const {
    throw "TODO: reconstruct 0x201f930";
}
// XP2 pending 0x201dbd0
void c6::AIControl::InitArchive() {
    throw "TODO: reconstruct 0x201dbd0";
}
// XP2 pending 0x201d0c0
void c6::AIControl::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x201d0c0";
}
// XP2 pending 0x201cf80
void c6::AIControl::Write(Serialization::OStream & stream) const {
    throw "TODO: reconstruct 0x201cf80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>
// XP2 pending 0x283c600
c6::CampRegion::RegionEvaluator(GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> &&) {
    throw "TODO: reconstruct 0x283c600";
}
// XP2 pending 0x283c730
c6::CampRegion::~RegionEvaluator() {
    throw "TODO: reconstruct 0x283c730";
}
// XP2 pending 0x283c760
c6::CampRegion::~RegionEvaluator() {
    throw "TODO: reconstruct 0x283c760";
}
// XP2 pending 0x283dc10
c6::CampRegion::RegionEvaluator() {
    throw "TODO: reconstruct 0x283dc10";
}
// XP2 pending 0x2832ad0
void c6::CampRegion::Initialize(GameCore::PlayerTypes player, GameCore::IDType region, c6::CampRegion::EvalFcn evaluator, c6::CampRegion::InitFcn initializor) {
    throw "TODO: reconstruct 0x2832ad0";
}
// XP2 pending 0x2832db0
bool c6::CampRegion::HasLocation() const {
    throw "TODO: reconstruct 0x2832db0";
}
// XP2 pending 0x2832e10
c6::CampRegion::iterator c6::CampRegion::begin() {
    throw "TODO: reconstruct 0x2832e10";
}
// XP2 pending 0x2832e00
c6::CampRegion::iterator c6::CampRegion::end() {
    throw "TODO: reconstruct 0x2832e00";
}
// XP2 pending 0x2832df0
GameCore::Barbarian::CampLocationEvaluation & c6::CampRegion::back() {
    throw "TODO: reconstruct 0x2832df0";
}
// XP2 pending 0x2832dc0
const GameCore::Barbarian::CampLocationEvaluation & c6::CampRegion::back() const {
    throw "TODO: reconstruct 0x2832dc0";
}
// XP2 pending 0x283ce30
int & c6::CampRegion::Scratchpad() {
    throw "TODO: reconstruct 0x283ce30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Barbarian::CampLocation
// XP2 pending 0x2833270
AutoVariableString c6::CampLocation::toString() const {
    throw "TODO: reconstruct 0x2833270";
}
// XP2 pending 0x28337f0
GameCore::Barbarian::CampLocation & c6::CampLocation::operator=(const GameCore::Barbarian::CampLocation & rhs) {
    throw "TODO: reconstruct 0x28337f0";
}
// XP2 pending 0x2839610
GameCore::Barbarian::CampLocation & c6::CampLocation::operator=(GameCore::Barbarian::CampLocation && rhs) {
    throw "TODO: reconstruct 0x2839610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Barbarian::CampLocationEvaluation
// XP2 pending 0x283cc80
c6::CampSite::CampSite(GameCore::Barbarian::CampLocationEvaluation &&) {
    throw "TODO: reconstruct 0x283cc80";
}
// XP2 pending 0x283ce40
GameCore::Barbarian::CampLocationEvaluation & c6::CampSite::operator=(const GameCore::Barbarian::CampLocationEvaluation &) {
    throw "TODO: reconstruct 0x283ce40";
}
// XP2 pending 0x283d590
GameCore::Barbarian::CampLocationEvaluation & c6::CampSite::operator=(GameCore::Barbarian::CampLocationEvaluation &&) {
    throw "TODO: reconstruct 0x283d590";
}
// XP2 pending 0x2831f50
AutoVariableString c6::CampSite::toString() const {
    throw "TODO: reconstruct 0x2831f50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Barbarian::Instance
// XP2 pending 0x2838390
c6::BarbarianTribe::~BarbarianTribe() {
    throw "TODO: reconstruct 0x2838390";
}
// XP2 pending 0x2827970
const GameCore::City::Instance * c6::BarbarianTribe::GetNearestPlayerCity(int iMaxDistance, GameCore::PlayerTypes eOwner) const {
    throw "TODO: reconstruct 0x2827970";
}
// XP2 pending 0x2825470
AutoVariableString c6::BarbarianTribe::toString() const {
    throw "TODO: reconstruct 0x2825470";
}
// XP2 pending 0x2827590
void c6::BarbarianTribe::AdjustForceNeeded(uint & numMelee, uint & numRanged, uint & numSiege, uint & numSupport, GameCore::HandicapTypes handicap, bool raidingForce) const {
    throw "TODO: reconstruct 0x2827590";
}
// XP2 pending 0x28276a0
const GameCore::Definition::BarbarianAttackForce * c6::BarbarianTribe::GetAttackForceForTribe(GameCore::HandicapTypes targetHandicap, bool raidingForce) const {
    throw "TODO: reconstruct 0x28276a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Barbarian::Instance::ClanPlayerStats
// XP2 pending 0x282a970
c6::ClanPlayerStats::~ClanPlayerStats() {
    throw "TODO: reconstruct 0x282a970";
}
// XP2 pending 0x282a9f0
GameCore::Barbarian::Instance::ClanPlayerStats & c6::ClanPlayerStats::operator=(const GameCore::Barbarian::Instance::ClanPlayerStats &) {
    throw "TODO: reconstruct 0x282a9f0";
}
// XP2 pending 0x282ad90
c6::ClanPlayerStats::ClanPlayerStats(const GameCore::Barbarian::Instance::ClanPlayerStats &) {
    throw "TODO: reconstruct 0x282ad90";
}
// XP2 pending 0x282b140
c6::ClanPlayerStats::ClanPlayerStats(GameCore::Barbarian::Instance::ClanPlayerStats &&) {
    throw "TODO: reconstruct 0x282b140";
}
// XP2 pending 0x282b510
GameCore::Barbarian::Instance::ClanPlayerStats & c6::ClanPlayerStats::operator=(GameCore::Barbarian::Instance::ClanPlayerStats &&) {
    throw "TODO: reconstruct 0x282b510";
}
// XP2 pending 0x2829cf0
AutoVariableString c6::ClanPlayerStats::toString() const {
    throw "TODO: reconstruct 0x2829cf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Barbarian::Manager
// XP2 pending 0x28332c0
c6::BarbarianManager::~BarbarianManager() {
    throw "TODO: reconstruct 0x28332c0";
}
// XP2 pending 0x28333e0
c6::BarbarianManager::~BarbarianManager() {
    throw "TODO: reconstruct 0x28333e0";
}
// XP2 pending 0x282ea30
void c6::BarbarianManager::AdjustForceNeeded(int tribe, uint & numMelee, uint & numRanged, uint & numSiege, uint & numSupport, GameCore::HandicapTypes handicap, bool raidingForce) const {
    throw "TODO: reconstruct 0x282ea30";
}
// XP2 pending 0x282eb00
GameCore::Definition::BarbarianAttackForceReference c6::BarbarianManager::GetAttackForceForTribe(int tribe, GameCore::HandicapTypes targetHandicap, bool raidingForce) const {
    throw "TODO: reconstruct 0x282eb00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::FreeCities::Instance
// XP2 pending 0x29507b0
c6::FreeCity::~FreeCity() {
    throw "TODO: reconstruct 0x29507b0";
}
// XP2 pending 0x2cb2690
int c6::FreeCity::GetIndex() const {
    throw "TODO: reconstruct 0x2cb2690";
}
// XP2 pending 0x2cb2630
const GameCore::PlotCoord & c6::FreeCity::GetLocation() const {
    throw "TODO: reconstruct 0x2cb2630";
}
// XP2 pending 0x2cb26a0
int c6::FreeCity::GetX() const {
    throw "TODO: reconstruct 0x2cb26a0";
}
// XP2 pending 0x2cb26b0
int c6::FreeCity::GetY() const {
    throw "TODO: reconstruct 0x2cb26b0";
}
// XP2 pending 0x294bc20
AutoVariableString c6::FreeCity::toString() const {
    throw "TODO: reconstruct 0x294bc20";
}
// XP2 pending 0x294bbc0
void c6::FreeCity::InitializeSignals() {
    throw "TODO: reconstruct 0x294bbc0";
}
// XP2 pending 0x294cbd0
bool c6::FreeCity::StartRetaliationBehaviorTree(GameCore::PlayerTypes target) {
    throw "TODO: reconstruct 0x294cbd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::FreeCities::Manager
// XP2 pending 0x294ede0
c6::FreeCitiesManager::~FreeCitiesManager() {
    throw "TODO: reconstruct 0x294ede0";
}
// XP2 pending 0x294ee70
c6::FreeCitiesManager::~FreeCitiesManager() {
    throw "TODO: reconstruct 0x294ee70";
}
// XP2 pending 0x294dd90
void c6::FreeCitiesManager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    throw "TODO: reconstruct 0x294dd90";
}
// XP2 pending 0x294de10
GameCore::FreeCities::Manager * c6::FreeCitiesManager::CreateComponent() {
    throw "TODO: reconstruct 0x294de10";
}
// XP2 pending 0x2cead50
const GameCore::Player::Instance & c6::FreeCitiesManager::GetPlayer() const {
    throw "TODO: reconstruct 0x2cead50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Barbarian::ClansManager
// XP2 pending 0x283b040
c6::Clans::~Clans() {
    throw "TODO: reconstruct 0x283b040";
}
// XP2 pending 0x283b160
GameCore::Barbarian::ClansManager & c6::Clans::operator=(GameCore::Barbarian::ClansManager &&) {
    throw "TODO: reconstruct 0x283b160";
}
// XP2 pending 0x2636e20
c6::Clans::Clans() {
    throw "TODO: reconstruct 0x2636e20";
}
// XP2 pending 0x263c5c0
void c6::Clans::LogEvent(int iTribeIndex, String::Basic sEvent) {
    throw "TODO: reconstruct 0x263c5c0";
}
// XP2 pending 0x2638c40
GameCore::BarbarianTribeTypes c6::Clans::SelectTribeTypeForPlot(GameCore::Map::Plot::Instance * pkPlot) const {
    throw "TODO: reconstruct 0x2638c40";
}
// XP2 pending 0x2638d60
int c6::Clans::GetTribePriorityForPlot(GameCore::BarbarianTribeTypes eTribeType, GameCore::Map::Plot::Instance * pkPlot) const {
    throw "TODO: reconstruct 0x2638d60";
}
// XP2 pending 0x2638ec0
bool c6::Clans::TestBarbarianTribeMapCondition(GameCore::Definition::BarbarianTribe_MapConditionSet * pkSetInfo, GameCore::Map::Plot::Instance * pkPlot) {
    throw "TODO: reconstruct 0x2638ec0";
}
// XP2 pending 0x263a260
GameCore::TechTypes c6::Clans::GetBestTechStealForTribe(GameCore::Barbarian::Instance * pkTribe) const {
    throw "TODO: reconstruct 0x263a260";
}
// XP2 pending 0x263c7a0
AutoVariableString c6::Clans::toString() const {
    throw "TODO: reconstruct 0x263c7a0";
}
// XP2 pending 0x263b250
void c6::Clans::OnTribeClaimedUniqueUnit(GameCore::Barbarian::Instance * pkTribe, GameCore::UnitTypes eUnit) {
    throw "TODO: reconstruct 0x263b250";
}
// XP2 pending 0x263b140
void c6::Clans::OnTribeStoleTech(GameCore::Barbarian::Instance * pkTribe, GameCore::TechTypes eTech) {
    throw "TODO: reconstruct 0x263b140";
}
// XP2 pending 0x263b360
void c6::Clans::OnTribeConvertedToCiv(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x263b360";
}
// XP2 pending 0x263c460
void c6::Clans::OnGameTurnEnded(uint uiCurrentTurn) {
    throw "TODO: reconstruct 0x263c460";
}
// XP2 pending 0x26376a0
void c6::Clans::InitializeLogging() {
    throw "TODO: reconstruct 0x26376a0";
}
// XP2 pending 0x2638560
void c6::Clans::LogStats() {
    throw "TODO: reconstruct 0x2638560";
}
#endif // XP2 scaffold
