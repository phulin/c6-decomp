#include "Simulation/Stats/Units.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace GameCore::Unit::Upgrade {

// Linux XP2 RVA 0x2c48a60
void Manager::RegisterComponent(Simulation::Components::Game& game, const char* name, GameCore::Game::CreateComponentFunc create) {
    game.unit_upgrade_index = game.RegisterComponent(name, std::move(create));
    game.unit_upgrade_hash = GameCore::Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x2c48ae0
std::unique_ptr<Manager> Manager::CreateComponent(
    GameCore::Unit::Manager& lifetime, Simulation::UnitTraining& training, Simulation::CityTraining& live,
    Simulation::ResourceClimate& climate, Simulation::Combat::HealthEffects& health, Simulation::SkipTurn::Effects& effects,
    std::function<GameCore::Unit::Experience&(Simulation::UnitUpgrade::Unit&)> experience) {
    return std::make_unique<Manager>(lifetime, training, live, climate, health, effects, std::move(experience));
}

// Linux XP2 RVA 0x2c49660
Manager::Manager(GameCore::Unit::Manager& lifetime, Simulation::UnitTraining& training, Simulation::CityTraining& live,
        Simulation::ResourceClimate& climate, Simulation::Combat::HealthEffects& health, Simulation::SkipTurn::Effects& effects,
        std::function<GameCore::Unit::Experience&(Simulation::UnitUpgrade::Unit&)> experience)
    : Manager(lifetime, climate, health, effects, std::move(experience)) {
    if (&live.grants != &grants) throw std::invalid_argument("mismatched upgrade roster");
    execution.emplace(training, live);
}

Manager::Manager(GameCore::Unit::Manager& lifetime, Simulation::ResourceClimate& climate,
        Simulation::Combat::HealthEffects& health, Simulation::SkipTurn::Effects& effects,
        std::function<GameCore::Unit::Experience&(Simulation::UnitUpgrade::Unit&)> experience)
    : lifetime(lifetime), grants(lifetime.world.grants), climate(climate), health(health),
      effects(effects), experience(std::move(experience)),
      abilities(grants.abilities), unit_tags(grants.unit_tags) {}

// Linux XP2 RVA 0x2c496c0
Manager::~Manager() = default;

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
void Manager::Initialize(GameCore::Game::IInstance* game) {
    if (game) parent = game;
}

// Linux XP2 RVA 0x2c48b90
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x2c48ba0
void Manager::Reset() {
    auto* game = parent;
    Uninitialize();
    Initialize(game);
}

} // namespace GameCore::Unit::Upgrade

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
    const auto& players = grants.game.processor.players;
    return static_cast<Simulation::UnitUpgrade::Hash>(owner) < players.size() &&
           players[owner].valid && grants.players.contains(owner);
}

bool Manager::CanReplace(Simulation::UnitUpgrade::Id owner) const {
    return execution && execution->live.owner == owner;
}

const Manager::Execution& Manager::RequireExecution(Simulation::UnitUpgrade::Id owner) const {
    if (!CanReplace(owner)) throw std::logic_error("missing unit upgrade production");
    return *execution;
}

const Simulation::TrainingDefinition* Manager::Definition(Simulation::UnitUpgrade::Id type) const {
    if (!execution) return nullptr;
    const auto& training = execution->training;
    return static_cast<Simulation::UnitUpgrade::Hash>(type) < training.definitions.size() ? &training.definitions[type] : nullptr;
}

// Linux XP2 RVA 0x2c48bd0
Simulation::UnitUpgrade::Id Manager::GetUpgradeUnitType(const Simulation::UnitUpgrade::Unit* unit) const {
    if (!unit) return -1;
    const auto* definition = unit->GetDefinition(grants);
    if (!definition) return -1;
    const auto owner = unit->GetOwner();
    return Valid(owner) ? grants.GetAvailableUpgrade(owner, *definition) : -1;
}

// Linux XP2 RVA 0x2c48c40
Simulation::UnitUpgrade::Id Manager::GetUpgradeCost(const Simulation::UnitUpgrade::Unit* unit) const {
    if (!unit) return 0;
    const auto target = GetUpgradeUnitType(unit);
    if (!CanReplace(unit->owner) || !Valid(unit->owner)) return 0;
    const Simulation::UnitUpgrade::Id discount = unit->veteran.GetUpgradeDiscount();
    return rules.GetUpgradeCost(grants, execution->training.player, unit->owner, unit->type, target,
                                discount, unit->military_formation, unit);
}

// Linux XP2 RVA 0x2c49340
Simulation::UnitUpgrade::Id Manager::ResourceForUpgrade(const Simulation::UnitUpgrade::Unit* unit) const {
    if (!unit || !CanReplace(unit->owner)) return -1;
    const auto* target = Definition(GetUpgradeUnitType(unit));
    return target ? target->strategic_resource : -1;
}

// Linux XP2 RVA 0x2c49160
Simulation::UnitUpgrade::Id Manager::GetUpgradeResourceCost(const Simulation::UnitUpgrade::Unit& unit) const {
    if (!CanReplace(unit.owner)) return 0;
    const auto* source = Definition(unit.type);
    if (!source) return 0;
    const auto type = GetUpgradeUnitType(&unit);
    const auto* target = Definition(type);
    if (!target || target->strategic_resource == -1) return 0;
    Simulation::UnitUpgrade::Id cost = target->strategic_resource == source->strategic_resource ? 0
        : execution->training.player.GetResourceCost(type, unit.military_formation);
    const auto& owner = grants.players.at(unit.owner);
    if (unit.levied) {
        const Simulation::UnitUpgrade::Id discount = owner.treasury.GetLeviedUnitUpgradeDiscountPercent();
        cost = Simulation::UnitUpgrade::discounted(grants, Simulation::UnitUpgrade::q8(cost), discount, rules.levy_minimum) >> 8;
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
    const auto* map = grants.game.map;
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
    if (!execution->training.resources) throw std::logic_error("missing upgrade stockpile");
    return *execution->training.resources;
}

// Linux XP2 RVA 0x2c48ce0
bool Manager::CanUpgrade(const Simulation::UnitUpgrade::Unit* unit, bool visible_only, Simulation::UnitUpgrade::Details* details) const {
    if (!unit || grants.game.IsBarbarian(unit->owner)) return false;
    const auto target = GetUpgradeUnitType(unit);
    if (target == -1) return false;
    if (details) details->target = target;
    if (visible_only) return true;
    if (!CanReplace(unit->owner)) return false;
    const auto& player = grants.players.at(unit->owner);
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
        (grants.game.players.at(unit->owner).GetIgnoreStrategicResourceLevied() &&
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
    const auto& movement = grants.players.at(unit->owner).movement;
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
        auto& signals = grants.game.GetSignals();
        if (gained) signals.unit_ability_earned.Emit(&unit, index);
        else signals.unit_ability_revoked.Emit(&unit, index);
        if (report) report(unit, index, gained);
    }
    return true;
}

} // namespace Simulation::UnitUpgrade

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c29410
bool Instance::ChangeAbilityCount(UnitAbilityTypes ability, int delta) {
    const int index = int(Types::GetIndex(ability));
    if (!roster || std::uint32_t(index) >= veteran.abilities.size()) return false;
    return Simulation::UnitUpgrade::ChangeCount(*roster, *this, index, delta, {});
}

// Linux XP2 RVA 0x2c29400
bool Instance::RemoveAbilityCount(UnitAbilityTypes ability) {
    return ChangeAbilityCount(ability, -1);
}

// Linux XP2 RVA 0x2c295a0
bool Instance::AddAbilityCount(UnitAbilityTypes ability) {
    return ChangeAbilityCount(ability, 1);
}

} // namespace GameCore::Unit

namespace GameCore::Unit::Upgrade {

bool Manager::ChangeAbilityCount(Simulation::UnitUpgrade::Unit& unit, Simulation::UnitUpgrade::Id index, Simulation::UnitUpgrade::Id delta) {
    return Simulation::UnitUpgrade::ChangeCount(grants, unit, index, delta, ability_report);
}

} // namespace GameCore::Unit::Upgrade

namespace Simulation::UnitUpgrade {

// Linux XP2 RVA 0x2c49680
Id Veteran::GetUpgradeDiscount() const {
    return discount;
}

}

namespace GameCore::Unit::Upgrade {

bool Manager::RemoveAbilityCount(Simulation::UnitUpgrade::Unit& unit, Simulation::UnitUpgrade::Id index) {
    return ChangeAbilityCount(unit, index, -1);
}

} // namespace GameCore::Unit::Upgrade

namespace Simulation::UnitUpgrade {

bool AddAbilityCount(Initialization::StartingGrants& grants, Unit& unit, Id index,
                     const std::function<void(Unit&, Id, bool)>& report) {
    return ChangeCount(grants, unit, index, 1, report);
}

}

namespace GameCore::Unit::Upgrade {

bool Manager::AddAbilityCount(Simulation::UnitUpgrade::Unit& unit, Simulation::UnitUpgrade::Id index) {
    return Simulation::UnitUpgrade::AddAbilityCount(grants, unit, index, ability_report);
}

void Manager::Send(Simulation::UnitUpgrade::Event event, Simulation::UnitUpgrade::Unit& unit) const {
    if (event == Simulation::UnitUpgrade::Event::unit_signal)
        grants.game.GetSignals().unit_initialized.Emit(&unit, nullptr);
    if (notify) notify(event, unit);
}

// Linux XP2 RVA 0x2c12ca0
bool Manager::IsEmbarked(const Simulation::UnitUpgrade::Unit& unit) const {
    const auto& moving = grants.players.at(unit.owner).movement.units.at(unit.id);
    return moving.activity != Simulation::SkipTurn::intercept && moving.embarked;
}

// Linux XP2 RVA 0x2c28a70
void Manager::SetEmbarked(Simulation::UnitUpgrade::Unit& unit, bool value) {
    auto& moving = grants.players.at(unit.owner).movement.units.at(unit.id);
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
    grants.players.at(unit.owner).movement.units.at(unit.id).SetOriginalOwner(owner);
}

// Shared sequence in the three handlers. The operation reads the price after
// replacement, and has different transfer rules for charges, XP and abilities.
Manager::Replacement Manager::Replace(Simulation::UnitUpgrade::Unit& old, Simulation::UnitUpgrade::Id target, bool operation) {
    if (!CanReplace(old.GetOwner())) return {nullptr, false};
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
    const auto parent = lifetime.GetPairings().GetParent(Simulation::UnitLifetime::GetComponentID(old));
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
    if (formation != -1) execution->live.SetMilitaryFormation(*next, formation);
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
        lifetime.GetPairings().AddChild(parent, Simulation::UnitLifetime::GetComponentID(*next));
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
    const auto& mover = grants.players.at(next.owner).movement.units.at(next.id);
    execution->live.stats.UnitUpgraded({next.health, next.type, mover.domain, mover.ranged_combat, mover.bombard_combat,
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
    if (grants.game.IsMajor(old.owner)) {
        const auto* row = Definition(target);
        if (row && row->strategic_resource != -1) {
            const auto* queue = Queue(lifetime.world, Plot(*next));
            if (queue && !queue->CanIgnoreStrategicResourceRequirements() &&
                !(grants.game.players.at(old.owner).GetIgnoreStrategicResourceLevied() &&
                  levied)) {
                const Simulation::UnitUpgrade::Id resource = row->strategic_resource;
                const Simulation::UnitUpgrade::Id cost = GetUpgradeResourceCost(old);
                Resources().ChangeResourceAmount(resource, Simulation::ResourceOwnership::Owned, -cost,
                                                 execution->training.resource_effects);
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
    auto& old = manager.grants.players.at(actor.context.owner).units.at(actor.context.unit_id);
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

// Linux XP2 RVA 0x2db9390
Upgrade::~Upgrade() = default;

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Upgrade {

// XP2 pending 0x2c48b60
const GameCore::Game::Instance & Manager::GetParent() const {
    /* XP2 assembly
    0x2c48b60: mov    rax,QWORD PTR [rdi+0x8]
    0x2c48b64: ret
    */
    ::xp2::unimplemented(0x2c48b60);
}

// Linux XP2 RVA 0x2c48b70
GameCore::Game::Instance & Manager::EditParent() {
    return *static_cast<GameCore::Game::Instance*>(parent);
}

bool Manager::CanHaveAbility(const Simulation::UnitUpgrade::Unit& unit, Simulation::UnitUpgrade::Id index) const {
    return grants.CanHaveAbility(unit, index);
}

} // namespace GameCore::Unit::Upgrade

namespace GameCore::Unit::Operations {

Upgrade::Upgrade(GameCore::Unit::Upgrade::Manager& manager)
    : Upgrade([&manager](Simulation::UnitUpgrade::Id) -> GameCore::Unit::Upgrade::Manager& { return manager; }) {}

} // namespace GameCore::Unit::Operations
