#include "c6/visibility/visibility.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "c6/unit_operations/unit_operations.hpp"
#include "c6/unit_pillage/unit_pillage.hpp"
#include "c6/initialization/player_events.hpp"

#include "c6/fortify/fortify.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::unit_pillage {
namespace ops = skip_turn;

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

bool enough(const movement::Unit& unit, Id cost) {
    return unit.GetMovesRemaining() >= whole(unit.GetMaxMoves()) ||
           unit.GetMovesRemaining() >= whole(cost);
}
} // namespace

StartingUnit& World::Actor(const Manager& manager) const {
    auto& player = build.game.grants.players.at(manager.context.owner);
    auto& unit = player.units.at(manager.context.unit_id);
    if (&manager.operations != &unit.operations || &manager.unit != &player.movement.units.at(unit.id))
        throw std::invalid_argument("Pillage and repair require the live unit and queue");
    return unit;
}

Record* World::Owner(const Plot& p) const {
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

const Modifiers& World::Effects(const StartingUnit& unit) const {
    static const Modifiers empty{};
    const auto& units = lookup(players, unit.owner).units;
    auto it = units.find(unit.id);
    return it == units.end() ? empty : it->second;
}

// Linux XP2 RVA 0x2be2480
bool Modifiers::GetAdvancedPillaging() const {
    return advanced;
}

Id World::Cost(const StartingUnit& unit) const {
    return Effects(unit).GetAdvancedPillaging() ? advanced_cost : movement_cost;
}

void World::Spend(const StartingUnit& unit) {
    auto& grants = build.game.grants;
    grants.players.at(unit.owner).movement.ChangeUnitMovesRemaining(
        unit.id, whole(Id(0u - Hash(Cost(unit)))), grants.reports);
}

void World::Finish(const StartingUnit& unit) {
    auto& grants = build.game.grants;
    grants.players.at(unit.owner).movement.FinishUnitMoves(unit.id, grants.reports);
}

// Linux XP2 RVA 0x2be0aa0
bool CanPillage(const movement::Unit& unit) {
    return fortify::IsCombat(unit) && (!unit.embarked || unit.fight_while_embarked) && unit.domain != 1;
}

bool World::Hostile(const Manager& manager, const Plot& p) const {
    const auto owner = build.yields.plots.at(p.index).owner;
    if (owner == -1) return true;
    if (!at_war(manager.context.owner, owner)) return false;
    if (!build.game.grants.game.IsBarbarian(manager.context.owner)) return true;
    const auto it = bribe_turns.find({manager.unit.tribe, owner});
    return it == bribe_turns.end() || it->second <= 0 || clan_exclusions.contains(manager.unit.type);
}

bool World::Target(const Manager& manager, const Plot* p, bool xp2) const {
    if (!p || !CanPillage(manager.unit)) return false;
    const auto& plot = build.yields.plots.at(p->index);
    if ((xp2 && plot.impassable) || !Hostile(manager, *p) || !manager.unit.CanMove()) return false;
    if (plot.improvement != -1) return !plot.pillaged && (!clans_active || plot.improvement != camp);
    const auto district = plot.GetDistrictType();
    return district != -1 && !build.yields.defs.districts.at(district).internal_only &&
           plot.IsDistrictComplete() && !plot.IsDistrictPillaged();
}

bool World::Repairable(const Manager& manager, const Plot* p, bool xp2) const {
    const auto& unit = Actor(manager);
    if (!p || builder::GetBuildCharges(unit) <= 0 || !manager.unit.CanMove()) return false;
    const auto& plot = build.yields.plots.at(p->index);
    const Id type = plot.improvement;
    if (type == -1 || !plot.pillaged || (xp2 && build.tiles.at(p->index).flooded)) return false;
    if (Hash(type) < build.definitions.size()) {
        const auto& def = build.definitions[type];
        if (def.mode == builder::Mode::ordinary && !def.units.empty()) {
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

// Linux XP2 RVA 0x2dc6da0
Pillage::Pillage(World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2dc7280
Hash Pillage::GetOperationHash() { return 0x4885d724; }

bool World::PillageCheck(const Manager& manager, const Plot* p, bool xp2, bool visible_only,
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

// Linux XP2 RVA 0x2da53f0
bool Pillage::BaseCanStart(const Manager& manager, std::optional<PlotCoord> coord, bool visible_only,
                           Preview* preview) const {
    return world.PillageCheck(manager, world.Resolve(coord), false, visible_only, preview);
}

// Local operation manager adapter without a result map.
bool Pillage::CanStart(const Manager& manager, const ops::Operation&, std::optional<PlotCoord> coord,
                       bool visible_only) const {
    return CanStart(manager, coord, visible_only, nullptr);
}

// Linux XP2 RVA 0x2dc6dd0
bool Pillage::CanStart(const Manager& manager, std::optional<PlotCoord> coord, bool visible_only,
                       Preview* preview) const {
    return world.PillageCheck(manager, world.Resolve(coord), true, visible_only, preview);
}

// Linux XP2 RVA 0x2da5820
void Pillage::Start(Manager& manager, const ops::Node&, ops::StartData& data) const {
    auto& unit = world.Actor(manager);
    const auto* p = world.Resolve(unit.operations.location);
    if (p) {
        const Id improvement = world.build.yields.plots.at(p->index).improvement;
        manager.Send({ops::EventType::started, hash, improvement});
        auto* stats = world.players.at(unit.owner).stats;
        if (!stats) throw std::logic_error("Pillage requires player stats");
        stats->ChangeNumPillagedTiles(1);
        Id building = -1, district = -1;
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
                const Id cost = world.production_cost(*city, building);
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
Repair::Repair(World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2daa6e0
Hash Repair::GetOperationHash() { return 0x08ca367f; }

// Linux XP2 RVA 0x2daa2b0
bool Repair::BaseCanStart(const Manager& manager, std::optional<PlotCoord> coord) const {
    return world.Repairable(manager, world.Resolve(coord), false);
}

bool Repair::CanStart(const Manager& manager, const ops::Operation&, std::optional<PlotCoord> coord,
                      bool) const {
    return BaseCanStart(manager, coord);
}

// Linux XP2 RVA 0x2daa430
void Repair::Start(Manager& manager, const ops::Node&, ops::StartData& data) const {
    auto& unit = world.Actor(manager);
    world.build.ReportObserver(manager, unit);
    const auto* p = world.Resolve(unit.operations.location);
    const Id improvement = p ? world.build.yields.plots.at(p->index).improvement : -1;
    if (improvement != -1) {
        manager.Send({ops::EventType::started, hash, improvement});
        world.SetImprovementPillaged(world.Resolve(unit.operations.location), false, -1);
        const auto* local = world.build.GetLocalPlayerVisibility();
        if (local && local->IsVisible(unit.operations.location))
            manager.Send({ops::EventType(0x981a9186), 0x81e30c58});
        world.Finish(unit);
        data.action = true;
    }
    data.remove = true;
}

// Linux XP2 RVA 0x2da5ed0
PillageRoute::PillageRoute(World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2da61f0
Hash PillageRoute::GetOperationHash() { return 0xcd8cd1ee; }

// Linux XP2 RVA 0x2da5f00
bool PillageRoute::CanStart(const Manager& manager, const ops::Operation&, std::optional<PlotCoord> coord,
                            bool visible_only) const {
    const auto* p = world.Resolve(coord);
    if (!p || !CanPillage(manager.unit) || !world.Hostile(manager, *p) ||
        world.build.yields.plots.at(p->index).GetDistrictType() != -1) return false;
    const Id cost = world.Cost(world.Actor(manager));
    const auto& route = world.routes.at(p->index);
    return manager.unit.CanMove() && route.GetRouteType() != -1 && !route.IsRoutePillaged() &&
           (visible_only || enough(manager.unit, cost));
}

// Linux XP2 RVA 0x2da60e0
void PillageRoute::Start(Manager& manager, const ops::Node&, ops::StartData& data) const {
    auto& unit = world.Actor(manager);
    const auto* p = world.Resolve(unit.operations.location);
    if (p && world.routes.at(p->index).IsRoute()) {
        manager.Send({ops::EventType::started, hash, world.routes.at(p->index).GetRouteType()});
        world.SetRoutePillaged(unit.operations.location, true);
        world.Spend(unit);
        data.action = true;
    }
    data.remove = true;
}

// Linux XP2 RVA 0x2daa900
RepairRoute::RepairRoute(World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2daaa50
Hash RepairRoute::GetOperationHash() { return 0x0d9c021e; }

// Linux XP2 RVA 0x2daa930
bool RepairRoute::CanStart(const Manager& manager, const ops::Operation&, std::optional<PlotCoord> coord,
                          bool) const {
    const auto* p = world.Resolve(coord);
    if (!p) return false;
    const auto& unit = world.Actor(manager);
    const auto& route = world.routes.at(p->index);
    return builder::GetBuildCharges(unit) > 0 && !unit.IsGreatPerson() && manager.unit.CanMove() &&
           route.IsRoute() && route.IsRoutePillaged();
}

// Linux XP2 RVA 0x2daa990
void RepairRoute::Start(Manager& manager, const ops::Node&, ops::StartData& data) const {
    auto& unit = world.Actor(manager);
    const auto* p = world.Resolve(unit.operations.location);
    if (p && world.routes.at(p->index).IsRoute()) {
        manager.Send({ops::EventType::started, hash, world.routes.at(p->index).GetRouteType()});
        world.SetRoutePillaged(unit.operations.location, false);
        world.Finish(unit);
        data.action = true;
    }
    data.remove = true;
}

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

Id World::Scale(const StartingUnit* unit, Id amount) const {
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
Id World::CalculateImprovementPlunder(const StartingUnit* unit, Id type) const {
    if (Hash(type) >= build.yields.defs.improvements.size()) return 0;
    return Scale(unit, lookup(improvements, type).amount);
}

// Linux XP2 RVA 0x2be0760
Id World::CalculateDistrictPlunder(const StartingUnit* unit, Id type) const {
    if (Hash(type) >= build.yields.defs.districts.size()) return 0;
    return Scale(unit, lookup(districts, type).amount);
}

// Linux XP2 RVA 0x2be0900
Id World::CalculateAdditionalDistrictPlunder(const StartingUnit* unit, Id district, Id amount) const {
    if (Hash(district) >= build.yields.defs.districts.size()) return 0;
    return Scale(unit, amount);
}

// Linux XP2 RVA 0x2be09d0
Id World::CalculateAdditionalPlunder(const StartingUnit* unit, Id improvement, Id amount) const {
    if (Hash(improvement) >= build.yields.defs.improvements.size()) return 0;
    return Scale(unit, amount);
}

// Linux XP2 RVA 0x28df210
Id World::GetPlunderAmount(const StartingUnit& unit, const Plot& p, bool scaled) const {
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
Id World::GetAdditionalPlunderAmounts(const StartingUnit* unit, const Plot& p, bool scaled,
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
void World::ExecutePostPillageEffects(StartingUnit* unit, PlotCoord coord) {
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
void World::AwardPlunder(StartingUnit& unit, const Plot& p) {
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

} // namespace c6::unit_pillage

namespace c6 {

// Linux XP2 RVA 0x2da5db0
unit_operations::PillageParameters* unit_pillage::Pillage::EditParameters(skip_turn::Parameters* parameters) {
    return static_cast<unit_operations::PillageParameters*>(parameters);
}

// Linux XP2 RVA 0x2da5dc0
const unit_operations::PillageParameters* unit_pillage::Pillage::GetParameters(const skip_turn::Parameters* parameters) {
    return static_cast<const unit_operations::PillageParameters*>(parameters);
}

// Linux XP2 RVA 0x2daa7e0
unit_operations::RepairParameters* unit_pillage::Repair::EditParameters(skip_turn::Parameters* parameters) {
    return static_cast<unit_operations::RepairParameters*>(parameters);
}

// Linux XP2 RVA 0x2daa7f0
const unit_operations::RepairParameters* unit_pillage::Repair::GetParameters(const skip_turn::Parameters* parameters) {
    return static_cast<const unit_operations::RepairParameters*>(parameters);
}

}  // namespace c6

namespace c6::unit_pillage {

// XP2 pending 0x2da51e0
void Pillage::Register() {
    /* XP2 assembly
    0x2da51e0: push   r14
    0x2da51e2: push   rbx
    0x2da51e3: push   rax
    0x2da51e4: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2da51e9: mov    rbx,rax
    0x2da51ec: mov    rax,QWORD PTR [rbx]
    0x2da51ef: mov    r14,QWORD PTR [rax+0xb8]
    0x2da51f6: call   1e94090 <GameCore::Unit::Operations::Pillage::Create()@plt>
    0x2da51fb: mov    rdi,rbx
    0x2da51fe: mov    rsi,rax
    0x2da5201: mov    rax,r14
    0x2da5204: add    rsp,0x8
    0x2da5208: pop    rbx
    0x2da5209: pop    r14
    0x2da520b: jmp    rax
    */
    ::xp2::unimplemented(0x2da51e0);
}

// XP2 pending 0x2da5210
GameCore::Unit::Operations::Pillage * Pillage::Create() {
    /* XP2 assembly
    0x2da5210: push   rbx
    0x2da5211: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2da5216: lea    rdx,[rip+0x1f1708]        # 2f96925 <typeinfo name for GameCore::Unit::Operations::Pillage+0x25>
    0x2da521d: mov    edi,0x10
    0x2da5222: mov    ecx,0x2d
    0x2da5227: mov    r8d,0x33
    0x2da522d: xor    r9d,r9d
    0x2da5230: mov    esi,eax
    0x2da5232: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2da5237: mov    rbx,rax
    0x2da523a: mov    rdi,rbx
    0x2da523d: call   1e41330 <GameCore::Unit::Operations::Pillage::Pillage()@plt>
    0x2da5242: mov    rax,rbx
    0x2da5245: pop    rbx
    0x2da5246: ret
    */
    ::xp2::unimplemented(0x2da5210);
}

// XP2 pending 0x2da5250
GameCore::UnitOperationTypes Pillage::GetOperationType() {
    /* XP2 assembly
    0x2da5250: push   r14
    0x2da5252: push   rbx
    0x2da5253: push   rax
    0x2da5254: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2da5259: mov    rbx,rax
    0x2da525c: mov    rax,QWORD PTR [rbx]
    0x2da525f: mov    r14,QWORD PTR [rax+0xa0]
    0x2da5266: call   1fb1a80 <GameCore::Unit::Operations::Pillage::GetOperationHash()@plt>
    0x2da526b: mov    rdi,rbx
    0x2da526e: mov    esi,eax
    0x2da5270: mov    rax,r14
    0x2da5273: add    rsp,0x8
    0x2da5277: pop    rbx
    0x2da5278: pop    r14
    0x2da527a: jmp    rax
    */
    ::xp2::unimplemented(0x2da5250);
}

// XP2 pending 0x2da53c0
void Pillage::Construct() {
    /* XP2 assembly
    0x2da53c0: push   rbx
    0x2da53c1: mov    rbx,rdi
    0x2da53c4: call   1e27e20 <GameCore::Unit::Operations::BaseHandler::BaseHandler()@plt>
    0x2da53c9: mov    rax,QWORD PTR [rip+0xd658b8]        # 3b0ac88 <vtable for GameCore::Unit::Operations::Pillage+0xb058>
    0x2da53d0: add    rax,0x10
    0x2da53d4: mov    QWORD PTR [rbx],rax
    0x2da53d7: call   1fb1a80 <GameCore::Unit::Operations::Pillage::GetOperationHash()@plt>
    0x2da53dc: mov    DWORD PTR [rbx+0xc],eax
    0x2da53df: pop    rbx
    0x2da53e0: ret
    */
    ::xp2::unimplemented(0x2da53c0);
}

// XP2 pending 0x2da5bb0
GameCore::ImprovementTypes Pillage::GetRequestImprovementType(const GameCore::SharedParameters::InstanceRef pkOperationRequest) {
    /* XP2 assembly
    0x2da5bb0: mov    rax,QWORD PTR [rdi]
    0x2da5bb3: test   rax,rax
    0x2da5bb6: je     2da5bbc
    0x2da5bb8: mov    eax,DWORD PTR [rax+0xc]
    0x2da5bbb: ret
    0x2da5bbc: mov    eax,0xffffffff
    0x2da5bc1: ret
    */
    ::xp2::unimplemented(0x2da5bb0);
}

// XP2 pending 0x2da5bd0
void Pillage::SetAsRequestImprovementType(GameCore::SharedParameters::InstanceRef pkOperationRequest, GameCore::ImprovementTypes improvement) {
    /* XP2 assembly
    0x2da5bd0: mov    rax,QWORD PTR [rdi]
    0x2da5bd3: test   rax,rax
    0x2da5bd6: je     2da5bdb
    0x2da5bd8: mov    DWORD PTR [rax+0xc],esi
    0x2da5bdb: ret
    */
    ::xp2::unimplemented(0x2da5bd0);
}

// XP2 pending 0x2da5c70
GameCore::Unit::Operations::Request Pillage::MakeRequest() {
    /* XP2 assembly
    0x2da5c70: push   rbx
    0x2da5c71: mov    rbx,rdi
    0x2da5c74: call   1e0b6c0 <GameCore::Unit::Operations::Pillage::GetOperationType()@plt>
    0x2da5c79: mov    rdi,rbx
    0x2da5c7c: mov    esi,eax
    0x2da5c7e: call   1f80d90 <GameCore::Unit::Operations::Request::Request(GameCore::UnitOperationTypes)@plt>
    0x2da5c83: mov    rax,rbx
    0x2da5c86: pop    rbx
    0x2da5c87: ret
    */
    ::xp2::unimplemented(0x2da5c70);
}

// Linux XP2 RVA 0x2da5d90
Pillage::~Pillage() = default;

// XP2 pending 0x2da5360
std::string Pillage::ClassParameters::toString() const {
    /* XP2 assembly
    0x2da5360: push   rbp
    0x2da5361: push   r14
    0x2da5363: push   rbx
    0x2da5364: mov    r14,rsi
    0x2da5367: mov    rbx,rdi
    0x2da536a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2da536f: mov    esi,0x80
    0x2da5374: mov    rdi,rbx
    0x2da5377: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2da537c: mov    ebp,DWORD PTR [r14+0xc]
    0x2da5380: mov    edi,ebp
    0x2da5382: call   1e90ac0 <GameCore::Types::GetName(GameCore::ImprovementTypes)@plt>
    0x2da5387: mov    rcx,rax
    0x2da538a: mov    r8d,DWORD PTR [r14+0x8]
    0x2da538e: lea    rsi,[rip+0x1efbce]        # 2f94f63 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0xc3>
    0x2da5395: xor    eax,eax
    0x2da5397: mov    rdi,rbx
    0x2da539a: mov    edx,ebp
    0x2da539c: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2da53a1: mov    rax,rbx
    0x2da53a4: pop    rbx
    0x2da53a5: pop    r14
    0x2da53a7: pop    rbp
    0x2da53a8: ret
    0x2da53a9: mov    rbp,rax
    0x2da53ac: mov    rdi,rbx
    0x2da53af: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2da53b4: mov    rdi,rbp
    0x2da53b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2da5360);
}

// XP2 pending 0x2da5ce0
Pillage::ClassParameters::ClassParameters() {
    /* XP2 assembly
    0x2da5ce0: push   rbx
    0x2da5ce1: mov    rbx,rdi
    0x2da5ce4: call   1f55ab0 <GameCore::SharedParameters::Instance::Instance()@plt>
    0x2da5ce9: mov    rax,QWORD PTR [rip+0xd65410]        # 3b0b100 <vtable for GameCore::Unit::Operations::Pillage::ClassParameters+0xb3f8>
    0x2da5cf0: add    rax,0x10
    0x2da5cf4: mov    QWORD PTR [rbx],rax
    0x2da5cf7: pop    rbx
    0x2da5cf8: ret
    */
    ::xp2::unimplemented(0x2da5ce0);
}

// XP2 pending 0x2da5d70
Pillage::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x2da5d70: push   rbx
    0x2da5d71: mov    rbx,rdi
    0x2da5d74: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2da5d79: mov    rdi,rbx
    0x2da5d7c: pop    rbx
    0x2da5d7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2da5d70);
}

} // namespace c6::unit_pillage

namespace c6::unit_pillage {

// Linux XP2 RVA 0x2da5ea0
Id PillageRoute::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da6200
PillageRoute::~PillageRoute() = default;

// Linux XP2 RVA 0x2daa0c0
bool Repair::Register(unit_operations::Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2daa0f0
std::unique_ptr<Repair> Repair::Create(World& world) {
    return std::make_unique<Repair>(world);
}

// Linux XP2 RVA 0x2daa130
Id Repair::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2daa590
bool Repair::MakeRequest(const unit_operations::Registry& registry, Id improvement, ops::Request& out) {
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
Id RepairRoute::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2daaa60
RepairRoute::~RepairRoute() = default;

} // namespace c6::unit_pillage

namespace c6::unit_operations {

// Linux XP2 RVA 0x2daa710
RepairParameters::RepairParameters(const builder::World& world) : definitions{world} {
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

} // namespace c6::unit_operations
