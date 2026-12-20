#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/City/Founding.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Goody_Hut.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace Simulation {

// Linux XP2 RVA 0x2d90c40
ClanEntry::Id ClanEntry::MakeRaidRequest() const {
    return command_index ? command_index(0xad4cd51e) : -1;
}

// Linux XP2 RVA 0x2d800c0
ClanEntry::Id ClanEntry::MakeDisperseRequest() const {
    return command_index ? command_index(0x25eb8706) : -1;
}

// Linux XP2 RVA 0x2639230
void ClanEntry::OnUnitEnterBarbarianCamp(TurnUnit* unit, const GameCore::Map::IInstance::Plot* plot) {
    if (!unit || !plot) return;
    if (entered) entered(*unit);
    if (report) report(0xa06c349e, *unit);
    const auto owner = unit->movement.owner;
    if (!(is_ai ? is_ai(owner) : !unit->human) || (observer && observer(owner))) return;

    Id nearest = -1;
    if (cities) {
        for (auto city : cities(owner)) {
            const auto distance = map.GetPlotDistance(map.GetPlotIndex(city), plot->index);
            if (nearest < 0 || distance < nearest) nearest = distance;
        }
    }
    auto request = MakeRaidRequest();
    if (nearest < 9 || !can_start || !can_start(*unit, request)) request = MakeDisperseRequest();
    if (can_start && can_start(*unit, request) && execute) execute(*unit, request);
}

}

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x263ce50
std::int32_t Instance::GetTribeIndex() const {
    return index;
}

// Linux XP2 RVA 0x2827220
std::int32_t Instance::GetPlayerBribeTurnsRemaining(std::int32_t player) const {
    return player >= 0 && player < std::ssize(bribes) ? bribes[player] : 0;
}

} // namespace GameCore::Barbarian

namespace Simulation {

bool ClanReports::valid(Id player) const {
    return player >= 0 && player < std::ssize(game.processor.players) && game.processor.players[player].valid;
}

// Linux XP2 RVA 0x263b470
void ClanReports::OnTribeRaided(const GameCore::Barbarian::Instance* tribe, Id player) {
    if (tribe && log) log(ClanLog::raid, tribe->GetTribeIndex(), player, -1);
}

void ClanReports::notify_witnesses(ClanNotice notice) {
    for (auto id : game.lists.alive) {
        if (!game.processor.players.at(id).human || id == notice.other ||
            !relations.player(id).HasMet(notice.other, relations) ||
            !game.visibility->GetVisibility(id).IsVisible(notice.location)) continue;
        notice.player = id;
        if (notify) notify(notice);
    }
}

// Linux XP2 RVA 0x263b580
void ClanReports::OnTribeHired(const GameCore::Barbarian::Instance* tribe, Id player, Id) {
    if (!tribe || !valid(player)) return;
    notify_witnesses({0x10117226, -1, tribe->name, tribe->GetCampLocation(), player});
    if (log) log(ClanLog::hire, tribe->GetTribeIndex(), player, -1);
}

// Linux XP2 RVA 0x263b8b0
void ClanReports::OnTribeBribed(const GameCore::Barbarian::Instance* tribe, Id player) {
    if (!tribe) return;
    if (notify) notify({0x8e4b63a9, player, tribe->name, tribe->GetCampLocation(), -1,
                        tribe->GetPlayerBribeTurnsRemaining(player)});
    if (log) log(ClanLog::bribe, tribe->GetTribeIndex(), player, -1);
}

// Linux XP2 RVA 0x263bb20
void ClanReports::OnTribeBribeExpired(const GameCore::Barbarian::Instance* tribe, Id player) {
    if (!tribe || !valid(player) || !game.processor.players[player].human) return;
    if (notify) notify({0xe441a24b, player, tribe->name, tribe->GetCampLocation()});
}

// Linux XP2 RVA 0x263bca0
void ClanReports::OnTribeRansomed(const GameCore::Barbarian::Instance* tribe, const TurnUnit* unit, Id player) {
    if (!tribe || !unit || !valid(player)) return;
    notify_witnesses({0xe8171fbe, -1, tribe->name, unit->location, player, 0, unit->type});
    if (log) log(ClanLog::ransom, tribe->GetTribeIndex(), player, -1);
}

// Linux XP2 RVA 0x263c040
void ClanReports::OnTribeIncited(const GameCore::Barbarian::Instance* tribe, Id player, Id target) {
    if (!tribe || !valid(player) || !valid(target)) return;
    const auto location = tribe->GetCampLocation();
    const auto name = tribe->name;
    if (notify) notify({0x3168241a, player, name, location, target});
    if (game.processor.players[target].human) {
        const Id known = game.visibility->GetVisibility(target).IsVisible(location) ? player : -1;
        if (notify) notify({0x3168241a, target, name, location, known});
    }
    if (log) log(ClanLog::incite, tribe->GetTribeIndex(), player, target);
}

}

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x2825f50
std::int32_t Instance::GetTribeType(const Manager& manager) const {
    if (name < 0 || name >= std::ssize(manager.names)) return -1;
    const auto type = manager.names[name].type;
    return type >= 0 && type < std::ssize(manager.types) ? type : -1;
}

} // namespace GameCore::Barbarian

namespace Simulation {

namespace {
using Id = std::int32_t;
using Hash = std::uint32_t;

const TribeType* definition(const GameCore::Barbarian::Manager& manager, const GameCore::Barbarian::Instance* tribe) {
    const auto type = tribe ? tribe->GetTribeType(manager) : -1;
    return type < 0 ? nullptr : &manager.types[type];
}

Id whole(Id amount) {
    return static_cast<Id>(static_cast<Hash>(amount) << 8);
}

Id adjusted(const Economic& rules, Id value) {
    return rules.AdjustForGameSpeed(whole(value)) >> 8;
}

Id scaled_gold(const PlayerUnitProduction& units, Id type, float scalar) {
    const auto cost = CityPurchase::CalculatePurchaseCostFromProductionCost(units.GetCost(type), PurchaseYield::gold);
    const auto scalar_q8 = static_cast<Id>(std::floor(scalar * 256.0f));
    return static_cast<Id>((std::int64_t{whole(cost)} * scalar_q8) >> 8) >> 8;
}
} // namespace

// Linux XP2 RVA 0x263a7f0
Id ClanOperations::GetOperationInterval(const GameCore::Barbarian::Instance& tribe, Hash operation) const {
    auto* type = definition(manager, &tribe);
    if (!type) return 0;
    Id turns = 0;
    switch (operation) {
        case hire: turns = type->hire_interval; break;
        case bribe: turns = type->bribe_interval; break;
        case incite: turns = type->incite_interval; break;
    }
    return adjusted(manager.economic, turns);
}

// Linux XP2 RVA 0x263a880
Id ClanOperations::GetOperationConversionPointChange(const GameCore::Barbarian::Instance& tribe, Hash operation) const {
    auto* type = definition(manager, &tribe);
    if (!type) return 0;
    switch (operation) {
        case hire: return type->hire_points;
        case bribe: return type->bribe_points;
        case incite: return type->incite_points;
        case ransom: return type->ransom_points;
        default: return 0;
    }
}

// Linux XP2 RVA 0x263a910
Id ClanOperations::GetRaidClanGoldReward(Id, Id player) const {
    const auto camp = world.GetBarbarianCampImprovement();
    if (camp == -1) return 0;
    const auto base = world.definitions.at(camp).GetDispersalGold();
    const auto& treasury = world.game.grants.players.at(player).treasury;
    const auto bonus = treasury.GetGoldDispersalForImprovmenet(camp) >> 8;
    const auto amount = static_cast<Id>(static_cast<Hash>(base) + bonus);
    return amount ? adjusted(manager.economic, amount) : 0;
}

// Linux XP2 RVA 0x263abe0
Id ClanOperations::GetHireClanGoldCost(Id, Id player, Id type) const {
    if (player == -1 || type == -1) return -1;
    return scaled_gold(units(player), type, hire_scalar);
}

// Linux XP2 RVA 0x263ac70
Id ClanOperations::GetBribeClanGoldCost(Id index, Id player) const {
    auto* type = definition(manager, manager.GetTribe(index));
    if (!type) return 0;
    auto cost = static_cast<Hash>(type->bribe_cost);
    if (bribe_cost_per_city > 0) {
        const auto& players = world.game.players;
        auto it = players.find(player);
        if (it != players.end()) cost += static_cast<Hash>(it->second.cities.size()) * bribe_cost_per_city;
    }
    return adjusted(manager.economic, static_cast<Id>(cost));
}

// Linux XP2 RVA 0x263ad80
Id ClanOperations::GetRansomClanGoldCost(Id, Id player, const TurnUnit& unit) const {
    return scaled_gold(units(player), unit.type, ransom_scalar);
}

// Linux XP2 RVA 0x263ae10
Id ClanOperations::GetInciteClanGoldCost(Id index, Id, Id target) const {
    auto* type = definition(manager, manager.GetTribe(index));
    if (!type) return 0;
    const auto sum = static_cast<Hash>(type->incite_cost) + GetBribeClanGoldCost(index, target);
    return adjusted(manager.economic, static_cast<Id>(sum));
}

}

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x28282c0
const Instance::ClanPlayerStats& Instance::GetStats(Simulation::Id player) const {
    return stats.at(player);
}

// Linux XP2 RVA 0x28282d0
Instance::ClanPlayerStats& Instance::EditStats(Simulation::Id player) {
    return stats.at(player);
}

// Linux XP2 RVA 0x2828420
void Instance::SetConversionPoints(Manager& manager, Simulation::Id value) {
    if (!IsConversionEnabled()) return;
    const auto change = static_cast<Simulation::Id>(static_cast<Simulation::Hash>(value) - conversion);
    conversion = value;
    if (manager.clans && manager.clans->conversion_changed) manager.clans->conversion_changed(*this, change);
}

// Linux XP2 RVA 0x2828470
void Instance::ChangeConversionPoints(Manager& manager, Simulation::Id delta) {
    if (!IsConversionEnabled()) return;
    const auto value = static_cast<Simulation::Id>(static_cast<Simulation::Hash>(conversion) + delta);
    SetConversionPoints(manager, std::max(0, value));
}

} // namespace GameCore::Barbarian

namespace Simulation {

void NpcPlayer::BindTrees(GameCore::AI::BehaviorTree::Manager& trees) {
    tree_exists = [&trees](Hash id) { return trees.FindById(id) != nullptr; };
    tree_target = [&trees](Hash id) -> std::optional<TreeTarget> {
        const auto* tree = std::as_const(trees).FindById(id);
        if (!tree) return {};
        const auto& trigger = tree->GetTrigger();
        TreeTarget target{int(trigger.CityId.GetOwner())};
        if (trigger.City) target.city_owner = trigger.City->GetOwner();
        return target;
    };
    remove_tree = [&trees](Hash id) { trees.RemoveTree(id); };
    destroy_tree = [&trees](Hash id, Hash operation) { trees.DestroyTree(id, operation); };
}

namespace {
Id target_owner(const NpcPlayer& player, Hash tree) {
    if (tree == 0xffffffff) return -1;
    const auto target = player.tree_target(tree);
    return target ? target->city_owner.value_or(target->component_owner) : -1;
}
} // namespace

}

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x28285b0
Simulation::Id Instance::GetRaidingTarget(const Simulation::NpcPlayer& player) const {
    return Simulation::target_owner(player, raiding_tree);
}

// Linux XP2 RVA 0x2828630
Simulation::Id Instance::GetAttackTarget(const Simulation::NpcPlayer& player) const {
    return Simulation::target_owner(player, attack_tree);
}

// Linux XP2 RVA 0x2828500
void Instance::SetPlayerBribeTurnsRemaining(Simulation::NpcPlayer& npc, Simulation::Id player, Simulation::Id turns) {
    if (player < 0 || player >= std::ssize(bribes)) return;
    bribes[player] = std::max(0, turns);
    if (bribes[player] <= 0) return;
    if (GetRaidingTarget(npc) == player) {
        npc.remove_tree(raiding_tree);
        raiding_tree = 0xffffffff;
    }
    if (GetAttackTarget(npc) == player) {
        npc.remove_tree(attack_tree);
        attack_tree = 0xffffffff;
    }
}

// Linux XP2 RVA 0x28286b0
void Instance::ChangePlayerBribeTurnsRemaining(Simulation::NpcPlayer& npc, Simulation::Id player, Simulation::Id delta) {
    if (player < 0 || player >= std::ssize(bribes)) return;
    const auto turns = static_cast<Simulation::Id>(static_cast<Simulation::Hash>(bribes[player]) + delta);
    SetPlayerBribeTurnsRemaining(npc, player, std::max(0, turns));
}

} // namespace GameCore::Barbarian

namespace Simulation {

bool ClanOperations::active() const {
    auto* caps = world.game.grants.game.capability_manager;
    return caps ? GameCore::Barbarian::ClansManager::IsActive(*caps) : manager.clans != nullptr;
}

}

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x26a4720
BribeClan::BribeClan(Simulation::ClanOperations& rules) : BaseHandler(Simulation::PlayerOperations::Operation::bribe_clan), rules(rules) {}

// Linux XP2 RVA 0x26a4bb0
bool BribeClan::MakeRequest(Simulation::PlayerOperations::Id id, const Simulation::PlayerOperations::Parameters& params, Request* out) const {
    if (!out || !BaseHandler::MakeRequest(id, params, out)) return false;
    out->parameters = params;
    return true;
}

Simulation::PlayerOperations::Id BribeClan::plot() const {
    auto it = parameters.find(plot_key);
    if (it == parameters.end()) return -1;
    const auto* value = std::get_if<Simulation::PlayerOperations::Hash>(&it->second);
    return value ? static_cast<Simulation::PlayerOperations::Id>(*value) : -1;
}

// Linux XP2 RVA 0x26a4740
bool BribeClan::CanStart(bool preview, Simulation::PlayerOperations::Parameters*) const {
    if (!rules.active()) return false;
    auto* site = rules.world.yields.map.GetPlot(plot());
    if (!site) return false;
    auto* tribe = rules.manager.GetTribeByCampLocation(site->location);
    if (!Simulation::definition(rules.manager, tribe)) return false;
    const auto interval = rules.GetOperationInterval(*tribe, rules.bribe);
    const auto& grants = rules.world.game.grants;
    if (interval > 0) {
        const auto last = tribe->GetStats(player).last_turns[2];
        if (last >= 0 && static_cast<Simulation::PlayerOperations::Id>(static_cast<Simulation::PlayerOperations::Hash>(grants.game.GetCurrentGameTurn()) - last) < interval)
            return preview;
    }
    const auto cost = rules.GetBribeClanGoldCost(tribe->GetTribeIndex(), player);
    if (cost <= 0) return cost == 0;
    return grants.players.at(player).treasury.GetGoldBalance() >= Simulation::whole(cost) || preview;
}

// Linux XP2 RVA 0x26a49e0
void BribeClan::Start() {
    auto* site = rules.world.yields.map.GetPlot(plot());
    if (!site) return;
    auto* tribe = rules.manager.GetTribeByCampLocation(site->location);
    if (!tribe) return;
    if (!rules.expel || !rules.manager.GetPlayer()) throw std::logic_error("bribe requires NPC player and expulsion handler");
    auto& grants = rules.world.game.grants;
    const auto cost = rules.GetBribeClanGoldCost(tribe->GetTribeIndex(), player);
    grants.players.at(player).treasury.ChangeGoldBalance(Simulation::whole(static_cast<Simulation::PlayerOperations::Id>(0u - cost)));
    tribe->ChangePlayerBribeTurnsRemaining(*rules.manager.GetPlayer(), player, rules.GetOperationInterval(*tribe, rules.bribe));
    if (auto points = rules.GetOperationConversionPointChange(*tribe, rules.bribe))
        tribe->ChangeConversionPoints(rules.manager, points);
    rules.expel(*tribe, player);
    const auto turn = grants.game.GetCurrentGameTurn();
    tribe->last_bribe = turn;
    tribe->EditStats(player).last_turns[2] = turn;
    auto& count = tribe->EditStats(player).counts[2];
    count = static_cast<Simulation::PlayerOperations::Id>(static_cast<Simulation::PlayerOperations::Hash>(count) + 1);
    if (auto* clans = rules.manager.clans) {
        if (clans->reports) clans->reports->OnTribeBribed(tribe, player);
        if (clans->bribed) clans->bribed(*tribe, player);
    }
    if (rules.report) rules.report(0x15f5c7c2, site->location, tribe->GetTribeIndex(), player);
}

} // namespace GameCore::Player::Operations

namespace Simulation {

// Linux XP2 RVA 0x2d905d0
bool ClanOperations::CanStartRaid(const TurnUnit& unit, bool preview, std::optional<Id> camp) const {
    if (!active() || !unit.movement.CanMove() || !Fortify::IsCombat(unit.movement) ||
        !unit.location.IsValid()) return false;
    auto* plot = world.yields.map.GetPlot(unit.location);
    if (!plot) return false;
    const auto improvement = world.yields.plots.at(plot->index).GetImprovementType();
    if (improvement == -1 || improvement != (camp ? *camp : world.GetBarbarianCampImprovement())) return false;
    auto* tribe = manager.GetTribeByCampLocation(unit.location);
    auto* type = definition(manager, tribe);
    if (!type) return false;
    if (type->raid_interval > 0) {
        const auto last = tribe->GetStats(unit.movement.owner).last_turns[0];
        if (last >= 0) {
            const auto turn = world.game.grants.game.GetCurrentGameTurn();
            const auto left = static_cast<Id>(static_cast<Hash>(type->raid_interval) - (static_cast<Hash>(turn) - last));
            if (left > 0) return preview;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2d90890
bool ClanOperations::StartRaid(TurnUnit* unit) {
    if (!unit || !unit->location.IsValid()) return false;
    const auto location = unit->location;
    const auto player = unit->movement.owner;
    auto* tribe = manager.GetTribeByCampLocation(location);
    auto* type = definition(manager, tribe);
    if (!type) return false;
    auto& grants = world.game.grants;
    auto& owner = grants.players.at(player);
    owner.movement.FinishUnitMoves(unit->health.id, grants.reports);
    if (const auto reward = GetRaidClanGoldReward(tribe->GetTribeIndex(), player))
        owner.treasury.ChangeGoldBalance(whole(reward));
    if (type->raid_points) tribe->ChangeConversionPoints(manager, type->raid_points);
    const auto turn = grants.game.GetCurrentGameTurn();
    tribe->last_raid = turn;
    auto& count = tribe->EditStats(player).counts[0];
    count = static_cast<Id>(static_cast<Hash>(count) + 1);
    tribe->EditStats(player).last_turns[0] = turn;
    if (auto* clans = manager.clans) {
        if (clans->reports) clans->reports->OnTribeRaided(tribe, player);
        if (clans->raided) clans->raided(*tribe, player);
    }
    if (report) report(0x35ee54b9, location, tribe->GetTribeIndex(), player);
    if (base_start) base_start(*unit);
    return true;
}

// Linux XP2 RVA 0x263d630
std::vector<Id> ClanDispersal::GetStolenTechs(const GameCore::Barbarian::Instance& tribe) {
    return tribe.clan_techs;
}

// Linux XP2 RVA 0x2639870
void ClanDispersal::GrantBoostsFromStolenTechs(const GameCore::Barbarian::Instance* tribe, Id player) {
    if (!tribe || player == -1) return;
    auto& grants = entry.build.game.grants;
    auto& owner = grants.State(player);
    for (const auto tech : GetStolenTechs(*tribe)) {
        if (!owner.techs.HasTech(grants.techs, tech) &&
            !owner.techs.HasBoostBeenTriggered(grants.techs, tech))
            owner.techs.TriggerBoost(grants.techs, tech, 9, owner.research_effects);
    }
}

// Linux XP2 RVA 0x2d80080
Id ClanDispersal::GetDispersalXPReward() const {
    return reward.value_or(0);
}

// Linux XP2 RVA 0x2639430
void ClanDispersal::ClearCamp(PlotCoord at, Id player, Unit* unit) {
    if (!at.IsValid()) return;
    auto& build = entry.build;
    const auto* plot = build.yields.map.GetPlot(at);
    if (!plot) return;
    const auto& tile = build.yields.plots.at(plot->index);
    const Id type = tile.GetImprovementType();
    if (type == -1 || type != build.GetBarbarianCampImprovement()) return;
    const auto& def = build.definitions.at(type);
    if (report) {
        report(0xf391d7b3, at, nullptr, 0);
        if (unit) report(0xd857b21b, unit->operations.location, unit,
                         build.game.plots.at(plot->index).GetImprovementOwner());
    }
    build.SetImprovementType(plot, -1, -1, -1, false);
    if (const auto replacement = def.GetImprovementOnRemoveHash()) {
        const Id next = build.GetImprovementReference(static_cast<Id>(replacement));
        if (next != -1) build.SetImprovementType(plot, next, -1, -1, false);
    }
    if (destroyed) destroyed(type, unit);
    auto& grants = build.game.grants;
    auto& owner = grants.State(player);
    if (auto* stats = entry.stats.at(player)) stats->ChangeBarbarianCampsCleared(1);
    if (const auto* tribe = rules.manager.GetTribeByCampLocation(at)) {
        const auto id = tribe->GetTribeIndex();
        GrantBoostsFromStolenTechs(tribe, player);
        if (rules.report) rules.report(0xe30b97a5, at, id, player);
    }
    if (const Id faith = owner.religion.GetFaithFromDispersal()) {
        const Id adjusted = grants.AdjustForGameSpeed(faith);
        owner.religion.ChangeFaithBalance(whole(adjusted), grants.faith, grants.faith_effects);
        if (report) report(0x45b517d6, at, nullptr, adjusted);
    }
    if (!unit) return;
    auto* hut = entry.villages.at(player);
    if (const Id xp = GetDispersalXPReward(); xp > 0) {
        if (!hut || !hut->experience) throw std::logic_error("missing clan experience");
        auto& view = hut->experience(*unit);
        if (view.CanEarnExperience()) view.state.ChangeExperience(xp);
    }
    const auto* live = grants.game.GetPlayer(player);
    const Id goody = live ? int(live->GetModifiedGoody(GameCore::ImprovementTypes(type))) : -1;
    if (goody != -1 && build.yields.defs.improvements.at(goody).IsGoody()) {
        if (!hut) throw std::logic_error("missing clan village rewards");
        const Village::Plot site{at, tile.owner, tile.city_id};
        hut->ApplyGoodyHut(unit, &site, goody);
    }
    if (const Id heal = owner.GetHealingFromDispersal(); heal > 0) {
        unit->health.ChangeDamage(-heal, entry.health);
        if (report) report(0x45b517d6, at, unit, heal);
    }
}

// Linux XP2 RVA 0x2d7fe20
bool ClanDispersal::CanStart(const Unit& unit, std::optional<Id> camp) const {
    if (!rules.active()) return false;
    const auto& build = entry.build;
    const auto& movement = build.game.grants.players.at(unit.owner).movement.units.at(unit.id);
    const auto location = unit.operations.location;
    if (!movement.CanMove() || !location.IsValid()) return false;
    const auto* plot = build.yields.map.GetPlot(location);
    if (!plot || !Fortify::IsCombat(movement)) return false;
    const auto type = build.yields.plots.at(plot->index).GetImprovementType();
    return type != -1 && type == (camp ? *camp : build.GetBarbarianCampImprovement());
}

// Linux XP2 RVA 0x2d7ff80
bool ClanDispersal::Start(Unit* unit) {
    if (!unit) return false;
    const auto at = unit->operations.location;
    if (!at.IsValid() || !entry.build.yields.map.GetPlot(at)) return false;
    auto& grants = entry.build.game.grants;
    grants.State(unit->owner).movement.FinishUnitMoves(unit->id, grants.reports);
    ClearCamp(at, unit->owner, unit);
    if (base_start) base_start(*unit);
    return true;
}

} // namespace Simulation

namespace GameCore::Player::Operations {

// XP2 pending 0x26a4c00
Localization::String BribeClan::GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const {
    /* XP2 assembly
    0x26a4c00: push   rbp
    0x26a4c01: push   r15
    0x26a4c03: push   r14
    0x26a4c05: push   r13
    0x26a4c07: push   r12
    0x26a4c09: push   rbx
    0x26a4c0a: push   rax
    0x26a4c0b: mov    r12,rdx
    0x26a4c0e: mov    rbp,rsi
    0x26a4c11: mov    r14,rdi
    0x26a4c14: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x26a4c19: mov    rdi,rax
    0x26a4c1c: call   1e32b20 <GameCore::Barbarian::Manager::GetClansManager() const@plt>
    0x26a4c21: mov    rbx,rax
    0x26a4c24: mov    rdi,r12
    0x26a4c27: call   1e8b820 <GameCore::Barbarian::Instance::GetTribeIndex() const@plt>
    0x26a4c2c: mov    edx,DWORD PTR [rbp+0xc]
    0x26a4c2f: mov    rdi,rbx
    0x26a4c32: mov    esi,eax
    0x26a4c34: call   1edec20 <GameCore::Barbarian::ClansManager::GetBribeClanGoldCost(int, GameCore::PlayerTypes) const@plt>
    0x26a4c39: mov    r13d,eax
    0x26a4c3c: mov    edx,DWORD PTR [rbp+0x8]
    0x26a4c3f: mov    rdi,rbx
    0x26a4c42: mov    rsi,r12
    0x26a4c45: call   1ed5ef0 <GameCore::Barbarian::ClansManager::GetOperationInterval(GameCore::Barbarian::Instance const&, GameCore::Player::Operations::Types::TypeHash) const@plt>
    0x26a4c4a: mov    r15d,eax
    0x26a4c4d: mov    edx,DWORD PTR [rbp+0x8]
    0x26a4c50: mov    rdi,rbx
    0x26a4c53: mov    rsi,r12
    0x26a4c56: call   1ea2790 <GameCore::Barbarian::ClansManager::GetOperationConversionPointChange(GameCore::Barbarian::Instance const&, GameCore::Player::Operations::Types::TypeHash) const@plt>
    0x26a4c5b: mov    ebx,eax
    0x26a4c5d: neg    ebx
    0x26a4c5f: cmovl  ebx,eax
    0x26a4c62: lea    rsi,[rip+0x85e2ba]        # 2f02f23 <typeinfo name for GameCore::Message::Slot<GameCore::Player::Heroes, void, GameCore::City::Instance*, GameCore::BuildingTypes, int, bool>(GameCore::Player::Heroes*, void (GameCore::Player::Heroes::*)(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool))::{lambda(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)#1}+0xe3>
    0x26a4c69: mov    rdi,r14
    0x26a4c6c: call   1f58800 <Localization::String::String(char const*)@plt>
    0x26a4c71: mov    rdi,r14
    0x26a4c74: mov    esi,r13d
    0x26a4c77: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a4c7c: mov    rdi,r14
    0x26a4c7f: mov    esi,r15d
    0x26a4c82: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a4c87: mov    rdi,r14
    0x26a4c8a: mov    esi,ebx
    0x26a4c8c: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a4c91: mov    rax,r14
    0x26a4c94: add    rsp,0x8
    0x26a4c98: pop    rbx
    0x26a4c99: pop    r12
    0x26a4c9b: pop    r13
    0x26a4c9d: pop    r14
    0x26a4c9f: pop    r15
    0x26a4ca1: pop    rbp
    0x26a4ca2: ret
    0x26a4ca3: mov    rbx,rax
    0x26a4ca6: mov    rdi,r14
    0x26a4ca9: call   1e2f960 <Localization::String::~String()@plt>
    0x26a4cae: mov    rdi,rbx
    0x26a4cb1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x26a4c00);
}

// Linux XP2 RVA 0x26a4cc0
bool BribeClan::Write(std::ostream&) const { return true; }

// Linux XP2 RVA 0x26a4cd0
bool BribeClan::Read(std::istream&) { return true; }

// Linux XP2 RVA 0x26a4ce0
Simulation::PlayerOperations::Handler BribeClan::Create(Simulation::ClanOperations& rules) {
    return std::make_unique<BribeClan>(rules);
}

// Linux XP2 RVA 0x26a4d90
BribeClan::~BribeClan() = default;

} // namespace GameCore::Player::Operations
