#include "GameCore/City/Founding.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/ProjectProduction.hpp"
#include "GameCore/Unit/Commands/Production.hpp"

#include "GameCore/Map/Player/Visibility/Instance.hpp"

#include <stdexcept>

namespace Simulation::ProductionCommands {

// Linux XP2 RVA 0x2421bf0
void Player::EditUnitModifiedDistrictPercent(Int delta) {
    district_percent = Int(Hash(district_percent) + Hash(delta));
}

// Linux XP2 RVA 0x2428e10
void Player::EditUnitModifiedProjectPercent(Int delta) {
    project_percent = Int(Hash(project_percent) + Hash(delta));
}

// Linux XP2 RVA 0x2421c40
void Player::EditUnitModifiedWonderPercent(Int delta) {
    wonder_percent = Int(Hash(wonder_percent) + Hash(delta));
}

// Linux XP2 RVA 0x26d4560
Int Player::GetUnitModifiedDistrictPercent() const { return district_percent; }

// Linux XP2 RVA 0x2d8f8d0
Int Player::GetUnitModifiedProjectPercent() const { return project_percent; }

// Linux XP2 RVA 0x26d4550
Int Player::GetUnitModifiedWonderPercent() const { return wonder_percent; }

namespace {
using SkipTurn::EventType;
constexpr Hash construct = 0xb164c04c, construct_wonder = 0xa2ae6a48;

const Player& player(const World& world, const GameCore::Unit::Instance& unit) {
    static const Player empty{};
    const auto it = world.players.find(unit.owner);
    return it == world.players.end() ? empty : it->second;
}

bool ready(const Actor& actor) {
    return Builder::GetBuildCharges(actor.unit) > 0 && !actor.unit.IsGreatPerson() &&
           actor.operations.unit.CanMove();
}

struct Site {
    Int index;
    const PlotYield::Plot& plot;
    GameCore::City::Instance& city;
};

std::optional<Site> site(const World& world, const Actor& actor, bool check_owner) {
    const auto& rules = world.build.yields;
    const auto* p = rules.map.GetPlot(actor.unit.operations.location);
    if (!p) return {};
    const auto& plot = rules.plots.at(p->index);
    if (check_owner && plot.owner != -1 && plot.owner != actor.unit.owner) return {};
    auto& players = world.build.game.players;
    const auto owner = players.find(plot.owner);
    if (owner == players.end()) return {};
    auto& cities = owner->second.cities;
    const auto city = cities.find(plot.city_id);
    if (city == cities.end()) return {};
    return Site{p->index, plot, city->second};
}

bool district_site(const World& world, const Site& target, bool complete) {
    const auto type = target.plot.GetDistrictType();
    return type != -1 && target.plot.IsDistrictComplete() == complete &&
           !world.build.yields.defs.districts.at(type).internal_only;
}

bool match(std::span<const Charge> rows, Int target, Int unit, Int& percent) {
    for (const auto& row : rows) {
        if (row.target == -1 || row.target != target || row.unit == -1 || row.unit != unit) continue;
        percent = row.percent;
        return true;
    }
    return false;
}

// Keep the signed low word after the fixed-point product, before dividing by 100.
Int contribution(Int cost, Int percent) {
    const auto cost_q8 = Int(Hash(cost) << 8);
    const auto percent_q8 = Int(Hash(percent) << 8);
    return Int((std::int64_t{cost_q8} * percent_q8) >> 8) / 100;
}

const BuildingDefinition* definition(const GameCore::City::BuildQueue& queue, Int index) {
    const auto* catalog = queue.effects.buildings;
    return catalog && Hash(index) < catalog->definitions.size() ? &catalog->definitions[index] : nullptr;
}

ProductionRules front_rules(const GameCore::City::BuildQueue& queue) {
    const auto* front = queue.Front();
    if (!front) return {};
    if (queue.effects.rules_for) return queue.effects.rules_for(*front);
    if (const auto* def = definition(queue, queue.GetCurrentProductionBuilding())) return def->rules;
    if ((front->item.kind == ProductionKind::district && queue.effects.districts) ||
        (front->item.kind == ProductionKind::project && queue.effects.projects)) return {};
    throw std::invalid_argument("missing production rules for the current order");
}

void add_building(GameCore::City::BuildQueue& queue, Int index, Int percent) {
    const auto rules = front_rules(queue);
    auto cost = rules.cost;
    if (index != queue.GetCurrentProductionBuilding() || (queue.effects.buildings && queue.effects.buildings->costs)) {
        if (!definition(queue, index)) throw std::invalid_argument("missing wonder production cost");
        cost = queue.GetBuildingProductionCost(index);
    }
    queue.AddProgress(rules, contribution(cost, percent), 0, true);
}

void add_district(const Site& target, Int percent) {
    auto& queue = target.city.queue;
    if (!queue.effects.districts) throw std::invalid_argument("missing district production");
    const auto cost = queue.GetDistrictProductionCost(target.plot.GetDistrictType());
    queue.AddProgress(front_rules(queue), contribution(cost, percent), 0, true);
}

void report(const World& world, Actor& actor, Hash action, bool activity) {
    auto& manager = actor.operations;
    if (world.observer_can_see && world.observer_can_see(actor.unit.owner))
        manager.Send({EventType(0xb6b48d9c), 0, actor.unit.operations.location.x,
                      actor.unit.operations.location.y});
    if (!world.local_visibility || !world.local_visibility->IsVisible(actor.unit.operations.location)) return;
    if (activity) manager.Send({EventType::activity, 0, Int(action)});
    else manager.Send({EventType(0x981a9186), action});
}

void destroy(World& world, Actor& actor) {
    actor.operations.Send({EventType(0xc1300ee7), 0, 0});
    world.build.game.DelayedDestroy(&actor.unit);
}

void consume(World& world, Actor& actor) {
    Builder::ChangeBuildCharges(actor.unit, -1, actor.operations.effects);
    if (Builder::GetBuildCharges(actor.unit) <= 0) return destroy(world, actor);
    auto& grants = world.build.game.grants;
    grants.players.at(actor.unit.owner).movement.FinishUnitMoves(actor.unit.id, grants.reports);
}
} // namespace

}

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7ea30
BuildingProduction::BuildingProduction(Simulation::ProductionCommands::World& world) : BaseHandler(Simulation::ProductionCommands::building), world(world) {}

// Linux XP2 RVA 0x2d7ebd0
bool BuildingProduction::CanAddProduction(const GameCore::Unit::Instance& unit, Simulation::ProductionCommands::Int index, Simulation::ProductionCommands::Int& percent) const {
    return Simulation::ProductionCommands::match(world.buildings, index, unit.type, percent);
}

// Linux XP2 RVA 0x2d7ea50
bool BuildingProduction::CanStart(const Simulation::UnitCommands::Actor& actor, const Command&, bool, Simulation::UnitCommands::Values*) {
    if (!Simulation::ProductionCommands::ready(actor)) return false;
    const auto target = Simulation::ProductionCommands::site(world, actor, true);
    if (!target || !Simulation::ProductionCommands::district_site(world, *target, true)) return false;
    const auto& queue = target->city.queue;
    const auto index = queue.GetCurrentProductionBuilding();
    Simulation::ProductionCommands::Int percent = 0;
    return index != -1 && queue.GetConstructionPlot(index) == target->index &&
           CanAddProduction(actor.unit, index, percent);
}

// Linux XP2 RVA 0x2d7ecb0
void BuildingProduction::Start(Simulation::UnitCommands::Actor& actor, const Command& command) {
    const auto target = Simulation::ProductionCommands::site(world, actor, false);
    if (!target) return;
    auto& queue = target->city.queue;
    const auto index = queue.GetCurrentProductionBuilding();
    Simulation::ProductionCommands::Int percent = 0;
    if (!CanAddProduction(actor.unit, index, percent)) return;
    Simulation::ProductionCommands::add_building(queue, index, percent);
    Simulation::ProductionCommands::report(world, actor, Simulation::ProductionCommands::construct, true);
    Simulation::ProductionCommands::consume(world, actor);
    BaseHandler::Start(actor, command);
}

// Linux XP2 RVA 0x2d801f0
DistrictProduction::DistrictProduction(Simulation::ProductionCommands::World& world) : BaseHandler(Simulation::ProductionCommands::district), world(world) {}

// Linux XP2 RVA 0x2d805a0
Request DistrictProduction::MakeRequest(const GameCore::XP2::Unit::Commands::Manager& manager) {
    Request result;
    result.runtime_id = manager.GetHandlerIDFromHash(Simulation::ProductionCommands::district);
    return result;
}

// Linux XP2 RVA 0x2d80210
bool DistrictProduction::CanStart(const Simulation::UnitCommands::Actor& actor, const Command&, bool, Simulation::UnitCommands::Values*) {
    if (!Simulation::ProductionCommands::ready(actor) || Simulation::ProductionCommands::player(world, actor.unit).GetUnitModifiedDistrictPercent() <= 0) return false;
    const auto target = Simulation::ProductionCommands::site(world, actor, true);
    return target && Simulation::ProductionCommands::district_site(world, *target, false) &&
           target->city.queue.GetCurrentProduction(Simulation::ProductionKind::district) == target->plot.GetDistrictType();
}

// Linux XP2 RVA 0x2d80380
void DistrictProduction::Start(Simulation::UnitCommands::Actor& actor, const Command& command) {
    const auto target = Simulation::ProductionCommands::site(world, actor, false);
    if (!target) return;
    Simulation::ProductionCommands::add_district(*target, Simulation::ProductionCommands::player(world, actor.unit).GetUnitModifiedDistrictPercent());
    Simulation::ProductionCommands::report(world, actor, Simulation::ProductionCommands::construct, true);
    Simulation::ProductionCommands::consume(world, actor);
    BaseHandler::Start(actor, command);
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d931f0
DistrictProduction::DistrictProduction(Simulation::ProductionCommands::World& world) : GameCore::Unit::Commands::DistrictProduction(world) {}

// Linux XP2 RVA 0x2d93390
bool DistrictProduction::CanAddProduction(const GameCore::Unit::Instance& unit, Simulation::ProductionCommands::Int index, Simulation::ProductionCommands::Int& percent) const {
    const auto modifier = Simulation::ProductionCommands::player(world, unit).GetUnitModifiedDistrictPercent();
    if (modifier <= 0) return Simulation::ProductionCommands::match(world.districts, index, unit.type, percent);
    percent = modifier;
    return true;
}

// Linux XP2 RVA 0x2d93210
bool DistrictProduction::CanStart(const Simulation::UnitCommands::Actor& actor, const GameCore::Unit::Commands::Command&, bool, Simulation::UnitCommands::Values*) {
    if (!Simulation::ProductionCommands::ready(actor)) return false;
    const auto target = Simulation::ProductionCommands::site(world, actor, true);
    if (!target || !Simulation::ProductionCommands::district_site(world, *target, false)) return false;
    const auto type = target->plot.GetDistrictType();
    Simulation::ProductionCommands::Int percent = 0;
    return target->city.queue.GetCurrentProduction(Simulation::ProductionKind::district) == type &&
           CanAddProduction(actor.unit, type, percent);
}

// Linux XP2 RVA 0x2d934a0
void DistrictProduction::Start(Simulation::UnitCommands::Actor& actor, const GameCore::Unit::Commands::Command& command) {
    const auto target = Simulation::ProductionCommands::site(world, actor, false);
    Simulation::ProductionCommands::Int percent = 0;
    if (!target || !CanAddProduction(actor.unit, target->plot.GetDistrictType(), percent)) return;
    Simulation::ProductionCommands::add_district(*target, percent);
    Simulation::ProductionCommands::report(world, actor, Simulation::ProductionCommands::construct, true);
    Simulation::ProductionCommands::consume(world, actor);
    GameCore::Unit::Commands::BaseHandler::Start(actor, command);
}

} // namespace GameCore::Unit::Commands::XP2

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8f4e0
ProjectProduction::ProjectProduction(Simulation::ProductionCommands::World& world) : BaseHandler(Simulation::ProductionCommands::project), world(world) {}

// Linux XP2 RVA 0x2d8f880
Request ProjectProduction::MakeRequest(const GameCore::XP2::Unit::Commands::Manager& manager) {
    Request result;
    result.runtime_id = manager.GetHandlerIDFromHash(Simulation::ProductionCommands::project);
    return result;
}

// Linux XP2 RVA 0x2d8f500
bool ProjectProduction::CanStart(const Simulation::UnitCommands::Actor& actor, const Command&, bool, Simulation::UnitCommands::Values*) {
    if (!Simulation::ProductionCommands::ready(actor) || Simulation::ProductionCommands::player(world, actor.unit).GetUnitModifiedProjectPercent() <= 0) return false;
    const auto target = Simulation::ProductionCommands::site(world, actor, true);
    if (!target || target->plot.GetDistrictType() == -1) return false;
    const auto& queue = target->city.queue;
    const auto index = queue.GetCurrentProduction(Simulation::ProductionKind::project);
    const auto* projects = queue.effects.projects;
    if (!projects || Simulation::ProductionCommands::Hash(index) >= projects->definitions.size()) return false;
    const auto required = projects->definitions[index].prerequisite_district;
    return required != -1 &&
           world.build.yields.defs.AreSameOrReplacement(required, target->plot.GetDistrictType()) &&
           !target->city.turn.GetProjectProduction();
}

// Linux XP2 RVA 0x2d8f660
void ProjectProduction::Start(Simulation::UnitCommands::Actor& actor, const Command& command) {
    const auto target = Simulation::ProductionCommands::site(world, actor, false);
    if (!target) return;
    auto& queue = target->city.queue;
    if (!queue.effects.projects) throw std::invalid_argument("missing project production");
    const auto index = queue.GetCurrentProduction(Simulation::ProductionKind::project);
    const auto modifier = Simulation::ProductionCommands::player(world, actor.unit).GetUnitModifiedProjectPercent();
    const auto percent = Simulation::ProductionCommands::Int(Simulation::ProductionCommands::Hash(modifier) * Simulation::ProductionCommands::Hash(Simulation::Builder::GetBuildCharges(actor.unit)));
    const auto cost = queue.GetProjectProductionCost(index);
    queue.AddProgress(Simulation::ProductionCommands::front_rules(queue), Simulation::ProductionCommands::contribution(cost, percent), 0, true);
    target->city.turn.SetProjectProduction(true);
    Simulation::ProductionCommands::report(world, actor, Simulation::ProductionCommands::construct, false);
    // At 0x2d8f816 the current charge count is passed as a positive delta.
    Simulation::Builder::ChangeBuildCharges(actor.unit, Simulation::Builder::GetBuildCharges(actor.unit), actor.operations.effects);
    Simulation::ProductionCommands::destroy(world, actor);
    BaseHandler::Start(actor, command);
}

// Linux XP2 RVA 0x2d922d0
WonderProduction::WonderProduction(Simulation::ProductionCommands::World& world) : BaseHandler(Simulation::ProductionCommands::wonder), world(world) {}

// Linux XP2 RVA 0x2d926f0
Request WonderProduction::MakeRequest(const GameCore::XP2::Unit::Commands::Manager& manager) {
    Request result;
    result.runtime_id = manager.GetHandlerIDFromHash(Simulation::ProductionCommands::wonder);
    return result;
}

// Linux XP2 RVA 0x2d922f0
bool WonderProduction::CanStart(const Simulation::UnitCommands::Actor& actor, const Command&, bool, Simulation::UnitCommands::Values*) {
    if (!Simulation::ProductionCommands::ready(actor) || Simulation::ProductionCommands::player(world, actor.unit).GetUnitModifiedWonderPercent() <= 0) return false;
    const auto target = Simulation::ProductionCommands::site(world, actor, true);
    if (!target || target->plot.wonder == -1 || world.build.yields.IsWonderComplete(target->plot)) return false;
    const auto& queue = target->city.queue;
    const auto index = queue.GetCurrentProductionBuilding();
    if (index != target->plot.wonder) return false;
    const auto limit = world.wonder_max_era;
    if (limit <= 0) return true;
    const auto* def = Simulation::ProductionCommands::definition(queue, index);
    if (!def) return false;
    const auto& grants = world.build.game.grants;
    if (def->civic != -1) {
        const auto era = grants.civics.definitions.at(def->civic).era;
        if (grants.civics.eras.at(era).chronology > limit) return false;
    }
    if (def->technology != -1) {
        const auto era = grants.techs.definitions.at(def->technology).era;
        if (grants.techs.eras.at(era).chronology > limit) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2d924d0
void WonderProduction::Start(Simulation::UnitCommands::Actor& actor, const Command& command) {
    const auto target = Simulation::ProductionCommands::site(world, actor, false);
    if (!target) return;
    Simulation::ProductionCommands::add_building(target->city.queue, target->plot.wonder,
                 Simulation::ProductionCommands::player(world, actor.unit).GetUnitModifiedWonderPercent());
    Simulation::ProductionCommands::report(world, actor, Simulation::ProductionCommands::construct_wonder, true);
    Simulation::ProductionCommands::consume(world, actor);
    BaseHandler::Start(actor, command);
}

// Linux XP2 RVA 0x2d835f0
HarvestWonder::HarvestWonder(Simulation::ProductionCommands::World& world) : BaseHandler(Simulation::ProductionCommands::harvest_wonder), world(world) {}

// Linux XP2 RVA 0x2d838d0
Request HarvestWonder::MakeRequest(const GameCore::XP2::Unit::Commands::Manager& manager) {
    Request result;
    result.runtime_id = manager.GetHandlerIDFromHash(Simulation::ProductionCommands::harvest_wonder);
    return result;
}

// Linux XP2 RVA 0x2d83610
bool HarvestWonder::CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) { return false; }

// Linux XP2 RVA 0x2d83620
void HarvestWonder::Start(Simulation::UnitCommands::Actor& actor, const Command& command) {
    const auto target = Simulation::ProductionCommands::site(world, actor, false);
    if (!target) return;
    const auto index = target->plot.wonder;
    auto& queue = target->city.queue;
    const auto half = Simulation::ProductionCommands::contribution(queue.GetProgress({Simulation::ProductionKind::building, index}), 50);
    const auto& yields = world.build.yields.defs.types;
    world.build.game.grants.GrantYield(actor.unit.owner, yields.gold, half, yields);
    queue.AddProgress(Simulation::ProductionCommands::front_rules(queue), half);
    queue.RemoveBuilding(index);
    Simulation::ProductionCommands::report(world, actor, Simulation::ProductionCommands::construct_wonder, false);
    Simulation::ProductionCommands::consume(world, actor);
    BaseHandler::Start(actor, command);
}

// Linux XP2 RVA 0x2d80130
void DistrictProduction::Register(GameCore::XP2::Unit::Commands::Manager& manager, Simulation::ProductionCommands::World& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d801b0
std::unique_ptr<DistrictProduction> DistrictProduction::Create(Simulation::ProductionCommands::World& state) {
    return std::make_unique<DistrictProduction>(state);
}

// Linux XP2 RVA 0x2d92210
void WonderProduction::Register(GameCore::XP2::Unit::Commands::Manager& manager, Simulation::ProductionCommands::World& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d92290
std::unique_ptr<WonderProduction> WonderProduction::Create(Simulation::ProductionCommands::World& state) {
    return std::make_unique<WonderProduction>(state);
}

// Linux XP2 RVA 0x2d83530
void HarvestWonder::Register(GameCore::XP2::Unit::Commands::Manager& manager, Simulation::ProductionCommands::World& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d835b0
std::unique_ptr<HarvestWonder> HarvestWonder::Create(Simulation::ProductionCommands::World& state) {
    return std::make_unique<HarvestWonder>(state);
}

// Linux XP2 RVA 0x2d7e950
void BuildingProduction::Register(GameCore::XP2::Unit::Commands::Manager& manager, Simulation::ProductionCommands::World& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d7e9d0
std::unique_ptr<BuildingProduction> BuildingProduction::Create(Simulation::ProductionCommands::World& state) {
    return std::make_unique<BuildingProduction>(state);
}

// Linux XP2 RVA 0x2d8f420
void ProjectProduction::Register(GameCore::XP2::Unit::Commands::Manager& manager, Simulation::ProductionCommands::World& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d8f4a0
std::unique_ptr<ProjectProduction> ProjectProduction::Create(Simulation::ProductionCommands::World& state) {
    return std::make_unique<ProjectProduction>(state);
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d93100
void DistrictProduction::Register(GameCore::XP2::Unit::Commands::Manager& manager, Simulation::ProductionCommands::World& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d93180
std::unique_ptr<DistrictProduction> DistrictProduction::Create(Simulation::ProductionCommands::World& state) {
    return std::make_unique<DistrictProduction>(state);
}

} // namespace GameCore::Unit::Commands::XP2

namespace Simulation::ProductionCommands {

void World::Register(GameCore::XP2::Unit::Commands::Manager& manager) {
    GameCore::Unit::Commands::DistrictProduction::Register(manager, *this);
    GameCore::Unit::Commands::WonderProduction::Register(manager, *this);
    GameCore::Unit::Commands::HarvestWonder::Register(manager, *this);
    GameCore::Unit::Commands::BuildingProduction::Register(manager, *this);
    GameCore::Unit::Commands::ProjectProduction::Register(manager, *this);
    GameCore::Unit::Commands::XP2::DistrictProduction::Register(manager, *this);
}

} // namespace Simulation::ProductionCommands

namespace GameCore::Unit::Commands {

// XP2 pending 0x2d7ea10
GameCore::UnitCommandTypes BuildingProduction::GetCommandType() {
    /* XP2 assembly
    0x2d7ea10: push   rax
    0x2d7ea11: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d7ea16: mov    rcx,QWORD PTR [rax]
    0x2d7ea19: mov    rcx,QWORD PTR [rcx+0x90]
    0x2d7ea20: mov    esi,0xfd1bd244
    0x2d7ea25: mov    rdi,rax
    0x2d7ea28: pop    rax
    0x2d7ea29: jmp    rcx
    */
    ::xp2::unimplemented(0x2d7ea10);
}

// Linux XP2 RVA 0x2d7ef50
BuildingProduction::~BuildingProduction() = default;

// Linux XP2 RVA 0x2d805f0
DistrictProduction::~DistrictProduction() = default;

// Linux XP2 RVA 0x2d83920
HarvestWonder::~HarvestWonder() = default;

// Linux XP2 RVA 0x2d8f8f0
ProjectProduction::~ProjectProduction() = default;

// Linux XP2 RVA 0x2d92750
WonderProduction::~WonderProduction() = default;

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d93750
DistrictProduction::~DistrictProduction() = default;

} // namespace GameCore::Unit::Commands::XP2
