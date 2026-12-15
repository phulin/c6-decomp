#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Player/EventManager.hpp"

#include "GameCore/Unit/Operations/Fortify.hpp"
#include "Simulation/ClanBribes.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::UnitPillage {
namespace ops = SkipTurn;

namespace {
Id whole(Id amount) { return Id(Hash(amount) << 8); }
Id percent(Id amount, Id rate) { return Id(Hash(amount) * Hash(rate)) / 100; }
Id adjusted(Id amount, Id bonus) {
    return bonus > 0 ? percent(amount, Id(100u + Hash(bonus))) : amount;
}

template<class T>
const T& lookup(const std::map<Id, T>& entries, Id key) {
    static const T empty{};
    auto it = entries.find(key);
    return it == entries.end() ? empty : it->second;
}

bool enough(const Simulation::Movement::Unit& unit, Id cost) {
    return unit.GetMovesRemaining() >= whole(unit.GetMaxMoves()) ||
           unit.GetMovesRemaining() >= whole(cost);
}
} // namespace

GameCore::Unit::Instance& World::Actor(const GameCore::Unit::Operations::Manager& manager) const {
    auto& player = build.game.grants.players.at(manager.context.owner);
    auto& unit = player.units.at(manager.context.unit_id);
    if (&manager.operations != &unit.operations || &manager.unit != &player.movement.units.at(unit.id))
        throw std::invalid_argument("Pillage and repair require the live unit and queue");
    return unit;
}

GameCore::City::Instance* World::Owner(const Plot& p) const {
    const auto& plot = build.yields.plots.at(p.index);
    auto player = build.game.players.find(plot.owner);
    if (player == build.game.players.end()) return nullptr;
    auto& cities = player->second.cities;
    auto it = cities.find(plot.city_id);
    return it == cities.end() ? nullptr : &it->second;
}

const Plot* World::Resolve(std::optional<PlotCoord> coord) const {
    return coord ? build.yields.map.GetPlot(*coord) : nullptr;
}

const Modifiers& World::Effects(const GameCore::Unit::Instance& unit) const {
    static const Modifiers empty{};
    const auto& units = lookup(players, unit.owner).units;
    auto it = units.find(unit.id);
    return it == units.end() ? empty : it->second;
}

// Linux XP2 RVA 0x2be2480
bool Modifiers::GetAdvancedPillaging() const {
    return advanced;
}

Id World::Cost(const GameCore::Unit::Instance& unit) const {
    return Effects(unit).GetAdvancedPillaging() ? advanced_cost : movement_cost;
}

void World::Spend(const GameCore::Unit::Instance& unit) {
    auto& grants = build.game.grants;
    grants.players.at(unit.owner).movement.ChangeUnitMovesRemaining(
        unit.id, whole(Id(0u - Hash(Cost(unit)))), grants.reports);
}

void World::Finish(const GameCore::Unit::Instance& unit) {
    auto& grants = build.game.grants;
    grants.players.at(unit.owner).movement.FinishUnitMoves(unit.id, grants.reports);
}

// Linux XP2 RVA 0x2be0aa0
bool CanPillage(const Simulation::Movement::Unit& unit) {
    return Fortify::IsCombat(unit) && (!unit.embarked || unit.fight_while_embarked) && unit.domain != 1;
}

bool World::Hostile(const GameCore::Unit::Operations::Manager& manager, const Plot& p) const {
    const auto owner = build.yields.plots.at(p.index).owner;
    if (owner == -1) return true;
    if (!at_war(manager.context.owner, owner)) return false;
    if (!build.game.grants.game.IsBarbarian(manager.context.owner)) return true;
    if (const auto* barbarians = build.game.grants.barbarians)
        return !ClanBribes::blocksUnit(*barbarians, Actor(manager), owner);
    const auto it = bribe_turns.find({manager.unit.tribe, owner});
    return it == bribe_turns.end() || it->second <= 0 || clan_exclusions.contains(manager.unit.type);
}

bool World::IsActiveCamp(Id improvement) const {
    const auto* caps = build.game.grants.game.capability_manager;
    return (caps ? GameCore::Barbarian::ClansManager::IsActive(*caps) : clans_active) &&
           improvement == build.GetBarbarianCampImprovement();
}

bool World::Target(const GameCore::Unit::Operations::Manager& manager, const Plot* p, bool xp2) const {
    if (!p || !CanPillage(manager.unit)) return false;
    const auto& plot = build.yields.plots.at(p->index);
    if ((xp2 && plot.impassable) || !Hostile(manager, *p) || !manager.unit.CanMove()) return false;
    if (plot.improvement != -1) return !plot.pillaged && !IsActiveCamp(plot.improvement);
    const auto district = plot.GetDistrictType();
    return district != -1 && !build.yields.defs.districts.at(district).internal_only &&
           plot.IsDistrictComplete() && !plot.IsDistrictPillaged();
}

bool World::Repairable(const GameCore::Unit::Operations::Manager& manager, const Plot* p, bool xp2) const {
    const auto& unit = Actor(manager);
    if (!p || Builder::GetBuildCharges(unit) <= 0 || !manager.unit.CanMove()) return false;
    const auto& plot = build.yields.plots.at(p->index);
    const Id type = plot.improvement;
    if (type == -1 || !plot.pillaged || (xp2 && build.tiles.at(p->index).flooded)) return false;
    if (Hash(type) < build.definitions.size()) {
        const auto& def = build.definitions[type];
        if (def.mode == Builder::Mode::ordinary && !def.units.empty()) {
            const auto& restricted = lookup(repair_only, type);
            const auto& types = build.game.grants.types;
            Id i = 0;
            for (const auto& row : def.units) {
                if (!restricted.contains(i) || types.at(row.unit).hash == types.at(unit.type).hash) break;
                ++i;
            }
            if (Hash(i) == def.units.size()) return false;
        }
    }
    if (plot.owner == -1 || plot.owner == unit.owner) return true;
    const auto* owner = build.yields.players.GetValidPlayer(plot.owner);
    return owner && owner->suzerain == unit.owner;
}

// Linux XP2 RVA 0x2b70a40
void World::OnImprovementPillaged(Id player, const Plot* p, Id type) {
    if (!p || build.yields.plots.at(p->index).owner != player) return;
    const Id after = build.GetResourceExtractableAt(player, p, -1);
    const Id before = build.GetResourceExtractableAt(player, p, type);
    build.HandleResourceChangeOnTile(player, p, before, after);
}

// Linux XP2 RVA 0x2b709c0
void World::OnImprovementRepaired(Id player, const Plot* p, Id type) {
    if (!p || build.yields.plots.at(p->index).owner != player) return;
    const Id after = build.GetResourceExtractableAt(player, p, type);
    const Id before = build.GetResourceExtractableAt(player, p, -1);
    build.HandleResourceChangeOnTile(player, p, before, after);
}

// Linux XP2 RVA 0x2a39570
void World::SetImprovementPillaged(const Plot* p, bool value, Id actor) {
    if (!p) return;
    auto& plot = build.yields.plots.at(p->index);
    if (plot.pillaged == value || plot.impassable) return;
    plot.pillaged = value;
    const Id type = plot.improvement;
    if (improvement_changed) improvement_changed(*p, type, value);
    if (value) {
        auto& signals = build.game.grants.game.GetSignals();
        if (signals.pillage == this) signals.improvement_pillaged.Emit(p, type);
        else if (plot.owner != -1) OnImprovementPillaged(plot.owner, p, type);
        if (actor != -1 && plot.owner != -1 && Hash(plot.improvement) < build.definitions.size() &&
            Owner(*p) && notify_owner) notify_owner(*p, actor);
    } else {
        for (const auto& boost : build.boosts) build.OnImprovementConstructed(*p, type, boost);
        auto& signals = build.game.grants.game.GetSignals();
        if (signals.pillage == this) signals.improvement_repaired.Emit(p, type);
        else if (plot.owner != -1) OnImprovementRepaired(plot.owner, p, type);
    }
    if (!messages_disabled && update_appeal) update_appeal(*p);
}

// Linux XP2 RVA 0x20e3570
bool Route::IsRoute() const {
    return type != -1;
}

// Linux XP2 RVA 0x242d6a0
Id Route::GetRouteType() const {
    return type;
}

// Linux XP2 RVA 0x2bcea10
bool Route::IsRoutePillaged() const {
    return movement.pillaged;
}

// Linux XP2 RVA 0x2bcd600
void World::SetRoutePillaged(const Plot& p, bool value) {
    auto& route = routes.at(p.index);
    if (route.IsRoutePillaged() == value) return;
    route.movement.pillaged = value;
    if (connectivity) connectivity(p, 0x3f);
}

// Linux XP2 RVA 0x2bcd910
void World::SetRoutePillaged(PlotCoord coord, bool value) {
    if (auto* p = Resolve(coord)) SetRoutePillaged(*p, value);
}

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da53c0
Pillage::Pillage(Simulation::UnitPillage::World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2da5c90
Simulation::UnitPillage::Hash Pillage::GetOperationHash() { return 0x4885d724; }

} // namespace GameCore::Unit::Operations

namespace Simulation::UnitPillage {

bool World::PillageCheck(const GameCore::Unit::Operations::Manager& manager, const Plot* p, bool xp2, bool visible_only,
                         Preview* preview) const {
    if (!Target(manager, p, xp2)) return false;
    if (visible_only) return true;
    const auto& unit = Actor(manager);
    if (preview) {
        const auto base = GetPlunderType(*p);
        if (xp2) {
            for (Id i = 0; i <= Id(Plunder::heal); ++i) {
                const auto kind = Plunder(i);
                const bool scaled = kind != Plunder::heal;
                const Id amount = base == kind ? GetPlunderAmount(unit, *p, scaled) : 0;
                const Id extra = GetAdditionalPlunderAmounts(&unit, *p, scaled, kind);
                if (std::int64_t(amount) + extra > 0)
                    preview->amounts.emplace_back(kind, Id(Hash(amount) + Hash(extra)));
            }
        } else if (base != Plunder::none) {
            preview->amounts.emplace_back(base, GetPlunderAmount(unit, *p, base != Plunder::heal));
        }
    }
    if (enough(manager.unit, Cost(unit))) return true;
    if (preview) preview->insufficient_moves = true;
    return false;
}

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da53f0
bool Pillage::BaseCanStart(const Manager& manager, std::optional<Simulation::PlotCoord> coord, bool visible_only,
                           Simulation::UnitPillage::Preview* preview) const {
    return world.PillageCheck(manager, world.Resolve(coord), false, visible_only, preview);
}

// Local operation manager adapter without a result map.
bool Pillage::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord> coord,
                       bool visible_only) const {
    return BaseCanStart(manager, coord, visible_only);
}

// Linux XP2 RVA 0x2da5820
void Pillage::Start(Manager& manager, const Node&, Simulation::SkipTurn::StartData& data) const {
    auto& unit = world.Actor(manager);
    const auto* p = world.Resolve(unit.operations.location);
    if (p) {
        const Simulation::UnitPillage::Id improvement = world.build.yields.plots.at(p->index).improvement;
        manager.Send({Simulation::SkipTurn::EventType::started, hash, improvement});
        auto* stats = world.players.at(unit.owner).stats;
        if (!stats) throw std::logic_error("Pillage requires player stats");
        stats->ChangeNumPillagedTiles(1);
        Simulation::UnitPillage::Id building = -1, district = -1;
        if (improvement != -1) {
            world.SetImprovementPillaged(p, true, unit.owner);
        } else {
            auto* city = world.Owner(*p);
            auto* roster = city ? city->queue.effects.districts : nullptr;
            auto* work = roster ? roster->EditDistrictAt(p->location) : nullptr;
            if (!work) {
                data.remove = true;
                return;
            }
            building = world.first_pillagable_building(*city, *work);
            if (building != -1) {
                const Simulation::UnitPillage::Id cost = world.production_cost(*city, building);
                city->buildings.SetPillaged(building, true, false, unit.owner, city->queue, cost);
            } else {
                district = work->GetType();
                if (!work->state.complete || work->IsPillaged() ||
                    world.build.yields.defs.districts.at(district).internal_only) {
                    data.remove = true;
                    return;
                }
                roster->SetPillaged(district, p->location, true, unit.owner, -1, city->queue);
            }
        }
        if (world.on_pillage) world.on_pillage(unit, improvement, building, district, p->index);
        world.ExecutePostPillageEffects(&unit, p->location);
        world.Spend(unit);
        world.AwardPlunder(unit, *p);
        data.action = true;
    }
    data.remove = true;
}

// Linux XP2 RVA 0x2daa280
Repair::Repair(Simulation::UnitPillage::World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2daa6e0
Simulation::UnitPillage::Hash Repair::GetOperationHash() { return 0x08ca367f; }

// Linux XP2 RVA 0x2daa2b0
bool Repair::BaseCanStart(const Manager& manager, std::optional<Simulation::PlotCoord> coord) const {
    return world.Repairable(manager, world.Resolve(coord), false);
}

bool Repair::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord> coord,
                      bool) const {
    return BaseCanStart(manager, coord);
}

// Linux XP2 RVA 0x2daa430
void Repair::Start(Manager& manager, const Node&, Simulation::SkipTurn::StartData& data) const {
    auto& unit = world.Actor(manager);
    world.build.ReportObserver(manager, unit);
    const auto* p = world.Resolve(unit.operations.location);
    const Simulation::UnitPillage::Id improvement = p ? world.build.yields.plots.at(p->index).improvement : -1;
    if (improvement != -1) {
        manager.Send({Simulation::SkipTurn::EventType::started, hash, improvement});
        world.SetImprovementPillaged(world.Resolve(unit.operations.location), false, -1);
        const auto* local = world.build.GetLocalPlayerVisibility();
        if (local && local->IsVisible(unit.operations.location))
            manager.Send({Simulation::SkipTurn::EventType(0x981a9186), 0x81e30c58});
        world.Finish(unit);
        data.action = true;
    }
    data.remove = true;
}

// Linux XP2 RVA 0x2da5ed0
PillageRoute::PillageRoute(Simulation::UnitPillage::World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2da61f0
Simulation::UnitPillage::Hash PillageRoute::GetOperationHash() { return 0xcd8cd1ee; }

// Linux XP2 RVA 0x2da5f00
bool PillageRoute::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord> coord,
                            bool visible_only) const {
    const auto* p = world.Resolve(coord);
    if (!p || !Simulation::UnitPillage::CanPillage(manager.unit) || !world.Hostile(manager, *p) ||
        world.build.yields.plots.at(p->index).GetDistrictType() != -1) return false;
    const Simulation::UnitPillage::Id cost = world.Cost(world.Actor(manager));
    const auto& route = world.routes.at(p->index);
    return manager.unit.CanMove() && route.GetRouteType() != -1 && !route.IsRoutePillaged() &&
           (visible_only || Simulation::UnitPillage::enough(manager.unit, cost));
}

// Linux XP2 RVA 0x2da60e0
void PillageRoute::Start(Manager& manager, const Node&, Simulation::SkipTurn::StartData& data) const {
    auto& unit = world.Actor(manager);
    const auto* p = manager.context.has_plot ? world.Resolve(unit.operations.location) : nullptr;
    if (p && world.routes.at(p->index).IsRoute()) {
        manager.Send({Simulation::SkipTurn::EventType::started, hash, world.routes.at(p->index).GetRouteType()});
        world.SetRoutePillaged(unit.operations.location, true);
        world.Spend(unit);
        data.action = true;
    }
    data.remove = true;
}

// Linux XP2 RVA 0x2daa900
RepairRoute::RepairRoute(Simulation::UnitPillage::World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2daaa50
Simulation::UnitPillage::Hash RepairRoute::GetOperationHash() { return 0x0d9c021e; }

// Linux XP2 RVA 0x2daa930
bool RepairRoute::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord> coord,
                          bool) const {
    const auto* p = world.Resolve(coord);
    if (!p) return false;
    const auto& unit = world.Actor(manager);
    const auto& route = world.routes.at(p->index);
    return Simulation::Builder::GetBuildCharges(unit) > 0 && !unit.IsGreatPerson() && manager.unit.CanMove() &&
           route.IsRoute() && route.IsRoutePillaged();
}

// Linux XP2 RVA 0x2daa990
void RepairRoute::Start(Manager& manager, const Node&, Simulation::SkipTurn::StartData& data) const {
    auto& unit = world.Actor(manager);
    const auto* p = world.Resolve(unit.operations.location);
    if (p && world.routes.at(p->index).IsRoute()) {
        manager.Send({Simulation::SkipTurn::EventType::started, hash, world.routes.at(p->index).GetRouteType()});
        world.SetRoutePillaged(unit.operations.location, false);
        world.Finish(unit);
        data.action = true;
    }
    data.remove = true;
}

} // namespace GameCore::Unit::Operations

namespace Simulation::UnitPillage {

// Linux XP2 RVA 0x21f1380
Plunder NameToPlunderType(Hash hash) {
    switch (hash) {
    case 0x0b90a0a5: return Plunder::science;
    case 0x3df735fb: return Plunder::gold;
    case 0xda2e0de6: return Plunder::culture;
    case 0xc3e39b3a: return Plunder::faith;
    case 0xd3765604: return Plunder::heal;
    default: return Plunder::none;
    }
}

// Linux XP2 RVA 0x28df180
Plunder World::GetPlunderType(const Plot& p) const {
    const auto& plot = build.yields.plots.at(p.index);
    const Id district = plot.GetDistrictType();
    const auto& reward = district == -1 ? lookup(improvements, plot.improvement) : lookup(districts, district);
    return NameToPlunderType(reward.type);
}

Id World::Scale(const GameCore::Unit::Instance* unit, Id amount) const {
    const auto& grants = build.game.grants;
    if (unit && unit->owner != -1) {
        const auto& player = grants.players.at(unit->owner);
        const Id techs = player.techs.GetPercentCompleteAllTechs(grants.techs);
        const Id civics = player.culture.GetPercentCompleteAllCivics(grants.civics);
        amount = ProductionCosts{}.ComputeCostEscalation(1, amount, escalation, std::max(techs, civics));
    }
    return grants.AdjustForGameSpeed(amount);
}

// Linux XP2 RVA 0x2be0830
Id World::CalculateImprovementPlunder(const GameCore::Unit::Instance* unit, Id type) const {
    if (Hash(type) >= build.yields.defs.improvements.size()) return 0;
    return Scale(unit, lookup(improvements, type).amount);
}

// Linux XP2 RVA 0x2be0760
Id World::CalculateDistrictPlunder(const GameCore::Unit::Instance* unit, Id type) const {
    if (Hash(type) >= build.yields.defs.districts.size()) return 0;
    return Scale(unit, lookup(districts, type).amount);
}

// Linux XP2 RVA 0x2be0900
Id World::CalculateAdditionalDistrictPlunder(const GameCore::Unit::Instance* unit, Id district, Id amount) const {
    if (Hash(district) >= build.yields.defs.districts.size()) return 0;
    return Scale(unit, amount);
}

// Linux XP2 RVA 0x2be09d0
Id World::CalculateAdditionalPlunder(const GameCore::Unit::Instance* unit, Id improvement, Id amount) const {
    if (Hash(improvement) >= build.yields.defs.improvements.size()) return 0;
    return Scale(unit, amount);
}

// Linux XP2 RVA 0x28df210
Id World::GetPlunderAmount(const GameCore::Unit::Instance& unit, const Plot& p, bool scaled) const {
    const auto& plot = build.yields.plots.at(p.index);
    const auto& player = lookup(players, unit.owner);
    const Id district = plot.GetDistrictType();
    if (district != -1) {
        const Id amount = scaled ? CalculateDistrictPlunder(&unit, district) : lookup(districts, district).amount;
        return adjusted(amount, player.live ? player.live->modifiers.pillage_district : player.district_percent);
    }
    if (plot.improvement == -1) return 0;
    const Id amount = scaled ? CalculateImprovementPlunder(&unit, plot.improvement)
                             : lookup(improvements, plot.improvement).amount;
    return adjusted(amount, player.live ? player.live->modifiers.pillage_improvement : player.improvement_percent);
}

// Linux XP2 RVA 0x2b32980
std::vector<Id> Player::GetAdditionalPillagingAmountImprovement(Id type, Plunder kind) const {
    std::vector<Id> amounts;
    if (live) {
        for (const auto& row : live->additional_pillage)
            if (row.improvement == type && row.plunder == static_cast<Id>(kind)) amounts.push_back(row.amount);
        return amounts;
    }
    for (const auto& row : additional)
        if (row.improvement == type && row.kind == kind) amounts.push_back(row.amount);
    return amounts;
}

// Linux XP2 RVA 0x2b32a30
std::vector<Id> Player::GetAdditionalPillagingAmountDistrict(Id type, Plunder kind) const {
    std::vector<Id> amounts;
    if (live) {
        for (const auto& row : live->additional_pillage)
            if (row.district == type && row.plunder == static_cast<Id>(kind)) amounts.push_back(row.amount);
        return amounts;
    }
    for (const auto& row : additional)
        if (row.district == type && row.kind == kind) amounts.push_back(row.amount);
    return amounts;
}

// Linux XP2 RVA 0x28df340
Id World::GetAdditionalPlunderAmounts(const GameCore::Unit::Instance* unit, const Plot& p, bool scaled,
                                      Plunder kind) const {
    if (!unit || unit->owner == -1) return 0;
    const auto& plot = build.yields.plots.at(p.index);
    const auto& player = lookup(players, unit->owner);
    const Id district = plot.GetDistrictType();
    const auto amounts = district == -1
        ? player.GetAdditionalPillagingAmountImprovement(plot.improvement, kind)
        : player.GetAdditionalPillagingAmountDistrict(district, kind);
    Hash total = 0;
    for (Id amount : amounts) {
        // Even district extras pass the improvement index to the scaled overload.
        total += Hash(scaled ? CalculateAdditionalPlunder(unit, plot.improvement, amount) : amount);
    }
    return adjusted(Id(total), player.live ? player.live->modifiers.pillage_improvement : player.improvement_percent);
}

// Linux XP2 RVA 0x28df520
void World::ExecutePostPillageEffects(GameCore::Unit::Instance* unit, PlotCoord coord) {
    if (!unit || !coord.IsValid() || unit->owner == -1) return;
    const auto* p = Resolve(coord);
    auto* city = p ? Owner(*p) : nullptr;
    if (!city) return;
    const auto& player = lookup(players, unit->owner);
    const auto* identity = build.game.identities ? build.game.identities->find(unit->owner) : nullptr;
    Id loyalty = 0;
    if (city->key.owner == unit->owner)
        loyalty = identity ? identity->GetPostPillageLocalLoyalty() : player.local_loyalty;
    else if (at_war(unit->owner, city->key.owner))
        loyalty = identity ? identity->GetPostPillageForeignLoyalty() : player.foreign_loyalty;
    if (loyalty != 0) {
        if (!build.game.identities) throw std::logic_error("Post-pillage loyalty requires an identity context");
        city->identity.ChangeLoyalty(*build.game.identities, whole(loyalty));
    }
    if (!at_war(unit->owner, city->key.owner)) return;
    const Id amount = Effects(*unit).heal;
    if (amount == 0) return;
    const Id before = unit->health.damage;
    unit->health.ChangeDamage(Id(0u - Hash(amount)), health);
    health.UnitHealed(unit->health, amount, Id(Hash(before) - Hash(unit->health.damage)));
}

// Linux XP2 RVA 0x28de530
void World::AwardPlunder(GameCore::Unit::Instance& unit, const Plot& p) {
    auto& grants = build.game.grants;
    const auto& plot = build.yields.plots.at(p.index);
    const Id district = plot.GetDistrictType(), improvement = plot.improvement;
    const auto base = GetPlunderType(p);
    const auto& types = build.yields.defs.types;
    const Id yields[]{types.science, types.gold, types.culture, types.faith};
    for (Id i = 0; i <= Id(Plunder::heal); ++i) {
        const auto kind = Plunder(i);
        const bool scaled = kind != Plunder::heal;
        const Id amount = kind == base ? GetPlunderAmount(unit, p, scaled) : 0;
        const Partners partners = joint_war ? joint_war(unit.owner, plot.owner) : Partners{};
        const Id extra = GetAdditionalPlunderAmounts(&unit, p, scaled, kind);
        // ADD/JLE tests signed positivity with overflow, before the wrapped value is used.
        if (std::int64_t(amount) + extra <= 0) continue;
        const Id total = Id(Hash(amount) + Hash(extra));
        if (kind == Plunder::heal) {
            const Id healing = GetPlunderAmount(unit, p, false);
            unit.health.ChangeDamage(Id(0u - Hash(healing)), health);
        } else {
            grants.GrantYield(unit.owner, yields[i], whole(total), types);
            for (Id partner : partners.players) {
                if (partner != unit.owner)
                    grants.GrantYield(partner, yields[i], whole(percent(total, partners.percent)), types);
            }
        }
        Id bonus = district != -1 ? unit.religion.GetDistrictFaithOnPlunder() : 0;
        if (bonus == 0 && improvement != -1) bonus = unit.religion.GetImprovementFaithOnPlunder();
        if (bonus != 0) grants.GrantYield(unit.owner, types.faith, whole(bonus), types);
    }
}

} // namespace Simulation::UnitPillage

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da5db0
Simulation::UnitOperations::PillageParameters* Pillage::EditParameters(Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<Simulation::UnitOperations::PillageParameters*>(parameters);
}

// Linux XP2 RVA 0x2da5dc0
const Simulation::UnitOperations::PillageParameters* Pillage::GetParameters(const Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<const Simulation::UnitOperations::PillageParameters*>(parameters);
}

// Linux XP2 RVA 0x2daa7e0
Simulation::UnitOperations::RepairParameters* Repair::EditParameters(Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<Simulation::UnitOperations::RepairParameters*>(parameters);
}

// Linux XP2 RVA 0x2daa7f0
const Simulation::UnitOperations::RepairParameters* Repair::GetParameters(const Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<const Simulation::UnitOperations::RepairParameters*>(parameters);
}

// Linux XP2 RVA 0x2da51e0
bool Pillage::Register(Simulation::UnitOperations::Registry& registry, Simulation::UnitPillage::World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2da5210
std::unique_ptr<Pillage> Pillage::Create(Simulation::UnitPillage::World& world) {
    return std::make_unique<Pillage>(world);
}

// Linux XP2 RVA 0x2da5250
Simulation::UnitPillage::Id Pillage::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da5bb0
Simulation::UnitPillage::Id Pillage::GetRequestImprovementType(std::shared_ptr<Simulation::SkipTurn::Parameters> parameters) {
    return parameters ? GetParameters(parameters.get())->improvement : -1;
}

// Linux XP2 RVA 0x2da5bd0
void Pillage::SetAsRequestImprovementType(std::shared_ptr<Simulation::SkipTurn::Parameters> parameters, Simulation::UnitPillage::Id improvement) {
    if (parameters) EditParameters(parameters.get())->improvement = improvement;
}

// Linux XP2 RVA 0x2da5c70
Simulation::SkipTurn::Request Pillage::MakeRequest(const Simulation::SkipTurn::Context& context) {
    return {{GetOperationType(context)}};
}

// Linux XP2 RVA 0x2da5d90
Pillage::~Pillage() = default;

// Linux XP2 RVA 0x2da5ea0
Simulation::UnitPillage::Id PillageRoute::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da6200
PillageRoute::~PillageRoute() = default;

// Linux XP2 RVA 0x2daa0c0
bool Repair::Register(Simulation::UnitOperations::Registry& registry, Simulation::UnitPillage::World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2daa0f0
std::unique_ptr<Repair> Repair::Create(Simulation::UnitPillage::World& world) {
    return std::make_unique<Repair>(world);
}

// Linux XP2 RVA 0x2daa130
Simulation::UnitPillage::Id Repair::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2daa590
bool Repair::MakeRequest(const Simulation::UnitOperations::Registry& registry, Simulation::UnitPillage::Id improvement, Simulation::SkipTurn::Request& out) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return false;
    out.runtime_id = handler->GetType();
    out.parameters = handler->MakeParameters();
    EditParameters(out.parameters.get())->improvement = improvement;
    return true;
}

// Linux XP2 RVA 0x2daa7c0
Repair::~Repair() = default;

// Linux XP2 RVA 0x2daa8d0
Simulation::UnitPillage::Id RepairRoute::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2daaa60
RepairRoute::~RepairRoute() = default;

} // namespace GameCore::Unit::Operations

namespace Simulation::UnitOperations {

// Linux XP2 RVA 0x2da5ce0
PillageParameters::PillageParameters(const GameCore::Map::Improvement::Builder& world) : definitions{world} {}

// Linux XP2 RVA 0x2da5360
std::string PillageParameters::toString() const {
    const auto& rows = definitions.world.definitions;
    const Id index = definitions.GetIndex(improvement);
    const char* name = Hash(index) < rows.size() ? rows[index].GetTypeName() : "";
    return "improvement type: " + std::to_string(improvement) + " (" + name +
           "), uiModifiers: " + std::to_string(Hash(modifiers));
}

// Linux XP2 RVA 0x2da5d70
PillageParameters::~PillageParameters() = default;

// Linux XP2 RVA 0x2daa710
RepairParameters::RepairParameters(const GameCore::Map::Improvement::Builder& world) : definitions{world} {
    improvement = -1;
}

// Linux XP2 RVA 0x2daa220
std::string RepairParameters::toString() const {
    const auto& rows = definitions.world.definitions;
    const Id index = definitions.GetIndex(improvement);
    const char* name = Hash(index) < rows.size() ? rows[index].GetTypeName() : "";
    return "improvement type: " + std::to_string(improvement) + " (" + name +
           "), uiModifiers: " + std::to_string(Hash(modifiers));
}

// Linux XP2 RVA 0x2daa7a0
RepairParameters::~RepairParameters() = default;

} // namespace Simulation::UnitOperations
