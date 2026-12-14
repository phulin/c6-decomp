#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace GameCore::Unit::Upgrade {

// Linux XP2 RVA 0x2c48a20
const Manager* Manager::Get(const Simulation::Components::Game& game) {
    return dynamic_cast<const Manager*>(game.GetComponentByIndex(game.unit_upgrade_index));
}

// Linux XP2 RVA 0x2c48a40
Manager* Manager::Edit(Simulation::Components::Game& game) {
    return dynamic_cast<Manager*>(game.EditComponentByIndex(game.unit_upgrade_index));
}

} // namespace GameCore::Unit::Upgrade

namespace Simulation::UnitUpgrade {

namespace {

using Wide = std::int64_t;

Id q8(Id value) {
    return static_cast<Id>(Wide{value} * 256);
}

Id fraction(float value) {
    const float whole = std::floor(value);
    return q8(static_cast<Id>(whole)) | (static_cast<Id>((value - whole) * 256.0f) & 255);
}

Id multiply(Id a, Id b) {
    return static_cast<Id>((Wide{a} * b) >> 8);
}

Id discounted(const Initialization::StartingGrants& grants, Id cost_q8, Id percent, Id minimum) {
    const auto ratio = fraction(static_cast<float>(percent) / 100.0f);
    const Id result = static_cast<Id>(Wide{cost_q8} - multiply(cost_q8, ratio));
    // The comparison uses the unscaled minimum. Only its replacement is scaled.
    return result < q8(minimum) ? q8(grants.AdjustForGameSpeed(minimum)) : result;
}

} // namespace

}

namespace GameCore::Unit::Upgrade {

// Linux XP2 RVA 0x2c48b80
void Manager::Initialize(Simulation::Components::Game* parent) {
    if (parent) game = parent;
}

// Linux XP2 RVA 0x2c48b90
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x2c48ba0
void Manager::Reset() {
    auto* parent = game;
    Uninitialize();
    Initialize(parent);
}

} // namespace GameCore::Unit::Upgrade

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d5f10
bool AdjustPlayerUnitUpgradeResourceCostDiscount::Initialize(Simulation::UnitUpgrade::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d5f90
bool AdjustPlayerUnitUpgradeResourceCostDiscount::Apply(Simulation::Initialization::GrantPlayer& player) const {
    player.ChangeUpgradeCostModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d5fb0
bool AdjustPlayerUnitUpgradeResourceCostDiscount::Remove(Simulation::Initialization::GrantPlayer& player) const {
    player.ChangeUpgradeCostModifier(-amount);
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::UnitUpgrade {

// Linux XP2 RVA 0x2bf4260
Id Rules::GetUpgradeCost(const Initialization::StartingGrants& grants,
                         const PlayerUnitProduction& costs, Id owner, Id from, Id to,
                         Id discount, Id formation, const Unit* unit) const {
    if (grants.game.IsBarbarian(owner) || to == -1) return 0;
    Id cost = grants.economic.AdjustForGameSpeed(q8(base_cost));
    const Id old_cost = costs.GetCost(from);
    const Id delta = static_cast<Id>(Wide{costs.GetCost(to)} - old_cost);
    const Id net = std::max(0, static_cast<Id>(Wide{delta} * net_percent) / 100);
    cost = static_cast<Id>(Wide{cost} + q8(static_cast<Id>(Wide{net} * gold_per_yield)) - q8(discount));
    if (formation == 1 || formation == 2) cost = multiply(cost, q8(formation + 1));
    const auto& treasury = grants.players.at(owner).treasury;
    cost = discounted(grants, cost, treasury.GetUnitUpgradeDiscountPercent(), minimum);
    if (unit && unit->levied)
        cost = discounted(grants, cost, treasury.GetLeviedUnitUpgradeDiscountPercent(), levy_minimum);
    if (!divisor) throw std::invalid_argument("zero purchase divisor");
    const Id whole = cost >> 8;
    return whole - whole % divisor;
}

}

namespace GameCore::Unit::Upgrade {

bool Manager::Valid(Simulation::UnitUpgrade::Id owner) const {
    const auto& players = live.grants.game.processor.players;
    return owner == live.owner && static_cast<Simulation::UnitUpgrade::Hash>(owner) < players.size() &&
           players[owner].valid && live.grants.players.contains(owner);
}

const Simulation::TrainingDefinition* Manager::Definition(Simulation::UnitUpgrade::Id type) const {
    return static_cast<Simulation::UnitUpgrade::Hash>(type) < training.definitions.size() ? &training.definitions[type] : nullptr;
}

// Linux XP2 RVA 0x2c48bd0
Simulation::UnitUpgrade::Id Manager::GetUpgradeUnitType(const Simulation::UnitUpgrade::Unit* unit) const {
    if (!unit || static_cast<Simulation::UnitUpgrade::Hash>(unit->type) >= live.grants.types.size() || !Valid(unit->owner)) return -1;
    return live.grants.GetAvailableUpgrade(unit->owner, live.grants.types[unit->type]);
}

// Linux XP2 RVA 0x2c48c40
Simulation::UnitUpgrade::Id Manager::GetUpgradeCost(const Simulation::UnitUpgrade::Unit* unit) const {
    if (!unit) return 0;
    const auto target = GetUpgradeUnitType(unit);
    if (!Valid(unit->owner)) return 0;
    const Simulation::UnitUpgrade::Id discount = unit->veteran.GetUpgradeDiscount();
    return rules.GetUpgradeCost(live.grants, training.player, unit->owner, unit->type, target,
                                discount, unit->military_formation, unit);
}

// Linux XP2 RVA 0x2c49340
Simulation::UnitUpgrade::Id Manager::ResourceForUpgrade(const Simulation::UnitUpgrade::Unit* unit) const {
    const auto* target = Definition(GetUpgradeUnitType(unit));
    return target ? target->strategic_resource : -1;
}

// Linux XP2 RVA 0x2c49160
Simulation::UnitUpgrade::Id Manager::GetUpgradeResourceCost(const Simulation::UnitUpgrade::Unit& unit) const {
    const auto* source = Definition(unit.type);
    if (!source) return 0;
    const auto type = GetUpgradeUnitType(&unit);
    const auto* target = Definition(type);
    if (!target || target->strategic_resource == -1) return 0;
    Simulation::UnitUpgrade::Id cost = target->strategic_resource == source->strategic_resource ? 0
        : training.player.GetResourceCost(type, unit.military_formation);
    const auto& owner = live.grants.players.at(unit.owner);
    if (unit.levied) {
        const Simulation::UnitUpgrade::Id discount = owner.treasury.GetLeviedUnitUpgradeDiscountPercent();
        cost = Simulation::UnitUpgrade::discounted(live.grants, Simulation::UnitUpgrade::q8(cost), discount, rules.levy_minimum) >> 8;
    }
    if (cost <= 0) return 0;
    const Simulation::UnitUpgrade::Id reduction = Simulation::UnitUpgrade::multiply(owner.GetUpgradeCostModifier(), Simulation::UnitUpgrade::q8(cost)) >> 8;
    return std::max(1, static_cast<Simulation::UnitUpgrade::Id>(Simulation::UnitUpgrade::Wide{cost} - reduction));
}

} // namespace GameCore::Unit::Upgrade

namespace Simulation::UnitUpgrade {

// Linux XP2 RVA 0x2bed4f0
Id Territory::GetDiplomaticTerritory(Id owner, const GameCore::Map::Plot::CityAttributes* plot) const {
    if (owner == -1 || !plot) return -1;
    const Id other = plot->owner;
    if (other == -1) return 2;
    if (other == owner || (suzerain && suzerain(other) == owner)) return 1;
    return allied && allied(owner, other) ? 1 : 3;
}

}

namespace GameCore::Unit::Upgrade {

const GameCore::Map::Plot::CityAttributes* Manager::Plot(const Simulation::UnitUpgrade::Unit& unit) const {
    const auto* map = live.grants.game.map;
    const auto* plot = map ? map->GetPlot(unit.operations.location) : nullptr;
    return plot ? &lifetime.world.plots.at(plot->index) : nullptr;
}

const GameCore::City::BuildQueue* Manager::Queue(const GameCore::City::Placement& world, const GameCore::Map::Plot::CityAttributes* plot) {
    if (!plot || !plot->purchased) return nullptr;
    const auto [owner, id] = *plot->purchased;
    const auto player = world.players.find(owner);
    if (player == world.players.end()) return nullptr;
    const auto& cities = player->second.cities;
    const auto it = cities.find(id);
    return it == cities.end() ? nullptr : &it->second.queue;
}

GameCore::Player::Resources& Manager::Resources() const {
    if (!training.resources) throw std::logic_error("missing upgrade stockpile");
    return *training.resources;
}

// Linux XP2 RVA 0x2c48ce0
bool Manager::CanUpgrade(const Simulation::UnitUpgrade::Unit* unit, bool visible_only, Simulation::UnitUpgrade::Details* details) const {
    if (!unit || live.grants.game.IsBarbarian(unit->owner)) return false;
    const auto target = GetUpgradeUnitType(unit);
    if (target == -1) return false;
    if (details) details->target = target;
    if (visible_only) return true;
    const auto& player = live.grants.players.at(unit->owner);
    bool valid = Simulation::UnitUpgrade::q8(GetUpgradeCost(unit)) <= player.treasury.GetGoldBalance();
    if (!valid && details) details->failures.push_back(Simulation::UnitUpgrade::Failure::gold);
    const auto* plot = Plot(*unit);
    if (!plot) return false;
    if (territory.GetDiplomaticTerritory(unit->owner, plot) != 1) {
        valid = false;
        if (details) details->failures.push_back(Simulation::UnitUpgrade::Failure::territory);
    }
    const auto* row = Definition(target);
    if (!row || row->strategic_resource == -1 || ignore_strategic) return valid;
    const auto* queue = Queue(lifetime.world, plot);
    if (!queue || !row->resource_cost || queue->CanIgnoreStrategicResourceRequirements() ||
        (Simulation::PlayerEffects::Bonuses{live.grants.game.players.at(unit->owner)}.GetIgnoreStrategicResourceLevied() &&
         unit->levied)) return valid;
    const Simulation::UnitUpgrade::Id resource = row->strategic_resource;
    const Simulation::UnitUpgrade::Id available = Resources().GetResourceAmount(resource, Simulation::ResourceOwnership::Owned, true);
    const Simulation::UnitUpgrade::Id cost = GetUpgradeResourceCost(*unit);
    if (cost <= available) return valid;
    if (details) {
        details->resource = resource;
        details->required = available > 0 ? cost - available : cost;
        details->failures.push_back(Simulation::UnitUpgrade::Failure::resource);
    }
    return false;
}

// Linux XP2 RVA 0x2d918b0
bool Manager::CanStart(const Simulation::UnitUpgrade::Unit* unit, bool visible_only, Simulation::UnitUpgrade::Details* details) const {
    if (!unit || !Valid(unit->owner)) return false;
    const auto& movement = live.grants.players.at(unit->owner).movement;
    return movement.units.at(unit->id).CanMove() && CanUpgrade(unit, visible_only, details);
}

} // namespace GameCore::Unit::Upgrade

namespace Simulation::UnitUpgrade {

// Linux XP2 RVA 0x2c189f0
void SetLevel(GameCore::Unit::Experience& xp, Id level) {
    xp.level = level;
    if (xp.report) xp.report(0xa038d885, xp.level);
}

// Linux XP2 RVA 0x26b0c40
void ResetCanPromote(GameCore::Unit::Experience& xp, bool ready) {
    xp.can_promote = ready;
    xp.at_threshold = ready;
}

// Linux XP2 RVA 0x2c29320
std::vector<Id> Veteran::GetAbilities() const {
    std::vector<Id> result;
    for (std::size_t i = 0; i < abilities.size(); ++i) {
        if (abilities[i] > 0) result.push_back(static_cast<Id>(i));
    }
    return result;
}

// Linux XP2 RVA 0x2c293b0
bool Veteran::HasAbility(Id index) const {
    return static_cast<Hash>(index) < abilities.size() && abilities[index] > 0;
}

// Linux XP2 RVA 0x2c29410
static bool ChangeCount(Initialization::StartingGrants& grants, Unit& unit, Id index, Id delta,
                        const std::function<void(Unit&, Id, bool)>& report) {
    if (static_cast<Hash>(index) >= grants.abilities.size() || !delta) return false;
    auto& counts = unit.veteran.abilities;
    counts.resize(grants.abilities.size());
    const Id before = counts[index];
    const bool gained = delta > 0 && before == 0;
    if (gained && !grants.CanHaveAbility(unit, index)) return false;
    const Id after = static_cast<Id>(Wide{before} + delta);
    counts[index] = std::max(0, after);
    if ((gained || (before > 0 && after <= 0)) && grants.game.game_attached) {
        if (grants.ability_signal) grants.ability_signal(unit, index, gained);
        if (report) report(unit, index, gained);
    }
    return true;
}

}

namespace GameCore::Unit::Upgrade {

// Linux XP2 RVA 0x2c29410
bool Manager::ChangeAbilityCount(Simulation::UnitUpgrade::Unit& unit, Simulation::UnitUpgrade::Id index, Simulation::UnitUpgrade::Id delta) {
    return Simulation::UnitUpgrade::ChangeCount(live.grants, unit, index, delta, ability_report);
}

} // namespace GameCore::Unit::Upgrade

namespace Simulation::UnitUpgrade {

// Linux XP2 RVA 0x2c49680
Id Veteran::GetUpgradeDiscount() const {
    return discount;
}

}

namespace GameCore::Unit::Upgrade {

// Linux XP2 RVA 0x2c29400
bool Manager::RemoveAbilityCount(Simulation::UnitUpgrade::Unit& unit, Simulation::UnitUpgrade::Id index) {
    return ChangeAbilityCount(unit, index, -1);
}

} // namespace GameCore::Unit::Upgrade

namespace Simulation::UnitUpgrade {

// Linux XP2 RVA 0x2c295a0
bool AddAbilityCount(Initialization::StartingGrants& grants, Unit& unit, Id index,
                     const std::function<void(Unit&, Id, bool)>& report) {
    return ChangeCount(grants, unit, index, 1, report);
}

}

namespace GameCore::Unit::Upgrade {

// Linux XP2 RVA 0x2c295a0
bool Manager::AddAbilityCount(Simulation::UnitUpgrade::Unit& unit, Simulation::UnitUpgrade::Id index) {
    return Simulation::UnitUpgrade::AddAbilityCount(live.grants, unit, index, ability_report);
}

void Manager::Send(Simulation::UnitUpgrade::Event event, Simulation::UnitUpgrade::Unit& unit) const {
    if (notify) notify(event, unit);
}

// Linux XP2 RVA 0x2c12ca0
bool Manager::IsEmbarked(const Simulation::UnitUpgrade::Unit& unit) const {
    const auto& moving = live.grants.players.at(unit.owner).movement.units.at(unit.id);
    return moving.activity != Simulation::SkipTurn::intercept && moving.embarked;
}

// Linux XP2 RVA 0x2c28a70
void Manager::SetEmbarked(Simulation::UnitUpgrade::Unit& unit, bool value) {
    auto& moving = live.grants.players.at(unit.owner).movement.units.at(unit.id);
    unit.health.embarked = value;
    if (moving.embarked == value) return;
    moving.embarked = value;
    Send(Simulation::UnitUpgrade::Event::embarked, unit);
}

// Linux XP2 RVA 0x2c27390
void Manager::SetLevied(Simulation::UnitUpgrade::Unit& unit, bool value) {
    unit.levied = value;
    Send(Simulation::UnitUpgrade::Event::levied, unit);
}

// Adapt the starting roster to the shared movement unit setter.
void Manager::SetOriginalOwner(Simulation::UnitUpgrade::Unit& unit, Simulation::UnitUpgrade::Id owner) {
    live.grants.players.at(unit.owner).movement.units.at(unit.id).SetOriginalOwner(owner);
}

// Shared sequence in the three handlers. The operation reads the price after
// replacement, and has different transfer rules for charges, XP and abilities.
Manager::Replacement Manager::Replace(Simulation::UnitUpgrade::Unit& old, Simulation::UnitUpgrade::Id target, bool operation) {
    auto& grants = live.grants;
    auto& player = grants.players.at(old.owner);
    auto& movement = player.movement;
    Send(operation ? Simulation::UnitUpgrade::Event::operation : Simulation::UnitUpgrade::Event::command, old);
    auto& source = experience(old);
    const Simulation::UnitUpgrade::Id name = source.GetVeteranName();
    const auto veteranName = old.veteran_name;
    const Simulation::UnitUpgrade::Id damage = old.health.damage;
    const Simulation::UnitUpgrade::Id formation = old.military_formation;
    const Simulation::UnitUpgrade::Id points = source.GetExperiencePoints();
    const Simulation::UnitUpgrade::Id modifier = operation ? 0 : source.GetExperienceModifier(false, government_percent);
    const Simulation::UnitUpgrade::Id level = source.GetLevel();
    const bool ready = source.can_promote;
    const Simulation::UnitUpgrade::Id charges = operation ? old.build_charges : 0;
    const auto location = old.operations.location;
    const bool levied = old.levied;
    const auto activity = movement.units.at(old.id).activity;
    const auto original = movement.units.at(old.id).GetOriginalOwner();
    const auto parent = lifetime.pairings.GetParent(Simulation::UnitLifetime::GetComponentID(old));
    const Simulation::UnitUpgrade::Id quote = operation ? 0 : GetUpgradeCost(&old);
    const auto carried = operation ? std::vector<Simulation::UnitUpgrade::Id>{} : old.veteran.GetAbilities();

    lifetime.Kill(&old, true, -1);
    Simulation::UnitUpgrade::Unit* next = grants.InitUnit(old.owner, target, location);
    if (!next) return {};
    if (auto* control = grants.game.players.at(next->owner).ai_control) control->trackUpgrade(*next);
    const Simulation::UnitUpgrade::Id price = operation ? GetUpgradeCost(&old) : quote;
    player.treasury.ChangeGoldBalance(Simulation::UnitUpgrade::q8(-price));
    SetEmbarked(*next, IsEmbarked(old));
    auto& xp = experience(*next);
    if (name != -1 || !veteranName.empty()) {
        next->veteran_name = veteranName;
        xp.SetVeteranName(name);
    }
    if (damage > 0) next->health.SetDamage(damage, health);
    if (formation != -1) live.SetMilitaryFormation(*next, formation);
    if (level > 0) Simulation::UnitUpgrade::SetLevel(xp, level);
    if (points > 0) xp.ChangeExperience(points);
    if (modifier > 0) xp.ChangeGeneralExperienceModifier(modifier >> 8);
    if (charges > 0) Simulation::Builder::ChangeBuildCharges(*next, charges, effects);
    SetLevied(*next, levied);
    SetOriginalOwner(*next, original);
    if (operation || ready) Simulation::UnitUpgrade::ResetCanPromote(xp, ready);

    // XP2 scans the delayed unit here. Destination setters may fire effects,
    // so collect all indices before applying any promotion.
    std::vector<Simulation::UnitUpgrade::Id> earned;
    for (std::size_t i = 0; i < source.player.definitions.size(); ++i) {
        if (source.HasPromotion(static_cast<Simulation::UnitUpgrade::Id>(i))) earned.push_back(static_cast<Simulation::UnitUpgrade::Id>(i));
    }
    for (Simulation::UnitUpgrade::Id promotion : earned) xp.SetPromotion(promotion);
    for (Simulation::UnitUpgrade::Id index : carried) {
        if (!next->veteran.HasAbility(index) && abilities.at(index).permanent) {
            AddAbilityCount(*next, index);
        }
    }
    if (parent != Simulation::UnitLifetime::empty) {
        lifetime.pairings.AddChild(parent, Simulation::UnitLifetime::GetComponentID(*next));
    }

    Simulation::SkipTurn::Context context{};
    context.owner = next->owner;
    context.unit_id = next->id;
    GameCore::Unit::Operations::Manager operations{movement.units.at(next->id), next->operations, nullptr, context, effects};
    operations.SetActivityType(activity);
    movement.FinishUnitMoves(next->id, grants.reports);
    next->health.remaining_moves_q8 = movement.units.at(next->id).remaining_q8;
    if (!next->processed_turn) {
        next->processed_turn = true;
        Send(Simulation::UnitUpgrade::Event::processed, *next);
    }
    return {next, levied};
}

void Manager::Record(Simulation::UnitUpgrade::Unit& next) {
    const auto& mover = live.grants.players.at(next.owner).movement.units.at(next.id);
    live.stats.UnitUpgraded({next.health, next.type, mover.domain, mover.ranged_combat, mover.bombard_combat,
                             0, 0, next.levied, next.military_formation == -1});
    Send(Simulation::UnitUpgrade::Event::upgraded, next);
}

// Linux XP2 RVA 0x2d918f0
Simulation::UnitUpgrade::Unit* Manager::Start(Simulation::UnitUpgrade::Unit& old) {
    const Simulation::UnitUpgrade::Id target = GetUpgradeUnitType(&old);
    auto* next = Replace(old, target, false).unit;
    if (!next) return nullptr;
    Send(Simulation::UnitUpgrade::Event::unit_signal, *next);
    Record(*next);
    if (base_start) base_start(old);
    return next;
}

// Linux XP2 RVA 0x2d94230
Simulation::UnitUpgrade::Unit* Manager::StartXP2(Simulation::UnitUpgrade::Unit& old) {
    const Simulation::UnitUpgrade::Id target = GetUpgradeUnitType(&old);
    const auto [next, levied] = Replace(old, target, false);
    if (!next) return nullptr;
    if (live.grants.game.IsMajor(old.owner)) {
        const auto* row = Definition(target);
        if (row && row->strategic_resource != -1) {
            const auto* queue = Queue(lifetime.world, Plot(*next));
            if (queue && !queue->CanIgnoreStrategicResourceRequirements() &&
                !(Simulation::PlayerEffects::Bonuses{live.grants.game.players.at(old.owner)}.GetIgnoreStrategicResourceLevied() &&
                  levied)) {
                const Simulation::UnitUpgrade::Id resource = row->strategic_resource;
                const Simulation::UnitUpgrade::Id cost = GetUpgradeResourceCost(old);
                Resources().ChangeResourceAmount(resource, Simulation::ResourceOwnership::Owned, -cost,
                                                 training.resource_effects);
                climate.ConsumeResource(old.owner, resource, cost, 3, true);
            }
        }
    }
    Record(*next);
    if (base_start) base_start(old);
    return next;
}

} // namespace GameCore::Unit::Upgrade

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db9380
Simulation::UnitUpgrade::Hash Upgrade::GetOperationHash() {
    return 0xd25fe9ae;
}

// Linux XP2 RVA 0x2db8e50
Upgrade::Upgrade(Resolver manager) : BaseHandler(GetOperationHash()), resolve(std::move(manager)) {}

// Linux XP2 RVA 0x2db8e20
Simulation::UnitUpgrade::Id Upgrade::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db8e80
bool Upgrade::CanStart(const Manager&, const Simulation::SkipTurn::Operation&,
                         std::optional<Simulation::PlotCoord>, bool) const {
    return false;
}

// Linux XP2 RVA 0x2db8e90
void Upgrade::Start(Manager& actor, const Node&, Simulation::SkipTurn::StartData& data) const {
    auto& manager = resolve(actor.context.owner);
    auto& old = manager.live.grants.players.at(actor.context.owner).units.at(actor.context.unit_id);
    const Simulation::UnitUpgrade::Id target = manager.GetUpgradeUnitType(&old);
    if (auto* next = manager.Replace(old, target, true).unit) {
        manager.Send(Simulation::UnitUpgrade::Event::unit_signal, *next);
        manager.Record(*next);
    }
    data.remove = true;
    data.action = true;
}

// Linux XP2 RVA 0x2db9360
Simulation::SkipTurn::Request Upgrade::MakeRequest(const Simulation::SkipTurn::Context& context) {
    return {{GetOperationType(context)}};
}

// XP2 pending 0x2db9390
void Upgrade::Destruct() {
    /* XP2 assembly
    0x2db9390: push   rbx
    0x2db9391: mov    rbx,rdi
    0x2db9394: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db9399: mov    rdi,rbx
    0x2db939c: pop    rbx
    0x2db939d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2db9390);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Upgrade {

// XP2 pending 0x2c48a60
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x2c48a60: push   r15
    0x2c48a62: push   r14
    0x2c48a64: push   r12
    0x2c48a66: push   rbx
    0x2c48a67: sub    rsp,0x38
    0x2c48a6b: mov    rbx,rsi
    0x2c48a6e: mov    r14,rdi
    0x2c48a71: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2c48a76: mov    r15,rax
    0x2c48a79: mov    r12,rsp
    0x2c48a7c: mov    rdi,r12
    0x2c48a7f: mov    rsi,rbx
    0x2c48a82: call   1efb520 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()> const&)@plt>
    0x2c48a87: mov    rdi,r15
    0x2c48a8a: mov    rsi,r14
    0x2c48a8d: mov    rdx,r12
    0x2c48a90: call   1eac6d0 <GameCore::Game::Instance::RegisterComponent(char const*, std::__1::function<GameCore::Game::Component::IInstance* ()>)@plt>
    0x2c48a95: mov    rcx,QWORD PTR [rip+0xecd354]        # 3b15df0 <GameCore::Unit::Upgrade::Manager::ms_uiComponentIndex-0xea724>
    0x2c48a9c: mov    DWORD PTR [rcx],eax
    0x2c48a9e: mov    rdi,rsp
    0x2c48aa1: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x2c48aa6: mov    rdi,r14
    0x2c48aa9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c48aae: mov    rcx,QWORD PTR [rip+0xed4a8b]        # 3b1d540 <GameCore::Unit::Upgrade::Manager::ms_uiComponentID-0xe9368>
    0x2c48ab5: mov    DWORD PTR [rcx],eax
    0x2c48ab7: add    rsp,0x38
    0x2c48abb: pop    rbx
    0x2c48abc: pop    r12
    0x2c48abe: pop    r14
    0x2c48ac0: pop    r15
    0x2c48ac2: ret
    0x2c48ac3: mov    rbx,rax
    0x2c48ac6: mov    rdi,rsp
    0x2c48ac9: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x2c48ace: mov    rdi,rbx
    0x2c48ad1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c48a60);
}

// XP2 pending 0x2c48ae0
GameCore::Unit::Upgrade::Manager * Manager::CreateComponent() {
    /* XP2 assembly
    0x2c48ae0: push   rbp
    0x2c48ae1: push   r14
    0x2c48ae3: push   rbx
    0x2c48ae4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2c48ae9: mov    ebp,eax
    0x2c48aeb: lea    rdx,[rip+0x32ac41]        # 2f73733 <Serialization::CurrentVersion+0x93>
    0x2c48af2: mov    edi,0x18
    0x2c48af7: mov    ecx,0x2a
    0x2c48afc: mov    r8d,0x33
    0x2c48b02: xor    r9d,r9d
    0x2c48b05: mov    esi,ebp
    0x2c48b07: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2c48b0c: mov    rbx,rax
    0x2c48b0f: xorps  xmm0,xmm0
    0x2c48b12: movups XMMWORD PTR [rbx],xmm0
    0x2c48b15: mov    QWORD PTR [rbx+0x10],0x0
    0x2c48b1d: mov    rdi,rbx
    0x2c48b20: call   1dff7d0 <GameCore::Unit::Upgrade::Manager::Manager()@plt>
    0x2c48b25: mov    rax,rbx
    0x2c48b28: pop    rbx
    0x2c48b29: pop    r14
    0x2c48b2b: pop    rbp
    0x2c48b2c: ret
    0x2c48b2d: mov    r14,rax
    0x2c48b30: lea    rdx,[rip+0x32abfc]        # 2f73733 <Serialization::CurrentVersion+0x93>
    0x2c48b37: mov    ecx,0x2a
    0x2c48b3c: mov    r8d,0x33
    0x2c48b42: xor    r9d,r9d
    0x2c48b45: mov    rdi,rbx
    0x2c48b48: mov    esi,ebp
    0x2c48b4a: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2c48b4f: mov    rdi,r14
    0x2c48b52: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c48ae0);
}

// XP2 pending 0x2c48b60
const GameCore::Game::Instance & Manager::GetParent() const {
    /* XP2 assembly
    0x2c48b60: mov    rax,QWORD PTR [rdi+0x8]
    0x2c48b64: ret
    */
    ::xp2::unimplemented(0x2c48b60);
}

// XP2 pending 0x2c48b70
GameCore::Game::Instance & Manager::EditParent() {
    /* XP2 assembly
    0x2c48b70: mov    rax,QWORD PTR [rdi+0x8]
    0x2c48b74: ret
    */
    ::xp2::unimplemented(0x2c48b70);
}

// XP2 pending 0x2c49660
void Manager::Construct() {
    /* XP2 assembly
    0x2c49660: push   rbx
    0x2c49661: mov    rbx,rdi
    0x2c49664: call   1f9d0c0 <GameCore::Game::Component::IInstance::IInstance()@plt>
    0x2c49669: mov    rax,QWORD PTR [rip+0xecce08]        # 3b16478 <vtable for GameCore::Unit::Upgrade::Manager+0x2ef08>
    0x2c49670: add    rax,0x10
    0x2c49674: mov    QWORD PTR [rbx],rax
    0x2c49677: pop    rbx
    0x2c49678: ret
    */
    ::xp2::unimplemented(0x2c49660);
}

// XP2 pending 0x2c496c0
void Manager::Destruct() {
    /* XP2 assembly
    0x2c496c0: push   rbx
    0x2c496c1: mov    rbx,rdi
    0x2c496c4: call   1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    0x2c496c9: mov    rdi,rbx
    0x2c496cc: pop    rbx
    0x2c496cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2c496c0);
}

} // namespace GameCore::Unit::Upgrade

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d5ea0
const char* AdjustPlayerUnitUpgradeResourceCostDiscount::GetTypeName() { return "EFFECT_ADJUST_PLAYER_UNIT_UPGRADE_RESOURCE_COST_DISCOUNT"; }

// Linux XP2 RVA 0x23d5eb0
void AdjustPlayerUnitUpgradeResourceCostDiscount::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustPlayerUnitUpgradeResourceCostDiscount");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Description("Game Effect for adjusting the strategic resource cost for unit upgrades");
    info.Argument("Amount")
        .Description("The integer percent value of discount on strategic resources required for unit upgrades")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// XP2 pending 0x2608740
void AdjustPlayerUnitUpgradeResourceCostDiscount::Construct() {
    /* XP2 assembly
    0x2608740: push   rbx
    0x2608741: mov    rbx,rdi
    0x2608744: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2608749: mov    rax,QWORD PTR [rip+0x14ff0c8]        # 3b07818 <vtable for GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount+0xab5f0>
    0x2608750: add    rax,0x10
    0x2608754: mov    QWORD PTR [rbx],rax
    0x2608757: pop    rbx
    0x2608758: ret
    */
    ::xp2::unimplemented(0x2608740);
}

} // namespace GameEffects::Effects
