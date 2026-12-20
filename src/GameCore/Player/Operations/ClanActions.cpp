#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Operations/ClanActions.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Manager.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation {

// Linux XP2 RVA 0x26b0c20
std::int32_t Simulation::Movement::Unit::GetOriginalOwner() const {
    return original_owner;
}

// Linux XP2 RVA 0x263d9c0
void Simulation::Movement::Unit::SetOriginalOwner(std::int32_t player) {
    original_owner = player;
}

// Linux XP2 RVA 0x213d220
std::int32_t Initialization::GetUnitCount(const StartingGrants& grants, const GameCore::Map::IInstance::Plot& plot) {
    const auto it = grants.layer_zero_counts.find(plot.index);
    return it == grants.layer_zero_counts.end() ? 0 : static_cast<std::int8_t>(it->second);
}

} // namespace Simulation

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x28289b0
void Instance::ClanPlayerStats::AddHiredUnit(UnitTypes type) {
    if (std::ranges::find(hired, type) == hired.end()) hired.push_back(type);
}

// Linux XP2 RVA 0x2639bb0
std::int32_t ClansManager::GetUniqueUnitClaimTribe(std::int32_t type) const {
    if (type != -1)
        for (const auto& claim : unique_claims)
            if (claim.m_eUnitType == UnitTypes{type}) return claim.m_iTribeIndex;
    return -1;
}

// Linux XP2 RVA 0x263a9b0
std::int32_t ClansManager::SelectBestTribeHireUnit(const Manager& manager, const Instance& tribe) const {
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
void Instance::SetRampageTarget(std::int32_t player) {
    if (rampage_target != player) rampage_target = player;
}

// Linux XP2 RVA 0x2828710
GameCore::Unit::Instance* Instance::FindFirstRansomUnit(
        Simulation::Initialization::GrantPlayer& barbarians, std::int32_t player) const {
    for (auto&& [id, unit] : barbarians.units) {
        if (unit.GetBarbarianTribeIndex() != index || unit.health.IsDead() ||
            unit.operations.IsDelayedDeath()) continue;
        const auto& moving = barbarians.movement.units.at(id);
        if (!Simulation::Fortify::IsCombat(moving) && moving.GetOriginalOwner() == player) return &unit;
    }
    return nullptr;
}

} // namespace GameCore::Barbarian

namespace Simulation::PlayerOperations {
namespace {
using Initialization::StartingGrants;

Id scalar(const Parameters& parameters, Hash key) {
    auto it = parameters.find(key);
    if (it == parameters.end()) return -1;
    auto* value = std::get_if<Hash>(&it->second);
    return value ? static_cast<Id>(*value) : -1;
}

const GameCore::Map::IInstance::Plot* site(const ClanOperations& rules, const Parameters& params) {
    return rules.world.yields.map.GetPlot(scalar(params, GameCore::Player::Operations::BribeClan::plot_key));
}

bool cooling_down(const ClanOperations& rules, const GameCore::Barbarian::Instance& tribe, Id player, Hash operation, Id slot) {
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

void convert(ClanOperations& rules, GameCore::Barbarian::Instance& tribe, Hash operation) {
    if (auto points = rules.GetOperationConversionPointChange(tribe, operation))
        tribe.ChangeConversionPoints(rules.manager, points);
}

void increment(Id& count) {
    count = static_cast<Id>(count + 1u);
}

GameCore::Unit::Instance* prisoner(ClanOperations& rules, const GameCore::Barbarian::Instance& tribe, Id player) {
    auto* npc = rules.manager.GetPlayer();
    if (!npc) return nullptr;
    auto& players = rules.world.game.grants.players;
    auto it = players.find(npc->id);
    return it == players.end() ? nullptr : tribe.FindFirstRansomUnit(it->second, player);
}

TurnUnit view(StartingGrants& grants, GameCore::Unit::Instance& unit) {
    auto& moving = grants.players.at(unit.owner).movement.units.at(unit.id);
    return {moving, unit.health, unit.operations, {}, nullptr, unit.operations.location, unit.type};
}
} // namespace

void ClanActions::Bind(Factories& factories) {
    factories.hire = [this] { return GameCore::Player::Operations::HireClan::Create(*this); };
    factories.bribe = [this] { return GameCore::Player::Operations::BribeClan::Create(rules); };
    factories.incite = [this] { return GameCore::Player::Operations::InciteClan::Create(*this); };
    factories.ransom = [this] { return GameCore::Player::Operations::RansomClan::Create(*this); };
}

} // namespace Simulation::PlayerOperations

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x26a4dc0
HireClan::HireClan(Simulation::PlayerOperations::ClanActions& actions) : BaseHandler(Simulation::PlayerOperations::Operation::hire_clan), actions(actions) {}

// Linux XP2 RVA 0x26a57a0
Simulation::PlayerOperations::Handler HireClan::Create(Simulation::PlayerOperations::ClanActions& actions) {
    return std::make_unique<HireClan>(actions);
}

// Linux XP2 RVA 0x26a55d0
bool HireClan::MakeRequest(Simulation::PlayerOperations::Id id, const Simulation::PlayerOperations::Parameters& params, Request* out) const {
    if (!out || !BaseHandler::MakeRequest(id, params, out)) return false;
    out->parameters = params;
    return true;
}

// Linux XP2 RVA 0x26a4de0
bool HireClan::CanStart(bool preview, Simulation::PlayerOperations::Parameters*) const {
    auto& rules = actions.rules;
    if (!rules.active()) return false;
    auto* plot = Simulation::PlayerOperations::site(rules, parameters);
    if (!plot) return false;
    auto* tribe = rules.manager.GetTribeByCampLocation(plot->location);
    if (!tribe || tribe->GetTribeType(rules.manager) == -1) return false;
    if (Simulation::PlayerOperations::cooling_down(rules, *tribe, player, rules.hire, 1)) return preview;
    auto* clans = rules.manager.clans;
    if (!clans) return false;
    const auto unit = clans->SelectBestTribeHireUnit(rules.manager, *tribe);
    if (unit == -1) return false;
    const auto cost = rules.GetHireClanGoldCost(tribe->GetTribeIndex(), player, unit);
    return Simulation::PlayerOperations::affordable(rules.world.game.grants, player, cost, preview);
}

// Linux XP2 RVA 0x26a5390
const GameCore::Map::IInstance::Plot* HireClan::FindSpawnPlot(const GameCore::Barbarian::Instance& tribe, const GameCore::Unit::Instance* unit) const {
    const auto& world = actions.rules.world;
    const auto& grants = world.game.grants;
    const auto& map = world.yields.map;
    const auto* camp = map.GetPlot(tribe.GetCampLocation());
    if (!camp) return nullptr;
    const auto* city = actions.cities.FindClosest(player, *camp, true, player);
    if (!city) return nullptr;
    const auto improvement = world.GetBarbarianCampImprovement();
    const auto* best = map.GetPlot(city->identity.location);
    Simulation::PlayerOperations::Id nearest = INT32_MAX;
    using Simulation::FoundCity::CityHexspace;
    for (Simulation::PlayerOperations::Hash i = 0; i < Simulation::FoundCity::CityHexspace::GetNumPlots(); ++i) {
        const auto* candidate = Simulation::FoundCity::CityHexspace::GetPlotFromCityIndex(map, *city, i);
        if (!candidate) continue;
        const auto& tile = world.yields.plots.at(candidate->index);
        if (tile.owner != player || Simulation::Initialization::GetUnitCount(grants, *candidate) > 0 ||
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
    auto* plot = Simulation::PlayerOperations::site(rules, parameters);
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
    Simulation::PlotCoord location = Simulation::Initialization::invalid;
    if (grants.IsValidLocation(*unit, spawn->location, 16, &location, INT32_MAX))
        grants.Set(*unit, location, true);
    auto& roster = grants.players.at(player).movement;
    roster.RestoreFormationMovement(roster.units.at(unit->id).formation.value(), grants.reports);
    const auto cost = rules.GetHireClanGoldCost(tribe->GetTribeIndex(), player, chosen);
    if (cost > 0) Simulation::PlayerOperations::pay(grants, player, cost);
    Simulation::PlayerOperations::convert(rules, *tribe, rules.hire);
    const auto turn = grants.game.GetCurrentGameTurn();
    tribe->last_hire = turn;
    auto& stats = tribe->EditStats(player);
    Simulation::PlayerOperations::increment(stats.counts[1]);
    stats.last_turns[1] = turn;
    stats.AddHiredUnit(GameCore::UnitTypes{chosen});
    if (clans->reports) clans->reports->OnTribeHired(tribe, player, chosen);
    if (clans->hired) clans->hired(*tribe, player, chosen);
    if (rules.report) rules.report(0xca77a9e6, plot->location, tribe->GetTribeIndex(), player);
}

// Linux XP2 RVA 0x26a5960
InciteClan::InciteClan(Simulation::PlayerOperations::ClanActions& actions) : BaseHandler(Simulation::PlayerOperations::Operation::incite_clan), actions(actions) {}

// Linux XP2 RVA 0x26a6100
Simulation::PlayerOperations::Handler InciteClan::Create(Simulation::PlayerOperations::ClanActions& actions) {
    return std::make_unique<InciteClan>(actions);
}

// Linux XP2 RVA 0x26a5f70
bool InciteClan::MakeRequest(Simulation::PlayerOperations::Id id, const Simulation::PlayerOperations::Parameters& params, Request* out) const {
    if (!out || !BaseHandler::MakeRequest(id, params, out)) return false;
    out->parameters = params;
    return true;
}

// Linux XP2 RVA 0x26a5cc0
Simulation::PlayerOperations::Id InciteClan::GetAgainstPlayer(const GameCore::Barbarian::Instance& tribe) const {
    if (parameters.contains(Simulation::PlayerOperations::Key::other_player)) return Simulation::PlayerOperations::scalar(parameters, Simulation::PlayerOperations::Key::other_player);
    const auto& game = actions.rules.world.game.grants.game;
    if (Simulation::PlayerOperations::scalar(parameters, Simulation::PlayerOperations::Key::flags) == 1 ||
        (actions.is_ai ? actions.is_ai(player) : !game.processor.players.at(player).human))
        return tribe.SelectInciteTarget(player, actions.relations);
    return -1;
}

// Linux XP2 RVA 0x26a5980
bool InciteClan::CanStart(bool preview, Simulation::PlayerOperations::Parameters*) const {
    auto& rules = actions.rules;
    if (!rules.active()) return false;
    auto* plot = Simulation::PlayerOperations::site(rules, parameters);
    if (!plot) return false;
    auto* tribe = rules.manager.GetTribeByCampLocation(plot->location);
    if (!tribe) return false;
    const auto target = GetAgainstPlayer(*tribe);
    if (Simulation::PlayerOperations::cooling_down(rules, *tribe, player, rules.incite, 3)) return preview;
    if (target == -1)
        return !tribe->GetAvailableInciteTargetsForPlayer(player, actions.relations).empty() || preview;
    const auto cost = rules.GetInciteClanGoldCost(tribe->GetTribeIndex(), player, target);
    return Simulation::PlayerOperations::affordable(rules.world.game.grants, player, cost, preview);
}

// Linux XP2 RVA 0x26a5d60
void InciteClan::Start() {
    auto& rules = actions.rules;
    auto* plot = Simulation::PlayerOperations::site(rules, parameters);
    if (!plot) return;
    auto* tribe = rules.manager.GetTribeByCampLocation(plot->location);
    if (!tribe) return;
    const auto target = GetAgainstPlayer(*tribe);
    if (target == -1) return;
    tribe->SetRampageTarget(target);
    auto& grants = rules.world.game.grants;
    Simulation::PlayerOperations::pay(grants, player, rules.GetInciteClanGoldCost(tribe->GetTribeIndex(), player, target));
    Simulation::PlayerOperations::convert(rules, *tribe, rules.incite);
    const auto turn = grants.game.GetCurrentGameTurn();
    tribe->last_incite = turn;
    tribe->inciter = player;
    tribe->incited_against = target;
    auto& stats = tribe->EditStats(player);
    Simulation::PlayerOperations::increment(stats.counts[3]);
    stats.last_turns[3] = turn;
    if (auto* clans = rules.manager.clans) {
        if (clans->reports) clans->reports->OnTribeIncited(tribe, player, target);
        if (clans->incited) clans->incited(*tribe, player, target);
    }
    if (actions.report) actions.report(0xeb93226e, plot->location, tribe->GetTribeIndex(), player, target);
}

// Linux XP2 RVA 0x26a63a0
RansomClan::RansomClan(Simulation::PlayerOperations::ClanActions& actions) : BaseHandler(Simulation::PlayerOperations::Operation::ransom_clan), actions(actions) {}

// Linux XP2 RVA 0x26a6a40
Simulation::PlayerOperations::Handler RansomClan::Create(Simulation::PlayerOperations::ClanActions& actions) {
    return std::make_unique<RansomClan>(actions);
}

// Linux XP2 RVA 0x26a6900
bool RansomClan::MakeRequest(Simulation::PlayerOperations::Id id, const Simulation::PlayerOperations::Parameters& params, Request* out) const {
    if (!out || !BaseHandler::MakeRequest(id, params, out)) return false;
    out->parameters = params;
    return true;
}

// Linux XP2 RVA 0x26a63c0
bool RansomClan::CanStart(bool preview, Simulation::PlayerOperations::Parameters*) const {
    auto& rules = actions.rules;
    if (!rules.active()) return false;
    auto* plot = Simulation::PlayerOperations::site(rules, parameters);
    if (!plot) return false;
    auto* tribe = rules.manager.GetTribeByCampLocation(plot->location);
    if (!tribe) return false;
    auto* unit = Simulation::PlayerOperations::prisoner(rules, *tribe, player);
    if (!unit) return false;
    auto& grants = rules.world.game.grants;
    const auto cost = rules.GetRansomClanGoldCost(tribe->GetTribeIndex(), player, Simulation::PlayerOperations::view(grants, *unit));
    return grants.players.at(player).treasury.GetGoldBalance() >= Simulation::PlayerOperations::whole(cost) || preview;
}

// Linux XP2 RVA 0x26a6590
void RansomClan::Start() {
    auto& rules = actions.rules;
    auto* plot = Simulation::PlayerOperations::site(rules, parameters);
    if (!plot) return;
    auto* tribe = rules.manager.GetTribeByCampLocation(plot->location);
    if (!tribe) return;
    auto* city = actions.cities.FindClosest(player, *plot, true, player);
    if (!city) return;
    auto* captive = Simulation::PlayerOperations::prisoner(rules, *tribe, player);
    if (!captive) return;
    auto& grants = rules.world.game.grants;
    const auto unit_type = captive->type;
    Simulation::PlayerOperations::pay(grants, player, rules.GetRansomClanGoldCost(tribe->GetTribeIndex(), player, Simulation::PlayerOperations::view(grants, *captive)));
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
    const bool unassigned = !actions.controller || actions.controller(*unit) == Simulation::Initialization::none;
    if (actions.unit_signal) actions.unit_signal(*unit);
    if (actions.ai_unit_captured) actions.ai_unit_captured(player, {ids.data(), unassigned ? 2u : 1u});
    actions.lifetime.Kill(captive, false, -1);
    Simulation::PlayerOperations::convert(rules, *tribe, rules.ransom);
    auto& stats = tribe->EditStats(player);
    Simulation::PlayerOperations::increment(stats.counts[4]);
    stats.last_turns[4] = grants.game.GetCurrentGameTurn();
    if (auto* clans = rules.manager.clans) {
        if (clans->reports) {
            const auto returned = Simulation::PlayerOperations::view(grants, *unit);
            clans->reports->OnTribeRansomed(tribe, &returned, player);
        }
        if (clans->ransomed) clans->ransomed(*tribe, *unit, player);
    }
    if (actions.report) actions.report(0x0a172bfa, plot->location, tribe->GetTribeIndex(), player, unit_type);
}

// XP2 pending 0x26a5620
Localization::String HireClan::GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const {
    /* XP2 assembly
    0x26a5620: push   rbp
    0x26a5621: push   r15
    0x26a5623: push   r14
    0x26a5625: push   r13
    0x26a5627: push   r12
    0x26a5629: push   rbx
    0x26a562a: sub    rsp,0x18
    0x26a562e: mov    r13,rdx
    0x26a5631: mov    r12,rsi
    0x26a5634: mov    r15,rdi
    0x26a5637: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x26a563c: mov    rdi,rax
    0x26a563f: call   1e32b20 <GameCore::Barbarian::Manager::GetClansManager() const@plt>
    0x26a5644: mov    rbx,rax
    0x26a5647: mov    rdi,rbx
    0x26a564a: mov    rsi,r13
    0x26a564d: call   1e1f760 <GameCore::Barbarian::ClansManager::SelectBestTribeHireUnit(GameCore::Barbarian::Instance const&) const@plt>
    0x26a5652: mov    ebp,eax
    0x26a5654: mov    rdi,r13
    0x26a5657: call   1e8b820 <GameCore::Barbarian::Instance::GetTribeIndex() const@plt>
    0x26a565c: mov    edx,DWORD PTR [r12+0xc]
    0x26a5661: mov    rdi,rbx
    0x26a5664: mov    esi,eax
    0x26a5666: mov    ecx,ebp
    0x26a5668: call   1e28760 <GameCore::Barbarian::ClansManager::GetHireClanGoldCost(int, GameCore::PlayerTypes, GameCore::UnitTypes) const@plt>
    0x26a566d: mov    r14d,eax
    0x26a5670: mov    edx,DWORD PTR [r12+0x8]
    0x26a5675: mov    rdi,rbx
    0x26a5678: mov    rsi,r13
    0x26a567b: call   1ed5ef0 <GameCore::Barbarian::ClansManager::GetOperationInterval(GameCore::Barbarian::Instance const&, GameCore::Player::Operations::Types::TypeHash) const@plt>
    0x26a5680: mov    DWORD PTR [rsp+0x4],eax
    0x26a5684: mov    QWORD PTR [rsp+0x8],r12
    0x26a5689: mov    edx,DWORD PTR [r12+0x8]
    0x26a568e: mov    rdi,rbx
    0x26a5691: mov    rsi,r13
    0x26a5694: call   1ea2790 <GameCore::Barbarian::ClansManager::GetOperationConversionPointChange(GameCore::Barbarian::Instance const&, GameCore::Player::Operations::Types::TypeHash) const@plt>
    0x26a5699: mov    ebx,eax
    0x26a569b: lea    rsi,[rip+0x85d964]        # 2f03006 <typeinfo name for GameCore::Player::Operations::BribeClan+0x56>
    0x26a56a2: mov    rdi,r15
    0x26a56a5: call   1f58800 <Localization::String::String(char const*)@plt>
    0x26a56aa: mov    rdi,r15
    0x26a56ad: mov    esi,r14d
    0x26a56b0: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a56b5: mov    esi,ebx
    0x26a56b7: neg    esi
    0x26a56b9: cmovl  esi,ebx
    0x26a56bc: mov    rdi,r15
    0x26a56bf: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a56c4: mov    rdi,r15
    0x26a56c7: mov    esi,DWORD PTR [rsp+0x4]
    0x26a56cb: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a56d0: cmp    ebp,0xffffffff
    0x26a56d3: je     26a5749
    0x26a56d5: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26a56da: mov    rdi,rax
    0x26a56dd: mov    esi,ebp
    0x26a56df: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26a56e4: test   rax,rax
    0x26a56e7: je     26a5749
    0x26a56e9: mov    rdi,rax
    0x26a56ec: call   1ea4a90 <GameCore::Definition::Unit::GetName() const@plt>
    0x26a56f1: mov    rdi,r15
    0x26a56f4: mov    rsi,rax
    0x26a56f7: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x26a56fc: xor    edx,edx
    0x26a56fe: mov    rdi,QWORD PTR [rsp+0x8]
    0x26a5703: mov    rsi,r13
    0x26a5706: call   1e63100 <GameCore::Player::Operations::HireClan::FindSpawnPlot(GameCore::Barbarian::Instance const&, GameCore::Unit::Instance*) const@plt>
    0x26a570b: test   rax,rax
    0x26a570e: je     26a5749
    0x26a5710: mov    rcx,QWORD PTR [rax]
    0x26a5713: mov    rdi,rax
    0x26a5716: call   QWORD PTR [rcx+0x38]
    0x26a5719: lea    rdi,[rsp+0x10]
    0x26a571e: mov    rsi,rax
    0x26a5721: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x26a5726: lea    rdi,[rsp+0x10]
    0x26a572b: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x26a5730: test   rax,rax
    0x26a5733: je     26a5749
    0x26a5735: mov    rcx,QWORD PTR [rax]
    0x26a5738: mov    rdi,rax
    0x26a573b: call   QWORD PTR [rcx+0x30]
    0x26a573e: mov    rdi,r15
    0x26a5741: mov    rsi,rax
    0x26a5744: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x26a5749: mov    rax,r15
    0x26a574c: add    rsp,0x18
    0x26a5750: pop    rbx
    0x26a5751: pop    r12
    0x26a5753: pop    r13
    0x26a5755: pop    r14
    0x26a5757: pop    r15
    0x26a5759: pop    rbp
    0x26a575a: ret
    0x26a575b: jmp    26a5763
    0x26a575d: jmp    26a5763
    0x26a575f: jmp    26a5763
    0x26a5761: jmp    26a5763
    0x26a5763: mov    rdi,r15
    0x26a5766: mov    rbx,rax
    0x26a5769: call   1e2f960 <Localization::String::~String()@plt>
    0x26a576e: mov    rdi,rbx
    0x26a5771: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x26a5620);
}

// Linux XP2 RVA 0x26a5780
bool HireClan::Write(std::ostream&) const { return true; }

// Linux XP2 RVA 0x26a5790
bool HireClan::Read(std::istream&) { return true; }

// Linux XP2 RVA 0x26a58b0
HireClan::~HireClan() = default;

// XP2 pending 0x26a5fc0
Localization::String InciteClan::GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe, GameCore::PlayerTypes eAgainstPlayer) const {
    /* XP2 assembly
    0x26a5fc0: push   rbp
    0x26a5fc1: push   r15
    0x26a5fc3: push   r14
    0x26a5fc5: push   r13
    0x26a5fc7: push   r12
    0x26a5fc9: push   rbx
    0x26a5fca: push   rax
    0x26a5fcb: mov    r12d,ecx
    0x26a5fce: mov    rbx,rdx
    0x26a5fd1: mov    r13,rsi
    0x26a5fd4: mov    r15,rdi
    0x26a5fd7: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x26a5fdc: mov    rdi,rax
    0x26a5fdf: call   1e32b20 <GameCore::Barbarian::Manager::GetClansManager() const@plt>
    0x26a5fe4: mov    r14,rax
    0x26a5fe7: mov    edx,DWORD PTR [r13+0x8]
    0x26a5feb: mov    rdi,r14
    0x26a5fee: mov    rsi,rbx
    0x26a5ff1: call   1ed5ef0 <GameCore::Barbarian::ClansManager::GetOperationInterval(GameCore::Barbarian::Instance const&, GameCore::Player::Operations::Types::TypeHash) const@plt>
    0x26a5ff6: mov    DWORD PTR [rsp+0x4],eax
    0x26a5ffa: mov    edx,DWORD PTR [r13+0x8]
    0x26a5ffe: mov    rdi,r14
    0x26a6001: mov    rsi,rbx
    0x26a6004: call   1ea2790 <GameCore::Barbarian::ClansManager::GetOperationConversionPointChange(GameCore::Barbarian::Instance const&, GameCore::Player::Operations::Types::TypeHash) const@plt>
    0x26a6009: mov    ebp,eax
    0x26a600b: neg    ebp
    0x26a600d: cmovl  ebp,eax
    0x26a6010: cmp    r12d,0xffffffff
    0x26a6014: je     26a6088
    0x26a6016: mov    rdi,rbx
    0x26a6019: call   1e8b820 <GameCore::Barbarian::Instance::GetTribeIndex() const@plt>
    0x26a601e: mov    edx,DWORD PTR [r13+0xc]
    0x26a6022: mov    rdi,r14
    0x26a6025: mov    esi,eax
    0x26a6027: mov    ecx,r12d
    0x26a602a: call   1eecd70 <GameCore::Barbarian::ClansManager::GetInciteClanGoldCost(int, GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x26a602f: mov    ebx,eax
    0x26a6031: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x26a6036: mov    rdi,rax
    0x26a6039: mov    esi,r12d
    0x26a603c: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x26a6041: mov    r14,rax
    0x26a6044: lea    rsi,[rip+0x85d0cc]        # 2f03117 <typeinfo name for GameCore::Player::Operations::HireClan+0x87>
    0x26a604b: mov    rdi,r15
    0x26a604e: call   1f58800 <Localization::String::String(char const*)@plt>
    0x26a6053: mov    rdi,r15
    0x26a6056: mov    esi,ebx
    0x26a6058: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a605d: mov    rdi,r15
    0x26a6060: mov    esi,ebp
    0x26a6062: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a6067: mov    rdi,r15
    0x26a606a: mov    esi,DWORD PTR [rsp+0x4]
    0x26a606e: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a6073: mov    rdi,r14
    0x26a6076: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x26a607b: mov    rdi,r15
    0x26a607e: mov    rsi,rax
    0x26a6081: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x26a6086: jmp    26a60ad
    0x26a6088: lea    rsi,[rip+0x85d0b4]        # 2f03143 <typeinfo name for GameCore::Player::Operations::HireClan+0xb3>
    0x26a608f: mov    rdi,r15
    0x26a6092: call   1f58800 <Localization::String::String(char const*)@plt>
    0x26a6097: mov    rdi,r15
    0x26a609a: mov    esi,ebp
    0x26a609c: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a60a1: mov    rdi,r15
    0x26a60a4: mov    esi,DWORD PTR [rsp+0x4]
    0x26a60a8: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a60ad: mov    rax,r15
    0x26a60b0: add    rsp,0x8
    0x26a60b4: pop    rbx
    0x26a60b5: pop    r12
    0x26a60b7: pop    r13
    0x26a60b9: pop    r14
    0x26a60bb: pop    r15
    0x26a60bd: pop    rbp
    0x26a60be: ret
    0x26a60bf: jmp    26a60c1
    0x26a60c1: mov    rbx,rax
    0x26a60c4: mov    rdi,r15
    0x26a60c7: call   1e2f960 <Localization::String::~String()@plt>
    0x26a60cc: mov    rdi,rbx
    0x26a60cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x26a5fc0);
}

// Linux XP2 RVA 0x26a60e0
bool InciteClan::Write(std::ostream&) const { return true; }

// Linux XP2 RVA 0x26a60f0
bool InciteClan::Read(std::istream&) { return true; }

// Linux XP2 RVA 0x26a6230
InciteClan::~InciteClan() = default;

// XP2 pending 0x26a6950
Localization::String RansomClan::GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const {
    /* XP2 assembly
    0x26a6950: push   rbp
    0x26a6951: push   r15
    0x26a6953: push   r14
    0x26a6955: push   r13
    0x26a6957: push   r12
    0x26a6959: push   rbx
    0x26a695a: push   rax
    0x26a695b: mov    r12,rdx
    0x26a695e: mov    rbx,rsi
    0x26a6961: mov    r14,rdi
    0x26a6964: lea    rsi,[rip+0x85c890]        # 2f031fb <typeinfo name for GameCore::Player::Operations::InciteClan+0x2b>
    0x26a696b: call   1f58800 <Localization::String::String(char const*)@plt>
    0x26a6970: mov    esi,DWORD PTR [rbx+0xc]
    0x26a6973: mov    rdi,r12
    0x26a6976: call   1f6e9e0 <GameCore::Barbarian::Instance::FindFirstRansomUnit(GameCore::PlayerTypes) const@plt>
    0x26a697b: mov    r15,rax
    0x26a697e: test   r15,r15
    0x26a6981: je     26a69f1
    0x26a6983: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x26a6988: mov    rdi,rax
    0x26a698b: call   1e32b20 <GameCore::Barbarian::Manager::GetClansManager() const@plt>
    0x26a6990: mov    r13,rax
    0x26a6993: mov    rdi,r12
    0x26a6996: call   1e8b820 <GameCore::Barbarian::Instance::GetTribeIndex() const@plt>
    0x26a699b: mov    edx,DWORD PTR [rbx+0xc]
    0x26a699e: mov    rdi,r13
    0x26a69a1: mov    esi,eax
    0x26a69a3: mov    rcx,r15
    0x26a69a6: call   1f0bde0 <GameCore::Barbarian::ClansManager::GetRansomClanGoldCost(int, GameCore::PlayerTypes, GameCore::Unit::Instance*) const@plt>
    0x26a69ab: mov    ebp,eax
    0x26a69ad: mov    edx,DWORD PTR [rbx+0x8]
    0x26a69b0: mov    rdi,r13
    0x26a69b3: mov    rsi,r12
    0x26a69b6: call   1ea2790 <GameCore::Barbarian::ClansManager::GetOperationConversionPointChange(GameCore::Barbarian::Instance const&, GameCore::Player::Operations::Types::TypeHash) const@plt>
    0x26a69bb: mov    ebx,eax
    0x26a69bd: neg    ebx
    0x26a69bf: cmovl  ebx,eax
    0x26a69c2: mov    rdi,r14
    0x26a69c5: mov    esi,ebp
    0x26a69c7: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a69cc: mov    rdi,r15
    0x26a69cf: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26a69d4: mov    rdi,rax
    0x26a69d7: call   1ea4a90 <GameCore::Definition::Unit::GetName() const@plt>
    0x26a69dc: mov    rdi,r14
    0x26a69df: mov    rsi,rax
    0x26a69e2: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x26a69e7: mov    rdi,r14
    0x26a69ea: mov    esi,ebx
    0x26a69ec: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a69f1: mov    rax,r14
    0x26a69f4: add    rsp,0x8
    0x26a69f8: pop    rbx
    0x26a69f9: pop    r12
    0x26a69fb: pop    r13
    0x26a69fd: pop    r14
    0x26a69ff: pop    r15
    0x26a6a01: pop    rbp
    0x26a6a02: ret
    0x26a6a03: jmp    26a6a09
    0x26a6a05: jmp    26a6a09
    0x26a6a07: jmp    26a6a09
    0x26a6a09: mov    rbx,rax
    0x26a6a0c: mov    rdi,r14
    0x26a6a0f: call   1e2f960 <Localization::String::~String()@plt>
    0x26a6a14: mov    rdi,rbx
    0x26a6a17: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x26a6950);
}

// Linux XP2 RVA 0x26a6a20
bool RansomClan::Write(std::ostream&) const { return true; }

// Linux XP2 RVA 0x26a6a30
bool RansomClan::Read(std::istream&) { return true; }

// Linux XP2 RVA 0x26a6b50
RansomClan::~RansomClan() = default;

} // namespace GameCore::Player::Operations
