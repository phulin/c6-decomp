#include "c6/clan_actions.hpp"
#include "c6/fortify.hpp"
#include "c6/harvest.hpp"
#include "c6/turn.hpp"
#include "c6/unit_lifetime.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6 {

// Linux XP2 RVA 0x26b0c20
std::int32_t movement::Unit::GetOriginalOwner() const {
    return original_owner;
}

// Linux XP2 RVA 0x263d9c0
void movement::Unit::SetOriginalOwner(std::int32_t player) {
    original_owner = player;
}

// Linux XP2 RVA 0x213d220
std::int32_t initialization::GetUnitCount(const StartingGrants& grants, const Map::Plot& plot) {
    const auto it = grants.layer_zero_counts.find(plot.index);
    return it == grants.layer_zero_counts.end() ? 0 : static_cast<std::int8_t>(it->second);
}

// Linux XP2 RVA 0x28289b0
void ClanPlayerStats::AddHiredUnit(std::int32_t type) {
    if (std::ranges::find(hired, type) == hired.end()) hired.push_back(type);
}

// Linux XP2 RVA 0x2639bb0
std::int32_t Clans::GetUniqueUnitClaimTribe(std::int32_t type) const {
    if (type != -1)
        for (const auto& claim : unique_claims)
            if (claim.unit == type) return claim.tribe;
    return -1;
}

// Linux XP2 RVA 0x263a9b0
std::int32_t Clans::SelectBestTribeHireUnit(const BarbarianManager& manager, const BarbarianTribe& tribe) const {
    const auto type = tribe.GetTribeType(manager);
    if (type == -1) return -1;
    const auto& def = manager.types[type];
    const std::array candidates{tribe.FindBestAvailableUnit(manager, def.melee),
                                tribe.FindBestAvailableUnit(manager, def.scout),
                                tribe.FindBestAvailableUnit(manager, def.ranged)};
    std::int32_t best = -1, strength = 0, moves = 0;
    for (auto id : candidates) {
        if (id == -1) continue;
        const auto& unit = manager.GetPlayer()->definitions.at(id);
        const auto combat = std::max(unit.combat, unit.ranged_combat);
        if (combat < strength) continue;
        if (combat == strength && GetUniqueUnitClaimTribe(id) != tribe.GetTribeIndex() &&
            unit.base_moves <= moves) continue;
        best = id;
        strength = combat;
        moves = unit.base_moves;
    }
    return best;
}

// Linux XP2 RVA 0x28281c0
void BarbarianTribe::SetRampageTarget(std::int32_t player) {
    if (rampage_target != player) rampage_target = player;
}

// Linux XP2 RVA 0x2828710
initialization::StartingUnit* BarbarianTribe::FindFirstRansomUnit(
        initialization::GrantPlayer& barbarians, std::int32_t player) const {
    for (auto& [id, unit] : barbarians.units) {
        if (unit.GetBarbarianTribeIndex() != index || unit.health.IsDead() ||
            unit.operations.IsDelayedDeath()) continue;
        const auto& moving = barbarians.movement.units.at(id);
        if (!fortify::IsCombat(moving) && moving.GetOriginalOwner() == player) return &unit;
    }
    return nullptr;
}

namespace player_operations {
namespace {
using initialization::StartingGrants;
using initialization::StartingUnit;

Id scalar(const Parameters& parameters, Hash key) {
    auto it = parameters.find(key);
    if (it == parameters.end()) return -1;
    auto* value = std::get_if<Hash>(&it->second);
    return value ? static_cast<Id>(*value) : -1;
}

const Map::Plot* site(const ClanOperations& rules, const Parameters& params) {
    return rules.world.yields.map.GetPlot(scalar(params, BribeClan::plot_key));
}

bool cooling_down(const ClanOperations& rules, const BarbarianTribe& tribe, Id player, Hash operation, Id slot) {
    const auto interval = rules.GetOperationInterval(tribe, operation);
    if (interval <= 0) return false;
    const auto last = tribe.GetStats(player).last_turns[slot];
    if (last < 0) return false;
    const auto turn = rules.world.game.grants.game.GetCurrentGameTurn();
    return static_cast<Id>(static_cast<Hash>(turn) - last) < interval;
}

Id whole(Id value) {
    return static_cast<Id>(static_cast<Hash>(value) << 8);
}

bool affordable(const StartingGrants& grants, Id player, Id cost, bool preview) {
    if (cost <= 0) return cost == 0;
    return grants.players.at(player).treasury.GetGoldBalance() >= whole(cost) || preview;
}

void pay(StartingGrants& grants, Id player, Id cost) {
    grants.players.at(player).treasury.ChangeGoldBalance(whole(static_cast<Id>(0u - cost)));
}

void convert(ClanOperations& rules, BarbarianTribe& tribe, Hash operation) {
    if (auto points = rules.GetOperationConversionPointChange(tribe, operation))
        tribe.ChangeConversionPoints(rules.manager, points);
}

void increment(Id& count) {
    count = static_cast<Id>(count + 1u);
}

StartingUnit* prisoner(ClanOperations& rules, const BarbarianTribe& tribe, Id player) {
    auto* npc = rules.manager.GetPlayer();
    if (!npc) return nullptr;
    auto& players = rules.world.game.grants.players;
    auto it = players.find(npc->id);
    return it == players.end() ? nullptr : tribe.FindFirstRansomUnit(it->second, player);
}

TurnUnit view(StartingGrants& grants, StartingUnit& unit) {
    auto& moving = grants.players.at(unit.owner).movement.units.at(unit.id);
    return {moving, unit.health, unit.operations, {}, nullptr, unit.operations.location, unit.type};
}
} // namespace

void ClanActions::Bind(Factories& factories) {
    factories.hire = [this] { return HireClan::Create(*this); };
    factories.bribe = [this] { return std::make_unique<BribeClan>(rules); };
    factories.incite = [this] { return InciteClan::Create(*this); };
    factories.ransom = [this] { return RansomClan::Create(*this); };
}

// Linux XP2 RVA 0x26a4dc0
HireClan::HireClan(ClanActions& actions) : BaseHandler(Operation::hire_clan), actions(actions) {}

// Linux XP2 RVA 0x26a57a0
Handler HireClan::Create(ClanActions& actions) {
    return std::make_unique<HireClan>(actions);
}

// Linux XP2 RVA 0x26a55d0
bool HireClan::MakeRequest(Id id, const Parameters& params, Request* out) const {
    if (!out || !BaseHandler::MakeRequest(id, params, out)) return false;
    out->parameters = params;
    return true;
}

// Linux XP2 RVA 0x26a4de0
bool HireClan::CanStart(bool preview, Parameters*) const {
    auto& rules = actions.rules;
    if (!rules.active()) return false;
    auto* plot = site(rules, parameters);
    if (!plot) return false;
    auto* tribe = rules.manager.GetTribeByCampLocation(plot->location);
    if (!tribe || tribe->GetTribeType(rules.manager) == -1) return false;
    if (cooling_down(rules, *tribe, player, rules.hire, 1)) return preview;
    auto* clans = rules.manager.clans;
    if (!clans) return false;
    const auto unit = clans->SelectBestTribeHireUnit(rules.manager, *tribe);
    if (unit == -1) return false;
    const auto cost = rules.GetHireClanGoldCost(tribe->GetTribeIndex(), player, unit);
    return affordable(rules.world.game.grants, player, cost, preview);
}

// Linux XP2 RVA 0x26a5390
const Map::Plot* HireClan::FindSpawnPlot(const BarbarianTribe& tribe, const StartingUnit* unit) const {
    const auto& world = actions.rules.world;
    const auto& grants = world.game.grants;
    const auto& map = world.yields.map;
    const auto* camp = map.GetPlot(tribe.GetCampLocation());
    if (!camp) return nullptr;
    const auto* city = actions.cities.FindClosest(player, *camp, true, player);
    if (!city) return nullptr;
    const auto improvement = world.GetBarbarianCampImprovement();
    const auto* best = map.GetPlot(city->identity.location);
    Id nearest = INT32_MAX;
    using found_city::CityHexspace;
    for (Hash i = 0; i < CityHexspace::GetNumPlots(); ++i) {
        const auto* candidate = CityHexspace::GetPlotFromCityIndex(map, *city, i);
        if (!candidate) continue;
        const auto& tile = world.yields.plots.at(candidate->index);
        if (tile.owner != player || initialization::GetUnitCount(grants, *candidate) > 0 ||
            tile.impassable || world.tiles.at(candidate->index).mountain ||
            tile.GetImprovementType() == improvement) continue;
        if (unit && !grants.IsValidLocation(*unit, candidate->location, 0, nullptr, INT32_MAX)) continue;
        const auto distance = map.GetPlotDistance(candidate->index, camp->index);
        if (distance < nearest) {
            nearest = distance;
            best = candidate;
        }
    }
    return best;
}

// Linux XP2 RVA 0x26a50a0
void HireClan::Start() {
    auto& rules = actions.rules;
    auto* plot = site(rules, parameters);
    if (!plot) return;
    auto* tribe = rules.manager.GetTribeByCampLocation(plot->location);
    auto* clans = rules.manager.clans;
    if (!tribe || !clans) return;
    const auto chosen = clans->SelectBestTribeHireUnit(rules.manager, *tribe);
    auto& grants = rules.world.game.grants;
    if (chosen == -1 || chosen >= std::ssize(grants.types)) return;
    auto* unit = grants.Create(player, grants.types[chosen].hash);
    if (!unit) return;
    auto* spawn = FindSpawnPlot(*tribe, unit);
    if (!spawn) throw std::logic_error("hiring requires a city with a valid center");
    PlotCoord location = initialization::invalid;
    if (grants.IsValidLocation(*unit, spawn->location, 16, &location, INT32_MAX))
        grants.Set(*unit, location, true);
    auto& roster = grants.players.at(player).movement;
    roster.RestoreFormationMovement(roster.units.at(unit->id).formation.value(), grants.reports);
    const auto cost = rules.GetHireClanGoldCost(tribe->GetTribeIndex(), player, chosen);
    if (cost > 0) pay(grants, player, cost);
    convert(rules, *tribe, rules.hire);
    const auto turn = grants.game.GetCurrentGameTurn();
    tribe->last_hire = turn;
    auto& stats = tribe->EditStats(player);
    increment(stats.counts[1]);
    stats.last_turns[1] = turn;
    stats.AddHiredUnit(chosen);
    if (clans->reports) clans->reports->OnTribeHired(tribe, player, chosen);
    if (clans->hired) clans->hired(*tribe, player, chosen);
    if (rules.report) rules.report(0xca77a9e6, plot->location, tribe->GetTribeIndex(), player);
}

// Linux XP2 RVA 0x26a5960
InciteClan::InciteClan(ClanActions& actions) : BaseHandler(Operation::incite_clan), actions(actions) {}

// Linux XP2 RVA 0x26a6100
Handler InciteClan::Create(ClanActions& actions) {
    return std::make_unique<InciteClan>(actions);
}

// Linux XP2 RVA 0x26a5f70
bool InciteClan::MakeRequest(Id id, const Parameters& params, Request* out) const {
    if (!out || !BaseHandler::MakeRequest(id, params, out)) return false;
    out->parameters = params;
    return true;
}

// Linux XP2 RVA 0x26a5cc0
Id InciteClan::GetAgainstPlayer(const BarbarianTribe& tribe) const {
    if (parameters.contains(key::other_player)) return scalar(parameters, key::other_player);
    const auto& game = actions.rules.world.game.grants.game;
    if (scalar(parameters, key::flags) == 1 ||
        (actions.is_ai ? actions.is_ai(player) : !game.processor.players.at(player).human))
        return tribe.SelectInciteTarget(player, actions.relations);
    return -1;
}

// Linux XP2 RVA 0x26a5980
bool InciteClan::CanStart(bool preview, Parameters*) const {
    auto& rules = actions.rules;
    if (!rules.active()) return false;
    auto* plot = site(rules, parameters);
    if (!plot) return false;
    auto* tribe = rules.manager.GetTribeByCampLocation(plot->location);
    if (!tribe) return false;
    const auto target = GetAgainstPlayer(*tribe);
    if (cooling_down(rules, *tribe, player, rules.incite, 3)) return preview;
    if (target == -1)
        return !tribe->GetAvailableInciteTargetsForPlayer(player, actions.relations).empty() || preview;
    const auto cost = rules.GetInciteClanGoldCost(tribe->GetTribeIndex(), player, target);
    return affordable(rules.world.game.grants, player, cost, preview);
}

// Linux XP2 RVA 0x26a5d60
void InciteClan::Start() {
    auto& rules = actions.rules;
    auto* plot = site(rules, parameters);
    if (!plot) return;
    auto* tribe = rules.manager.GetTribeByCampLocation(plot->location);
    if (!tribe) return;
    const auto target = GetAgainstPlayer(*tribe);
    if (target == -1) return;
    tribe->SetRampageTarget(target);
    auto& grants = rules.world.game.grants;
    pay(grants, player, rules.GetInciteClanGoldCost(tribe->GetTribeIndex(), player, target));
    convert(rules, *tribe, rules.incite);
    const auto turn = grants.game.GetCurrentGameTurn();
    tribe->last_incite = turn;
    tribe->inciter = player;
    tribe->incited_against = target;
    auto& stats = tribe->EditStats(player);
    increment(stats.counts[3]);
    stats.last_turns[3] = turn;
    if (auto* clans = rules.manager.clans) {
        if (clans->reports) clans->reports->OnTribeIncited(tribe, player, target);
        if (clans->incited) clans->incited(*tribe, player, target);
    }
    if (actions.report) actions.report(0xeb93226e, plot->location, tribe->GetTribeIndex(), player, target);
}

// Linux XP2 RVA 0x26a63a0
RansomClan::RansomClan(ClanActions& actions) : BaseHandler(Operation::ransom_clan), actions(actions) {}

// Linux XP2 RVA 0x26a6a40
Handler RansomClan::Create(ClanActions& actions) {
    return std::make_unique<RansomClan>(actions);
}

// Linux XP2 RVA 0x26a6900
bool RansomClan::MakeRequest(Id id, const Parameters& params, Request* out) const {
    if (!out || !BaseHandler::MakeRequest(id, params, out)) return false;
    out->parameters = params;
    return true;
}

// Linux XP2 RVA 0x26a63c0
bool RansomClan::CanStart(bool preview, Parameters*) const {
    auto& rules = actions.rules;
    if (!rules.active()) return false;
    auto* plot = site(rules, parameters);
    if (!plot) return false;
    auto* tribe = rules.manager.GetTribeByCampLocation(plot->location);
    if (!tribe) return false;
    auto* unit = prisoner(rules, *tribe, player);
    if (!unit) return false;
    auto& grants = rules.world.game.grants;
    const auto cost = rules.GetRansomClanGoldCost(tribe->GetTribeIndex(), player, view(grants, *unit));
    return grants.players.at(player).treasury.GetGoldBalance() >= whole(cost) || preview;
}

// Linux XP2 RVA 0x26a6590
void RansomClan::Start() {
    auto& rules = actions.rules;
    auto* plot = site(rules, parameters);
    if (!plot) return;
    auto* tribe = rules.manager.GetTribeByCampLocation(plot->location);
    if (!tribe) return;
    auto* city = actions.cities.FindClosest(player, *plot, true, player);
    if (!city) return;
    auto* captive = prisoner(rules, *tribe, player);
    if (!captive) return;
    auto& grants = rules.world.game.grants;
    const auto unit_type = captive->type;
    pay(grants, player, rules.GetRansomClanGoldCost(tribe->GetTribeIndex(), player, view(grants, *captive)));
    auto* unit = grants.InitUnit(player, unit_type, city->identity.location);
    if (!unit) return;
    auto& roster = grants.players.at(player).movement;
    roster.units.at(unit->id).SetOriginalOwner(player);
    roster.FinishUnitMoves(unit->id, grants.reports);
    if (!unit->processed_turn) {
        unit->processed_turn = true;
        if (actions.processed) actions.processed(*unit);
    }
    // The capture analysis appends the same ID twice for an unassigned unit.
    const std::array ids{unit->id, unit->id};
    const bool unassigned = !actions.controller || actions.controller(*unit) == initialization::none;
    if (actions.unit_signal) actions.unit_signal(*unit);
    if (actions.ai_unit_captured) actions.ai_unit_captured(player, {ids.data(), unassigned ? 2u : 1u});
    actions.lifetime.Kill(captive, false, -1);
    convert(rules, *tribe, rules.ransom);
    auto& stats = tribe->EditStats(player);
    increment(stats.counts[4]);
    stats.last_turns[4] = grants.game.GetCurrentGameTurn();
    if (auto* clans = rules.manager.clans) {
        if (clans->reports) {
            const auto returned = view(grants, *unit);
            clans->reports->OnTribeRansomed(tribe, &returned, player);
        }
        if (clans->ransomed) clans->ransomed(*tribe, *unit, player);
    }
    if (actions.report) actions.report(0x0a172bfa, plot->location, tribe->GetTribeIndex(), player, unit_type);
}

} // namespace player_operations
} // namespace c6

#if 0 // XP2 scaffold
// GameCore::Player::Operations::HireClan
// XP2 pending 0x26a58b0
c6::player_operations::HireClan::~HireClan() {
    throw "TODO: reconstruct 0x26a58b0";
}
// XP2 pending 0x26a5620
Localization::String c6::player_operations::HireClan::GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const {
    throw "TODO: reconstruct 0x26a5620";
}
// XP2 pending 0x26a5780
bool c6::player_operations::HireClan::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x26a5780";
}
// XP2 pending 0x26a5790
bool c6::player_operations::HireClan::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x26a5790";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Operations::InciteClan
// XP2 pending 0x26a6230
c6::player_operations::InciteClan::~InciteClan() {
    throw "TODO: reconstruct 0x26a6230";
}
// XP2 pending 0x26a5fc0
Localization::String c6::player_operations::InciteClan::GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe, GameCore::PlayerTypes eAgainstPlayer) const {
    throw "TODO: reconstruct 0x26a5fc0";
}
// XP2 pending 0x26a60e0
bool c6::player_operations::InciteClan::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x26a60e0";
}
// XP2 pending 0x26a60f0
bool c6::player_operations::InciteClan::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x26a60f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Operations::RansomClan
// XP2 pending 0x26a6b50
c6::player_operations::RansomClan::~RansomClan() {
    throw "TODO: reconstruct 0x26a6b50";
}
// XP2 pending 0x26a6950
Localization::String c6::player_operations::RansomClan::GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const {
    throw "TODO: reconstruct 0x26a6950";
}
// XP2 pending 0x26a6a20
bool c6::player_operations::RansomClan::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x26a6a20";
}
// XP2 pending 0x26a6a30
bool c6::player_operations::RansomClan::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x26a6a30";
}
#endif // XP2 scaffold
