#include "Simulation/CityTransfer/Player.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/Religion/City.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "Simulation/PlayerDecisions.hpp"
#include "Simulation/TurnEffects.hpp"
#include "GameCore/Unit/Operations/ExecuteScript.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Manager.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace Simulation {
namespace {

using Int = std::int32_t;
using Wide = std::int64_t;

Int q8(Int value) {
    return static_cast<Int>(Wide{value} * 256);
}

Int multiply(Int left, Int right) {
    return static_cast<Int>((Wide{left} * right) >> 8);
}

void add(Int& current, Int delta) {
    current = static_cast<Int>(Wide{current} + delta);
}

Int penalty(Int missing, Int demand, Int maximum) {
    const Int percent = static_cast<Int>(Wide{missing} * 100) / demand;
    const float ratio = static_cast<float>(percent) * 0.01f;
    const float whole = std::floor(ratio);
    const Int fraction = static_cast<Int>((ratio - whole) * 256.0f);
    const Int factor = q8(static_cast<Int>(whole)) | (fraction & 255);
    return multiply(factor, q8(maximum)) >> 8;
}

bool blocked(const TurnUnit& unit) {
    const auto& context = unit.healing;
    const auto territory = context.current_territory(unit.health.owner, unit.operations.location);
    return (territory == Combat::Territory::enemy && context.restrictions(unit.health).IsNoForeignHeal()) ||
           (territory == Combat::Territory::neutral && context.restrictions(unit.health).IsNoNeutralHeal());
}

}  // namespace

// Linux XP2 RVA 0x2b32e30
Int ResourceClimate::GetCO2GenerationReduction(Int player, Int usage) const {
    if (usage < 0 || usage >= 4) return 0;
    if (roster && static_cast<unsigned>(player) <= Initialization::Initializer::scratch_id) {
        if (const auto* live = roster->GetPlayer(player)) return live->co2_reductions[usage];
    }
    const auto it = reductions.find(player);
    return it == reductions.end() ? 0 : it->second[usage];
}

// Linux XP2 RVA 0x296be00
void ResourceClimate::ConsumeResource(Int player, Int resource, Int amount, Int usage, bool major) {
    if (amount < 0) return;
    const auto it = definitions.find(resource);
    if (it == definitions.end() || amount == 0 || it->second.co2_per_kwh <= 0 || !major) return;

    Int weighted = q8(amount), raw = weighted;
    if (usage == 3) weighted = multiply(weighted, q8(unit_percent)) / 100;
    const auto reduction = GetCO2GenerationReduction(player, usage);
    if (reduction > 0) {
        const auto scale = q8(100 - reduction);
        weighted = multiply(weighted, scale) / 100;
        raw = multiply(raw, scale) / 100;
    }

    auto entry = std::find_if(consumed.begin(), consumed.end(), [&](const GameCore::Game::Climate::ResourceConsumed& row) {
        return row.owner == player && row.resource == resource;
    });
    if (entry == consumed.end()) {
        consumed.push_back({player, resource, weighted, weighted, raw, raw});
    } else {
        add(entry->weighted_q8, weighted);
        add(entry->amount_q8, raw);
        add(entry->turn_weighted_q8, weighted);
        add(entry->turn_amount_q8, raw);
    }
    if (!generating && report) report(player, resource, amount);

    if (usage < 0 || usage >= 4) return;
    const auto power = multiply(weighted, q8(it->second.power));
    if (power <= 0) return;
    const auto co2 = multiply(power, q8(it->second.co2_per_kwh));
    const Simulation::Religion::Rules speed{.speed_percent = speed_percent};
    add(co2_by_usage[usage], speed.AdjustForGameSpeedInverted(co2) >> 8);
}

// Linux XP2 RVA 0x296c310
void ResourceClimate::ResetPlayerTurnResourceConsumption(Int player) {
    for (auto& row : consumed) {
        if (row.owner == player) {
            row.turn_weighted_q8 = 0;
            row.turn_amount_q8 = 0;
        }
    }
}

// Linux XP2 RVA 0x26b0cc0
void UnitMaintenance::SetHiddenVisibility(bool value) noexcept {
    hidden_visibility = value;
    unit.movement.hidden_visibility = HasHiddenVisibility();
}

// Linux XP2 RVA 0x28e0460
void UnitMaintenance::SetForfeitHiddenVisibility() noexcept {
    hidden_visibility_forfeited = true;
    unit.movement.hidden_visibility = HasHiddenVisibility();
}

// Linux XP2 RVA 0x21ac9a0
bool UnitMaintenance::HasHiddenVisibility() const noexcept {
    return hidden_visibility && !hidden_visibility_forfeited;
}

// Linux XP2 RVA 0x2422a80
void UnitMaintenance::SetIgnoreResourceMaintenance(bool value) noexcept {
    ignore = value;
}

// Linux XP2 RVA 0x2bab290
bool UnitMaintenance::GetIgnoreResourceMaintenance() const noexcept {
    return ignore;
}

// Linux XP2 RVA 0x2be2270
Int UnitMaintenance::GetFuelStrengthReductionModifier() const noexcept {
    return unit.health.fuel_reduction;
}

// Linux XP2 RVA 0x2bab2f0
void UnitMaintenance::SetFuelStrengthReductionModifier(Int value) noexcept {
    unit.health.fuel_reduction = value;
}

// Linux XP2 RVA 0x2b74960
Int UnitActivation::GetResourceDemandPerTurn(Int resource) const {
    return demand.at(resource);
}

// Linux XP2 RVA 0x2ba7360
void UnitActivation::DoTurnActivate(GameCore::Player::TurnManager& turn, GameCore::Player::Resources& resources,
                                    const ResourceEffects& effects) {
    demand.assign(resources.Stock().size(), 0);
    for (const auto id : turn.effects.UnitOrder()) {
        auto& record = units.at(id);
        record.hidden_visibility_forfeited = false;
        record.unit.movement.hidden_visibility = record.HasHiddenVisibility();
        if (record.GetIgnoreResourceMaintenance()) continue;
        const auto it = definitions.find(record.unit.movement.type);
        if (it == definitions.end()) continue;
        add(demand.at(it->second.resource), it->second.amount);
    }

    if (effects.begin_change_block) effects.begin_change_block();
    if (turn.IsMajor()) {
        for (std::size_t index = 0; index < demand.size(); ++index) {
            const auto required = demand[index];
            if (required <= 0) continue;
            const auto resource = static_cast<Int>(index);
            const auto available = resources.GetResourceAmount(resource, ResourceOwnership::Owned, true);
            const bool shortage = required > available;
            const auto paid = shortage ? available : required;
            resources.ChangeResourceAmount(resource, ResourceOwnership::Owned,
                                           static_cast<Int>(-Wide{paid}), effects);
            climate.ConsumeResource(owner, resource, paid, 3, turn.IsMajor());

            const auto missing = static_cast<Int>(Wide{required} - available);
            const auto reduction = shortage ? penalty(missing, required, max_reduction) : 0;
            // This second pass includes exempt units. It caches its own End.
            for (const auto id : turn.effects.UnitOrder()) {
                auto& record = units.at(id);
                const auto it = definitions.find(record.unit.movement.type);
                if (it == definitions.end() || it->second.resource != resource) continue;
                record.SetFuelStrengthReductionModifier(reduction);
                if (shortage && observer_can_see && observer_can_see(record.unit.health.owner) &&
                    it->second.reference && report_shortage) {
                    report_shortage(record.unit, *it->second.reference);
                }
            }
        }
    }
    if (effects.end_change_block) effects.end_change_block();
}

}

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d31c70
bool PromoteUnit::Register(Manager& manager) {
    auto pool = std::make_shared<PoolType>();
    manager.pools.try_emplace(Simulation::DecisionType::PromoteUnit, pool);
    return manager.Register(Simulation::DecisionType::PromoteUnit,
        [pool](const Simulation::AutoDecision& definition,
                const Simulation::PlayerDecisions& player, const Simulation::NotificationRequest& request) {
            return Create(pool, definition, player, request);
        });
}

// Linux XP2 RVA 0x2d31b70
Instance PromoteUnit::Create(const std::shared_ptr<PoolType>& pool,
                               const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
                               const Simulation::NotificationRequest& request) {
    // XP2 passes null arguments to Instance::Create even for a typed request.
    auto record = Instance::Create(pool, definition, player, false, {request.automatic});
    if (!request.automatic) return record;

    if (!player.unit_start || !player.unit_start->roster || !player.unit_start->roster->grants)
        throw std::invalid_argument("automatic promotion requires live player units");
    auto& roster = *player.unit_start->roster;
    for (auto it = roster.Begin(); it != roster.End(); ++it) {
        auto& unit = it->second;
        if (roster.grants->GetExperience(unit).CanPromote())
            record.promotion->AddPromotableUnit(Simulation::UnitLifetime::GetComponentID(unit));
    }
    return record;
}

// Linux XP2 RVA 0x2cd0300
const GameCore::Player::ComponentID& PromoteUnit::GetTarget() const noexcept {
    return target;
}

// Linux XP2 RVA 0x2d28ff0
void PromoteUnit::SetTarget(const GameCore::Player::ComponentID& value) noexcept {
    target = value;
}

// Linux XP2 RVA 0x2d318c0
void PromoteUnit::AddPromotableUnit(GameCore::Player::ComponentID unit) {
    if (unit == GameCore::Player::ComponentID{} ||
        std::find(units.begin(), units.end(), unit) != units.end()) return;
    units.push_back(unit);
    const auto& current = GetTarget();
    if (current.IsInvalid()) SetTarget(unit);
}

} // namespace GameCore::Reporting::Notification

namespace Simulation {

void UnitStart::Bind(CityTransfer::Roster& live, TurnEffects& host) {
    roster = &live.grants;
    effects = &host;
    live.manager.unit_start = this;
    const auto owner = live.player.owner;
    host.managers.at(owner) = &live.manager;
    if (auto* binding = host.notifications.at(owner)) binding->decisions.unit_start = this;
    find_promotion = [&host](Int player) -> GameCore::Reporting::Notification::PromoteUnit* {
        auto* binding = host.notifications.at(player);
        if (!binding) throw std::invalid_argument("missing promotion notification manager");
        const auto hash = static_cast<std::uint32_t>(DecisionType::PromoteUnit);
        auto* record = binding->manager.FindType(hash, player);
        return record ? &record->promotion.value() : nullptr;
    };
}

const UnitStartActor& UnitStart::Actor(Simulation::Movement::Id id) const {
    const auto& actor = actors.at(id);
    if (roster) {
        const auto& record = roster->units.at(id);
        const auto& manager = actor.operations;
        if (&actor.unit.health != &record.health || &actor.unit.operations != &record.operations ||
            &actor.unit.movement != &roster->movement.units.at(id) ||
            &manager.unit != &actor.unit.movement || &manager.operations != &record.operations ||
            manager.context.unit_id != id || manager.context.owner != record.owner ||
            roster->movement.GetFormation(id) != (manager.formation ? &manager.formation->formation : nullptr))
            throw std::invalid_argument("activation actor must share the live unit");
    }
    return actor;
}

// Linux XP2 RVA 0x2b5c0d0
void UnitStart::GetUnitCounts(bool human, UnitCounts& counts) const {
    if (!roster) throw std::invalid_argument("unit counts require a live roster");
    const auto& units = *roster;
    for (auto it = units.Begin(); it != units.End(); ++it) {
        const auto& unit = it->second;
        ++counts.total;
        if ((!human && unit.HasProcessedTurn()) || unit.health.delayed_death) continue;
        const auto& moving = units.movement.units.at(unit.id);
        if (moving.NeedsAttention()) ++counts.attention;
        if (!moving.CanMove()) continue;
        const auto& manager = Actor(unit.id).operations;
        if (manager.CanCyclePast()) continue;
        ++counts.movable;
        if (!manager.IsReadyToMove() || (unit.operations.IsAutomated() && unit.ai_type != -1)) {
            ++counts.excluded;
            continue;
        }
        const auto* formation = units.movement.GetFormation(unit.id);
        if (!formation) throw std::invalid_argument("ready unit has no live formation");
        if (formation->HasMoved() && !moving.NeedsAttention()) ++counts.excluded;
    }
}

// Linux XP2 RVA 0x2c18a40
void UnitStart::CheckPromoteNotification(Simulation::Movement::Id id) {
    if (roster) {
        auto& unit = roster->units.at(id);
        auto& xp = roster->grants->GetExperience(unit);
        if (!xp.CanPromote() || !xp.notify_needed) return;
        xp.notify_needed = false;
        const auto& processor = roster->grants->game.processor;
        if (!unit.IsHuman(roster->grants->game)) return;

        if (auto* existing = find_promotion(unit.owner)) {
            existing->AddPromotableUnit(UnitLifetime::GetComponentID(unit));
            return;
        }
        auto* binding = effects ? effects->notifications.at(unit.owner) : nullptr;
        if (!binding) throw std::invalid_argument("missing promotion notification manager");
        constexpr auto kind = DecisionType::PromoteUnit;
        auto& manager = binding->manager;
        const auto& update = binding->update;
        const auto row = std::ranges::find(update.automatic, kind, &AutoDecision::kind);
        const bool defined = row != update.automatic.end();
        const AutoDecision fallback{kind, 0, false};
        auto player = binding->decisions;
        player.player = unit.owner;
        player.human = true;
        player.turn = processor.turn;
        player.tactical_commands = processor.IsAllowTacticalCommands(unit.owner);
        auto record = manager.Create(defined ? *row : fallback, player, update, {false});
        if (!record) return;
        record->promotion.value().AddPromotableUnit(UnitLifetime::GetComponentID(unit));
        player.player = unit.owner;
        manager.Send(std::move(record), defined, player, update, binding->effects);
        return;
    }

    auto& actor = actors.at(id);
    if (!actor.can_promote || !actor.notify_needed) return;
    actor.notify_needed = false;
    if (!actor.unit.human) return;
    auto& unit = actor.unit.health;
    auto* notification = find_promotion(unit.owner);
    const bool created = !notification;
    if (created) {
        notification = create_promotion(unit.owner);
        if (!notification) return;
    }
    notification->AddPromotableUnit({GameCore::PlayerTypes(unit.owner), unit.id, GameCore::Player::ComponentID::UNIT});
    if (created) send_promotion(unit.owner, *notification);
}

// Linux XP2 RVA 0x2d95680
bool UnitStartActor::BaseTurnStartCheck() const noexcept {
    return false;
}

// Linux XP2 RVA 0x2d9fee0
bool UnitStartActor::HealCannotHealThisTerritory() const {
    return blocked(unit);
}

// Linux XP2 RVA 0x2dab130
bool UnitStartActor::RestRepairCannotHealThisTerritory() const {
    return blocked(unit);
}

// Linux XP2 RVA 0x2d9fe90
bool UnitStartActor::HealTurnStartCheck() {
    if (unit.health.damage > 0 && !HealCannotHealThisTerritory()) return false;
    operations.SetActivityType(SkipTurn::awake);
    return true;
}

// Linux XP2 RVA 0x2dab0c0
bool UnitStartActor::RestRepairTurnStartCheck() {
    if (unit.health.damage > 0 && !RestRepairCannotHealThisTerritory()) return false;
    operations.SetActivityType(SkipTurn::awake);
    return true;
}

// Linux XP2 RVA 0x2d95a70
bool UnitStartActor::IsEnemyVisible(const AlertSight& sight) const {
    const auto plots = sight_plots;
    const auto owner = unit.health.owner;
    for (const auto index : plots) {
        const auto* plot = sight.map.GetPlot(index);
        if (!plot) continue;
        for (const auto* other : sight.occupants(plot->location)) {
            if (owner == -1 || !other || !sight.visible(owner, *other) || other->IsDelayedDeath()) continue;
            const auto rival = other->health.owner;
            if (unit.health.owner != rival && sight.at_war(owner, rival)) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2d959e0
bool UnitStartActor::AlertTurnStartCheck(UnitStartActor* actor, const AlertSight& sight) {
    if (!actor || !actor->IsEnemyVisible(sight)) return false;
    actor->operations.SetActivityType(SkipTurn::awake);
    return true;
}

// Linux XP2 RVA 0x2da1960
void UnitStart::TurnStartCheck(Simulation::Movement::Id id) {
    auto& manager = Actor(id).operations;
    auto& actor = actors.at(id);
    manager.SetTimer(0);
    const auto& queue = manager.operations.queue;
    if (queue.empty() || actor.unit.IsDelayedDeath()) return;

    const auto runtime = queue.front().runtime_id;
    const auto& context = manager.context;
    std::uint32_t hash;
    if (context.registry) {
        const auto* handler = context.registry->GetHandler(runtime);
        if (!handler) throw std::invalid_argument("unregistered front operation");
        if (const auto* script = dynamic_cast<const GameCore::Unit::Operations::ExecuteScript*>(handler)) {
            script->TurnStartCheck(&manager);
            return;
        }
        if (const auto* spy = dynamic_cast<const GameCore::Unit::Operations::SpyBaseHandler*>(handler)) {
            if (roster) {
                auto current = context;
                current.turn = roster->grants->game.processor.turn;
                GameCore::Unit::Operations::Manager live{manager.unit, manager.operations, manager.cache, current,
                                        manager.effects, manager.formation, manager.moves};
                if (spy->TurnStartCheck(&live)) live.PopFront();
            } else if (spy->TurnStartCheck(&manager)) manager.PopFront();
            return;
        }
        hash = handler->GetHash();
    } else if (runtime < 0) throw std::invalid_argument("invalid front operation");
    else if (runtime == context.skip_id) hash = SkipTurn::skip_hash;
    else if (runtime == context.move_to_id) hash = SkipTurn::move_to_hash;
    else {
        const auto it = context.handlers.find(runtime);
        if (it == context.handlers.end() || !it->second)
            throw std::invalid_argument("unregistered front operation");
        if (const auto* script = dynamic_cast<const GameCore::Unit::Operations::ExecuteScript*>(it->second)) {
            script->TurnStartCheck(&manager);
            return;
        }
        hash = it->second->hash;
    }

    bool pop;
    switch (hash) {
    case SkipTurn::skip_hash:
    case SkipTurn::move_to_hash:
    case 0xfd89387a: // Sleep
    case Fortify::fortify_hash: pop = actor.BaseTurnStartCheck(); break;
    case 0x7eb896fb: pop = actor.HealTurnStartCheck(); break;
    case 0x7d63187b: pop = actor.RestRepairTurnStartCheck(); break;
    case 0xe547bc17:
        if (!sight) throw std::invalid_argument("missing alert sight queries");
        if (roster) {
            actor.sight_plots.clear();
            for (const auto& entry : roster->units.at(id).GetSightPlots())
                actor.sight_plots.push_back(static_cast<Int>(entry.plot));
        }
        pop = UnitStartActor::AlertTurnStartCheck(&actor, *sight);
        break;
    default:
        if (!other_handler) throw std::invalid_argument("unsupported turn start handler");
        pop = other_handler(actor, hash);
        break;
    }
    if (pop) manager.PopFront();
}

}  // namespace Simulation
