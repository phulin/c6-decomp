#include "c6/turn.hpp"
#include "c6/calendar.hpp"
#include "c6/game_instance.hpp"
#include "c6/world_turn.hpp"
#include "c6/culture_components.hpp"
#include "c6/diplomacy_state.hpp"
#include "c6/player_events.hpp"
#include "c6/improvement_entry.hpp"
#include "c6/npc.hpp"
#include "c6/quests.hpp"
#include "c6/eras.hpp"
#include "c6/city_transfer.hpp"
#include "c6/espionage.hpp"
#include "c6/stats.hpp"
#include "c6/policies.hpp"
#include "c6/deals.hpp"
#include "c6/diplomacy.hpp"
#include "c6/diplomacy_messages.hpp"
#include "c6/congress.hpp"
#include "c6/capabilities.hpp"
#include "c6/emergency.hpp"
#include "c6/climate.hpp"
#include "c6/random_events.hpp"
#include "c6/weather.hpp"
#include "c6/monopolies.hpp"
#include "c6/fallout.hpp"
#include "c6/relations.hpp"
#include "c6/score.hpp"
#include "c6/governors.hpp"
#include "c6/fortify.hpp"
#include "c6/heroes.hpp"
#include "c6/improvement_capture.hpp"
#include "c6/upkeep.hpp"
#include "c6/dismissal_commands.hpp"
#include "c6/trade.hpp"
#include "c6/unit_activation.hpp"
#include "c6/unit_lifetime.hpp"
#include "c6/production.hpp"

#include <algorithm>
#include <bit>
#include <iterator>
#include <stdexcept>
#include <vector>

namespace c6 {

// Linux XP2 RVA 0x2021030
bool PlayerTurn::IsTurnActive() const noexcept {
    return active;
}

// Linux XP2 RVA 0x2b31700
bool PlayerTurn::CanUnreadyTurn(std::uint32_t mode, bool processing) const noexcept {
    return !IsTurnActive() && IsSimultaneousTurns(mode) && !NeedsTurnActivate() && !processing;
}

// Linux XP2 RVA 0x2b5bb60
bool PlayerTurn::IsTurnComplete() const noexcept {
    return turn_complete;
}

// Linux XP2 RVA 0x2b5bb80
bool PlayerTurn::IsGameTurnComplete() const noexcept {
    return game_turn_complete;
}

// Linux XP2 RVA 0x2b5bba0
bool PlayerTurn::SetGameTurnComplete(bool complete) noexcept {
    game_turn_complete = complete;
    return true;
}

// Linux XP2 RVA 0x2b5c230
bool PlayerTurn::HasProcessedAutomation() const noexcept {
    return automation_processed;
}

// Linux XP2 RVA 0x2b5bd10
std::uint32_t PlayerTurn::GetPhaseUpdateCount() const noexcept {
    return phase_updates;
}

// Linux XP2 RVA 0x2b5bd30
std::uint32_t PlayerTurn::GetTurnUpdateCount() const noexcept {
    return turn_updates;
}

// Linux XP2 RVA 0x2b5bd50
std::uint32_t PlayerTurn::GetAITurnUpdateCount() const noexcept {
    return ai_updates;
}

// Linux XP2 RVA 0x2b5bbf0
bool PlayerTurn::NeedsTurnActivate() const noexcept {
    return alive && !active && needs_activation;
}

// Linux XP2 RVA 0x2b5bce0
bool PlayerTurn::NeedsSequentialActivate(bool simultaneous_turns) const noexcept {
    return NeedsTurnActivate() && !simultaneous_turns;
}

// Linux XP2 RVA 0x2b5bc30
bool PlayerTurn::NeedsTurnActivateUpdate() const noexcept {
    return alive && active && needs_activation_event;
}

// Linux XP2 RVA 0x2b316e0
bool PlayerTurn::IsTurnActiveComplete() const noexcept {
    return active && !NeedsTurnActivateUpdate();
}

// Linux XP2 RVA 0x2b5bc70
bool PlayerTurn::IsTurnActiveAndUpdated() const noexcept {
    return alive && active && !needs_activation_event;
}

// Linux XP2 RVA 0x2b5bbc0
bool PlayerTurn::PreviouslyActiveThisTurn() const noexcept {
    return !needs_activation_event && !active;
}

// Linux XP2 RVA 0x2b31590
bool PlayerTurnManager::IsBarbarian() const noexcept {
    return player.civilization_level == 0xd959ec24u;
}

// Linux XP2 RVA 0x2c27eb0
void PlayerTurnManager::SetAttacksRemaining(movement::Id id, std::int32_t value) {
    auto& unit = player.units.at(id);
    if (unit.attacks_remaining != value) {
        unit.attacks_remaining = value;
        effects.ReportAttacksRemaining(id, unit.attacks_remaining);
    }
}

// Linux XP2 RVA 0x26af860
void PlayerTurnManager::RestoreAttacksRemaining(movement::Id id) {
    SetAttacksRemaining(id, player.units.at(id).GetMaxNumAttacks());
}

// Linux XP2 RVA 0x2c27f70
void PlayerTurnManager::SetProcessedTurn(movement::Id id, bool processed) {
    auto& flag = effects.ProcessedTurn(id);
    if (flag != processed) {
        flag = processed;
        if (flag) {
            effects.ReportProcessedTurn(id);
        }
    }
}

// Linux XP2 RVA 0x2a5b250
void PlayerCities::DoTurnActivate(std::int32_t player) noexcept {
    ImprovementCapture::HandleImprovementVisResets(player);
}

// Linux XP2 RVA 0x269be70
void PlayerHeroes::DoTurn() noexcept {}

// Linux XP2 RVA 0x2ba0b10
PlayerTurnManager::PlayerTurnManager(movement::Player& owner, ActivationEffects& effects,
                                     PlayerUpkeep* upkeep) noexcept
    : player(owner), effects(effects), upkeep(upkeep) {}

// Linux XP2 RVA 0x2ba0b30
PlayerTurnManager PlayerTurnManager::Initialize(movement::Player& owner, ActivationEffects& effects) {
    return {owner, effects};
}

// Linux XP2 RVA 0x2ba0b40
void PlayerTurnManager::Uninitialize() noexcept {}

// Linux XP2 RVA 0x2ba0b50
void PlayerTurnManager::Reset() noexcept {}

// Local owner lookup for the shared first-activation signal. A roster and
// diplomacy state can both expose the same player and signal collection.
namespace {
struct ActivationOwner {
    initialization::GameSignals& signals;
    std::int32_t id;
};

std::optional<ActivationOwner> activation_owner(const PlayerTurnManager& manager) {
    if (auto* owner = manager.city_transfers)
        return ActivationOwner{owner->world.cities.grants.game.GetSignals(), owner->owner};
    auto* diplomacy = manager.upkeep ? manager.upkeep->diplomacy : nullptr;
    if (!diplomacy || !diplomacy->state) return {};
    return ActivationOwner{diplomacy->state->contacts.game.GetSignals(), diplomacy->player};
}
} // namespace

// Linux XP2 RVA 0x2ba0b60
void PlayerTurnManager::DoTurnActivate(bool first, const std::function<void()>& on_activation) {
    using enum ActivationStep;
    if (first) {
        effects.Run(begin_signal);
        if (auto owner = activation_owner(*this)) owner->signals.player_turn_start.Emit(owner->id);
        if (upkeep && upkeep->diplomacy) {
            auto& owner = *upkeep->diplomacy;
            if (!owner.state && owner.manager && owner.manager->wars)
                owner.OnPlayerTurnStart(owner.player, upkeep->turn, *owner.manager->wars);
        }
        if (upkeep && upkeep->scoring) {
            upkeep->scoring->CalculateScore(upkeep->turn, false);
        } else {
            effects.CalculateScore(false);
        }
        if (!IsBarbarian()) {
            for (auto step : {research, tax, deals, culture, religion, great_people_points,
                              influence, quests, diplomacy, cities, heroes, congress, espionage,
                              reset_resource_consumption, resources, units, governors, trade,
                              stats, log_stats}) {
                if (!upkeep) {
                    effects.Run(step);
                    continue;
                }
                auto& u = *upkeep;
                auto& gp = u.great_people;
                switch (step) {
                case research:
                    if (u.diplomacy && u.diplomacy->state) {
                        const auto yield = u.diplomacy->state->science;
                        u.science.delegations = u.diplomacy->CalculateYieldPerDelegation(yield);
                        u.science.embassies = u.diplomacy->CalculateYieldPerEmbassy(yield);
                    }
                    if (gp) u.science.great_people_percent_q8 =
                        gp->points.GetYieldModifierFromEarnedGreatPeople(gp->types.science);
                    u.techs.DoResearch(u.tech_rules, u.science, u.research_effects);
                    break;
                case tax:
                    if (u.diplomacy && u.diplomacy->state) {
                        const auto yield = u.diplomacy->state->gold;
                        u.gold.delegations = u.diplomacy->CalculateYieldPerDelegation(yield);
                        u.gold.embassies = u.diplomacy->CalculateYieldPerEmbassy(yield);
                    }
                    if (gp) u.gold.great_people_percent_q8 =
                        gp->points.GetYieldModifierFromEarnedGreatPeople(gp->types.gold);
                    (void)u.treasury.DoTaxForGold(u.gold, u.disband);
                    break;
                case deals:
                    if (u.deals) {
                        u.deals->manager.DoTurn(u.deals->player);
                    } else {
                        effects.Run(step);
                    }
                    break;
                case culture:
                    if (u.diplomacy && u.diplomacy->state) {
                        const auto yield = u.diplomacy->state->culture;
                        u.culture_turn.yield.delegations = u.diplomacy->CalculateYieldPerDelegation(yield);
                        u.culture_turn.yield.embassies = u.diplomacy->CalculateYieldPerEmbassy(yield);
                    }
                    if (gp) u.culture_turn.yield.great_people_percent_q8 =
                        gp->points.GetYieldModifierFromEarnedGreatPeople(gp->types.culture);
                    u.culture_turn.turn = u.turn;
                    if (player_eras) {
                        auto& input = u.culture_turn;
                        input.era_start_turn = player_eras->world.GetCurrentEraStartTurn();
                        input.dark = player_eras->HasDarkAge();
                        input.golden = player_eras->HasGoldenAge();
                        if (input.context) {
                            auto context = *input.context;
                            context.turn = u.turn;
                            context.dark = input.dark;
                            context.golden = input.golden;
                            context.player_game_era = player_eras->GetGameEra();
                            auto live = input;
                            live.context = &context;
                            u.culture.DoCulture(u.civic_rules, live);
                            break;
                        }
                    }
                    u.culture.DoCulture(u.civic_rules, u.culture_turn);
                    break;
                case religion:
                    if (auto& faith = u.faith) {
                        if (gp) {
                            faith->inputs.unused_great_people_points =
                                gp->points.GetFaithFromUnusedGreatPeoplePoints();
                            faith->inputs.great_people_percent =
                                gp->points.GetYieldModifierFromEarnedGreatPeople(gp->types.faith);
                        }
                        faith->player.DoReligion(faith->game, faith->inputs, faith->effects);
                    } else {
                        effects.Run(step);
                    }
                    break;
                case great_people_points:
                    if (gp) {
                        gp->points.DoTurn();
                    } else {
                        effects.Run(step);
                    }
                    break;
                case influence:
                    if (u.levies) u.levies->DoTurn(u.influence, u.influence_context, u.observe_influence);
                    else u.influence.AccrueTurn(u.influence_context, u.observe_influence);
                    break;
                case quests:
                    if (u.quests) u.quests->DoTurn();
                    else effects.Run(step);
                    break;
                case cities:
                    if (improvements) PlayerCities::DoTurnActivate(improvements->player);
                    else effects.Run(step);
                    break;
                case heroes:
                    PlayerHeroes::DoTurn();
                    break;
                case congress:
                    if (u.congress) u.congress->DoTurn();
                    else effects.Run(step);
                    break;
                case stats:
                    if (u.stats) u.stats->DoTurnActivate();
                    else effects.Run(step);
                    break;
                case espionage:
                    if (u.espionage) u.espionage->DoTurn(u.turn);
                    else effects.Run(step);
                    break;
                case diplomacy:
                    if (u.diplomacy) u.diplomacy->DoTurn(u.turn);
                    else effects.Run(step);
                    break;
                case reset_resource_consumption:
                    if (auto* manager = u.unit_activation) {
                        manager->climate.ResetPlayerTurnResourceConsumption(manager->owner);
                    } else effects.Run(step);
                    break;
                case units:
                    if (u.unit_activation) {
                        u.unit_activation->DoTurnActivate(*this, u.resources, u.resource_effects);
                    } else effects.Run(step);
                    break;
                case trade:
                    if (u.trade) {
                        u.trade->manager.turn = u.turn;
                        u.trade->manager.DoTurnActivate(u.trade->player);
                    } else effects.Run(step);
                    break;
                case governors:
                    if (u.governors) u.governors->DoTurn();
                    else effects.Run(step);
                    break;
                case resources:
                    u.resources.DoTurnActivate(u.resource_cities, u.resource_effects);
                    break;
                default:
                    effects.Run(step);
                    break;
                }
            }
        }
        if (player_eras) player_eras->DoTurnActivate();
        else effects.Run(eras);
        if (improvements) {
            improvements->ExecuteForcedUnitRebase();
            improvements->ExecuteImprovementCaptures();
        } else {
            effects.Run(forced_unit_rebase);
            effects.Run(improvement_captures);
        }

        // XP2 defers transfers by ID. Later city work can change both the
        // owner and the transfer target of an already visited city.
        std::vector<std::uint32_t> transfers;
        for (std::size_t i = 0;; ++i) {
            const auto order = effects.CityOrder();
            if (i >= order.size()) {
                break;
            }
            const auto id = order[i];
            if (const auto* city = effects.FindCity(id)) {
                effects.ActivateCity(id);
                if (city->transfer_player != -1) {
                    transfers.push_back(id);
                }
            }
        }
        for (const auto id : transfers) {
            if (const auto* city = effects.FindCity(id); city && city->owner != -1) {
                if (city_transfers) city_transfers->TransferCityByCulturalIdentity(id, city->transfer_player);
                else effects.TransferCityByCulturalIdentity(id, city->transfer_player);
            }
        }

        if (!IsBarbarian()) {
            if (upkeep) {
                upkeep->resources.DoTurnResourceMaintenance(upkeep->building_costs,
                    upkeep->resource_effects, upkeep->power);
            } else {
                effects.Run(resource_maintenance);
            }
            if (upkeep && upkeep->unit_activation) {
                upkeep->resources.CheckNotifications(*upkeep->unit_activation, upkeep->resource_effects);
            } else effects.Run(resource_notifications);
            if (upkeep && upkeep->trade) {
                upkeep->trade->manager.CheckCapacityNotification(upkeep->trade->player);
            } else effects.Run(trade_capacity_notification);
        }

        const auto activate = [&](movement::Id id) {
            player.RestoreUnitMovement(id, effects);
            RestoreAttacksRemaining(id);
            if (unit_start) {
                unit_start->TurnStartCheck(id);
                unit_start->CheckPromoteNotification(id);
            } else {
                effects.TurnStartCheck(id);
                effects.CheckPromoteNotification(id);
            }
            SetProcessedTurn(id, false);
        };
        if (unit_start && unit_start->roster) {
            auto& units = *unit_start->roster;
            for (auto it = units.Begin(); it != units.End(); ++it) {
                const auto* unit = units.FindByID(it->second.GetID());
                if (!unit) throw std::logic_error("missing activation unit");
                activate(unit->GetID());
            }
        } else {
            for (std::size_t i = 0;; ++i) {
                const auto order = effects.UnitOrder();
                if (i >= order.size()) break;
                activate(order[i]);
            }
        }
        // Only the formation pass retains its end. Members already ran above.
        for (const auto id : effects.FormationOrder()) {
            player.RestoreMovement(id, effects);
        }
        effects.Run(end_signal);
    }
    effects.Run(activation_signal);
    if (on_activation) on_activation();
    UpdateInfluenceMap();
    if (ai_control) ai_control->DoTurnActivate(true, Gameplay());
    else effects.ActivateAIControl(true);
}

// Linux XP2 RVA 0x206e2d0
std::int32_t ActivationCity::GetJustConqueredFrom() const noexcept {
    return just_conquered_from;
}

// Linux XP2 RVA 0x206e2f0
std::int32_t ActivationCity::GetJustRebelledFrom() const noexcept {
    return just_rebelled_from;
}

// Linux XP2 RVA 0x281a2b0
void ActivationCity::SetJustConqueredFrom(std::int32_t from) noexcept {
    just_conquered_from = from;
}

// Linux XP2 RVA 0x2820600
void ActivationCity::SetJustRebelledFrom(std::int32_t from) noexcept {
    just_rebelled_from = from;
}

// Linux XP2 RVA 0x2a5b290
void CityEndTurn::CheckUnhandledCityDecisions(const PlayerTurn& owner) {
    std::vector<std::uint32_t> decisions;
    for (std::size_t i = 0;; ++i) {
        const auto order = roster.CityOrder();
        if (i >= order.size()) {
            break;
        }
        const auto id = order[i];
        const auto* city = roster.FindCity(id);
        if (!city) {
            throw std::invalid_argument("city missing from the decision pass");
        }
        if (city->GetJustConqueredFrom() != -1 || city->GetJustRebelledFrom() != -1) {
            decisions.push_back(id);
        }
    }
    for (const auto id : decisions) {
        if (auto* city = roster.FindCity(id)) {
            if (owner.human) {
                effects.StartDestroy(id, 2);
            } else {
                city->SetJustConqueredFrom(-1);
                city->SetJustRebelledFrom(-1);
            }
        }
    }
}

// Linux XP2 RVA 0x2a5b280
void CityEndTurn::DoTurnDeactivate(const PlayerTurn& owner) {
    CheckUnhandledCityDecisions(owner);
}

// Linux XP2 RVA 0x291f760
std::int32_t TurnDistrict::GetDamage(std::uint32_t defense) const noexcept {
    return defense == garrison ? garrison_damage : (defense == outer ? outer_damage : 0);
}

// Linux XP2 RVA 0x291f790
void TurnDistrict::SetDamage(std::uint32_t defense, std::int32_t value, CityEndEffects& effects) {
    if (defense != garrison && defense != outer) {
        return;
    }
    const auto maximum = defense == garrison ? garrison_max : outer_max;
    auto& current = defense == garrison ? garrison_damage : outer_damage;
    const auto previous = current;
    current = value < 0 ? 0 : std::min(value, maximum);
    if (current != previous) {
        effects.ReportDamage(id, defense, current, previous);
    }
}

// Linux XP2 RVA 0x2921a40
void TurnDistrict::SetLastTurnDamaged(std::int32_t turn) noexcept {
    last_turn_damaged = turn;
}

// Linux XP2 RVA 0x291f840
void TurnDistrict::ChangeDamage(std::uint32_t defense, std::int32_t delta, std::int32_t attacker,
                                std::int32_t turn, CityEndEffects& effects) {
    if (defense == garrison && attacker != -1 && !effects.IsMajor(attacker) && city_center &&
        !effects.CanRaze(id, attacker)) {
        const auto limit = static_cast<std::int32_t>(
            static_cast<std::uint32_t>(garrison_max) - GetDamage(defense) - 1u);
        delta = std::min(delta, limit);
    }
    SetDamage(defense, static_cast<std::int32_t>(
        static_cast<std::uint32_t>(GetDamage(defense)) + delta), effects);
    if (delta > 0) {
        SetLastTurnDamaged(turn);
    }
}

// Linux XP2 RVA 0x28b94f0
void CityEndTurn::Heal(std::uint32_t city, const ActivationCity& record, std::int32_t turn) {
    const auto owner = record.owner;
    for (std::size_t i = 0;; ++i) {
        const auto order = effects.DistrictOrder(city);
        if (i >= order.size()) {
            break;
        }
        auto* district = effects.FindDistrict(owner, order[i]);
        if (!district) {
            continue;
        }
        if (district->besieged) {
            if (district->city_center) {
                effects.SignalBesieged(city);
                effects.NotifyBesieged(owner, city, 0x17ca2d2f);
            }
        } else if (!district->contaminated && !district->pillaged) {
            const auto delta = static_cast<std::int32_t>(0u - effects.GarrisonHeal());
            district->ChangeDamage(TurnDistrict::garrison, delta, -1, turn, effects);
        }
    }
}

// Linux XP2 RVA 0x2a5b190
void CityEndTurn::DoEndTurn(std::int32_t turn) {
    for (std::size_t i = 0;; ++i) {
        const auto order = roster.CityOrder();
        if (i >= order.size()) {
            break;
        }
        const auto id = order[i];
        const auto* city = roster.FindCity(id);
        if (!city) {
            throw std::invalid_argument("city missing from the healing pass");
        }
        Heal(id, *city, turn);
    }
}

// Linux XP2 RVA 0x2004610
bool TurnUnit::IsDelayedDeath() const noexcept {
    return health.delayed_death;
}

// Linux XP2 RVA 0x265b300
std::uint32_t TurnUnit::GetActivityType() const noexcept {
    return movement.activity;
}

// Linux XP2 RVA 0x294aee0
bool TurnUnit::IsAutomated() const noexcept {
    return operations.automation != -1;
}

// Linux XP2 RVA 0x2bab300
std::int32_t TurnUnit::GetWMDFalloutResistance() const noexcept {
    return fallout_resistance;
}

// Linux XP2 RVA 0x2bab310
std::int32_t TurnUnit::GetWaterDamageResistance() const noexcept {
    return water_resistance;
}

// Linux XP2 RVA 0x26b0c90
void TurnUnit::SetEligibleToHeal(bool eligible) noexcept {
    movement.eligible_to_heal = eligible;
    health.eligible_to_heal = eligible;
}

// Linux XP2 RVA 0x26af6a0
void TurnUnit::Heal(combat::HealthEffects& effects) {
    health.eligible_to_heal = movement.eligible_to_heal;
    healing.has_plot = plot != nullptr;
    combat::HealUnit(&health, healing, effects);
}

// Linux XP2 RVA 0x2da1840
void PlayerTurnManager::SetActivityType(TurnUnit& unit, std::uint32_t activity, UnitEndEffects& end) {
    if (unit.GetActivityType() != activity) {
        unit.movement.activity = activity;
        end.ReportActivity(unit.health.id, activity);
    }
}

namespace {

// XP2 first converts the float percentage to Q8. The product is narrowed
// to a signed Q8 word before the final arithmetic shift to whole damage.
std::int32_t resisted_damage(std::int32_t damage, std::int32_t resistance) {
    if (resistance <= 0) {
        return damage;
    }
    const auto percent = static_cast<float>(resistance) * 0.01f;
    const auto factor = static_cast<std::int32_t>(static_cast<std::int64_t>(percent * 256.f));
    const auto base = static_cast<std::int32_t>(static_cast<std::uint32_t>(damage) << 8);
    const auto reduction = static_cast<std::int32_t>((std::int64_t{factor} * base) >> 8) >> 8;
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(damage) - reduction);
}

void apply_plot_damage(TurnUnit& unit, UnitEndEffects& end, UnitLoss cause, std::int32_t amount,
                       std::int32_t owner, PlotCoord location) {
    combat::ChangeDamage(unit.health, amount, -1, end);
    if (unit.health.IsDead()) {
        const auto id = unit.health.id;
        if (cause == UnitLoss::fallout) {
            end.ReportUnit(id, 0x705fc8ec, unit.type);
        }
        end.ReportUnit(id, 0x754cbd1b);
        end.NotifyLoss({id, cause, 0x3f11d594, owner, location});
    }
    unit.SetEligibleToHeal(false);
}

} // namespace

// Linux XP2 RVA 0x2ba79e0
void PlayerTurnManager::UnitsDoEndTurn(std::int32_t turn, UnitEndEffects& end,
                                       const world::Fallout* fallout) {
    if (effects.UnitOrder().empty()) {
        return;
    }
    const auto water_damage = end.WaterDamage();
    std::vector<movement::Id> deferred;
    for (std::size_t i = 0;; ++i) {
        const auto order = effects.UnitOrder();
        if (i >= order.size()) {
            break;
        }
        const auto id = order[i];
        auto& unit = end.FindUnit(id);
        if (unit.IsDelayedDeath()) {
            deferred.push_back(id);
            continue;
        }
        if (IsBarbarian()) {
            continue;
        }
        const auto owner = unit.health.owner;
        const auto location = unit.location;
        if (const auto* plot = unit.plot) {
            const bool exposed = fallout ? fallout->HasFallout(plot->index) : plot->fallout_turns > 0;
            if (exposed && (!plot->fallout_turn || *plot->fallout_turn < turn)) {
                const auto damage = fallout ? fallout->GetFalloutDamage() : end.FalloutDamage();
                apply_plot_damage(unit, end, UnitLoss::fallout,
                    resisted_damage(damage, unit.GetWMDFalloutResistance()), owner, location);
            }
            if (water_damage != 0 && plot->water) {
                apply_plot_damage(unit, end, UnitLoss::water,
                    resisted_damage(water_damage, unit.GetWaterDamageResistance()), owner, location);
            }
        }

        auto* live_hero = hero_manager ? hero_manager->LoadTurnUnit(unit) : nullptr;
        if (unit.lifespan) {
            const auto before = *unit.lifespan;
            if (before > 0) {
                unit.lifespan = before - 1;
                if (live_hero) {
                    live_hero->lifespan = unit.lifespan;
                    live_hero->EditDynamicProperties()[0xb16c65f9].Set(*unit.lifespan);
                    if (hero_manager->IsActive()) hero_manager->OnUnitPropertyChanged(live_hero, 0xb16c65f9);
                }
                end.SignalProperty(id, 0xb16c65f9);
            }
            if (before <= 1) {
                end.ReportUnit(id, 0x35c46e9e);
                if (unit.health.hero) {
                    end.NotifyLoss({id, UnitLoss::hero_expired, 0xd1b78a2b, owner, location,
                                    unit.hero_class});
                } else {
                    end.NotifyLoss({id, UnitLoss::expired, 0x3f11d594, owner, location});
                }
                unit.SetEligibleToHeal(false);
                end.Kill(unit.health, true, -1);
            }
        }

        // Re-read both the dynamic property and plot after the rules call.
        if (unit.plot && unit.movement_plot != unit.plot->index) {
            if (entry) entry->UnitTakeMovementDamage(&unit, unit.location);
            else end.UnitTakeMovementDamage(id, unit.plot->index);
        }
        if (unit.plot && unit.movement_plot == unit.plot->index) {
            unit.SetEligibleToHeal(false);
        }
        unit.movement_plot = -1;
        if (unit.health.hero) {
            if (hero_manager) heroes::Hero{&unit, *hero_manager}.DoEndTurn();
            else end.EndHeroTurn(id);
            if (live_hero) live_hero->hero_ranged_modifier = unit.ranged_modifier;
        }
        unit.Heal(end);
        const auto activity = unit.GetActivityType();
        if ((activity == skip_turn::hold && (unit.human || fortify::GetFortifyTurns(unit.operations) == 0)) ||
            (activity == fortify::heal && (!unit.human || unit.IsAutomated() || unit.health.damage == 0))) {
            SetActivityType(unit, skip_turn::awake, end);
        }
    }
    // Only units already marked on entry to their visit are destroyed here.
    for (const auto id : deferred) {
        end.Destroy(id);
    }
}

// Linux XP2 RVA 0x2b315c0
bool PlayerTurnManager::IsMajor() const noexcept {
    return player.civilization_level == 0x253718b0u;
}

Random& PlayerTurnManager::Gameplay() const {
    if (!gameplay) throw std::logic_error("AI control needs the world gameplay stream");
    return *gameplay;
}

// Linux XP2 RVA 0x2ba1750
void PlayerTurnManager::DoBeginTurn() {
    if (ai_control) ai_control->BeginTurn();
    else effects.Run(ActivationStep::begin_ai_turn);
}

// Linux XP2 RVA 0x2ba16c0
void PlayerTurnManager::DoTurn(const PlayerTurn& owner) {
    if (!owner.human) {
        if (ai_control) ai_control->DoTurn(owner.active, Gameplay());
        else effects.Run(ActivationStep::ai_turn);
    }
}

// Linux XP2 RVA 0x2ba16f0
void PlayerTurnManager::DoTurnDeactivate(const PlayerTurn& owner) {
    if (IsMajor()) {
        if (gossip) {
            if (!upkeep || !upkeep->diplomacy)
                throw std::logic_error("Recording gossip requires the player diplomacy manager");
            upkeep->diplomacy->RecordVisibilityLevels(*gossip);
        } else effects.Run(ActivationStep::record_visibility);
    }
    if (ai_control) ai_control->DoTurnDeactivate(true);
    else effects.Run(ActivationStep::deactivate_ai_control);
    if (city_end) {
        CityEndTurn{effects, *city_end}.DoTurnDeactivate(owner);
    } else {
        effects.Run(ActivationStep::deactivate_cities);
    }
    if (upkeep) {
        upkeep->resources.DoTurnDeactivate(upkeep->resource_effects);
    } else {
        effects.Run(ActivationStep::deactivate_resources);
    }
}

// Linux XP2 RVA 0x2ba1770
void PlayerTurnManager::DoEndTurn(std::int32_t turn, const world::Fallout* fallout) {
    if (unit_end) {
        UnitsDoEndTurn(turn, *unit_end, fallout);
    } else {
        effects.Run(ActivationStep::end_units);
    }
    if (city_end) {
        CityEndTurn{effects, *city_end}.DoEndTurn(turn);
    } else {
        effects.Run(ActivationStep::end_cities);
    }
    if (upkeep) {
        upkeep->culture.DoEndTurn();
    } else {
        effects.Run(ActivationStep::end_culture);
    }
}

namespace world {

// Linux XP2 RVA 0x2b60ff0
Id PlayerReligion::GetPantheon() const noexcept {
    return pantheon;
}

// Linux XP2 RVA 0x2b5fb10
bool PlayerReligion::HasCreatedPantheon() const noexcept {
    return GetPantheon() != -1;
}

// Linux XP2 RVA 0x20deaa0
std::int32_t PlayerReligion::GetFaithBalance() const noexcept {
    return faith_q8;
}

// Linux XP2 RVA 0x2b627b0
bool Religion::CanFoundPantheonThisTurn(Id player) const noexcept {
    return pantheon_player == player;
}

// Linux XP2 RVA 0x2a160c0
void Religion::DoTurn(std::span<const Id> alive_majors) {
    const auto previous = pantheon_player;
    pantheon_player = -1;
    std::int32_t best = 0;
    for (const auto id : alive_majors) {
        const auto& player = players.at(id);
        if (player.HasCreatedPantheon() || id == previous) {
            continue;
        }
        const auto faith = player.GetFaithBalance();
        if (pantheon_player == -1 || faith > best) {
            pantheon_player = id;
            best = faith;
        }
    }
    // Unlike the initial pass this lookup has no living-major requirement.
    if (pantheon_player == -1 && previous != -1 && !players.at(previous).HasCreatedPantheon()) {
        pantheon_player = previous;
    }
}

// Linux XP2 RVA 0x26a7720
void Quests::CleanupFinishedQuests() {
    for (auto it = current.begin(); it != current.end();) {
        if (it->state == 2) {
            completed.push_back(*it);
        }
        if (it->state == 2 || it->state == 3) {
            it = current.erase(it);
        } else {
            ++it;
        }
    }
}

// Linux XP2 RVA 0x26a7710
void Quests::DoTurn() {
    CleanupFinishedQuests();
}

// Linux XP2 RVA 0x263ef30
std::int32_t EventChoices::GetTotalWeight() const noexcept {
    std::uint32_t sum = 0;
    for (const auto& item : weights) {
        sum += item.weight;
    }
    return static_cast<std::int32_t>(sum);
}

// Linux XP2 RVA 0x263ce80
Id EventChoices::ChooseByWeight(Random& gameplay) const noexcept {
    // XP2 truncates the bound to 16 bits, then subtracts full-width weights.
    std::uint32_t remaining = gameplay.Get(static_cast<std::uint16_t>(GetTotalWeight()));
    Id index = 0;
    for (const auto& item : weights) {
        index = item.index;
        remaining -= item.weight;
        if (static_cast<std::int32_t>(remaining) < 0) {
            break;
        }
    }
    return index;
}

// Linux XP2 RVA 0x2a0f990
PossibleEvent EventChoices::ChooseEvent(Random& gameplay) const {
    return events.at(ChooseByWeight(gameplay));
}

// Linux XP2 RVA 0x2dd9a50
bool Volcano::IsActive() const noexcept {
    return active_since > 0;
}

// Linux XP2 RVA 0x2dd9a90
bool NaturalWonderVolcano::IsActive() const noexcept {
    return true;
}

// Linux XP2 RVA 0x2dd6550
std::int32_t Volcanoes::GetNumNormalVolcanoes(bool named_only) const noexcept {
    return std::ranges::count_if(normal, [named_only](const auto& v) {
        return !named_only || v.type != -1;
    });
}

// Linux XP2 RVA 0x2dd6490
std::int32_t Volcanoes::GetNumActiveVolcanoes() const noexcept {
    return std::ranges::count_if(normal, &Volcano::IsActive);
}

// Linux XP2 RVA 0x2dd63a0
std::int32_t Volcanoes::GetPercentVolcanoesActive() const noexcept {
    const auto total = static_cast<std::uint32_t>(normal.size() + wonders.size());
    const auto active = static_cast<std::uint32_t>(
        GetNumActiveVolcanoes() + std::ranges::count_if(wonders, &NaturalWonderVolcano::IsActive));
    return total == 0 ? 100 : (100u * active) / total;
}

namespace {

void report_volcano(Effects& effects, Id plot, std::uint32_t notification) {
    // Both native reports pass true, including the inactive transition.
    effects.ReportVolcano(plot, true);
    for (const auto player : effects.AliveMajors()) {
        if (effects.IsRevealed(player, plot)) {
            effects.NotifyVolcano(player, plot, notification);
        }
    }
}

} // namespace

// Linux XP2 RVA 0x2dd4200
void Volcanoes::SetVolcanoActive(bool named_only, std::int32_t turn, Random& gameplay,
                                 Effects& effects) {
    const auto available = GetNumNormalVolcanoes(named_only) - GetNumActiveVolcanoes();
    if (available <= 0) {
        return;
    }
    auto index = gameplay.Get(static_cast<std::uint16_t>(available));
    for (auto& v : normal) {
        if (!v.IsActive() && (!named_only || v.type != -1)) {
            if (index == 0) {
                v.active_since = turn;
                report_volcano(effects, v.plot, 0x83a55269u);
                return;
            }
            --index;
        }
    }
}

// Linux XP2 RVA 0x2dd45d0
void Volcanoes::SetVolcanoInactive(bool named_only, Random& gameplay, Effects& effects) {
    // All active normal volcanoes count towards the draw, even unnamed ones.
    const auto active = GetNumActiveVolcanoes();
    if (active <= 0) {
        return;
    }
    auto index = gameplay.Get(static_cast<std::uint16_t>(active));
    for (auto& v : normal) {
        if ((!named_only || v.type != -1) && v.IsActive()) {
            if (index == 0) {
                v.active_since = -1;
                report_volcano(effects, v.plot, 0xd387ec4du);
                return;
            }
            --index;
        }
    }
}

// Linux XP2 RVA 0x2a0f570
Id RandomEvents::GetRealism() const noexcept {
    return realism == -1 ? configured_realism : realism;
}

// Linux XP2 RVA 0x2a11f30
std::int32_t RandomEvents::GetExpectedGameTurns() const noexcept {
    if (game_end > game_start) {
        return static_cast<std::int32_t>(static_cast<std::uint32_t>(game_end) - game_start);
    }
    std::uint32_t sum = 0;
    for (const auto increment : speed_turns) {
        sum += increment.value_or(0);
    }
    const auto turns = static_cast<std::int32_t>(sum);
    return turns > 0 ? turns : 500;
}

// Linux XP2 RVA 0x2a0f590
bool RandomEvents::ChangeVolcanoStatus(Id setting, std::int32_t turn, Random& gameplay,
                                       Effects& effects) {
    const auto all = volcanoes.GetNumNormalVolcanoes(false);
    const auto named = volcanoes.GetNumNormalVolcanoes(true);
    const auto turns = GetExpectedGameTurns();
    if (named <= 0 || turns <= 0) {
        return false;
    }
    const auto target = effects.PercentVolcanoesActive(setting);
    if (!target) {
        return false;
    }
    const auto percent = volcanoes.GetPercentVolcanoesActive();
    auto bound = turns / static_cast<std::int32_t>(2u * all);
    const auto active = volcanoes.GetNumActiveVolcanoes();
    const bool activate = percent < *target;
    if (activate) {
        if (named <= active) {
            return false;
        }
        const auto gap = static_cast<std::uint32_t>(*target) - percent;
        const auto deficit = static_cast<std::int32_t>(gap * named);
        if (deficit >= 200) {
            bound /= deficit / 100;
        }
    } else if (active <= 0) {
        return false;
    }
    if (gameplay.Get(static_cast<std::uint16_t>(bound)) != 0) {
        return false;
    }
    if (activate) {
        volcanoes.SetVolcanoActive(true, turn, gameplay, effects);
    } else {
        volcanoes.SetVolcanoInactive(true, gameplay, effects);
    }
    return true;
}

// Linux XP2 RVA 0x2a0f470
void RandomEvents::DoTurn(std::int32_t turn, Random& gameplay, Effects& effects) {
    if (!(capabilities ? capabilities->HasCapability(0x72ce2afbu) : enabled)) {
        return;
    }
    const auto setting = GetRealism();
    const auto first = static_cast<std::uint32_t>(game_start) + start_turn - 1u;
    if (turn < static_cast<std::int32_t>(first)) {
        return;
    }
    if (manager && manager->weather) manager->weather->ContinueEvents(turn, gameplay);
    else effects.Run(Step::continue_events);
    ChangeVolcanoStatus(setting, turn, gameplay, effects);
    if (manager) manager->CompilePossibleEvents(*this, setting, turn, gameplay);
    else effects.CompilePossibleEvents(setting, choices);
    effects.LogPossibleEvents(setting);
    if (!choices.events.empty()) {
        const auto selected = choices.ChooseEvent(gameplay);
        if (selected.type != -1) {
            if (manager) manager->ApplyEvent(*this, selected, turn, gameplay);
            else effects.ApplyEvent(selected);
        }
    }
    if (manager && manager->weather) manager->weather->SendNotifications(turn);
    else effects.Run(Step::climate_notifications);
}

// Linux XP2 RVA 0x2a55380
void TurnSegments::SetTurnSegmentDisabled(std::uint32_t type, bool value) {
    const auto it = indices.find(type);
    if (it != indices.end() && it->second > 0 && it->second < std::ssize(disabled)) {
        disabled[it->second] = value;
    }
}

// Linux XP2 RVA 0x2a54f90
bool TurnSegments::IsTurnSegmentDisabled(std::uint32_t type) const {
    const auto it = indices.find(type);
    return it == indices.end() || it->second < 0 || it->second >= std::ssize(disabled) ||
           disabled[it->second];
}

// Linux XP2 RVA 0x2c4a830
void Congress::AwardFavor(Effects& effects) {
    for (const auto player : effects.AliveMajors()) {
        if (manager) {
            auto& voter = manager->players.at(player);
            const auto rate = voter.GetDiplomaticFavorPerTurn(*manager, false);
            voter.ChangeDiplomaticFavor(rate.value_q8 >> 8, -1);
        } else {
            const auto favor = effects.DiplomaticFavorPerTurnQ8(player, false);
            effects.ChangeDiplomaticFavor(player, favor >> 8, -1);
        }
    }
}

std::int32_t Congress::SessionInterval() const {
    return diplomacy_rules ? diplomacy_rules->GetWorldCongressTurnsBetweenSessions() : turns_between_sessions;
}

// Linux XP2 RVA 0x2c4a600
void Congress::DoTurn(Effects& effects) {
    bool normal_session = false;
    bool special_session = false;
    if (capabilities ? capabilities->HasCapability(0x7237dec9u) : enabled) {
        const auto current_era = era;
        AwardFavor(effects);
        session_counter = static_cast<std::int32_t>(session_counter + 1u);
        elapsed = static_cast<std::int32_t>(elapsed + 1u);
        if (current_era >= initial_era) {
            special_session = manager ? manager->GetWorldCongressHasDiscussions() : effects.HasDiscussions();
            if (!special_session && session_counter >= SessionInterval()) {
                session_counter = 0;
                normal_session = true;
            }
        }
    }
    segments.SetTurnSegmentDisabled(regular, !normal_session);
    segments.SetTurnSegmentDisabled(special, !special_session);
    segments.SetTurnSegmentDisabled(resolution, true);
}

} // namespace world

// Linux XP2 RVA 0x2a480e0
void WorldTurnManager::MapDoTurn(std::int32_t turn) {
    if (game) {
        features = {};
        rivers = {};
    }
    for (std::uint32_t i = 0; i < effects.MapComponentCount(); ++i) {
        if (game) {
            auto* slot = game->components->map->EditComponentByIndex(i);
            if (auto* component = dynamic_cast<components::MapComponent*>(slot)) {
                component->DoTurn();
                continue;
            }
            if (i == game->components->map->feature_index)
                features = {i, map_turn::FeatureManager::Edit(*game->components)};
            if (auto* river = dynamic_cast<components::RiverComponent*>(slot))
                rivers = {i, &river->manager};
        }
        if (features.manager && i == features.index) {
            auto* events = game ? random_events::Component::Get(*game->components) : nullptr;
            features.manager->DoTurn(turn, (events ? events->world : random_events).volcanoes);
        } else if (rivers.manager && i == rivers.index)
            rivers.manager->DoTurn(turn);
        else
            effects.MapComponentTurn(i);
    }
}

// Linux XP2 RVA 0x2c05990
std::uint32_t WorldTurnManager::ClearTempRoutes() {
    if (trade) {
        const auto count = static_cast<std::uint32_t>(trade->temporary.size());
        while (!trade->temporary.empty()) trade->temporary.pop_back();
        return count;
    }
    const auto count = static_cast<std::uint32_t>(temp_routes.size());
    while (!temp_routes.empty()) {
        temp_routes.pop_back();
    }
    return count;
}

// Linux XP2 RVA 0x2c05960
void WorldTurnManager::TradeDoTurn() {
    if (ClearTempRoutes() != 0) {
        effects.Run(world::Step::temp_routes_cleared);
    }
}

// Linux XP2 RVA 0x29cf480
void WorldTurnManager::GreatPeopleDoTurn() {
    if (great_people) great_people->gameplay = &gameplay;
    if (great_people) timeline_initialized = great_people->timeline_initialized;
    if (!timeline_initialized) {
        if (great_people) great_people->InitializeTimeline(false);
        else effects.Run(world::Step::initialize_timeline);
        timeline_initialized = true;
        if (great_people) great_people->timeline_initialized = true;
    }
    if (great_people && great_people->grants) great_people->CheckGuarantees(-1, -1);
    else effects.CheckGuarantees(-1, -1);
    if (great_people) great_people->CheckLapsedClaims();
    else effects.Run(world::Step::check_lapsed_claims);
}

// Linux XP2 RVA 0x29a8670
void WorldTurnManager::FalloutDoTurn() {
    if (fallout) {
        fallout->UpdateFallout();
        fallout->UpdateNuclearReactorStatus();
        return;
    }
    effects.Run(world::Step::update_fallout);
    effects.Run(world::Step::update_reactor_status);
}

// Linux XP2 RVA 0x26472b0
void WorldTurnManager::EconomicDoTurn() {
    if (economy) economy->RecalculateValues();
    else effects.Run(world::Step::recalculate_values);
}

// Linux XP2 RVA 0x2661e40
void WorldTurnManager::BaseDoBeginTurn() noexcept {}

namespace {

// The standalone managers take a Random reference. Propagate nested draws
// to the owning game's sync flag, including when a later callback throws.
struct WorldDraws {
    initialization::Initializer* game;
    std::uint32_t calls;
    ~WorldDraws() {
        if (game && calls != game->gameplay.GetCallCount()) initialization::EditGameplay(*game);
    }
};

void update_event_inputs(initialization::Initializer& game, world::RandomEvents& events) {
    events.capabilities = game.capability_manager;
    const auto& config = game.config;
    if (events.capabilities ? events.capabilities->HasCapability(0x72ce2afbu) : events.enabled) {
        events.game_start = game.GetGameStartTurn();
        events.game_end = game.GetGameEndTurn();
        events.speed_turns = config.speed_turns;
        const auto speed = GameSpeedIndex(config.game_speeds, config.speed);
        if (events.speed_turns.empty() && speed != -1)
            for (const auto& row : config.game_speeds[speed].increments)
                events.speed_turns.emplace_back(row.turns);
    }
    if (auto* manager = events.manager) {
        manager->alive_players = game.GetAlive();
        manager->alive_majors = game.GetAliveMajors();
        manager->local_player = game.GetLocalPlayer();
        manager->multiplayer = config.IsAnyMultiplayer();
        if (manager->weather) manager->weather->alive_majors = game.GetAliveMajors();
    }
}

void update_climate_players(initialization::Initializer& game, climate::Manager& manager) {
    manager.ever_alive = game.GetWasEverAlive();
    manager.ever_alive_majors = game.GetWasEverAliveMajors();
    manager.alive_barbarians.clear();
    for (const auto id : game.GetAliveBarbarians()) {
        if (auto* owner = game.GetPlayer(id))
            if (auto* stats = owner->GetStats()) manager.alive_barbarians.push_back(stats);
    }
}

} // namespace

// Linux XP2 RVA 0x2d77fa0
void WorldTurnManager::DoBeginTurn(std::int32_t turn) {
    using enum world::Step;
    auto* registry = game ? game->components : nullptr;
    WorldDraws draws{game, gameplay.GetCallCount()};
    if (!registry && quest_manager) quest_manager->turn = turn;
    MapDoTurn(turn);
    if (registry) climate_manager = climate::Manager::Edit(*registry);
    auto* atmosphere = climate_manager;
    auto* event_slot = registry ? random_events::Component::Get(*registry) : nullptr;
    auto& settings = event_slot ? event_slot->world : random_events;
    if (settings.manager && (!registry || !atmosphere)) atmosphere = &settings.manager->climate;
    if (atmosphere) {
        if (game) update_climate_players(*game, *atmosphere);
        atmosphere->DoTurn(turn, effects.AliveMajors(), settings.GetRealism());
    } else effects.Run(climate);

    if (registry) trade = components::TradeComponent::Edit(*registry);
    if (trade) {
        trade->turn = turn;
        if (game) trade->ever_alive = game->GetWasEverAlive();
    }
    TradeDoTurn();
    if (registry) great_people = components::GreatPeopleComponent::Edit(*registry);
    if (great_people) {
        great_people->turn = turn;
        if (game) {
            great_people->alive.clear();
            for (auto id : game->GetAlive()) {
                auto* player = game->GetPlayer(id);
                if (auto* points = player ? player->EditGreatPeoplePoints() : nullptr)
                    great_people->alive.push_back(points);
            }
        }
    }
    GreatPeopleDoTurn();
    auto* faith = registry ? religion::GameReligionComponent::Edit(*registry) : nullptr;
    (faith ? faith->world : religion).DoTurn(effects.AliveMajors());

    if (registry) {
        quest_manager = components::QuestsComponent::Edit(*registry);
        if (quest_manager) {
            quest_manager->turn = turn;
            quest_manager->ever_alive = game->GetWasEverAlive();
        }
    }
    (quest_manager ? quest_manager->records : quests).DoTurn();

    auto* slot = registry ? random_events::Component::Edit(*registry) : nullptr;
    auto& events = slot ? slot->world : random_events;
    if (slot) events.manager = &slot->events;
    if (game) update_event_inputs(*game, events);
    if (auto* manager = events.manager) {
        if (fallout) manager->fallout = fallout;
        if (registry || features.manager) manager->features = features.manager;
        if (registry || rivers.manager) manager->rivers = rivers.manager;
    }
    events.DoTurn(turn, gameplay, effects);
    FalloutDoTurn();
    if (registry) relations = diplomacy::DiplomaticRelations::Edit(*registry);
    if (relations) {
        if (game) {
            relations->ever_alive_majors = game->GetWasEverAliveMajors();
            relations->trade = trade;
        }
        relations->DoTurn(turn, effects.AliveMajors());
    } else effects.Run(diplomatic_relations);
    if (registry) game_eras = components::ErasComponent::Edit(*registry);
    if (game_eras) {
        game_eras->DoTurn(turn);
        congress.era = game_eras->GetCurrentEra();
    } else effects.Run(eras);

    auto* emergencies = registry ? components::EmergencyComponent::Edit(*registry)
                                : congress.manager ? congress.manager->emergency_manager : nullptr;
    if (emergencies) {
        auto& session = emergencies->congress;
        session.current_turn = turn;
        const auto living = effects.AliveMajors();
        session.alive_majors.assign(living.begin(), living.end());
        emergencies->DoTurn(turn);
    } else effects.Run(emergency);
    if (registry) {
        congress.manager = components::CongressComponent::Edit(*registry);
        congress.capabilities = game->capability_manager;
        congress.diplomacy_rules = diplomacy::DiplomacyRules::Get(*registry->rules);
    }
    // Emergency actions can change player state before the favor pass.
    if (auto* session = congress.manager) {
        session->current_turn = turn;
        const auto living = effects.AliveMajors();
        session->alive_majors.assign(living.begin(), living.end());
        if (relations) {
            for (const auto id : living) {
                const auto& source = relations->player(id);
                auto& target = session->players.at(id);
                for (const auto other : living) {
                    if (other != id)
                        target.grievances_from[other] = source.GetGrievancesFromPlayer(other, *relations);
                }
            }
        }
        if (atmosphere) {
            session->average_last_co2 = atmosphere->GetLastTurnAverageCO2();
            for (const auto id : living) {
                auto& player = session->players.at(id);
                player.this_co2 = atmosphere->GetPlayerThisTurnCO2(id);
                player.last_co2 = atmosphere->GetPlayerLastTurnCO2(id);
            }
        }
    }
    congress.DoTurn(effects);
    if (registry) economy = monopolies::Manager::Edit(*registry);
    EconomicDoTurn();
    if (registry) hero_manager = components::HeroesComponent::Edit(*registry);
    if (hero_manager) hero_manager->DoTurn(turn, effects.AliveMajors());
    else effects.Run(heroes);
}

// Linux XP2 RVA 0x1fc94b0
void TurnEffects::TurnComplete(double seconds) {
    const double milliseconds = seconds * 1000.0;
    if (!(milliseconds >= 0 && milliseconds < 0x1p64)) {
        throw std::invalid_argument("invalid AI timer reading");
    }
    ai_turn_time += static_cast<std::uint64_t>(milliseconds);
    ++ai_turns;
}

// Linux XP2 RVA 0x1fc9510
std::uint64_t TurnEffects::GetAccumulatedTurnTime() const noexcept {
    return ai_turn_time;
}

// Linux XP2 RVA 0x1fc9520
void TurnEffects::ResetAccumulatedTurnTime() noexcept {
    ai_turn_time = 0;
}

// Linux XP2 RVA 0x2824880
void Autoplay::SetActive(bool value) noexcept {
    if (active != value) {
        pending_change = true;
        pending_state = value;
    }
}

// Linux XP2 RVA 0x2824910
void Autoplay::EndTurn(TurnEffects& effects) {
    if (active) {
        if (turns >= 0 && --turns <= 0) {
            SetActive(false);
            turns = 0;
        }
        if (effects.TestAutoPlayEndTurn()) {
            SetActive(false);
        }
    }
    end_turn_signaled = true;
}

// Linux XP2 RVA 0x2a0c9d0
bool Processor::IsTurnProcessing() const noexcept {
    return turn_complete;
}

// Linux XP2 RVA 0x2a0d4a0
bool Processor::NeedsUpdate() const noexcept {
    return needs_update;
}

// Linux XP2 RVA 0x2a0d4b0
void Processor::SetNeedsUpdate(bool value) noexcept {
    needs_update = value;
}

// Linux XP2 RVA 0x2a55220
std::int32_t Processor::GetCurrentPhase() const noexcept {
    return phase;
}

// Linux XP2 RVA 0x2b5c890
bool Processor::AnyNeedTurnActivate() const noexcept {
    return std::ranges::any_of(players, &PlayerTurn::NeedsTurnActivate);
}

// Linux XP2 RVA 0x2a0c430
bool Processor::IsNewTurn() const noexcept {
    return IsNewTurn(new_game, turn_complete, advance_turn);
}

std::int32_t Processor::ActivePlayer() const {
    std::int32_t active = -1;
    for (std::int32_t id = 0; id < std::ssize(players); ++id) {
        if (players[id].active) {
            if (active != -1) {
                throw std::invalid_argument("simultaneous activation is unsupported");
            }
            active = id;
        }
    }
    return active;
}

bool Processor::PlayerDecisionReady(std::int32_t id, bool pending_messages,
                                    bool ai_processing) const noexcept {
    if (id < 0 || id >= std::ssize(players) || id != local_player) {
        return false;
    }
    const auto& player = players[id];
    return player.human && player.IsTurnActiveComplete() && !pending_messages && !NeedsUpdate() &&
           !ai_processing && !NeedsTurnAdvance() && !IsTurnProcessing() && !IsNewTurn();
}

void Processor::SyncDiplomacy(TurnEffects& effects) const {
    auto* game = effects.diplomacy;
    if (!game) return;
    game->local_player = local_player;
    game->hotseat = hotseat;
    game->network = network_multiplayer;
    game->any_multiplayer = any_multiplayer;
    for (std::int32_t id = 0; id < std::ssize(players); ++id) {
        const auto& p = players[id];
        if (!p.valid) continue;
        auto& participant = game->players[id];
        participant.ai = !p.human;
        participant.alive = p.alive;
        participant.major = p.major;
        participant.active = p.active;
        if (auto* n = effects.notifications[id]) participant.notifications = &n->manager.players[id];
    }
}

void Processor::ValidateRoster() const {
    bool occupied = false;
    for (const auto& player : players) {
        // PlayerDefeated sets the completion flag after removing the player
        // from the living roster. The next update still owes a deactivation.
        if (((player.alive || player.active) && !player.valid) ||
            (player.active && !player.alive && !player.IsTurnComplete())) {
            throw std::invalid_argument("invalid turn player state");
        }
        occupied |= player.valid;
    }
    if (!occupied) {
        throw std::invalid_argument("turn processing requires an initialized roster");
    }
}

// Linux XP2 RVA 0x2b5adc0
void Processor::SetTurnActive(std::int32_t id, bool active, TurnEffects& effects) {
    auto& player = players.at(id);
    if (player.active == active) {
        return;
    }
    active_count += active ? 1u : -1u;
    player.active = active;
    player.automation_processed = false;
    if (active) {
        player.turn_complete = false;
        player.SetNeedsTurnActivate(false);
        player.needs_activation_event = true;
        if (player.human) {
            human_first_activated = true;
            if (hotseat) {
                local_player = id;
            }
        }
    }
    SyncDiplomacy(effects);
    using enum TurnReport::Type;
    const auto type = id == local_player ? (active ? local_active : local_inactive)
                                         : (active ? other_active : other_inactive);
    effects.ReportTurn({type, id});
}

// Linux XP2 RVA 0x2a54860
void Processor::BeginPhaseTurn() noexcept {
    phase = -1;
}

// Linux XP2 RVA 0x2a54870
void Processor::EndPhaseTurn() noexcept {
    phase = -1;
}

// Linux XP2 RVA 0x295d3a0
const char* TurnSegment::GetName() const { return name ? name->c_str() : nullptr; }

// Linux XP2 RVA 0x2a55c70
std::uint32_t TurnSegment::GetTurnSegmentTypeHash() const { return hash; }

// Linux XP2 RVA 0x2a55c80
std::int32_t TurnSegment::GetTimeLimit_Base() const { return base; }

// Linux XP2 RVA 0x2a55c90
std::int32_t TurnSegment::GetTimeLimit_PerCity() const { return per_city; }

// Linux XP2 RVA 0x2a55ca0
std::int32_t TurnSegment::GetTimeLimit_PerUnit() const { return per_unit; }

// Linux XP2 RVA 0x2a55bb0
bool TurnSegment::IsAllowStrategicCommands() const { return strategic; }

// Linux XP2 RVA 0x2a55bc0
bool TurnSegment::IsAllowTacticalCommands() const { return tactical; }

// Linux XP2 RVA 0x2a55bd0
bool TurnSegment::IsAllowTurnUnready() const { return unready; }

// Linux XP2 RVA 0x2a55cf0
std::uint32_t TurnPhase::GetTurnPhaseTypeHash() const { return type; }

// Linux XP2 RVA 0x2a55be0
std::uint32_t TurnPhase::GetTurnModeHash() const { return mode; }

// Linux XP2 RVA 0x2a562c0
std::int32_t TurnPhase::GetPhaseOrder() const { return order; }

// Linux XP2 RVA 0x2a55b80
std::uint32_t TurnPhase::GetActiveSegmentTypeHash() const { return segment_type; }

// Linux XP2 RVA 0x2a55ba0
const TurnSegment* TurnPhase::GetActiveSegment() const { return segment ? &*segment : nullptr; }

// Linux XP2 RVA 0x2a54700
void Processor::InitializeTurnPhaseData(std::span<const TurnPhase> definitions, std::uint32_t type) {
    phases.clear();
    for (const auto& row : definitions)
        if (row.GetTurnPhaseTypeHash() == type) phases.push_back(row);
    std::stable_sort(phases.begin(), phases.end(),
        // Linux XP2 RVA 0x2a55800
        [](const TurnPhase& a, const TurnPhase& b) { return a.GetPhaseOrder() < b.GetPhaseOrder(); });
}

// Linux XP2 RVA 0x2a54fe0
const char* Processor::GetPhaseName() const {
    const auto* def = GetCurrentPhaseDefinition();
    const auto* segment = def ? def->GetActiveSegment() : nullptr;
    return segment ? segment->GetName() : nullptr;
}

// Linux XP2 RVA 0x2a553c0
bool Processor::IsCurrentTurnSegment(std::uint32_t type) const {
    return type == GetCurrentTurnSegment();
}

// Linux XP2 RVA 0x2a54f20
const std::vector<TurnPhase>& Processor::GetTurnPhases() const noexcept {
    return phases;
}

// Linux XP2 RVA 0x2a55230
const TurnPhase* Processor::GetCurrentPhaseDefinition() const {
    return phase == -1 ? nullptr : &phases.at(phase);
}

// Linux XP2 RVA 0x2a54f60
std::uint32_t Processor::GetCurrentTurnSegment() const {
    const auto* def = GetCurrentPhaseDefinition();
    const auto* segment = def ? def->GetActiveSegment() : nullptr;
    return segment ? segment->GetTurnSegmentTypeHash() : 0xffffffffu;
}

// Linux XP2 RVA 0x2a55320
std::uint32_t Processor::GetPhaseTurnMode() const {
    const auto* def = GetCurrentPhaseDefinition();
    return def ? def->GetTurnModeHash() : TurnPhase::sequential;
}

// Linux XP2 RVA 0x2a552c0
bool Processor::HasDynamicTurnPhases() const {
    return std::ranges::any_of(phases, [](const auto& def) { return def.mode == TurnPhase::dynamic; });
}

// Linux XP2 RVA 0x2a54f30
bool Processor::IsAllowTacticalCommands(std::int32_t) const {
    const auto* def = GetCurrentPhaseDefinition();
    const auto* segment = def ? def->GetActiveSegment() : nullptr;
    return !segment || segment->IsAllowTacticalCommands();
}

// Linux XP2 RVA 0x2a55260
bool Processor::IsAllowStrategicCommands(std::int32_t) const {
    const auto* def = GetCurrentPhaseDefinition();
    const auto* segment = def ? def->GetActiveSegment() : nullptr;
    return !segment || segment->IsAllowStrategicCommands();
}

// Linux XP2 RVA 0x2a55290
bool Processor::IsAllowTurnUnready(std::int32_t) const {
    const auto* def = GetCurrentPhaseDefinition();
    const auto* segment = def ? def->GetActiveSegment() : nullptr;
    return !segment || segment->IsAllowTurnUnready();
}

// Linux XP2 RVA 0x2a0cac0
std::int32_t Processor::GetPlayerIDForTurnOrder(std::uint32_t index) const {
    return turn_order.at(index);
}

// Linux XP2 RVA 0x2b5c990
std::int32_t Processor::CountSeqHumanTurnsUntilPlayerTurn(std::int32_t player,
                                                         bool completed_only) const {
    std::int32_t count = 0;
    for (std::uint32_t i = 0; i < turn_order.size(); ++i) {
        const auto id = GetPlayerIDForTurnOrder(i);
        if (static_cast<std::uint32_t>(id) >= players.size()) continue;
        const auto& p = players[id];
        if (!p.valid) continue;
        if (id == player) {
            if (p.needs_activation) break;
            continue;
        }
        if (!p.IsAlive() || !p.human || p.IsSimultaneousTurns(GetPhaseTurnMode())) continue;
        if (!completed_only || (!p.needs_activation && !p.IsTurnActive())) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b5c8f0
std::int32_t Processor::GetPhaseTimeLimitForPlayer(std::int32_t, bool include_wait) const {
    if (IsTurnProcessing() || GetCurrentPhase() == -1) return 0;
    const auto alive = LivingPlayers();
    if (alive.empty()) return 0;
    // XP2 reads only the first living player, ignoring the supplied ID.
    const auto first = alive.front();
    if (!include_wait || players.at(first).IsTurnActive()) return GetPhaseTimeLimit();
    const auto turns = std::max(1, CountSeqHumanTurnsUntilPlayerTurn(first, false));
    return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(turns) * GetPhaseTimeLimit());
}

// Linux XP2 RVA 0x2a55370
std::int32_t Processor::GetPhaseTimeLimit() const noexcept {
    return phase_time_limit;
}

std::vector<std::int32_t> Processor::LivingPlayers() const {
    if (!alive_order.empty()) return alive_order;
    std::vector<std::int32_t> alive;
    for (std::int32_t id = 0; id < std::ssize(players); ++id) {
        if (players[id].alive) alive.push_back(id);
    }
    return alive;
}

// Linux XP2 RVA 0x2b5be70
bool Processor::IsHumanFirstActivated() const noexcept {
    return human_first_activated;
}

// Linux XP2 RVA 0x2b5c250
std::uint32_t Processor::GetUnprocessedAutomationCount(bool skip_game_complete) const {
    std::uint32_t count = 0;
    for (auto id : LivingPlayers()) {
        const auto& p = players.at(id);
        if (!p.HasProcessedAutomation() && !(skip_game_complete && p.IsGameTurnComplete())) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b5c300
std::vector<std::int32_t> Processor::GetUnprocessedAutomationIDList() const {
    std::vector<std::int32_t> result;
    for (auto id : LivingPlayers()) {
        if (!players.at(id).HasProcessedAutomation()) result.push_back(id);
    }
    return result;
}

// Linux XP2 RVA 0x2b5c3c0
std::int32_t Processor::GetPlayerProcessingAutomation() const noexcept {
    return processing_automation;
}

// Linux XP2 RVA 0x2b5c610
std::uint32_t Processor::GetActivePlayerCount() const noexcept {
    return active_count;
}

// Linux XP2 RVA 0x2b5c620
std::uint32_t Processor::GetActiveAIPlayerCount() const {
    std::uint32_t count = 0;
    for (auto id : LivingPlayers()) {
        const auto& p = players.at(id);
        if (!p.human && p.IsTurnActive()) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b52d90
std::int32_t Processor::GetFirstTurnActiveHuman() const {
    for (const auto id : LivingPlayers()) {
        const auto& player = players.at(id);
        if (player.major && player.human && player.IsTurnActive()) return id;
    }
    return -1;
}

// Linux XP2 RVA 0x2b5c6a0
std::uint32_t Processor::GetActiveHumanPlayerCount() const {
    std::uint32_t count = 0;
    for (auto id : LivingPlayers()) {
        const auto& p = players.at(id);
        if (p.human && p.IsTurnActive()) ++count;
    }
    return count;
}

PlayerDecisions Processor::CurrentDecisions(std::int32_t id, const TurnNotifications& binding) const {
    auto current = binding.decisions;
    current.player = id;
    current.human = players.at(id).human;
    current.turn = turn;
    current.strategic_commands = IsAllowStrategicCommands(id);
    current.tactical_commands = IsAllowTacticalCommands(id);
    return current;
}

// Linux XP2 RVA 0x2a55010
std::int32_t Processor::CalcPhaseTimeLimit(TurnEffects& effects) const {
    const auto* def = GetCurrentPhaseDefinition();
    const auto* seg = def ? def->GetActiveSegment() : nullptr;
    if (!seg) return 0;
    std::uint32_t cities = 0, units = 0, extra = 0;
    for (auto id : LivingPlayers()) {
        const auto& p = players.at(id);
        if (!p.major || !p.human) continue;
        cities = std::max(cities, effects.PhaseCityCount(id));
        units = std::max(units, effects.PhaseUnitCount(id));
        auto blocked = [&](std::uint32_t type) {
            if (const auto* n = effects.notifications[id]) {
                return n->manager.HasEndTurnBlocking(std::bit_cast<std::int32_t>(type),
                                                     CurrentDecisions(id, *n));
            }
            return effects.HasPhaseBlocker(id, type);
        };
        if (IsAllowStrategicCommands(id) &&
            (blocked(0xa0064eea) || blocked(0x57bcfe42) || blocked(0x86bfebd1))) extra = 30;
    }
    return std::bit_cast<std::int32_t>(extra + seg->GetTimeLimit_Base() +
        seg->GetTimeLimit_PerCity() * cities + seg->GetTimeLimit_PerUnit() * units);
}

// Linux XP2 RVA 0x2b316a0
bool PlayerTurn::IsSimultaneousTurns(std::uint32_t mode) const noexcept {
    return human && (mode == TurnPhase::dynamic ? simultaneous : mode == TurnPhase::simultaneous);
}

// Linux XP2 RVA 0x2b5bcb0
bool PlayerTurn::NeedsSimultaneousActivate(bool simultaneous_turns) const noexcept {
    return NeedsTurnActivate() && simultaneous_turns;
}

// Linux XP2 RVA 0x2b5be80
void Processor::SetSimultaneousTurns(std::int32_t id, bool value, TurnEffects& effects) {
    auto& p = players.at(id);
    if (p.simultaneous == value) return;
    p.simultaneous = value;
    if (HasDynamicTurnPhases()) effects.TurnModeNotification(id, value ? 0x2f25b411 : 0x798f27ff);
}

// Linux XP2 RVA 0x2a0bef0
void Processor::ActivatePlayersAtTurnStart(TurnEffects& effects) {
    SyncDiplomacy(effects);
    const auto alive = LivingPlayers();
    for (auto id : alive) {
        const auto* manager = effects.managers.at(id);
        const auto* relations = manager && manager->upkeep ? manager->upkeep->diplomacy : nullptr;
        const bool at_war = players.at(id).human &&
            (relations && effects.diplomacy ? relations->IsAtWarWithHumans(alive, *effects.diplomacy)
                                            : effects.IsAtWarWithHumans(id));
        SetSimultaneousTurns(id, !at_war, effects);
    }
    ActivateNextPlayer(effects);
}

// Linux XP2 RVA 0x2a0c9e0
void Processor::BeginPhase(std::uint32_t previous, TurnEffects& effects) {
    BeginPlayerPhase(effects);
    if (effects.world && effects.world->congress.manager) {
        auto& session = *effects.world->congress.manager;
        session.current_turn = turn;
        session.segment = GetCurrentTurnSegment();
        WorldDraws draws{effects.world->game, effects.world->gameplay.GetCallCount()};
        session.OnNewPhaseStarted(std::bit_cast<std::int32_t>(previous), effects.world->gameplay);
    }
    effects.BeginPhase(previous, GetCurrentPhase());
    for (auto id : turn_order) {
        const auto& p = players.at(id);
        if (p.valid && p.NeedsSimultaneousActivate(p.IsSimultaneousTurns(GetPhaseTurnMode()))) {
            SetTurnActive(id, true, effects);
        }
    }
}

// Linux XP2 RVA 0x2a0cae0
void Processor::DoAutomation(TurnEffects& effects) {
    for (auto id : turn_order) {
        const auto& p = players.at(id);
        if (!p.valid) continue;
        DoAutomation(id, effects);
        if (!p.IsSimultaneousTurns(GetPhaseTurnMode()) && (p.active || !p.HasProcessedAutomation())) break;
    }
}

// Linux XP2 RVA 0x2a54880
bool Processor::ActivateNextTurnPhase(bool& changed, TurnEffects& effects) {
    if (phase != -1 && IsAllowTacticalCommands(-1)) {
        DoAutomation(effects);
        if (active_count) {
            changed = false;
            return true;
        }
    }
    if (phase != -1) {
        last_valid_phase = GetCurrentTurnSegment();
        EndPhase(effects);
    }
    changed = true;
    for (auto next = phase + 1; next < std::ssize(phases); ++next) {
        const auto type = phases[next].GetActiveSegmentTypeHash();
        const auto& flags = effects.world && effects.world->congress.segments.indices.contains(type)
                                ? effects.world->congress.segments : segments;
        if (flags.IsTurnSegmentDisabled(type)) continue;
        phase = next;
        phase_time_limit = CalcPhaseTimeLimit(effects);
        BeginPhase(last_valid_phase, effects);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a0bf90
bool Processor::ActivateNextPlayer(TurnEffects& effects) {
    auto activate = [&](bool nonhuman_only) {
        for (auto id : turn_order) {
            const auto& p = players.at(id);
            if (p.valid && p.NeedsSequentialActivate(p.IsSimultaneousTurns(GetPhaseTurnMode())) &&
                !(nonhuman_only && p.human)) {
                SetTurnActive(id, true, effects);
                return true;
            }
        }
        return false;
    };
    if (network_multiplayer && activate(true)) return false;
    bool changed = false;
    if ((phase == -1 || !AnyNeedTurnActivate()) && !ActivateNextTurnPhase(changed, effects)) return false;
    activate(false);
    return changed;
}

static AIControl* bind_control(TurnEffects& effects, const PlayerTurn& player, std::int32_t id) {
    auto* manager = effects.managers[id];
    if (!manager || !manager->ai_control) return nullptr;
    auto* ai = manager->ai_control;
    ai->player = id;
    ai->human = player.human;
    ai->timing = &effects;
    if (effects.world) manager->gameplay = &effects.world->gameplay;
    return ai;
}

// Linux XP2 RVA 0x2b5a8c0
void Processor::BeginPlayerTurns(TurnEffects& effects) {
    active_count = 0;
    human_first_activated = false;
    for (std::int32_t id = 0; id < std::ssize(players); ++id) {
        auto& player = players[id];
        player.needs_activation_event = true;
        player.first_activation = true;
        player.SetNeedsTurnActivate(true);
        player.automation_processed = false;
        player.turn_complete = false;
        player.game_turn_complete = false;
        player.turn_updates = 0;
        player.ai_updates = 0;
        if (!player.valid) continue;
        player.blocking_state = 0;
        if (player.alive) {
            if (auto* manager = effects.managers[id]) {
                bind_control(effects, player, id);
                manager->DoBeginTurn();
            } else {
                effects.BeginPlayerTurn(id);
            }
        }
    }
}

// Linux XP2 RVA 0x2a0c460
void Processor::BeginTurn(TurnEffects& effects) {
    ValidateRoster();
    if (effects.world && effects.world->game && &effects.world->game->processor != this)
        throw std::invalid_argument("world belongs to another processor");
    if (!IsNewTurn() || ActivePlayer() != -1 || phase != -1) {
        throw std::invalid_argument("cannot begin turn during an activation or phase");
    }
    const auto upcoming = [&] {
        return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(turn) + unsigned(advance_turn));
    };
    effects.ReportRound({RoundReport::Type::upcoming_turn, upcoming()});
    BeginPlayerTurns(effects);
    BeginPhaseTurn();
    if (advance_turn) turn = upcoming();
    SyncDiplomacy(effects);
    if (effects.world) {
        effects.world->DoBeginTurn(turn);
    }
    effects.ReportRound({RoundReport::Type::begin_turn, turn});
    if (effects.world && effects.world->game)
        effects.world->game->GetSignals().turn_started.Emit(turn);
    effects.BeginWorldTurn(turn);
    ActivatePlayersAtTurnStart(effects);
    turn_complete = false;
    advance_turn = false;
    new_game = false;
}

// Linux XP2 RVA 0x2b5ab10
void Processor::BeginPlayerPhase(TurnEffects& effects) {
    for (auto& player : players) {
        if (player.alive && player.human) {
            player.SetNeedsTurnActivate(true);
        }
    }
    for (auto& player : players) {
        player.phase_updates = 0;
    }
    effects.ReportRound({RoundReport::Type::begin_phase, GetCurrentPhase()});
}

// Linux XP2 RVA 0x2b5abe0
void Processor::EndPlayerPhase(TurnEffects& effects) {
    effects.ReportRound({RoundReport::Type::end_phase, GetCurrentPhase()});
}

// Linux XP2 RVA 0x2a0ca90
void Processor::EndPhase(TurnEffects& effects) {
    if (effects.world && effects.world->congress.manager) {
        effects.world->congress.manager->OnPhaseEnded();
    }
    effects.EndPhase(GetCurrentPhase());
    EndPlayerPhase(effects);
}

// Linux XP2 RVA 0x2b5aa00
void Processor::EndPlayerTurns(TurnEffects& effects) {
    effects.StartEndTurnTimer();
    for (std::int32_t id = 0; id < std::ssize(players); ++id) {
        if (!players[id].valid || !players[id].alive) {
            continue;
        }
        if (auto* manager = effects.managers[id]) {
            manager->DoEndTurn(turn, effects.world ? effects.world->fallout : nullptr);
        } else {
            effects.EndPlayerTurn(id);
        }
    }
    const double milliseconds = effects.EndTurnSeconds() * 1000.0;
    if (!(milliseconds >= 0 && milliseconds < 0x1p64)) {
        throw std::invalid_argument("invalid end-turn timer reading");
    }
    const auto elapsed = static_cast<std::uint64_t>(milliseconds);
    const auto ai = effects.GetAccumulatedTurnTime();
    effects.ResetAccumulatedTurnTime();
    effects.ReportRound({RoundReport::Type::timing, static_cast<std::int32_t>(elapsed),
                         static_cast<std::int32_t>(ai)});
    effects.BroadcastGameTurnComplete(GameTurnComplete{local_player});
}

// Linux XP2 RVA 0x2a0c750
void Processor::EndTurn(TurnEffects& effects) {
    ValidateRoster();
    if (phase < 0 || phase >= std::ssize(phases) || IsNewTurn() || active_count || AnyNeedTurnActivate()) {
        throw std::invalid_argument("cannot end turn with outstanding player activations");
    }

    advance_turn = true;
    turn_complete = true;
    EndPlayerTurns(effects);
    EndPhaseTurn();
    effects.ReportRound({RoundReport::Type::end_turn, turn});
    if (effects.diplomacy) diplomacy::SessionSetup::TurnEnded{*effects.diplomacy}(turn);
    if (effects.world && effects.world->game)
        effects.world->game->GetSignals().turn_ended.Emit(turn);
    effects.EndWorldTurn(turn);
    autoplay.EndTurn(effects);
}

// Linux XP2 RVA 0x2b5c3d0
void Processor::DoOverstackedCheck(std::int32_t id, unit_lifetime::Manager& manager,
                                   const movement::Placement& rules) const {
    if (players.at(id).human) return;
    auto& grants = manager.world.grants;
    auto player = grants.players.find(id);
    if (player == grants.players.end()) return;
    auto& roster = player->second;
    std::vector<movement::Id> ids;
    roster.GetUnitIDs(ids);
    for (auto key : ids) {
        auto* unit = roster.FindByID(key);
        if (!unit) continue;
        const auto turns = fortify::GetFortifyTurns(unit->operations);
        (void)unit->GetPlot(rules.map);
        const auto location = unit->GetLayeredLocation(grants.occupants);
        const auto residents = grants.occupants.GetUnits(location);
        const auto& moving = roster.movement.units.at(unit->GetID());
        bool over_limit = false;
        for (auto resident : residents) {
            const auto* other = manager.EditUnit(resident);
            if (!other || unit == other || other->GetOwner() != unit->GetOwner()) continue;
            const auto& peer = roster.movement.units.at(other->GetID());
            // The XP2 sharing predicate is constant false. Keep the caller's
            // positive test, fortification tie and whole-scan early return.
            if (!rules.CanShareLocation(&moving, &peer)) continue;
            const auto occupants = rules.occupants(location.location, location.layer);
            if (rules.GetFriendlyUnitsOfTypeCount(moving, occupants, false) > rules.plot_unit_limit &&
                fortify::GetFortifyTurns(other->operations) >= turns) over_limit = true;
        }
        if (over_limit) {
            (void)rules.ValidateRange(&moving, 1, true);
            return;
        }
        manager.DoDelayedDeath(*unit);
    }
}

// Linux XP2 RVA 0x2b5ac00
void Processor::DoTurnActivate(std::int32_t id, TurnEffects& effects) {
    auto& player = players.at(id);
    if (player.needs_activation_event) {
        const bool first = player.first_activation;
        player.first_activation = false;
        player.needs_activation_event = false;
        if (first && effects.world && effects.world->congress.manager) {
            if (auto* manager = effects.world->congress.manager->emergency_manager)
                manager->OnPlayerTurnStarted(id);
        }
        // XP2 dispatches +0x9c0 on every activation, including another phase in the same turn.
        const auto on_activation = [&] {
            if (!effects.world) return;
            const auto& congress = effects.world->congress;
            if (congress.manager) congress.manager->OnPlayerTurnStarted(id, congress);
        };
        auto* manager = effects.managers[id];
        if (manager && manager->upkeep) manager->upkeep->turn = turn;
        // With no player owner, use the world's +0x990 signal at the same boundary.
        if (first && effects.world && effects.world->game && !(manager && activation_owner(*manager)))
            effects.world->game->GetSignals().player_turn_start.Emit(id);
        if (manager) {
            bind_control(effects, player, id);
            manager->DoTurnActivate(first, on_activation);
        } else {
            effects.DoTurnActivate(id, first);
            on_activation();
        }
        effects.ReportTurn({TurnReport::Type::activated, id, first});
    }
}

// Linux XP2 RVA 0x2b5acb0
void Processor::DoTurn(std::int32_t id, TurnEffects& effects) {
    auto& player = players.at(id);
    if (auto* manager = effects.managers[id]) {
        bind_control(effects, player, id);
        manager->DoTurn(player);
    } else {
        effects.DoTurn(id);
    }
    ++player.phase_updates;
    ++player.turn_updates;
    if (!player.human) {
        ++player.ai_updates;
    }
}

// Linux XP2 RVA 0x2b5c720
void Processor::UpdatePlayer(std::int32_t id, TurnEffects& effects) {
    auto& player = players.at(id);
    if (!player.active) {
        if (auto* ai = bind_control(effects, player, id)) {
            ai->DoTurn(false, effects.managers[id]->Gameplay());
        } else effects.DoInactiveAITurn(id);
        return;
    }
    DoTurnActivate(id, effects);
    DoTurn(id, effects);
    if (player.GetPhaseUpdateCount() == 1) {
        player.blocking_state = -1;
    }
    UpdateEndTurnBlockingState(id, effects);
}

void Processor::UpdateEndTurnBlockingState(std::int32_t id, TurnEffects& effects) {
    auto& player = players.at(id);
    if (auto* n = effects.notifications[id]) {
        auto update = n->update;
        update.local_player = local_player;
        update.turn_active = player.IsTurnActive();
        update.network = network_multiplayer;
        n->manager.UpdateEndTurnBlockingState(player.blocking_state, !player.IsTurnComplete(),
                                              CurrentDecisions(id, *n), update, n->effects);
    } else {
        player.blocking_state = effects.EndTurnBlockingState(id, !player.turn_complete);
    }
}

// Linux XP2 RVA 0x2b5b7d0
void PlayerTurn::SetNeedsTurnActivate(bool value) noexcept {
    needs_activation = value;
}

// Linux XP2 RVA 0x2b5b7f0
void Processor::SetPlayerRevived(std::int32_t id, TurnEffects& effects) {
    SetTurnComplete(id, true, 0xb6fa1284, effects);
    players.at(id).automation_processed = true;
    players[id].SetNeedsTurnActivate(false);
}

static bool automation_diplomacy(TurnEffects& effects, std::int32_t id) {
    // The second statement query follows the open-session query in XP2.
    if (auto* d = effects.diplomacy) {
        return d->HasPendingSessionStatements(id, 2) || d->HasOpenSession(id, -1) ||
               d->HasPendingSessionStatements(id, 2) || d->HasPendingAction(id, 2) ||
               d->HasPendingDeal(id, 2) || d->HasPendingControlStatements(1, 2);
    }
    return effects.HasPendingSessionStatements(id, 2) || effects.HasOpenSession(id, -1) ||
           effects.HasPendingSessionStatements(id, 2) || effects.HasPendingAction(id, 2) ||
           effects.HasPendingDeal(id, 2) || effects.HasPendingControlStatements(1, 2);
}

static UnitStart* live_units(TurnEffects& effects, std::int32_t id) {
    auto* owner = effects.managers.at(id);
    auto* start = owner ? owner->unit_start : nullptr;
    return start && start->roster ? start : nullptr;
}

// Linux XP2 RVA 0x2b5b1a0
void Processor::DoAutomation(std::int32_t id, TurnEffects& effects) {
    auto& player = players.at(id);
    if (player.HasProcessedAutomation()) return;
    if (!IsAllowTacticalCommands(id) || !player.alive) {
        player.automation_processed = true;
        return;
    }
    const bool human = player.human;
    auto* live = live_units(effects, id);
    auto* roster = effects.automation[id];
    processing_automation = id;
    if (!live && !roster) {
        const bool reactivate = effects.DoAutomation(id);
        processing_automation = -1;
        if (reactivate) SetTurnActive(id, true, effects);
        player.automation_processed = player.turn_complete || !human;
        return;
    }
    bool needs_attention = false;
    auto process = [&](skip_turn::Manager& bound) {
        const bool pending = bound.operations.HasPendingOperations();
        auto ctx = bound.context;
        ctx.turn = turn;
        ctx.automation_player = GetPlayerProcessingAutomation();
        ctx.turn_active = player.active;
        ctx.tactical_commands = true;
        ctx.player_human = human;
        if (live) {
            const auto& unit = live->roster->units.at(ctx.unit_id);
            ctx.unit_human = unit.IsHuman(live->roster->grants->game);
            ctx.local_player = local_player;
            if (unit.disabled_operations) ctx.disabled_operations = &*unit.disabled_operations;
        }
        skip_turn::Manager manager{bound.unit, bound.operations, bound.cache, ctx, bound.effects,
                                   bound.formation, bound.moves};
        manager.UpdateAutomation();
        if (human && !manager.IsDoingPartialMove() && pending && player.turn_complete &&
            manager.IsReadyToMove() && !manager.operations.IsDelayedDeath() &&
            !manager.operations.IsAutomated() && !manager.CanCyclePast()) {
            manager.unit.SetNeedsAttention(true);
            needs_attention = true;
        }
    };
    if (live) {
        auto& units = *live->roster;
        for (auto it = units.Begin(); it != units.End(); ++it)
            process(live->Actor(it->second.GetID()).operations);
    } else {
        for (std::size_t i = 0; i < roster->size(); ++i) process(*roster->at(i));
    }
    processing_automation = -1;

    const bool diplomacy = automation_diplomacy(effects, id) && !any_multiplayer;
    const bool engine = !network_multiplayer && effects.EngineWantsUnready(id);
    if (diplomacy || engine || (human && needs_attention)) {
        const auto reason = diplomacy ? 0xfc731e25u : engine ? 0xd60b7e54u : 0x05006ddau;
        if (RequestTurnUnready(player, reason, effects)) {
            player.turn_complete = false;
            SetTurnActive(id, true, effects);
        }
    }
    if (player.turn_complete || !human) player.automation_processed = true;
}

// Linux XP2 RVA 0x2b5ad20
void Processor::DeactivatePlayer(std::int32_t id, TurnEffects& effects) {
    auto& player = players.at(id);
    SetTurnActive(id, false, effects);
    DoAutomation(id, effects);
    if (player.active) {
        // Automation reactivated the player in the same activation.
        player.needs_activation_event = false;
        effects.ReportTurn({TurnReport::Type::activated, id, false, 0x07085d90});
    } else {
        if (auto* manager = effects.managers[id]) {
            bind_control(effects, player, id);
            manager->DoTurnDeactivate(player);
        } else {
            effects.DoTurnDeactivate(id);
        }
        effects.ReportTurn({TurnReport::Type::deactivated, id});
    }
}

// Linux XP2 RVA 0x2a0beb0
void Processor::SetAIProcessed(TurnEffects& effects) {
    const auto current = turn;
    if (last_ai_turn != current) {
        effects.EngineRequest(0x4fc6296a);
        last_ai_turn = current;
    }
}

// Linux XP2 RVA 0x2a0b2e0
void Processor::SetInitialAIProcessed(std::int32_t id, TurnEffects& effects) {
    const auto current = turn;
    if (last_initial_ai.at(id) == current) return;
    const auto& player = players[id];
    UnitCounts counts;
    if (auto* live = live_units(effects, id)) live->GetUnitCounts(player.human, counts);
    else GetUnitCounts(effects.Decisions(id), player.human, counts);
    if (player.active && counts.excluded) return;
    last_initial_ai[id] = current;
    if (id == local_player) effects.EngineRequest(0x91d5ac36);
}

// Linux XP2 RVA 0x2a0c0c0
std::vector<std::int32_t> Processor::GetPlayersToProcess(TurnEffects& effects) {
    const auto alive = LivingPlayers();
    for (auto id : alive) {
        const auto& p = players.at(id);
        if (p.active && !p.human) return {id};
    }

    SetAIProcessed(effects);
    if (local_player >= 0 && local_player < std::ssize(slot_status) && slot_status[local_player] == 4) {
        effects.EngineRequest(0x715c87d1);
    }
    bool skip_inactive = auto_player_game;
    std::vector<std::int32_t> selected;
    for (auto id : alive) {
        SetInitialAIProcessed(id, effects);
        const auto& p = players[id];
        if (p.active && p.human) {
            selected.push_back(id);
        } else if (!skip_inactive && !p.active) {
            auto* ai = bind_control(effects, p, id);
            if (!(ai ? ai->HasOutOfTurnProcessing() : effects.HasOutOfTurnProcessing(id))) continue;
            selected.push_back(id);
            skip_inactive = true;
        }
    }
    return selected;
}

static bool pending_diplomacy(TurnEffects& effects, std::int32_t id, bool include_open) {
    if (auto* manager = effects.diplomacy) {
        return manager->HasPendingSessionStatements(id, 2) || manager->HasPendingAction(id, 2) ||
               (include_open && manager->HasOpenSession(id, -1)) || manager->HasPendingDeal(id, 2) ||
               manager->HasPendingControlStatements(1, 1);
    }
    return effects.HasPendingSessionStatements(id, 2) || effects.HasPendingAction(id, 2) ||
           (include_open && effects.HasOpenSession(id, -1)) || effects.HasPendingDeal(id, 2) ||
           effects.HasPendingControlStatements(1, 1);
}

// Linux XP2 RVA 0x2a0c2b0
std::vector<std::int32_t> Processor::GetPlayersToDeactivate(TurnEffects& effects) {
    std::vector<std::int32_t> selected;
    for (auto id : turn_order) {
        const auto& p = players.at(id);
        if (!p.valid || !p.active) continue;
        if (p.IsTurnComplete() || p.IsGameTurnComplete()) {
            auto_player_game = false;
        } else {
            if (p.human) continue;
            auto* ai = bind_control(effects, p, id);
            if (!(ai ? ai->IsDoneTurn() : effects.IsDoneTurn(id))) continue;
            if (effects.diplomacy) effects.diplomacy->ValidatePending(id);
            else effects.ValidatePending(id);
            if (pending_diplomacy(effects, id, false) && !any_multiplayer) continue;
            UnitCounts counts;
            if (auto* live = live_units(effects, id)) live->GetUnitCounts(p.human, counts);
            else GetUnitCounts(effects.Decisions(id), p.human, counts);
        }
        selected.push_back(id);
    }
    return selected;
}

// Linux XP2 RVA 0x2a0cb70
void Processor::Update(TurnEffects& effects) {
    ValidateRoster();
    if (active_count != std::ranges::count(players, true, &PlayerTurn::active) ||
        (!IsNewTurn() && ((phase < 0 && !network_multiplayer) || phase >= std::ssize(phases)))) {
        throw std::invalid_argument("inconsistent active roster or turn phase");
    }

    autoplay.Update(*this, effects.autoplay_effects);
    SetNeedsUpdate(false);
    bool yield = false;
    if (IsNewTurn()) {
        BeginTurn(effects);
        for (auto id : GetPlayersToProcess(effects)) {
            yield |= players[id].human && players[id].alive;
        }
    }

    for (int pass = 0; !yield && pass < 100; ++pass) {
        for (auto id : GetPlayersToProcess(effects)) {
            yield |= players[id].human;
            UpdatePlayer(id, effects);
        }
        for (auto id : GetPlayersToDeactivate(effects)) DeactivatePlayer(id, effects);
        if (!active_count) {
            // A phase change keeps the loop running even after processing a human.
            // A sequential handoff or the end of the round yields to the caller.
            yield = !ActivateNextPlayer(effects);
            if (!active_count && yield && std::ranges::any_of(players, [](const auto& p) {
                    return p.alive && p.major;
                })) {
                EndTurn(effects);
            }
        }
        effects.WaitForJobs();
        if (!yield && !any_multiplayer) {
            for (auto id : LivingPlayers()) {
                if (players.at(id).active && pending_diplomacy(effects, id, true)) {
                    yield = true;
                    break;
                }
            }
        }
    }
    autoplay.Update(*this, effects.autoplay_effects);
}

// Linux XP2 RVA 0x2a5b570
void PlayerCities::RemoveUnassignedProductionOverflow() {
    for (auto* queue : queues) {
        const auto& read = *queue;
        if (!read.Front()) {
            queue->ClearOverflow();
        }
    }
}

// Linux XP2 RVA 0x2a5b640
void PlayerCities::DoSetTurnComplete(std::uint32_t reason) {
    constexpr std::uint32_t user_forced = 0x720b6468, timer_expired = 0x4601eac9;
    if ((reason == user_forced || reason == timer_expired) && owner.human) {
        RemoveUnassignedProductionOverflow();
    }
}

// Linux XP2 RVA 0x2ba17b0
void PlayerTurnManager::DoSetTurnComplete(PlayerCities& cities, std::uint32_t reason) {
    cities.DoSetTurnComplete(reason);
}

// Linux XP2 RVA 0x2b5b840
bool Processor::SetTurnComplete(std::int32_t id, bool complete, std::uint32_t reason,
                                TurnEffects& effects) {
    auto& player = players.at(id);
    player.turn_complete = complete;
    if (complete) {
        // The receiver is always the completing player. A hook can change
        // either the roster or the sender's life state during iteration.
        for (const auto& slot : players) {
            if (slot.valid && player.alive) {
                if (auto* manager = effects.managers[id]; manager && manager->completion_cities) {
                    manager->DoSetTurnComplete(*manager->completion_cities, reason);
                } else effects.DoSetTurnComplete(id, reason);
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x2667960
bool GlobalAi::IsProcessingAi() const noexcept {
    return work_count > 0;
}

// Linux XP2 RVA 0x2661bc0
bool Processor::IsAiProcessing(TurnEffects& effects) const {
    if (!effects.global_ai.IsProcessingAi()) return false;
    const auto waiting = [&](std::int32_t id, auto& diplomacy_state) {
        const auto& player = id == std::ssize(players) && effects.scratch_turn
            ? *effects.scratch_turn : players.at(id);
        if (player.human || !player.IsTurnActive() || any_multiplayer) return false;
        // The two session tests are global to control type 1, even for another NPC.
        return diplomacy_state.HasPendingControlStatements(1, diplomacy::either) ||
               diplomacy_state.HasOpenControlSession(1) ||
               diplomacy_state.HasPendingAction(id, diplomacy::either) ||
               diplomacy_state.HasPendingDeal(id, diplomacy::either);
    };
    if (auto* manager = effects.diplomacy) {
        for (auto id : manager->ever_alive)
            if (waiting(id, *manager)) return false;
    } else {
        // Standalone fixtures without a roster manager use occupied slots.
        for (std::int32_t id = 0; id < std::ssize(players); ++id)
            if (players[id].valid && waiting(id, effects)) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2661ba0
void Processor::GameUpdate(TurnEffects& effects) {
    Update(effects);
    if (effects.diplomacy) effects.diplomacy->ProcessPending();
    else effects.ProcessPendingDiplomacy();
}

// Linux XP2 RVA 0x2a0d4c0
bool Processor::NeedsTurnAdvance() const noexcept {
    return advance_turn;
}

// Linux XP2 RVA 0x2b5bb00
bool Processor::RequestTurnUnready(const PlayerTurn& player, std::uint32_t reason,
                                   TurnEffects& effects) const {
    auto id = static_cast<std::int32_t>(std::ssize(players));
    if (&player != effects.scratch_turn) {
        const auto it = std::ranges::find_if(players, [&](const auto& p) { return &p == &player; });
        if (it == players.end()) throw std::invalid_argument("unbound player");
        id = static_cast<std::int32_t>(it - players.begin());
    }
    return IsAllowTurnUnready(id) && effects.ApproveTurnUnready(id, reason);
}

// Linux XP2 RVA 0x2b5b8d0
bool Processor::RequestTurnUnready(std::int32_t id, std::uint32_t reason, TurnEffects& effects) const {
    if (static_cast<std::uint32_t>(id) > players.size()) return false;
    const auto* player = id == std::ssize(players) ? effects.scratch_turn : &players[id];
    return player && RequestTurnUnready(*player, reason, effects);
}

// Linux XP2 RVA 0x2d24090
bool Processor::HandleSendTurnUnready(bool unreadies, TurnEffects& effects,
                                      const std::function<void(PlayerTurnUnready)>& send) const {
    const auto id = local_player;
    if (!unreadies || id < 0 || id >= std::ssize(players)) return false;
    const auto& p = players[id];
    if (!p.CanUnreadyTurn(GetPhaseTurnMode(), IsTurnProcessing()) ||
        !RequestTurnUnready(p, 0xd60b7e54, effects)) return false;
    send(PlayerTurnUnready{id});
    return true;
}

// Linux XP2 RVA 0x2d28140
PlayerTurnUnready::PlayerTurnUnready() noexcept : player(-1) {}

// Linux XP2 RVA 0x2d28170
PlayerTurnUnready::PlayerTurnUnready(std::int32_t id) noexcept : player(id) {}

// Linux XP2 RVA 0x2d281b0
void PlayerTurnUnready::Init(std::int32_t id) noexcept {
    player = id;
}

// Linux XP2 RVA 0x2d28520
bool PlayerTurnUnready::GetUnreadiesTurn() const noexcept {
    return false;
}

// Linux XP2 RVA 0x2d281c0
void PlayerTurnUnready::Execute(Processor& processor, TurnEffects& effects) const {
    if (player < 0 || player >= std::ssize(processor.players)) return;
    const auto& p = processor.players[player];
    if (!p.CanUnreadyTurn(processor.GetPhaseTurnMode(), processor.IsTurnProcessing()) ||
        !processor.RequestTurnUnready(p, 0x0a99df6c, effects)) return;
    processor.SetTurnComplete(player, false, 0xb6fa1284, effects);
    processor.SetTurnActive(player, true, effects);
    using enum TurnReport::Type;
    effects.ReportTurn({player == processor.local_player ? local_unready : other_unready, player});
}

// Linux XP2 RVA 0x2d27b50
void PlayerTurnComplete::Execute(Processor& processor, bool paused, TurnEffects& effects) const {
    if (player < 0 || player >= std::ssize(processor.players)) {
        return;
    }
    const auto& sender = processor.players[player];
    if (sender.human && paused) {
        effects.ReportTurn({TurnReport::Type::paused_completion, player});
        return;
    }
    if (sender.IsTurnComplete()) {
        return;
    }
    processor.SetTurnComplete(player, true, reason, effects);
    processor.GameUpdate(effects);
    if (sender.active) {
        processor.GameUpdate(effects);
    }
}

// Linux XP2 RVA 0x2d23260
GameTurnComplete::GameTurnComplete(std::int32_t player) noexcept : player(player) {}

// Linux XP2 RVA 0x2d233c0
bool GameTurnComplete::GetUnreadiesTurn() const noexcept {
    return false;
}

// Linux XP2 RVA 0x2d232b0
void GameTurnComplete::Execute(Processor& processor, TurnEffects& effects) const {
    if (processor.NeedsTurnAdvance() || player < 0 || player >= std::ssize(processor.players)) {
        return;
    }
    const auto& sender = processor.players[player];
    processor.players[player].SetGameTurnComplete(true);
    processor.GameUpdate(effects);
    if (sender.active) {
        processor.GameUpdate(effects);
    }
}

void Processor::ExecutePlayerTurnComplete(std::int32_t id, std::uint32_t reason, bool paused,
                                          TurnEffects& effects) {
    if (id < 0 || id >= std::ssize(players) || !players[id].valid) {
        throw std::invalid_argument("invalid turn owner");
    }
    auto& player = players[id];
    if (player.human && paused) {
        throw std::invalid_argument("cannot end a human turn while paused");
    }
    if (player.turn_complete) {
        throw std::invalid_argument("player turn already complete");
    }
    ValidateRoster();
    if (!player.active || (phase < 0 && !network_multiplayer) || phase >= std::ssize(phases) || IsNewTurn()) {
        throw std::invalid_argument("turn request outside an activation");
    }
    PlayerTurnComplete{id, reason}.Execute(*this, paused, effects);
}

} // namespace c6

#if 0 // XP2 scaffold
// GameCore::AI::GlobalAi
// XP2 pending 0x20f59a0
c6::GlobalAi::GlobalAi() {
    /* XP2 assembly
    0x20f59a0: push   rbp
    0x20f59a1: push   r15
    0x20f59a3: push   r14
    0x20f59a5: push   r13
    0x20f59a7: push   r12
    0x20f59a9: push   rbx
    0x20f59aa: sub    rsp,0x228
    0x20f59b1: mov    r15,rdi
    0x20f59b4: lea    rsi,[rip+0xd212de]        # 2e16c99 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x229>
    0x20f59bb: lea    rdi,[rsp+0x18]
    0x20f59c0: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20f59c5: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x20f59ca: lea    rdx,[rsp+0x18]
    0x20f59cf: mov    rdi,r15
    0x20f59d2: mov    rsi,r15
    0x20f59d5: mov    rcx,rax
    0x20f59d8: call   1fa99c0 <FAutoArchiveClassContainer<GameCore::AI::GlobalAi>::FAutoArchiveClassContainer(GameCore::AI::GlobalAi&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x20f59dd: lea    rdi,[rsp+0x18]
    0x20f59e2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20f59e7: lea    rsi,[rip+0xd212b4]        # 2e16ca2 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x232>
    0x20f59ee: lea    rdi,[rsp+0x18]
    0x20f59f3: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20f59f8: lea    r12,[r15+0x98]
    0x20f59ff: lea    rsi,[rsp+0x18]
    0x20f5a04: mov    rdi,r12
    0x20f5a07: mov    rdx,r15
    0x20f5a0a: call   1e37a20 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x20f5a0f: lea    rdi,[rsp+0x18]
    0x20f5a14: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20f5a19: lea    rsi,[rip+0xd21293]        # 2e16cb3 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x243>
    0x20f5a20: lea    rdi,[rsp+0x18]
    0x20f5a25: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20f5a2a: lea    r13,[r15+0xc0]
    0x20f5a31: lea    rsi,[rsp+0x18]
    0x20f5a36: mov    rdi,r13
    0x20f5a39: mov    rdx,r15
    0x20f5a3c: call   1e37a20 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x20f5a41: lea    rdi,[rsp+0x18]
    0x20f5a46: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20f5a4b: lea    rsi,[rip+0xd2126e]        # 2e16cc0 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x250>
    0x20f5a52: lea    rdi,[rsp+0x18]
    0x20f5a57: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20f5a5c: lea    r14,[r15+0xe8]
    0x20f5a63: mov    DWORD PTR [rsp+0x10],0x0
    0x20f5a6b: lea    rsi,[rsp+0x18]
    0x20f5a70: lea    rcx,[rsp+0x10]
    0x20f5a75: xor    r8d,r8d
    0x20f5a78: mov    rdi,r14
    0x20f5a7b: mov    rdx,r15
    0x20f5a7e: call   1e67410 <FAutoVariable<unsigned int, GameCore::AI::GlobalAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int&&, bool)@plt>
    0x20f5a83: lea    rdi,[rsp+0x18]
    0x20f5a88: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20f5a8d: lea    rsi,[rip+0xd21240]        # 2e16cd4 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x264>
    0x20f5a94: lea    rdi,[rsp+0x18]
    0x20f5a99: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20f5a9e: lea    rbp,[r15+0x100]
    0x20f5aa5: mov    DWORD PTR [rsp+0x10],0x0
    0x20f5aad: lea    rsi,[rsp+0x18]
    0x20f5ab2: lea    rcx,[rsp+0x10]
    0x20f5ab7: xor    r8d,r8d
    0x20f5aba: mov    rdi,rbp
    0x20f5abd: mov    rdx,r15
    0x20f5ac0: call   1e2ce30 <FAutoVariable<int, GameCore::AI::GlobalAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x20f5ac5: lea    rdi,[rsp+0x18]
    0x20f5aca: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20f5acf: lea    rsi,[rip+0xd2120e]        # 2e16ce4 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x274>
    0x20f5ad6: lea    rdi,[rsp+0x18]
    0x20f5adb: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20f5ae0: lea    rdi,[rsp+0x10]
    0x20f5ae5: mov    esi,0x2
    0x20f5aea: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20f5aef: lea    rbx,[r15+0x118]
    0x20f5af6: lea    rsi,[rsp+0x18]
    0x20f5afb: lea    rcx,[rsp+0x10]
    0x20f5b00: xor    r8d,r8d
    0x20f5b03: mov    rdi,rbx
    0x20f5b06: mov    rdx,r15
    0x20f5b09: call   1e08ab0 <FAutoVariable<FixedPointT<8u>, GameCore::AI::GlobalAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&, FixedPointT<8u>&&, bool)@plt>
    0x20f5b0e: lea    rdi,[rsp+0x18]
    0x20f5b13: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20f5b18: lea    rsi,[rip+0xd211d9]        # 2e16cf8 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x288>
    0x20f5b1f: lea    rdi,[rsp+0x18]
    0x20f5b24: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20f5b29: lea    rdi,[r15+0x130]
    0x20f5b30: lea    rsi,[rsp+0x18]
    0x20f5b35: mov    QWORD PTR [rsp+0x220],rdi
    0x20f5b3d: mov    rdx,r15
    0x20f5b40: call   1f47800 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x20f5b45: lea    rdi,[rsp+0x18]
    0x20f5b4a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20f5b4f: lea    rsi,[rip+0xd211b2]        # 2e16d08 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x298>
    0x20f5b56: lea    rdi,[rsp+0x18]
    0x20f5b5b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20f5b60: lea    rdi,[r15+0x158]
    0x20f5b67: lea    rsi,[rsp+0x18]
    0x20f5b6c: mov    QWORD PTR [rsp+0x218],rdi
    0x20f5b74: mov    rdx,r15
    0x20f5b77: call   1e386b0 <FAutoVariable<GameCore::AI::MayhemTracker, GameCore::AI::GlobalAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x20f5b7c: lea    rdi,[rsp+0x18]
    0x20f5b81: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20f5b86: lea    rsi,[rip+0xd2118b]        # 2e16d18 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x2a8>
    0x20f5b8d: lea    rdi,[rsp+0x18]
    0x20f5b92: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20f5b97: lea    rdi,[r15+0x170]
    0x20f5b9e: lea    rsi,[rsp+0x18]
    0x20f5ba3: mov    QWORD PTR [rsp+0x210],rdi
    0x20f5bab: mov    rdx,r15
    0x20f5bae: call   1f7c850 <FAutoVariable<GameCore::AI::Control::Factory, GameCore::AI::GlobalAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x20f5bb3: lea    rdi,[rsp+0x18]
    0x20f5bb8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20f5bbd: lea    rdi,[r15+0x188]
    0x20f5bc4: mov    QWORD PTR [rsp+0x208],rdi
    0x20f5bcc: call   1f195a0 <GameCore::AI::UnitEfficiencyManager::UnitEfficiencyManager()@plt>
    0x20f5bd1: lea    rdi,[r15+0x1d0]
    0x20f5bd8: mov    QWORD PTR [rsp+0x200],rdi
    0x20f5be0: call   1e820f0 <GameCore::AI::GameEffectAnalyzer::GameEffectAnalyzer()@plt>
    0x20f5be5: lea    rdi,[r15+0x2f0]
    0x20f5bec: mov    QWORD PTR [rsp+0x1f8],rdi
    0x20f5bf4: call   1eacf00 <GameCore::AI::BoostSupportFunctions::BoostSupportFunctions()@plt>
    0x20f5bf9: lea    rdi,[r15+0x318]
    0x20f5c00: mov    QWORD PTR [rsp+0x1f0],rdi
    0x20f5c08: call   1ec88f0 <GameCore::AI::DiplomaticSupport::DiplomaticSupport()@plt>
    0x20f5c0d: lea    rdi,[r15+0x368]
    0x20f5c14: mov    QWORD PTR [rsp+0x1e8],rdi
    0x20f5c1c: call   1dfede0 <GameCore::AI::CongressSupport::CongressSupport()@plt>
    0x20f5c21: lea    rdi,[r15+0x390]
    0x20f5c28: mov    QWORD PTR [rsp+0x1e0],rdi
    0x20f5c30: call   1f3e860 <GameCore::AI::Operation::OperationConditionFunctions::OperationConditionFunctions()@plt>
    0x20f5c35: lea    rdi,[r15+0x3b8]
    0x20f5c3c: mov    QWORD PTR [rsp+0x1d0],rdi
    0x20f5c44: mov    QWORD PTR [rsp+0x1d8],rbx
    0x20f5c4c: call   1f22360 <GameCore::AI::VictorySupportFunctions::VictorySupportFunctions()@plt>
    0x20f5c51: mov    QWORD PTR [r15+0x3e0],0x0
    0x20f5c5c: lea    rdi,[r15+0x3e8]
    0x20f5c63: mov    QWORD PTR [rsp+0x8],rdi
    0x20f5c68: call   1f04bb0 <GameCore::AI::EspionageManager::EspionageManager()@plt>
    0x20f5c6d: lea    rdi,[r15+0x408]
    0x20f5c74: mov    QWORD PTR [rsp+0x1c8],rdi
    0x20f5c7c: call   1ec6b00 <GameCore::AI::ReligiousManager::ReligiousManager()@plt>
    0x20f5c81: lea    rdi,[r15+0x428]
    0x20f5c88: mov    QWORD PTR [rsp+0x1c0],rdi
    0x20f5c90: call   1f00420 <Platform::JobSet::JobSet()@plt>
    0x20f5c95: mov    QWORD PTR [r15+0x438],0x0
    0x20f5ca0: lea    rdi,[r15+0x440]
    0x20f5ca7: mov    QWORD PTR [rsp+0x1b8],rdi
    0x20f5caf: call   1f45ed0 <GameCore::AI::Lists::Handler<int>::Handler()@plt>
    0x20f5cb4: lea    rdi,[r15+0x590]
    0x20f5cbb: mov    QWORD PTR [rsp+0x1b0],rdi
    0x20f5cc3: call   1f33b30 <GameCore::AI::Lists::Handler<bool>::Handler()@plt>
    0x20f5cc8: lea    rdi,[r15+0x6e0]
    0x20f5ccf: mov    QWORD PTR [rsp+0x1a8],rdi
    0x20f5cd7: call   1f33b30 <GameCore::AI::Lists::Handler<bool>::Handler()@plt>
    0x20f5cdc: lea    rdi,[r15+0x830]
    0x20f5ce3: mov    QWORD PTR [rsp+0x1a0],rdi
    0x20f5ceb: call   1f45ed0 <GameCore::AI::Lists::Handler<int>::Handler()@plt>
    0x20f5cf0: lea    rdi,[r15+0x980]
    0x20f5cf7: mov    QWORD PTR [rsp+0x198],rdi
    0x20f5cff: call   1f45ed0 <GameCore::AI::Lists::Handler<int>::Handler()@plt>
    0x20f5d04: lea    rdi,[r15+0xad0]
    0x20f5d0b: mov    QWORD PTR [rsp+0x190],rdi
    0x20f5d13: call   1f45ed0 <GameCore::AI::Lists::Handler<int>::Handler()@plt>
    0x20f5d18: lea    rdi,[r15+0xc20]
    0x20f5d1f: mov    QWORD PTR [rsp+0x188],rdi
    0x20f5d27: call   1f33b30 <GameCore::AI::Lists::Handler<bool>::Handler()@plt>
    0x20f5d2c: lea    rdi,[r15+0xd70]
    0x20f5d33: mov    QWORD PTR [rsp+0x180],rdi
    0x20f5d3b: call   1f34030 <GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::Handler()@plt>
    0x20f5d40: lea    rdi,[r15+0xed0]
    0x20f5d47: mov    QWORD PTR [rsp+0x178],rdi
    0x20f5d4f: call   1f45ed0 <GameCore::AI::Lists::Handler<int>::Handler()@plt>
    0x20f5d54: lea    rdi,[r15+0x1020]
    0x20f5d5b: mov    QWORD PTR [rsp+0x170],rdi
    0x20f5d63: call   1f45ed0 <GameCore::AI::Lists::Handler<int>::Handler()@plt>
    0x20f5d68: lea    rdi,[r15+0x1170]
    0x20f5d6f: mov    QWORD PTR [rsp+0x168],rdi
    0x20f5d77: call   1f45ed0 <GameCore::AI::Lists::Handler<int>::Handler()@plt>
    0x20f5d7c: lea    rdi,[r15+0x12c0]
    0x20f5d83: mov    QWORD PTR [rsp+0x160],rdi
    0x20f5d8b: call   1f1c1b0 <GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::Handler()@plt>
    0x20f5d90: lea    rdi,[r15+0x1450]
    0x20f5d97: mov    QWORD PTR [rsp+0x158],rdi
    0x20f5d9f: call   1ecbfd0 <GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>::Handler()@plt>
    0x20f5da4: lea    rdi,[r15+0x15a0]
    0x20f5dab: mov    QWORD PTR [rsp+0x150],rdi
    0x20f5db3: call   1f45ed0 <GameCore::AI::Lists::Handler<int>::Handler()@plt>
    0x20f5db8: lea    rdi,[r15+0x16f0]
    0x20f5dbf: mov    QWORD PTR [rsp+0x148],rdi
    0x20f5dc7: call   1ec7b30 <GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::Handler()@plt>
    0x20f5dcc: lea    rdi,[r15+0x18b0]
    0x20f5dd3: mov    QWORD PTR [rsp+0x140],rdi
    0x20f5ddb: call   1f12020 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::Handler()@plt>
    0x20f5de0: lea    rdi,[r15+0x1a00]
    0x20f5de7: mov    QWORD PTR [rsp+0x138],rdi
    0x20f5def: call   1f12020 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::Handler()@plt>
    0x20f5df4: lea    rdi,[r15+0x1b50]
    0x20f5dfb: mov    QWORD PTR [rsp+0x130],rdi
    0x20f5e03: call   1f12020 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::Handler()@plt>
    0x20f5e08: lea    rdi,[r15+0x1ca0]
    0x20f5e0f: mov    QWORD PTR [rsp+0x128],rdi
    0x20f5e17: call   1f12020 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::Handler()@plt>
    0x20f5e1c: lea    rdi,[r15+0x1df0]
    0x20f5e23: mov    QWORD PTR [rsp+0x120],rdi
    0x20f5e2b: call   1f12020 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::Handler()@plt>
    0x20f5e30: mov    QWORD PTR [rsp+0x40],rbp
    0x20f5e35: mov    QWORD PTR [rsp+0x38],r14
    0x20f5e3a: lea    rdi,[r15+0x1f40]
    0x20f5e41: mov    QWORD PTR [rsp+0x118],rdi
    0x20f5e49: call   1f45ed0 <GameCore::AI::Lists::Handler<int>::Handler()@plt>
    0x20f5e4e: lea    rdi,[r15+0x2090]
    0x20f5e55: mov    QWORD PTR [rsp+0x110],rdi
    0x20f5e5d: call   1f45ed0 <GameCore::AI::Lists::Handler<int>::Handler()@plt>
    0x20f5e62: lea    rdi,[r15+0x21e0]
    0x20f5e69: mov    QWORD PTR [rsp+0x108],rdi
    0x20f5e71: call   1f45ed0 <GameCore::AI::Lists::Handler<int>::Handler()@plt>
    0x20f5e76: lea    rdi,[r15+0x2330]
    0x20f5e7d: mov    QWORD PTR [rsp+0x100],rdi
    0x20f5e85: call   1f45ed0 <GameCore::AI::Lists::Handler<int>::Handler()@plt>
    0x20f5e8a: lea    rdi,[r15+0x2480]
    0x20f5e91: mov    QWORD PTR [rsp+0xf8],rdi
    0x20f5e99: call   1f45ed0 <GameCore::AI::Lists::Handler<int>::Handler()@plt>
    0x20f5e9e: lea    rdi,[r15+0x25d0]
    0x20f5ea5: mov    QWORD PTR [rsp+0xf0],rdi
    0x20f5ead: call   1f45ed0 <GameCore::AI::Lists::Handler<int>::Handler()@plt>
    0x20f5eb2: lea    rdi,[r15+0x2720]
    0x20f5eb9: mov    QWORD PTR [rsp+0xe8],rdi
    0x20f5ec1: call   1f45ed0 <GameCore::AI::Lists::Handler<int>::Handler()@plt>
    0x20f5ec6: lea    rdi,[r15+0x2870]
    0x20f5ecd: mov    QWORD PTR [rsp+0xe0],rdi
    0x20f5ed5: call   1f45ed0 <GameCore::AI::Lists::Handler<int>::Handler()@plt>
    0x20f5eda: lea    rdi,[r15+0x29c0]
    0x20f5ee1: mov    QWORD PTR [rsp+0xd8],rdi
    0x20f5ee9: call   1f45ed0 <GameCore::AI::Lists::Handler<int>::Handler()@plt>
    0x20f5eee: lea    rdi,[r15+0x2b10]
    0x20f5ef5: mov    QWORD PTR [rsp+0xd0],rdi
    0x20f5efd: call   1f560d0 <GameCore::AI::Lists::Handler<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Handler()@plt>
    0x20f5f02: lea    rbp,[r15+0x2c48]
    0x20f5f09: lea    r14,[r15+0x2c60]
    0x20f5f10: xor    ebx,ebx
    0x20f5f12: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20f5f20: mov    rdi,r14
    0x20f5f23: call   1ed41f0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20f5f28: add    rbx,0xffffffffffffffe8
    0x20f5f2c: add    r14,0x18
    0x20f5f30: cmp    rbx,0xffffffffffffffa0
    0x20f5f34: jne    20f5f20
    0x20f5f36: lea    r14,[r15+0x2cc0]
    0x20f5f3d: mov    rdi,r14
    0x20f5f40: mov    QWORD PTR [rsp+0xc8],r12
    0x20f5f48: mov    QWORD PTR [rsp+0xc0],r13
    0x20f5f50: call   1ed41f0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20f5f55: lea    rbp,[r15+0x2cd8]
    0x20f5f5c: mov    rdi,rbp
    0x20f5f5f: mov    QWORD PTR [rsp+0xb8],r14
    0x20f5f67: call   1ed41f0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20f5f6c: lea    rbx,[r15+0x2cf0]
    0x20f5f73: mov    rdi,rbx
    0x20f5f76: mov    QWORD PTR [rsp+0xb0],rbp
    0x20f5f7e: call   1ed41f0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20f5f83: lea    rdi,[r15+0x2d08]
    0x20f5f8a: mov    QWORD PTR [rsp+0xa0],rdi
    0x20f5f92: mov    QWORD PTR [rsp+0xa8],rbx
    0x20f5f9a: call   1ed41f0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20f5f9f: lea    rdi,[r15+0x2d20]
    0x20f5fa6: mov    QWORD PTR [rsp+0x98],rdi
    0x20f5fae: call   1ed41f0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20f5fb3: lea    rdi,[r15+0x2d38]
    0x20f5fba: mov    QWORD PTR [rsp+0x90],rdi
    0x20f5fc2: call   1ed41f0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20f5fc7: lea    rdi,[r15+0x2d50]
    0x20f5fce: mov    QWORD PTR [rsp+0x88],rdi
    0x20f5fd6: call   1ed41f0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20f5fdb: lea    rdi,[r15+0x2d68]
    0x20f5fe2: mov    QWORD PTR [rsp+0x80],rdi
    0x20f5fea: call   1ed41f0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20f5fef: lea    rdi,[r15+0x2d80]
    0x20f5ff6: mov    QWORD PTR [rsp+0x78],rdi
    0x20f5ffb: call   1ed41f0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20f6000: lea    rdi,[r15+0x2d98]
    0x20f6007: mov    QWORD PTR [rsp+0x70],rdi
    0x20f600c: call   1ed41f0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20f6011: lea    rdi,[r15+0x2db0]
    0x20f6018: mov    QWORD PTR [rsp+0x68],rdi
    0x20f601d: call   1ed41f0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20f6022: lea    rdi,[r15+0x2dc8]
    0x20f6029: mov    QWORD PTR [rsp+0x60],rdi
    0x20f602e: call   1ed41f0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20f6033: lea    rdi,[r15+0x2de0]
    0x20f603a: mov    QWORD PTR [rsp+0x58],rdi
    0x20f603f: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20f6044: lea    rdi,[r15+0x2df0]
    0x20f604b: mov    QWORD PTR [rsp+0x50],rdi
    0x20f6050: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20f6055: lea    rdi,[r15+0x2e00]
    0x20f605c: mov    QWORD PTR [rsp+0x48],rdi
    0x20f6061: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20f6066: lea    r13,[r15+0x2e10]
    0x20f606d: mov    rdi,r13
    0x20f6070: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20f6075: lea    r12,[r15+0x2e20]
    0x20f607c: mov    rdi,r12
    0x20f607f: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20f6084: lea    rbp,[r15+0x2e30]
    0x20f608b: mov    rdi,rbp
    0x20f608e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20f6093: lea    r14,[r15+0x2e40]
    0x20f609a: mov    rdi,r14
    0x20f609d: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20f60a2: lea    rbx,[r15+0x2e50]
    0x20f60a9: mov    rdi,rbx
    0x20f60ac: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20f60b1: lea    rdi,[r15+0x2e60]
    0x20f60b8: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20f60bd: mov    DWORD PTR [r15+0x2e70],0x0
    0x20f60c8: mov    WORD PTR [r15+0x2e74],0x0
    0x20f60d2: mov    rax,QWORD PTR [rip+0x1a17b57]        # 3b0dc30 <GameCore::AI::GlobalAi::s_barbarianLeader-0xf2028>
    0x20f60d9: mov    DWORD PTR [rax],0xffffffff
    0x20f60df: add    rsp,0x228
    0x20f60e6: pop    rbx
    0x20f60e7: pop    r12
    0x20f60e9: pop    r13
    0x20f60eb: pop    r14
    0x20f60ed: pop    r15
    0x20f60ef: pop    rbp
    0x20f60f0: ret
    0x20f60f1: mov    QWORD PTR [rsp],rax
    0x20f60f5: mov    rdi,rbx
    0x20f60f8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f60fd: jmp    20f6103
    0x20f60ff: mov    QWORD PTR [rsp],rax
    0x20f6103: mov    rdi,r14
    0x20f6106: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f610b: jmp    20f6111
    0x20f610d: mov    QWORD PTR [rsp],rax
    0x20f6111: mov    rdi,rbp
    0x20f6114: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f6119: jmp    20f611f
    0x20f611b: mov    QWORD PTR [rsp],rax
    0x20f611f: mov    rdi,r12
    0x20f6122: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f6127: jmp    20f612d
    0x20f6129: mov    QWORD PTR [rsp],rax
    0x20f612d: mov    rdi,r13
    0x20f6130: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f6135: mov    rdi,QWORD PTR [rsp+0x48]
    0x20f613a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f613f: mov    rdi,QWORD PTR [rsp+0x50]
    0x20f6144: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f6149: mov    rdi,QWORD PTR [rsp+0x58]
    0x20f614e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f6153: mov    rdi,QWORD PTR [rsp+0x60]
    0x20f6158: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f615d: mov    rdi,QWORD PTR [rsp+0x68]
    0x20f6162: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f6167: mov    rdi,QWORD PTR [rsp+0x70]
    0x20f616c: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f6171: mov    rdi,QWORD PTR [rsp+0x78]
    0x20f6176: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f617b: mov    rdi,QWORD PTR [rsp+0x80]
    0x20f6183: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f6188: mov    rdi,QWORD PTR [rsp+0x88]
    0x20f6190: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f6195: mov    rdi,QWORD PTR [rsp+0x90]
    0x20f619d: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f61a2: mov    rdi,QWORD PTR [rsp+0x98]
    0x20f61aa: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f61af: mov    rdi,QWORD PTR [rsp+0xa0]
    0x20f61b7: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f61bc: mov    rdi,QWORD PTR [rsp+0xa8]
    0x20f61c4: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f61c9: mov    rdi,QWORD PTR [rsp+0xb0]
    0x20f61d1: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f61d6: mov    rdi,QWORD PTR [rsp+0xb8]
    0x20f61de: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f61e3: lea    rbx,[r15+0x2ca8]
    0x20f61ea: mov    rbp,0xffffffffffffffa0
    0x20f61f1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20f6200: mov    rdi,rbx
    0x20f6203: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f6208: add    rbx,0xffffffffffffffe8
    0x20f620c: add    rbp,0x18
    0x20f6210: jne    20f6200
    0x20f6212: mov    r12,QWORD PTR [rsp+0xc8]
    0x20f621a: mov    r13,QWORD PTR [rsp+0xc0]
    0x20f6222: mov    r14,QWORD PTR [rsp+0x38]
    0x20f6227: jmp    20f64b2
    0x20f622c: mov    QWORD PTR [rsp],rax
    0x20f6230: jmp    20f6135
    0x20f6235: mov    QWORD PTR [rsp],rax
    0x20f6239: jmp    20f613f
    0x20f623e: mov    QWORD PTR [rsp],rax
    0x20f6242: jmp    20f6149
    0x20f6247: mov    QWORD PTR [rsp],rax
    0x20f624b: jmp    20f6153
    0x20f6250: mov    QWORD PTR [rsp],rax
    0x20f6254: jmp    20f615d
    0x20f6259: mov    QWORD PTR [rsp],rax
    0x20f625d: jmp    20f6167
    0x20f6262: mov    QWORD PTR [rsp],rax
    0x20f6266: jmp    20f6171
    0x20f626b: mov    QWORD PTR [rsp],rax
    0x20f626f: jmp    20f617b
    0x20f6274: mov    QWORD PTR [rsp],rax
    0x20f6278: jmp    20f6188
    0x20f627d: mov    QWORD PTR [rsp],rax
    0x20f6281: jmp    20f6195
    0x20f6286: mov    QWORD PTR [rsp],rax
    0x20f628a: jmp    20f61a2
    0x20f628f: mov    QWORD PTR [rsp],rax
    0x20f6293: jmp    20f61af
    0x20f6298: mov    QWORD PTR [rsp],rax
    0x20f629c: jmp    20f61bc
    0x20f62a1: mov    QWORD PTR [rsp],rax
    0x20f62a5: jmp    20f61c9
    0x20f62aa: mov    QWORD PTR [rsp],rax
    0x20f62ae: jmp    20f61d6
    0x20f62b3: mov    QWORD PTR [rsp],rax
    0x20f62b7: jmp    20f61e3
    0x20f62bc: mov    QWORD PTR [rsp],rax
    0x20f62c0: mov    r14,QWORD PTR [rsp+0x38]
    0x20f62c5: jmp    20f64bf
    0x20f62ca: mov    QWORD PTR [rsp],rax
    0x20f62ce: mov    rbx,QWORD PTR [rsp+0x8]
    0x20f62d3: jmp    20f654b
    0x20f62d8: mov    QWORD PTR [rsp],rax
    0x20f62dc: mov    rbx,QWORD PTR [rsp+0x8]
    0x20f62e1: jmp    20f6558
    0x20f62e6: mov    QWORD PTR [rsp],rax
    0x20f62ea: mov    rbx,QWORD PTR [rsp+0x8]
    0x20f62ef: jmp    20f6565
    0x20f62f4: mov    QWORD PTR [rsp],rax
    0x20f62f8: mov    rbx,QWORD PTR [rsp+0x8]
    0x20f62fd: jmp    20f6572
    0x20f6302: mov    QWORD PTR [rsp],rax
    0x20f6306: mov    rbx,QWORD PTR [rsp+0x8]
    0x20f630b: jmp    20f657f
    0x20f6310: mov    QWORD PTR [rsp],rax
    0x20f6314: mov    rbx,QWORD PTR [rsp+0x8]
    0x20f6319: jmp    20f658c
    0x20f631e: mov    QWORD PTR [rsp],rax
    0x20f6322: mov    rbx,QWORD PTR [rsp+0x8]
    0x20f6327: jmp    20f65b3
    0x20f632c: mov    QWORD PTR [rsp],rax
    0x20f6330: mov    rbx,QWORD PTR [rsp+0x8]
    0x20f6335: jmp    20f65e7
    0x20f633a: mov    QWORD PTR [rsp],rax
    0x20f633e: mov    rbx,QWORD PTR [rsp+0x8]
    0x20f6343: jmp    20f665c
    0x20f6348: mov    QWORD PTR [rsp],rax
    0x20f634c: jmp    20f6664
    0x20f6351: mov    QWORD PTR [rsp],rax
    0x20f6355: jmp    20f6698
    0x20f635a: mov    QWORD PTR [rsp],rax
    0x20f635e: jmp    20f66ad
    0x20f6363: mov    QWORD PTR [rsp],rax
    0x20f6367: jmp    20f66ba
    0x20f636c: mov    QWORD PTR [rsp],rax
    0x20f6370: jmp    20f66c7
    0x20f6375: mov    QWORD PTR [rsp],rax
    0x20f6379: jmp    20f66d4
    0x20f637e: mov    QWORD PTR [rsp],rax
    0x20f6382: jmp    20f66e1
    0x20f6387: mov    QWORD PTR [rsp],rax
    0x20f638b: jmp    20f66ee
    0x20f6390: mov    QWORD PTR [rsp],rax
    0x20f6394: lea    rdi,[rsp+0x18]
    0x20f6399: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20f639e: jmp    20f66fb
    0x20f63a3: mov    QWORD PTR [rsp],rax
    0x20f63a7: jmp    20f66fb
    0x20f63ac: mov    QWORD PTR [rsp],rax
    0x20f63b0: lea    rdi,[rsp+0x18]
    0x20f63b5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20f63ba: jmp    20f6708
    0x20f63bf: mov    QWORD PTR [rsp],rax
    0x20f63c3: jmp    20f6708
    0x20f63c8: mov    QWORD PTR [rsp],rax
    0x20f63cc: lea    rdi,[rsp+0x18]
    0x20f63d1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20f63d6: jmp    20f6715
    0x20f63db: mov    QWORD PTR [rsp],rax
    0x20f63df: jmp    20f6715
    0x20f63e4: mov    QWORD PTR [rsp],rax
    0x20f63e8: jmp    20f671d
    0x20f63ed: mov    rbx,rax
    0x20f63f0: lea    rdi,[rsp+0x18]
    0x20f63f5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20f63fa: jmp    20f6729
    0x20f63ff: mov    rbx,rax
    0x20f6402: jmp    20f6729
    0x20f6407: mov    rbx,rax
    0x20f640a: lea    rdi,[rsp+0x18]
    0x20f640f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20f6414: jmp    20f6731
    0x20f6419: mov    rbx,rax
    0x20f641c: jmp    20f6731
    0x20f6421: mov    rbx,rax
    0x20f6424: lea    rdi,[rsp+0x18]
    0x20f6429: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20f642e: jmp    20f6739
    0x20f6433: mov    rbx,rax
    0x20f6436: jmp    20f6739
    0x20f643b: mov    rbx,rax
    0x20f643e: lea    rdi,[rsp+0x18]
    0x20f6443: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20f6448: jmp    20f6741
    0x20f644d: mov    rbx,rax
    0x20f6450: jmp    20f6741
    0x20f6455: mov    QWORD PTR [rsp],rax
    0x20f6459: lea    rdi,[rsp+0x18]
    0x20f645e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20f6463: jmp    20f671d
    0x20f6468: mov    rbx,rax
    0x20f646b: lea    rdi,[rsp+0x18]
    0x20f6470: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20f6475: mov    rdi,rbx
    0x20f6478: call   1f76d40 <_Unwind_Resume@plt>
    0x20f647d: mov    QWORD PTR [rsp],rax
    0x20f6481: test   rbx,rbx
    0x20f6484: je     20f6222
    0x20f648a: sub    rbp,rbx
    0x20f648d: mov    r14,QWORD PTR [rsp+0x38]
    0x20f6492: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20f64a0: mov    rdi,rbp
    0x20f64a3: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f64a8: add    rbp,0xffffffffffffffe8
    0x20f64ac: add    rbx,0x18
    0x20f64b0: jne    20f64a0
    0x20f64b2: mov    rdi,QWORD PTR [rsp+0xd0]
    0x20f64ba: call   1e6ed20 <GameCore::AI::Lists::Handler<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Handler()@plt>
    0x20f64bf: mov    rbp,QWORD PTR [rsp+0x40]
    0x20f64c4: mov    rbx,QWORD PTR [rsp+0x8]
    0x20f64c9: mov    rdi,QWORD PTR [rsp+0xd8]
    0x20f64d1: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f64d6: mov    rdi,QWORD PTR [rsp+0xe0]
    0x20f64de: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f64e3: mov    rdi,QWORD PTR [rsp+0xe8]
    0x20f64eb: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f64f0: mov    rdi,QWORD PTR [rsp+0xf0]
    0x20f64f8: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f64fd: mov    rdi,QWORD PTR [rsp+0xf8]
    0x20f6505: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f650a: mov    rdi,QWORD PTR [rsp+0x100]
    0x20f6512: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f6517: mov    rdi,QWORD PTR [rsp+0x108]
    0x20f651f: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f6524: mov    rdi,QWORD PTR [rsp+0x110]
    0x20f652c: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f6531: mov    rdi,QWORD PTR [rsp+0x118]
    0x20f6539: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f653e: mov    rdi,QWORD PTR [rsp+0x120]
    0x20f6546: call   1e8f520 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::~Handler()@plt>
    0x20f654b: mov    rdi,QWORD PTR [rsp+0x128]
    0x20f6553: call   1e8f520 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::~Handler()@plt>
    0x20f6558: mov    rdi,QWORD PTR [rsp+0x130]
    0x20f6560: call   1e8f520 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::~Handler()@plt>
    0x20f6565: mov    rdi,QWORD PTR [rsp+0x138]
    0x20f656d: call   1e8f520 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::~Handler()@plt>
    0x20f6572: mov    rdi,QWORD PTR [rsp+0x140]
    0x20f657a: call   1e8f520 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::~Handler()@plt>
    0x20f657f: mov    rdi,QWORD PTR [rsp+0x148]
    0x20f6587: call   1eb2000 <GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::~Handler()@plt>
    0x20f658c: mov    rdi,QWORD PTR [rsp+0x150]
    0x20f6594: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f6599: mov    rdi,QWORD PTR [rsp+0x158]
    0x20f65a1: call   1e74830 <GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>::~Handler()@plt>
    0x20f65a6: mov    rdi,QWORD PTR [rsp+0x160]
    0x20f65ae: call   1ec2180 <GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::~Handler()@plt>
    0x20f65b3: mov    rdi,QWORD PTR [rsp+0x168]
    0x20f65bb: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f65c0: mov    rdi,QWORD PTR [rsp+0x170]
    0x20f65c8: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f65cd: mov    rdi,QWORD PTR [rsp+0x178]
    0x20f65d5: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f65da: mov    rdi,QWORD PTR [rsp+0x180]
    0x20f65e2: call   1e5c7c0 <GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::~Handler()@plt>
    0x20f65e7: mov    rdi,QWORD PTR [rsp+0x188]
    0x20f65ef: call   1ee7c20 <GameCore::AI::Lists::Handler<bool>::~Handler()@plt>
    0x20f65f4: mov    rdi,QWORD PTR [rsp+0x190]
    0x20f65fc: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f6601: mov    rdi,QWORD PTR [rsp+0x198]
    0x20f6609: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f660e: mov    rdi,QWORD PTR [rsp+0x1a0]
    0x20f6616: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f661b: mov    rdi,QWORD PTR [rsp+0x1a8]
    0x20f6623: call   1ee7c20 <GameCore::AI::Lists::Handler<bool>::~Handler()@plt>
    0x20f6628: mov    rdi,QWORD PTR [rsp+0x1b0]
    0x20f6630: call   1ee7c20 <GameCore::AI::Lists::Handler<bool>::~Handler()@plt>
    0x20f6635: mov    rdi,QWORD PTR [rsp+0x1b8]
    0x20f663d: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f6642: mov    rdi,QWORD PTR [rsp+0x1c0]
    0x20f664a: call   1e11760 <Platform::JobSet::~JobSet()@plt>
    0x20f664f: mov    rdi,QWORD PTR [rsp+0x1c8]
    0x20f6657: call   1e11ec0 <GameCore::AI::ReligiousManager::~ReligiousManager()@plt>
    0x20f665c: mov    rdi,rbx
    0x20f665f: call   1fb2c60 <GameCore::AI::EspionageManager::~EspionageManager()@plt>
    0x20f6664: mov    rbx,QWORD PTR [r15+0x3e0]
    0x20f666b: mov    QWORD PTR [r15+0x3e0],0x0
    0x20f6676: test   rbx,rbx
    0x20f6679: je     20f668b
    0x20f667b: mov    rdi,rbx
    0x20f667e: call   1f94ad0 <GameCore::AI::DiplomaticActionEvaluators::~DiplomaticActionEvaluators()@plt>
    0x20f6683: mov    rdi,rbx
    0x20f6686: call   1e79f60 <operator delete(void*)@plt>
    0x20f668b: mov    rdi,QWORD PTR [rsp+0x1d0]
    0x20f6693: call   1e0de90 <GameCore::AI::VictorySupportFunctions::~VictorySupportFunctions()@plt>
    0x20f6698: mov    rdi,QWORD PTR [rsp+0x1e0]
    0x20f66a0: call   1ed97b0 <GameCore::AI::Operation::OperationConditionFunctions::~OperationConditionFunctions()@plt>
    0x20f66a5: mov    rbx,QWORD PTR [rsp+0x1d8]
    0x20f66ad: mov    rdi,QWORD PTR [rsp+0x1e8]
    0x20f66b5: call   1f81a70 <GameCore::AI::CongressSupport::~CongressSupport()@plt>
    0x20f66ba: mov    rdi,QWORD PTR [rsp+0x1f0]
    0x20f66c2: call   1e21d00 <GameCore::AI::DiplomaticSupport::~DiplomaticSupport()@plt>
    0x20f66c7: mov    rdi,QWORD PTR [rsp+0x1f8]
    0x20f66cf: call   1ec9330 <GameCore::AI::BoostSupportFunctions::~BoostSupportFunctions()@plt>
    0x20f66d4: mov    rdi,QWORD PTR [rsp+0x200]
    0x20f66dc: call   1f19e50 <GameCore::AI::GameEffectAnalyzer::~GameEffectAnalyzer()@plt>
    0x20f66e1: mov    rdi,QWORD PTR [rsp+0x208]
    0x20f66e9: call   1ecc240 <GameCore::AI::UnitEfficiencyManager::~UnitEfficiencyManager()@plt>
    0x20f66ee: mov    rdi,QWORD PTR [rsp+0x210]
    0x20f66f6: call   1f65e60 <FAutoVariable<GameCore::AI::Control::Factory, GameCore::AI::GlobalAi>::~FAutoVariable()@plt>
    0x20f66fb: mov    rdi,QWORD PTR [rsp+0x218]
    0x20f6703: call   1f8bdc0 <FAutoVariable<GameCore::AI::MayhemTracker, GameCore::AI::GlobalAi>::~FAutoVariable()@plt>
    0x20f6708: mov    rdi,QWORD PTR [rsp+0x220]
    0x20f6710: call   1f508d0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::~FAutoVariable()@plt>
    0x20f6715: mov    rdi,rbx
    0x20f6718: call   1e1b1b0 <FAutoVariable<FixedPointT<8u>, GameCore::AI::GlobalAi>::~FAutoVariable()@plt>
    0x20f671d: mov    rdi,rbp
    0x20f6720: call   1f4cc50 <FAutoVariable<int, GameCore::AI::GlobalAi>::~FAutoVariable()@plt>
    0x20f6725: mov    rbx,QWORD PTR [rsp]
    0x20f6729: mov    rdi,r14
    0x20f672c: call   1e2f080 <FAutoVariable<unsigned int, GameCore::AI::GlobalAi>::~FAutoVariable()@plt>
    0x20f6731: mov    rdi,r13
    0x20f6734: call   1e46730 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::~FAutoVariable()@plt>
    0x20f6739: mov    rdi,r12
    0x20f673c: call   1e46730 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::~FAutoVariable()@plt>
    0x20f6741: mov    rdi,r15
    0x20f6744: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x20f6749: mov    rdi,rbx
    0x20f674c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f59a0";
}
// XP2 pending 0x20f6760
c6::GlobalAi::~GlobalAi() {
    /* XP2 assembly
    0x20f6760: push   r15
    0x20f6762: push   r14
    0x20f6764: push   rbx
    0x20f6765: mov    r14,rdi
    0x20f6768: lea    rdi,[r14+0x2e60]
    0x20f676f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f6774: lea    rdi,[r14+0x2e50]
    0x20f677b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f6780: lea    rdi,[r14+0x2e40]
    0x20f6787: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f678c: lea    rdi,[r14+0x2e30]
    0x20f6793: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f6798: lea    rdi,[r14+0x2e20]
    0x20f679f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f67a4: lea    rdi,[r14+0x2e10]
    0x20f67ab: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f67b0: lea    rdi,[r14+0x2e00]
    0x20f67b7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f67bc: lea    rdi,[r14+0x2df0]
    0x20f67c3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f67c8: lea    rdi,[r14+0x2de0]
    0x20f67cf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f67d4: lea    rdi,[r14+0x2dc8]
    0x20f67db: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f67e0: lea    rdi,[r14+0x2db0]
    0x20f67e7: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f67ec: lea    rdi,[r14+0x2d98]
    0x20f67f3: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f67f8: lea    rdi,[r14+0x2d80]
    0x20f67ff: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f6804: lea    rdi,[r14+0x2d68]
    0x20f680b: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f6810: lea    rdi,[r14+0x2d50]
    0x20f6817: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f681c: lea    rdi,[r14+0x2d38]
    0x20f6823: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f6828: lea    rdi,[r14+0x2d20]
    0x20f682f: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f6834: lea    rdi,[r14+0x2d08]
    0x20f683b: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f6840: lea    rdi,[r14+0x2cf0]
    0x20f6847: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f684c: lea    rdi,[r14+0x2cd8]
    0x20f6853: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f6858: lea    rdi,[r14+0x2cc0]
    0x20f685f: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f6864: lea    rbx,[r14+0x2ca8]
    0x20f686b: mov    r15,0xffffffffffffffa0
    0x20f6872: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20f6880: mov    rdi,rbx
    0x20f6883: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f6888: add    rbx,0xffffffffffffffe8
    0x20f688c: add    r15,0x18
    0x20f6890: jne    20f6880
    0x20f6892: lea    rdi,[r14+0x2b10]
    0x20f6899: call   1e6ed20 <GameCore::AI::Lists::Handler<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Handler()@plt>
    0x20f689e: lea    rdi,[r14+0x29c0]
    0x20f68a5: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f68aa: lea    rdi,[r14+0x2870]
    0x20f68b1: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f68b6: lea    rdi,[r14+0x2720]
    0x20f68bd: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f68c2: lea    rdi,[r14+0x25d0]
    0x20f68c9: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f68ce: lea    rdi,[r14+0x2480]
    0x20f68d5: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f68da: lea    rdi,[r14+0x2330]
    0x20f68e1: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f68e6: lea    rdi,[r14+0x21e0]
    0x20f68ed: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f68f2: lea    rdi,[r14+0x2090]
    0x20f68f9: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f68fe: lea    rdi,[r14+0x1f40]
    0x20f6905: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f690a: lea    rdi,[r14+0x1df0]
    0x20f6911: call   1e8f520 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::~Handler()@plt>
    0x20f6916: lea    rdi,[r14+0x1ca0]
    0x20f691d: call   1e8f520 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::~Handler()@plt>
    0x20f6922: lea    rdi,[r14+0x1b50]
    0x20f6929: call   1e8f520 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::~Handler()@plt>
    0x20f692e: lea    rdi,[r14+0x1a00]
    0x20f6935: call   1e8f520 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::~Handler()@plt>
    0x20f693a: lea    rdi,[r14+0x18b0]
    0x20f6941: call   1e8f520 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::~Handler()@plt>
    0x20f6946: lea    rdi,[r14+0x16f0]
    0x20f694d: call   1eb2000 <GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::~Handler()@plt>
    0x20f6952: lea    rdi,[r14+0x15a0]
    0x20f6959: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f695e: lea    rdi,[r14+0x1450]
    0x20f6965: call   1e74830 <GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>::~Handler()@plt>
    0x20f696a: lea    rdi,[r14+0x12c0]
    0x20f6971: call   1ec2180 <GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::~Handler()@plt>
    0x20f6976: lea    rdi,[r14+0x1170]
    0x20f697d: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f6982: lea    rdi,[r14+0x1020]
    0x20f6989: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f698e: lea    rdi,[r14+0xed0]
    0x20f6995: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f699a: lea    rdi,[r14+0xd70]
    0x20f69a1: call   1e5c7c0 <GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::~Handler()@plt>
    0x20f69a6: lea    rdi,[r14+0xc20]
    0x20f69ad: call   1ee7c20 <GameCore::AI::Lists::Handler<bool>::~Handler()@plt>
    0x20f69b2: lea    rdi,[r14+0xad0]
    0x20f69b9: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f69be: lea    rdi,[r14+0x980]
    0x20f69c5: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f69ca: lea    rdi,[r14+0x830]
    0x20f69d1: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f69d6: lea    rdi,[r14+0x6e0]
    0x20f69dd: call   1ee7c20 <GameCore::AI::Lists::Handler<bool>::~Handler()@plt>
    0x20f69e2: lea    rdi,[r14+0x590]
    0x20f69e9: call   1ee7c20 <GameCore::AI::Lists::Handler<bool>::~Handler()@plt>
    0x20f69ee: lea    rdi,[r14+0x440]
    0x20f69f5: call   1eb2800 <GameCore::AI::Lists::Handler<int>::~Handler()@plt>
    0x20f69fa: lea    rdi,[r14+0x428]
    0x20f6a01: call   1e11760 <Platform::JobSet::~JobSet()@plt>
    0x20f6a06: lea    rdi,[r14+0x408]
    0x20f6a0d: call   1e11ec0 <GameCore::AI::ReligiousManager::~ReligiousManager()@plt>
    0x20f6a12: lea    rdi,[r14+0x3e8]
    0x20f6a19: call   1fb2c60 <GameCore::AI::EspionageManager::~EspionageManager()@plt>
    0x20f6a1e: mov    rbx,QWORD PTR [r14+0x3e0]
    0x20f6a25: mov    QWORD PTR [r14+0x3e0],0x0
    0x20f6a30: test   rbx,rbx
    0x20f6a33: je     20f6a45
    0x20f6a35: mov    rdi,rbx
    0x20f6a38: call   1f94ad0 <GameCore::AI::DiplomaticActionEvaluators::~DiplomaticActionEvaluators()@plt>
    0x20f6a3d: mov    rdi,rbx
    0x20f6a40: call   1e79f60 <operator delete(void*)@plt>
    0x20f6a45: lea    rdi,[r14+0x3b8]
    0x20f6a4c: call   1e0de90 <GameCore::AI::VictorySupportFunctions::~VictorySupportFunctions()@plt>
    0x20f6a51: lea    rdi,[r14+0x390]
    0x20f6a58: call   1ed97b0 <GameCore::AI::Operation::OperationConditionFunctions::~OperationConditionFunctions()@plt>
    0x20f6a5d: lea    rdi,[r14+0x368]
    0x20f6a64: call   1f81a70 <GameCore::AI::CongressSupport::~CongressSupport()@plt>
    0x20f6a69: lea    rdi,[r14+0x318]
    0x20f6a70: call   1e21d00 <GameCore::AI::DiplomaticSupport::~DiplomaticSupport()@plt>
    0x20f6a75: lea    rdi,[r14+0x2f0]
    0x20f6a7c: call   1ec9330 <GameCore::AI::BoostSupportFunctions::~BoostSupportFunctions()@plt>
    0x20f6a81: lea    rdi,[r14+0x1d0]
    0x20f6a88: call   1f19e50 <GameCore::AI::GameEffectAnalyzer::~GameEffectAnalyzer()@plt>
    0x20f6a8d: lea    rdi,[r14+0x188]
    0x20f6a94: call   1ecc240 <GameCore::AI::UnitEfficiencyManager::~UnitEfficiencyManager()@plt>
    0x20f6a99: lea    rdi,[r14+0x170]
    0x20f6aa0: call   1f65e60 <FAutoVariable<GameCore::AI::Control::Factory, GameCore::AI::GlobalAi>::~FAutoVariable()@plt>
    0x20f6aa5: lea    rdi,[r14+0x158]
    0x20f6aac: call   1f8bdc0 <FAutoVariable<GameCore::AI::MayhemTracker, GameCore::AI::GlobalAi>::~FAutoVariable()@plt>
    0x20f6ab1: lea    rdi,[r14+0x130]
    0x20f6ab8: call   1f508d0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::~FAutoVariable()@plt>
    0x20f6abd: lea    rdi,[r14+0x118]
    0x20f6ac4: call   1e1b1b0 <FAutoVariable<FixedPointT<8u>, GameCore::AI::GlobalAi>::~FAutoVariable()@plt>
    0x20f6ac9: lea    rdi,[r14+0x100]
    0x20f6ad0: call   1f4cc50 <FAutoVariable<int, GameCore::AI::GlobalAi>::~FAutoVariable()@plt>
    0x20f6ad5: lea    rdi,[r14+0xe8]
    0x20f6adc: call   1e2f080 <FAutoVariable<unsigned int, GameCore::AI::GlobalAi>::~FAutoVariable()@plt>
    0x20f6ae1: lea    rdi,[r14+0xc0]
    0x20f6ae8: call   1e46730 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::~FAutoVariable()@plt>
    0x20f6aed: lea    rdi,[r14+0x98]
    0x20f6af4: call   1e46730 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::~FAutoVariable()@plt>
    0x20f6af9: mov    rdi,r14
    0x20f6afc: pop    rbx
    0x20f6afd: pop    r14
    0x20f6aff: pop    r15
    0x20f6b01: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    throw "TODO: reconstruct 0x20f6760";
}
// XP2 pending 0x20f6b10
void c6::GlobalAi::Initialize() {
    /* XP2 assembly
    0x20f6b10: push   rbp
    0x20f6b11: push   r15
    0x20f6b13: push   r14
    0x20f6b15: push   r12
    0x20f6b17: push   rbx
    0x20f6b18: sub    rsp,0x500
    0x20f6b1f: mov    r15,rdi
    0x20f6b22: mov    DWORD PTR [r15+0x2e70],0x1
    0x20f6b2d: mov    rax,QWORD PTR [rip+0x1a170fc]        # 3b0dc30 <GameCore::AI::GlobalAi::s_barbarianLeader-0xf2028>
    0x20f6b34: mov    DWORD PTR [rax],0xffffffff
    0x20f6b3a: call   1f1e040 <GameCore::AI::InitializeIndices()@plt>
    0x20f6b3f: call   1ee1e00 <GameCore::AI::BehaviorTree::InitializeBehaviorTreeNodeIndices()@plt>
    0x20f6b44: call   1f7ad50 <GameCore::AI::Operation::OperationEvaluator::StartupGame()@plt>
    0x20f6b49: call   1e61b80 <Platform::JobManager::CreateJobList()@plt>
    0x20f6b4e: mov    QWORD PTR [r15+0x438],rax
    0x20f6b55: lea    rdi,[r15+0x170]
    0x20f6b5c: call   1e8a5c0 <FAutoVariable<GameCore::AI::Control::Factory, GameCore::AI::GlobalAi>::edit()@plt>
    0x20f6b61: mov    rdi,rax
    0x20f6b64: call   1e15100 <GameCore::AI::Control::Factory::Initialize()@plt>
    0x20f6b69: lea    rdi,[r15+0x188]
    0x20f6b70: call   1e86c70 <GameCore::AI::UnitEfficiencyManager::Initialize()@plt>
    0x20f6b75: lea    rdi,[r15+0x2f0]
    0x20f6b7c: call   1ee55a0 <GameCore::AI::BoostSupportFunctions::Initialize()@plt>
    0x20f6b81: lea    rdi,[r15+0x368]
    0x20f6b88: call   1eca720 <GameCore::AI::CongressSupport::Initialize()@plt>
    0x20f6b8d: lea    rdi,[r15+0x318]
    0x20f6b94: call   1e47940 <GameCore::AI::DiplomaticSupport::Initialize()@plt>
    0x20f6b99: lea    rdi,[r15+0x390]
    0x20f6ba0: call   1ed0670 <GameCore::AI::Operation::OperationConditionFunctions::Initialize()@plt>
    0x20f6ba5: lea    rdi,[r15+0x3b8]
    0x20f6bac: call   1e1bae0 <GameCore::AI::VictorySupportFunctions::Initialize()@plt>
    0x20f6bb1: lea    rdi,[r15+0x158]
    0x20f6bb8: call   1e81460 <FAutoVariable<GameCore::AI::MayhemTracker, GameCore::AI::GlobalAi>::edit()@plt>
    0x20f6bbd: mov    rdi,rax
    0x20f6bc0: call   1f36620 <GameCore::AI::MayhemTracker::Reset(GameCore::AI::GlobalAi&)@plt>
    0x20f6bc5: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f6bca: mov    ebp,eax
    0x20f6bcc: lea    rdx,[rip+0xd20156]        # 2e16d29 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x2b9>
    0x20f6bd3: mov    edi,0xe8
    0x20f6bd8: mov    ecx,0x216
    0x20f6bdd: mov    r8d,0x33
    0x20f6be3: xor    r9d,r9d
    0x20f6be6: mov    esi,ebp
    0x20f6be8: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f6bed: mov    rbx,rax
    0x20f6bf0: mov    rdi,rbx
    0x20f6bf3: call   1ee28c0 <GameCore::AI::DiplomaticActionEvaluators::DiplomaticActionEvaluators()@plt>
    0x20f6bf8: mov    rbp,QWORD PTR [r15+0x3e0]
    0x20f6bff: mov    QWORD PTR [r15+0x3e0],rbx
    0x20f6c06: test   rbp,rbp
    0x20f6c09: je     20f6c1b
    0x20f6c0b: mov    rdi,rbp
    0x20f6c0e: call   1f94ad0 <GameCore::AI::DiplomaticActionEvaluators::~DiplomaticActionEvaluators()@plt>
    0x20f6c13: mov    rdi,rbp
    0x20f6c16: call   1e79f60 <operator delete(void*)@plt>
    0x20f6c1b: mov    rdi,QWORD PTR [r15+0x3e0]
    0x20f6c22: call   1ebfd10 <GameCore::AI::DiplomaticActionEvaluators::Initialize()@plt>
    0x20f6c27: mov    DWORD PTR [rsp+0x20],0x0
    0x20f6c2f: lea    rdi,[r15+0x100]
    0x20f6c36: lea    rsi,[rsp+0x20]
    0x20f6c3b: call   1e8d600 <FAutoVariable<int, GameCore::AI::GlobalAi>::operator=(int&&)@plt>
    0x20f6c40: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x20f6c45: mov    rbx,rax
    0x20f6c48: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f6c4d: mov    rdi,rax
    0x20f6c50: call   1e81d10 <GameCore::Game::GlobalParameters::AI_DISCOUNT_RATE() const@plt>
    0x20f6c55: lea    rbp,[rsp+0xa8]
    0x20f6c5d: mov    rdi,rbp
    0x20f6c60: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20f6c65: lea    r14,[rsp+0x20]
    0x20f6c6a: mov    rdi,r14
    0x20f6c6d: mov    rsi,rbx
    0x20f6c70: mov    rdx,rbp
    0x20f6c73: call   1e93e50 <GameCore::Rules::Economic::Instance::AdjustForGameSpeedInverted(FixedPointT<8u>)@plt>
    0x20f6c78: lea    rdi,[r15+0x118]
    0x20f6c7f: mov    rsi,r14
    0x20f6c82: call   1eb19b0 <FAutoVariable<FixedPointT<8u>, GameCore::AI::GlobalAi>::operator=(FixedPointT<8u>&&)@plt>
    0x20f6c87: lea    rbx,[r15+0x130]
    0x20f6c8e: mov    rdi,rbx
    0x20f6c91: call   1f3a300 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20f6c96: mov    DWORD PTR [rsp+0x20],0x0
    0x20f6c9e: lea    rdx,[rsp+0x20]
    0x20f6ca3: mov    esi,0x4
    0x20f6ca8: mov    rdi,rax
    0x20f6cab: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x20f6cb0: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x20f6cb5: mov    esi,0x32
    0x20f6cba: mov    rdi,rax
    0x20f6cbd: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x20f6cc2: mov    ebp,eax
    0x20f6cc4: mov    rdi,rbx
    0x20f6cc7: call   1f3a300 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20f6ccc: xor    esi,esi
    0x20f6cce: mov    rdi,rax
    0x20f6cd1: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20f6cd6: mov    DWORD PTR [rax],ebp
    0x20f6cd8: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x20f6cdd: mov    esi,0x64
    0x20f6ce2: mov    rdi,rax
    0x20f6ce5: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x20f6cea: mov    ebp,eax
    0x20f6cec: mov    rdi,rbx
    0x20f6cef: call   1f3a300 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20f6cf4: mov    esi,0x1
    0x20f6cf9: mov    rdi,rax
    0x20f6cfc: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20f6d01: mov    DWORD PTR [rax],ebp
    0x20f6d03: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x20f6d08: mov    esi,0xc8
    0x20f6d0d: mov    rdi,rax
    0x20f6d10: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x20f6d15: mov    ebp,eax
    0x20f6d17: mov    rdi,rbx
    0x20f6d1a: call   1f3a300 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20f6d1f: mov    esi,0x2
    0x20f6d24: mov    rdi,rax
    0x20f6d27: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20f6d2c: mov    DWORD PTR [rax],ebp
    0x20f6d2e: mov    rdi,rbx
    0x20f6d31: call   1f3a300 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20f6d36: mov    esi,0x3
    0x20f6d3b: mov    rdi,rax
    0x20f6d3e: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20f6d43: mov    DWORD PTR [rax],0x32
    0x20f6d49: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20f6d4e: mov    rdi,rax
    0x20f6d51: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x20f6d56: mov    ebx,eax
    0x20f6d58: lea    rdi,[r15+0x98]
    0x20f6d5f: call   1f60ad0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20f6d64: mov    rbp,rax
    0x20f6d67: lea    r14,[rsp+0x20]
    0x20f6d6c: xorps  xmm0,xmm0
    0x20f6d6f: mov    rdi,r14
    0x20f6d72: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20f6d77: mov    rdi,rbp
    0x20f6d7a: mov    esi,ebx
    0x20f6d7c: mov    rdx,r14
    0x20f6d7f: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x20f6d84: lea    rdi,[r15+0xc0]
    0x20f6d8b: call   1f60ad0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20f6d90: mov    rbp,rax
    0x20f6d93: lea    r14,[rsp+0x20]
    0x20f6d98: xorps  xmm0,xmm0
    0x20f6d9b: mov    rdi,r14
    0x20f6d9e: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20f6da3: mov    rdi,rbp
    0x20f6da6: mov    esi,ebx
    0x20f6da8: mov    rdx,r14
    0x20f6dab: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x20f6db0: lea    rbx,[r15+0x1f40]
    0x20f6db7: mov    DWORD PTR [rsp+0x10],0x0
    0x20f6dbf: call   1e54af0 <GameCore::Definitions::GetSettlementPreferenceDefinitions()@plt>
    0x20f6dc4: mov    rbp,rax
    0x20f6dc7: lea    r14,[rsp+0x20]
    0x20f6dcc: mov    rdi,r14
    0x20f6dcf: call   20f7e80 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_0, void>(GameCore::AI::GlobalAi::Initialize()::$_0)>
    0x20f6dd4: lea    rsi,[rip+0xd4a862]        # 2e4163d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xba1d>
    0x20f6ddb: lea    rdx,[rip+0xd1ff8e]        # 2e16d70 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x300>
    0x20f6de2: lea    rcx,[rsp+0x10]
    0x20f6de7: mov    rdi,rbx
    0x20f6dea: mov    r8,rbp
    0x20f6ded: mov    r9,r14
    0x20f6df0: call   1e43920 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f6df5: lea    rdi,[rsp+0x20]
    0x20f6dfa: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f6dff: lea    rbx,[r15+0x2090]
    0x20f6e06: mov    DWORD PTR [rsp+0x10],0x0
    0x20f6e0e: call   1ea2f30 <GameCore::Definitions::GetAiBuildSpecializationDefinitions()@plt>
    0x20f6e13: mov    QWORD PTR [rsp+0x40],0x0
    0x20f6e1c: lea    rsi,[rip+0xd3f2b5]        # 2e360d8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4b8>
    0x20f6e23: lea    rdx,[rip+0xd1ff55]        # 2e16d7f <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x30f>
    0x20f6e2a: lea    rcx,[rsp+0x10]
    0x20f6e2f: lea    r9,[rsp+0x20]
    0x20f6e34: mov    rdi,rbx
    0x20f6e37: mov    r8,rax
    0x20f6e3a: call   1e4a990 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f6e3f: lea    rdi,[rsp+0x20]
    0x20f6e44: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f6e49: lea    rbx,[r15+0x440]
    0x20f6e50: mov    DWORD PTR [rsp+0x10],0x0
    0x20f6e58: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x20f6e5d: mov    rbp,rax
    0x20f6e60: lea    r14,[rsp+0x20]
    0x20f6e65: mov    rdi,r14
    0x20f6e68: call   20f7e90 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_1, void>(GameCore::AI::GlobalAi::Initialize()::$_1)>
    0x20f6e6d: lea    rsi,[rip+0xd3f0a0]        # 2e35f14 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2f4>
    0x20f6e74: lea    rdx,[rip+0xd1ff17]        # 2e16d92 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x322>
    0x20f6e7b: lea    rcx,[rsp+0x10]
    0x20f6e80: mov    rdi,rbx
    0x20f6e83: mov    r8,rbp
    0x20f6e86: mov    r9,r14
    0x20f6e89: call   1e013d0 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f6e8e: lea    rdi,[rsp+0x20]
    0x20f6e93: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f6e98: lea    rbx,[r15+0x590]
    0x20f6e9f: mov    BYTE PTR [rsp+0x10],0x0
    0x20f6ea4: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x20f6ea9: mov    QWORD PTR [rsp+0x40],0x0
    0x20f6eb2: lea    rsi,[rip+0xd40fdd]        # 2e37e96 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2276>
    0x20f6eb9: lea    rdx,[rip+0xd1fedd]        # 2e16d9d <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x32d>
    0x20f6ec0: lea    rcx,[rsp+0x10]
    0x20f6ec5: lea    r9,[rsp+0x20]
    0x20f6eca: mov    rdi,rbx
    0x20f6ecd: mov    r8,rax
    0x20f6ed0: call   1f60690 <void GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f6ed5: lea    rdi,[rsp+0x20]
    0x20f6eda: call   1e06020 <std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f6edf: lea    rbx,[r15+0x6e0]
    0x20f6ee6: mov    BYTE PTR [rsp+0x10],0x0
    0x20f6eeb: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x20f6ef0: mov    QWORD PTR [rsp+0x40],0x0
    0x20f6ef9: lea    rsi,[rip+0xd47f35]        # 2e3ee35 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9215>
    0x20f6f00: lea    rdx,[rip+0xd1fea0]        # 2e16da7 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x337>
    0x20f6f07: lea    rcx,[rsp+0x10]
    0x20f6f0c: lea    r9,[rsp+0x20]
    0x20f6f11: mov    rdi,rbx
    0x20f6f14: mov    r8,rax
    0x20f6f17: call   1e599f0 <void GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f6f1c: lea    rdi,[rsp+0x20]
    0x20f6f21: call   1e06020 <std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f6f26: lea    rbx,[r15+0xc20]
    0x20f6f2d: mov    BYTE PTR [rsp+0x10],0x0
    0x20f6f32: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x20f6f37: mov    rbp,rax
    0x20f6f3a: lea    r14,[rsp+0x20]
    0x20f6f3f: mov    rdi,r14
    0x20f6f42: call   20f7ea0 <std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_2, void>(GameCore::AI::GlobalAi::Initialize()::$_2)>
    0x20f6f47: lea    rsi,[rip+0xd4b0a6]        # 2e41ff4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc3d4>
    0x20f6f4e: lea    rdx,[rip+0xd1fe5d]        # 2e16db2 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x342>
    0x20f6f55: lea    rcx,[rsp+0x10]
    0x20f6f5a: mov    rdi,rbx
    0x20f6f5d: mov    r8,rbp
    0x20f6f60: mov    r9,r14
    0x20f6f63: call   1f2b010 <void GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f6f68: lea    rdi,[rsp+0x20]
    0x20f6f6d: call   1e06020 <std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f6f72: lea    rbx,[r15+0x2330]
    0x20f6f79: mov    DWORD PTR [rsp+0x10],0x0
    0x20f6f81: call   1f81190 <GameCore::Definitions::GetSavingTypeDefinitions()@plt>
    0x20f6f86: mov    QWORD PTR [rsp+0x40],0x0
    0x20f6f8f: lea    rsi,[rip+0xd4a23e]        # 2e411d4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb5b4>
    0x20f6f96: lea    rdx,[rip+0xd1fe24]        # 2e16dc1 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x351>
    0x20f6f9d: lea    rcx,[rsp+0x10]
    0x20f6fa2: lea    r9,[rsp+0x20]
    0x20f6fa7: mov    rdi,rbx
    0x20f6faa: mov    r8,rax
    0x20f6fad: call   1f5ddc0 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f6fb2: lea    rdi,[rsp+0x20]
    0x20f6fb7: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f6fbc: lea    rdi,[rsp+0x10]
    0x20f6fc1: xor    esi,esi
    0x20f6fc3: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x20f6fc8: call   1eb3630 <GameCore::Definitions::GetCityEventDefinitions()@plt>
    0x20f6fcd: lea    rdi,[r15+0x2b10]
    0x20f6fd4: mov    QWORD PTR [rsp+0x40],0x0
    0x20f6fdd: lea    rsi,[rip+0xd40dcb]        # 2e37daf <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x218f>
    0x20f6fe4: lea    rdx,[rip+0xdac2d5]        # 2ea32c0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdb90>
    0x20f6feb: lea    rcx,[rsp+0x10]
    0x20f6ff0: lea    r9,[rsp+0x20]
    0x20f6ff5: mov    r8,rax
    0x20f6ff8: call   1e4adc0 <void GameCore::AI::Lists::Handler<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> >(char const*, char const*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> const&, std::__1::function<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f6ffd: lea    rdi,[rsp+0x20]
    0x20f7002: call   1e25300 <std::__1::function<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7007: lea    rdi,[rsp+0x10]
    0x20f700c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f7011: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x20f7016: lea    rbx,[r15+0x830]
    0x20f701d: mov    DWORD PTR [rsp+0x18],0x0
    0x20f7025: mov    QWORD PTR [rsp+0x20],rax
    0x20f702a: mov    QWORD PTR [rsp+0x10],rax
    0x20f702f: lea    rbp,[rsp+0x4d0]
    0x20f7037: mov    rdi,rbp
    0x20f703a: call   20f8070 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_7, void>(GameCore::AI::GlobalAi::Initialize()::$_7)>
    0x20f703f: lea    rsi,[rsp+0x18]
    0x20f7044: lea    rdx,[rsp+0x20]
    0x20f7049: lea    rcx,[rsp+0x10]
    0x20f704e: mov    rdi,rbx
    0x20f7051: mov    r8,rbp
    0x20f7054: call   20f7eb0 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_3, GameCore::AI::GlobalAi::Initialize()::$_4, GameCore::AI::GlobalAi::Initialize()::$_5, GameCore::AI::GlobalAi::Initialize()::$_6>(char const*, char const*, char const*, int const&&, GameCore::AI::GlobalAi::Initialize()::$_3&&, GameCore::AI::GlobalAi::Initialize()::$_4&&, GameCore::AI::GlobalAi::Initialize()::$_5&&, GameCore::AI::GlobalAi::Initialize()::$_6&&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f7059: lea    rdi,[rsp+0x4d0]
    0x20f7061: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7066: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x20f706b: lea    rbx,[r15+0x980]
    0x20f7072: mov    DWORD PTR [rsp+0x18],0x0
    0x20f707a: mov    QWORD PTR [rsp+0x20],rax
    0x20f707f: mov    QWORD PTR [rsp+0x10],rax
    0x20f7084: lea    rbp,[rsp+0x4a0]
    0x20f708c: mov    rdi,rbp
    0x20f708f: call   20f8240 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_12, void>(GameCore::AI::GlobalAi::Initialize()::$_12)>
    0x20f7094: lea    rsi,[rsp+0x18]
    0x20f7099: lea    rdx,[rsp+0x20]
    0x20f709e: lea    rcx,[rsp+0x10]
    0x20f70a3: mov    rdi,rbx
    0x20f70a6: mov    r8,rbp
    0x20f70a9: call   20f8080 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_8, GameCore::AI::GlobalAi::Initialize()::$_9, GameCore::AI::GlobalAi::Initialize()::$_10, GameCore::AI::GlobalAi::Initialize()::$_11>(char const*, char const*, char const*, int const&&, GameCore::AI::GlobalAi::Initialize()::$_8&&, GameCore::AI::GlobalAi::Initialize()::$_9&&, GameCore::AI::GlobalAi::Initialize()::$_10&&, GameCore::AI::GlobalAi::Initialize()::$_11&&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f70ae: lea    rdi,[rsp+0x4a0]
    0x20f70b6: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f70bb: call   1f7a0b0 <GameCore::Definitions::GetDiscussionDefinitions()@plt>
    0x20f70c0: lea    rbx,[r15+0xad0]
    0x20f70c7: mov    DWORD PTR [rsp+0x18],0x0
    0x20f70cf: mov    QWORD PTR [rsp+0x20],rax
    0x20f70d4: mov    QWORD PTR [rsp+0x10],rax
    0x20f70d9: lea    rbp,[rsp+0x470]
    0x20f70e1: mov    rdi,rbp
    0x20f70e4: call   20f8410 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_17, void>(GameCore::AI::GlobalAi::Initialize()::$_17)>
    0x20f70e9: lea    rsi,[rsp+0x18]
    0x20f70ee: lea    rdx,[rsp+0x20]
    0x20f70f3: lea    rcx,[rsp+0x10]
    0x20f70f8: mov    rdi,rbx
    0x20f70fb: mov    r8,rbp
    0x20f70fe: call   20f8250 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_13, GameCore::AI::GlobalAi::Initialize()::$_14, GameCore::AI::GlobalAi::Initialize()::$_15, GameCore::AI::GlobalAi::Initialize()::$_16>(char const*, char const*, char const*, int const&&, GameCore::AI::GlobalAi::Initialize()::$_13&&, GameCore::AI::GlobalAi::Initialize()::$_14&&, GameCore::AI::GlobalAi::Initialize()::$_15&&, GameCore::AI::GlobalAi::Initialize()::$_16&&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f7103: lea    rdi,[rsp+0x470]
    0x20f710b: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7110: lea    rbx,[r15+0x18b0]
    0x20f7117: lea    r14,[rsp+0x10]
    0x20f711c: xor    esi,esi
    0x20f711e: mov    rdi,r14
    0x20f7121: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20f7126: call   1e3cf10 <GameCore::Definitions::GetPseudoYieldDefinitions()@plt>
    0x20f712b: mov    rbp,rax
    0x20f712e: lea    r12,[rsp+0x20]
    0x20f7133: mov    rdi,r12
    0x20f7136: call   20f8420 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_18, void>(GameCore::AI::GlobalAi::Initialize()::$_18)>
    0x20f713b: lea    rsi,[rip+0xd48767]        # 2e3f8a9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9c89>
    0x20f7142: lea    rdx,[rip+0xd1fca1]        # 2e16dea <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x37a>
    0x20f7149: mov    rdi,rbx
    0x20f714c: mov    rcx,r14
    0x20f714f: mov    r8,rbp
    0x20f7152: mov    r9,r12
    0x20f7155: call   1e5f440 <void GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f715a: lea    rdi,[rsp+0x20]
    0x20f715f: call   1f47570 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7164: lea    rbx,[r15+0x1a00]
    0x20f716b: lea    r14,[rsp+0x10]
    0x20f7170: xor    esi,esi
    0x20f7172: mov    rdi,r14
    0x20f7175: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20f717a: call   1f32a70 <GameCore::Definitions::GetAiScoutUseDefinitions()@plt>
    0x20f717f: mov    rbp,rax
    0x20f7182: lea    r12,[rsp+0x20]
    0x20f7187: mov    rdi,r12
    0x20f718a: call   20f8430 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_19, void>(GameCore::AI::GlobalAi::Initialize()::$_19)>
    0x20f718f: lea    rsi,[rip+0xd3f189]        # 2e3631f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6ff>
    0x20f7196: lea    rdx,[rip+0xd1fc5d]        # 2e16dfa <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x38a>
    0x20f719d: mov    rdi,rbx
    0x20f71a0: mov    rcx,r14
    0x20f71a3: mov    r8,rbp
    0x20f71a6: mov    r9,r12
    0x20f71a9: call   1ec4060 <void GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f71ae: lea    rdi,[rsp+0x20]
    0x20f71b3: call   1f47570 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f71b8: lea    rbx,[r15+0x1b50]
    0x20f71bf: lea    r14,[rsp+0x10]
    0x20f71c4: xor    esi,esi
    0x20f71c6: mov    rdi,r14
    0x20f71c9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20f71ce: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20f71d3: mov    rbp,rax
    0x20f71d6: lea    r12,[rsp+0x20]
    0x20f71db: mov    rdi,r12
    0x20f71de: call   20f8440 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_20, void>(GameCore::AI::GlobalAi::Initialize()::$_20)>
    0x20f71e3: lea    rsi,[rip+0xd4c98f]        # 2e43b79 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdf59>
    0x20f71ea: lea    rdx,[rip+0xd9ff23]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20f71f1: mov    rdi,rbx
    0x20f71f4: mov    rcx,r14
    0x20f71f7: mov    r8,rbp
    0x20f71fa: mov    r9,r12
    0x20f71fd: call   1eba660 <void GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f7202: lea    rdi,[rsp+0x20]
    0x20f7207: call   1f47570 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f720c: lea    rbx,[r15+0x1df0]
    0x20f7213: lea    rbp,[rsp+0x10]
    0x20f7218: mov    esi,0x1
    0x20f721d: mov    rdi,rbp
    0x20f7220: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20f7225: call   1f1f8f0 <GameCore::Definitions::GetUnitPromotionClassDefinitions()@plt>
    0x20f722a: mov    QWORD PTR [rsp+0x40],0x0
    0x20f7233: lea    rsi,[rip+0xd4bfb6]        # 2e431f0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd5d0>
    0x20f723a: lea    rdx,[rip+0xda3d2a]        # 2e9af6b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x583b>
    0x20f7241: lea    r9,[rsp+0x20]
    0x20f7246: mov    rdi,rbx
    0x20f7249: mov    rcx,rbp
    0x20f724c: mov    r8,rax
    0x20f724f: call   1eef830 <void GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f7254: lea    r12,[rsp+0x20]
    0x20f7259: mov    rdi,r12
    0x20f725c: call   1f47570 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7261: lea    rbp,[r15+0x1ca0]
    0x20f7268: lea    r14,[rsp+0x10]
    0x20f726d: xor    esi,esi
    0x20f726f: mov    rdi,r14
    0x20f7272: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20f7277: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20f727c: mov    rbx,rax
    0x20f727f: mov    rdi,r12
    0x20f7282: call   20f8450 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_21, void>(GameCore::AI::GlobalAi::Initialize()::$_21)>
    0x20f7287: mov    QWORD PTR [rsp],r12
    0x20f728b: lea    rsi,[rip+0xd4c8e7]        # 2e43b79 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdf59>
    0x20f7292: lea    rdx,[rip+0xd9fe7b]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20f7299: lea    rcx,[rip+0xd1fb67]        # 2e16e07 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x397>
    0x20f72a0: mov    rdi,rbp
    0x20f72a3: mov    r8,r14
    0x20f72a6: mov    r9,rbx
    0x20f72a9: call   1f45330 <void GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f72ae: lea    rdi,[rsp+0x20]
    0x20f72b3: call   1f47570 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f72b8: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f72bd: test   rax,rax
    0x20f72c0: je     20f763f
    0x20f72c6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f72cb: mov    rdi,rax
    0x20f72ce: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x20f72d3: mov    r14,rax
    0x20f72d6: lea    rbp,[r14+0x4c8]
    0x20f72dd: lea    rbx,[r15+0x2de0]
    0x20f72e4: mov    rdi,rbp
    0x20f72e7: mov    rsi,rbx
    0x20f72ea: call   1f5db00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Combat::Results const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20f72ef: lea    r12,[rsp+0x440]
    0x20f72f7: mov    rdi,r12
    0x20f72fa: mov    rsi,r15
    0x20f72fd: call   20f8460 <std::__1::function<void (GameCore::Combat::Results const&)>::function<GameCore::AI::GlobalAi::Initialize()::$_22, void>(GameCore::AI::GlobalAi::Initialize()::$_22)>
    0x20f7302: lea    rdi,[rsp+0x20]
    0x20f7307: mov    rsi,rbp
    0x20f730a: mov    rdx,r12
    0x20f730d: call   1ef0b00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Combat::Results const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Combat::Results const&)>)@plt>
    0x20f7312: lea    rsi,[rsp+0x20]
    0x20f7317: mov    rdi,rbx
    0x20f731a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20f731f: lea    rdi,[rsp+0x20]
    0x20f7324: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7329: lea    rdi,[rsp+0x440]
    0x20f7331: call   1e22240 <std::__1::function<void (GameCore::Combat::Results const&)>::~function()@plt>
    0x20f7336: lea    rbp,[r14+0xcc0]
    0x20f733d: lea    rbx,[r15+0x2e50]
    0x20f7344: mov    rdi,rbp
    0x20f7347: mov    rsi,rbx
    0x20f734a: call   1f96ce0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20f734f: lea    r12,[rsp+0x410]
    0x20f7357: mov    rdi,r12
    0x20f735a: mov    rsi,r15
    0x20f735d: call   20f8480 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::function<GameCore::AI::GlobalAi::Initialize()::$_23, void>(GameCore::AI::GlobalAi::Initialize()::$_23)>
    0x20f7362: lea    rdi,[rsp+0x20]
    0x20f7367: mov    rsi,rbp
    0x20f736a: mov    rdx,r12
    0x20f736d: call   1f86770 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>)@plt>
    0x20f7372: lea    rsi,[rsp+0x20]
    0x20f7377: mov    rdi,rbx
    0x20f737a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20f737f: lea    rdi,[rsp+0x20]
    0x20f7384: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7389: lea    rdi,[rsp+0x410]
    0x20f7391: call   1e34520 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::~function()@plt>
    0x20f7396: lea    rbp,[r14+0xcf0]
    0x20f739d: lea    rbx,[r15+0x2df0]
    0x20f73a4: mov    rdi,rbp
    0x20f73a7: mov    rsi,rbx
    0x20f73aa: call   1f26e50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20f73af: lea    r12,[rsp+0x3e0]
    0x20f73b7: mov    rdi,r12
    0x20f73ba: mov    rsi,r15
    0x20f73bd: call   20f84a0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::function<GameCore::AI::GlobalAi::Initialize()::$_24, void>(GameCore::AI::GlobalAi::Initialize()::$_24)>
    0x20f73c2: lea    rdi,[rsp+0x20]
    0x20f73c7: mov    rsi,rbp
    0x20f73ca: mov    rdx,r12
    0x20f73cd: call   1fb2d40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>)@plt>
    0x20f73d2: lea    rsi,[rsp+0x20]
    0x20f73d7: mov    rdi,rbx
    0x20f73da: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20f73df: lea    rdi,[rsp+0x20]
    0x20f73e4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f73e9: lea    rdi,[rsp+0x3e0]
    0x20f73f1: call   1e2a160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::~function()@plt>
    0x20f73f6: lea    rbp,[r14+0x228]
    0x20f73fd: lea    rbx,[r15+0x2e10]
    0x20f7404: mov    rdi,rbp
    0x20f7407: mov    rsi,rbx
    0x20f740a: call   1e9fca0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20f740f: lea    r12,[rsp+0x3b0]
    0x20f7417: mov    rdi,r12
    0x20f741a: mov    rsi,r15
    0x20f741d: call   20f84c0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>::function<GameCore::AI::GlobalAi::Initialize()::$_25, void>(GameCore::AI::GlobalAi::Initialize()::$_25)>
    0x20f7422: lea    rdi,[rsp+0x20]
    0x20f7427: mov    rsi,rbp
    0x20f742a: mov    rdx,r12
    0x20f742d: call   1f97610 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>)@plt>
    0x20f7432: lea    rsi,[rsp+0x20]
    0x20f7437: mov    rdi,rbx
    0x20f743a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20f743f: lea    rdi,[rsp+0x20]
    0x20f7444: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7449: lea    rdi,[rsp+0x3b0]
    0x20f7451: call   1ef11c0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>::~function()@plt>
    0x20f7456: lea    rbp,[r14+0x540]
    0x20f745d: lea    rbx,[r15+0x2e20]
    0x20f7464: mov    rdi,rbp
    0x20f7467: mov    rsi,rbx
    0x20f746a: call   1f321b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20f746f: lea    r12,[rsp+0x380]
    0x20f7477: mov    rdi,r12
    0x20f747a: mov    rsi,r15
    0x20f747d: call   20f84e0 <std::__1::function<void (GameCore::District::Instance*)>::function<GameCore::AI::GlobalAi::Initialize()::$_26, void>(GameCore::AI::GlobalAi::Initialize()::$_26)>
    0x20f7482: lea    rdi,[rsp+0x20]
    0x20f7487: mov    rsi,rbp
    0x20f748a: mov    rdx,r12
    0x20f748d: call   1e87170 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::District::Instance*)>)@plt>
    0x20f7492: lea    rsi,[rsp+0x20]
    0x20f7497: mov    rdi,rbx
    0x20f749a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20f749f: lea    rdi,[rsp+0x20]
    0x20f74a4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f74a9: lea    rdi,[rsp+0x380]
    0x20f74b1: call   1e49020 <std::__1::function<void (GameCore::District::Instance*)>::~function()@plt>
    0x20f74b6: lea    rbp,[r14+0x810]
    0x20f74bd: lea    rbx,[r15+0x2e30]
    0x20f74c4: mov    rdi,rbp
    0x20f74c7: mov    rsi,rbx
    0x20f74ca: call   1f079c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20f74cf: lea    r12,[rsp+0x350]
    0x20f74d7: mov    rdi,r12
    0x20f74da: mov    rsi,r15
    0x20f74dd: call   20f8500 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::function<GameCore::AI::GlobalAi::Initialize()::$_27, void>(GameCore::AI::GlobalAi::Initialize()::$_27)>
    0x20f74e2: lea    rdi,[rsp+0x20]
    0x20f74e7: mov    rsi,rbp
    0x20f74ea: mov    rdx,r12
    0x20f74ed: call   1f40640 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>)@plt>
    0x20f74f2: lea    rsi,[rsp+0x20]
    0x20f74f7: mov    rdi,rbx
    0x20f74fa: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20f74ff: lea    rdi,[rsp+0x20]
    0x20f7504: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7509: lea    rdi,[rsp+0x350]
    0x20f7511: call   1e54620 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::~function()@plt>
    0x20f7516: lea    rbp,[r14+0x900]
    0x20f751d: lea    rbx,[r15+0x2e40]
    0x20f7524: mov    rdi,rbp
    0x20f7527: mov    rsi,rbx
    0x20f752a: call   1f0cb50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20f752f: lea    r12,[rsp+0x320]
    0x20f7537: mov    rdi,r12
    0x20f753a: mov    rsi,r15
    0x20f753d: call   20f8520 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameCore::AI::GlobalAi::Initialize()::$_28, void>(GameCore::AI::GlobalAi::Initialize()::$_28)>
    0x20f7542: lea    rdi,[rsp+0x20]
    0x20f7547: mov    rsi,rbp
    0x20f754a: mov    rdx,r12
    0x20f754d: call   1f5dc00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x20f7552: lea    rsi,[rsp+0x20]
    0x20f7557: mov    rdi,rbx
    0x20f755a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20f755f: lea    rdi,[rsp+0x20]
    0x20f7564: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7569: lea    rdi,[rsp+0x320]
    0x20f7571: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x20f7576: lea    rbp,[r14+0x15c0]
    0x20f757d: lea    rbx,[r15+0x2e00]
    0x20f7584: mov    rdi,rbp
    0x20f7587: mov    rsi,rbx
    0x20f758a: call   1e93730 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20f758f: lea    r12,[rsp+0x2f0]
    0x20f7597: mov    rdi,r12
    0x20f759a: mov    rsi,r15
    0x20f759d: call   20f8540 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::function<GameCore::AI::GlobalAi::Initialize()::$_29, void>(GameCore::AI::GlobalAi::Initialize()::$_29)>
    0x20f75a2: lea    rdi,[rsp+0x20]
    0x20f75a7: mov    rsi,rbp
    0x20f75aa: mov    rdx,r12
    0x20f75ad: call   1f60360 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>)@plt>
    0x20f75b2: lea    rsi,[rsp+0x20]
    0x20f75b7: mov    rdi,rbx
    0x20f75ba: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20f75bf: lea    rdi,[rsp+0x20]
    0x20f75c4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f75c9: lea    rdi,[rsp+0x2f0]
    0x20f75d1: call   1e85ac0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::~function()@plt>
    0x20f75d6: add    r14,0x930
    0x20f75dd: lea    rbx,[r15+0x2e60]
    0x20f75e4: mov    rdi,r14
    0x20f75e7: mov    rsi,rbx
    0x20f75ea: call   1eb5dd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20f75ef: mov    rdx,QWORD PTR [rip+0x1a289ca]        # 3b1ffc0 <GameCore::AI::GlobalAi::OnPlayerIntroduced(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)+0x1a27a60>
    0x20f75f6: lea    rbp,[rsp+0x2c0]
    0x20f75fe: xor    ecx,ecx
    0x20f7600: mov    rdi,rbp
    0x20f7603: mov    rsi,r15
    0x20f7606: call   1e53ae0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)> GameCore::Message::Slot<GameCore::AI::GlobalAi, void, GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes>(GameCore::AI::GlobalAi*, void (GameCore::AI::GlobalAi::*)(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes))@plt>
    0x20f760b: lea    rdi,[rsp+0x20]
    0x20f7610: mov    rsi,r14
    0x20f7613: mov    rdx,rbp
    0x20f7616: call   1e6d960 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>)@plt>
    0x20f761b: lea    rsi,[rsp+0x20]
    0x20f7620: mov    rdi,rbx
    0x20f7623: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20f7628: lea    rdi,[rsp+0x20]
    0x20f762d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7632: lea    rdi,[rsp+0x2c0]
    0x20f763a: call   1e18300 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>::~function()@plt>
    0x20f763f: call   1f07010 <GameCore::Definitions::GetAiEventDefinitions()@plt>
    0x20f7644: mov    rbx,rax
    0x20f7647: call   1e3a6b0 <GameCore::Definitions::GetTriggeredBehaviorTreeDefinitions()@plt>
    0x20f764c: mov    rbp,rax
    0x20f764f: lea    r14,[rsp+0x20]
    0x20f7654: mov    rdi,r14
    0x20f7657: call   1f2f500 <GameCore::AI::TriggeredTreeInfo::TriggeredTreeInfo()@plt>
    0x20f765c: mov    QWORD PTR [rsp+0x10],rbx
    0x20f7661: mov    QWORD PTR [rsp+0x18],rbp
    0x20f7666: mov    QWORD PTR [rsp+0xa0],rbp
    0x20f766e: lea    rbx,[rsp+0x290]
    0x20f7676: mov    rdi,rbx
    0x20f7679: call   20f8780 <std::__1::function<Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_34, void>(GameCore::AI::GlobalAi::Initialize()::$_34)>
    0x20f767e: lea    rdi,[r15+0xd70]
    0x20f7685: lea    rdx,[rsp+0x10]
    0x20f768a: lea    rcx,[rsp+0x18]
    0x20f768f: lea    r8,[rsp+0xa0]
    0x20f7697: mov    rsi,r14
    0x20f769a: mov    r9,rbx
    0x20f769d: call   20f85b0 <void GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_30, GameCore::AI::GlobalAi::Initialize()::$_31, GameCore::AI::GlobalAi::Initialize()::$_32, GameCore::AI::GlobalAi::Initialize()::$_33>(char const*, char const*, char const*, GameCore::AI::TriggeredTreeInfo const&&, GameCore::AI::GlobalAi::Initialize()::$_30&&, GameCore::AI::GlobalAi::Initialize()::$_31&&, GameCore::AI::GlobalAi::Initialize()::$_32&&, GameCore::AI::GlobalAi::Initialize()::$_33&&, std::__1::function<Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f76a2: lea    rdi,[rsp+0x290]
    0x20f76aa: call   1e87490 <std::__1::function<Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f76af: lea    rdi,[rsp+0x20]
    0x20f76b4: call   1fa1330 <GameCore::AI::TriggeredTreeInfo::~TriggeredTreeInfo()@plt>
    0x20f76b9: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x20f76be: lea    rdi,[r15+0xed0]
    0x20f76c5: mov    QWORD PTR [rsp+0x20],rax
    0x20f76ca: mov    DWORD PTR [rsp+0x18],0x0
    0x20f76d2: mov    QWORD PTR [rsp+0x10],rax
    0x20f76d7: mov    QWORD PTR [rsp+0x190],0x0
    0x20f76e3: lea    rsi,[rsp+0x18]
    0x20f76e8: lea    rdx,[rsp+0x20]
    0x20f76ed: lea    rcx,[rsp+0x10]
    0x20f76f2: lea    r8,[rsp+0x170]
    0x20f76fa: call   20f8790 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_35, GameCore::AI::GlobalAi::Initialize()::$_36, GameCore::AI::GlobalAi::Initialize()::$_37, GameCore::AI::GlobalAi::Initialize()::$_38>(char const*, char const*, char const*, int const&&, GameCore::AI::GlobalAi::Initialize()::$_35&&, GameCore::AI::GlobalAi::Initialize()::$_36&&, GameCore::AI::GlobalAi::Initialize()::$_37&&, GameCore::AI::GlobalAi::Initialize()::$_38&&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f76ff: lea    rdi,[rsp+0x170]
    0x20f7707: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f770c: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20f7711: lea    rbx,[r15+0x1020]
    0x20f7718: mov    DWORD PTR [rsp+0x18],0x0
    0x20f7720: mov    QWORD PTR [rsp+0x20],rax
    0x20f7725: mov    QWORD PTR [rsp+0x10],rax
    0x20f772a: lea    rbp,[rsp+0x260]
    0x20f7732: mov    rdi,rbp
    0x20f7735: call   20f8b10 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_43, void>(GameCore::AI::GlobalAi::Initialize()::$_43)>
    0x20f773a: lea    rsi,[rsp+0x18]
    0x20f773f: lea    rdx,[rsp+0x20]
    0x20f7744: lea    rcx,[rsp+0x10]
    0x20f7749: mov    rdi,rbx
    0x20f774c: mov    r8,rbp
    0x20f774f: call   20f8950 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_39, GameCore::AI::GlobalAi::Initialize()::$_40, GameCore::AI::GlobalAi::Initialize()::$_41, GameCore::AI::GlobalAi::Initialize()::$_42>(char const*, char const*, char const*, int const&&, GameCore::AI::GlobalAi::Initialize()::$_39&&, GameCore::AI::GlobalAi::Initialize()::$_40&&, GameCore::AI::GlobalAi::Initialize()::$_41&&, GameCore::AI::GlobalAi::Initialize()::$_42&&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f7754: lea    rdi,[rsp+0x260]
    0x20f775c: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7761: call   1faa020 <GameCore::Definitions::GetCommemorationTypeDefinitions()@plt>
    0x20f7766: lea    rbx,[r15+0x1170]
    0x20f776d: mov    DWORD PTR [rsp+0x18],0x0
    0x20f7775: mov    QWORD PTR [rsp+0x20],rax
    0x20f777a: mov    QWORD PTR [rsp+0x10],rax
    0x20f777f: lea    rbp,[rsp+0x230]
    0x20f7787: mov    rdi,rbp
    0x20f778a: call   20f8cf0 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_48, void>(GameCore::AI::GlobalAi::Initialize()::$_48)>
    0x20f778f: lea    rsi,[rsp+0x18]
    0x20f7794: lea    rdx,[rsp+0x20]
    0x20f7799: lea    rcx,[rsp+0x10]
    0x20f779e: mov    rdi,rbx
    0x20f77a1: mov    r8,rbp
    0x20f77a4: call   20f8b20 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_44, GameCore::AI::GlobalAi::Initialize()::$_45, GameCore::AI::GlobalAi::Initialize()::$_46, GameCore::AI::GlobalAi::Initialize()::$_47>(char const*, char const*, char const*, int const&&, GameCore::AI::GlobalAi::Initialize()::$_44&&, GameCore::AI::GlobalAi::Initialize()::$_45&&, GameCore::AI::GlobalAi::Initialize()::$_46&&, GameCore::AI::GlobalAi::Initialize()::$_47&&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f77a9: lea    rdi,[rsp+0x230]
    0x20f77b1: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f77b6: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x20f77bb: lea    rbx,[r15+0x1450]
    0x20f77c2: mov    DWORD PTR [rsp+0x18],0x0
    0x20f77ca: mov    QWORD PTR [rsp+0x20],rax
    0x20f77cf: mov    QWORD PTR [rsp+0x10],rax
    0x20f77d4: lea    rbp,[rsp+0x200]
    0x20f77dc: mov    rdi,rbp
    0x20f77df: call   20f8ec0 <std::__1::function<Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_53, void>(GameCore::AI::GlobalAi::Initialize()::$_53)>
    0x20f77e4: lea    rsi,[rsp+0x18]
    0x20f77e9: lea    rdx,[rsp+0x20]
    0x20f77ee: lea    rcx,[rsp+0x10]
    0x20f77f3: mov    rdi,rbx
    0x20f77f6: mov    r8,rbp
    0x20f77f9: call   20f8d00 <void GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_49, GameCore::AI::GlobalAi::Initialize()::$_50, GameCore::AI::GlobalAi::Initialize()::$_51, GameCore::AI::GlobalAi::Initialize()::$_52>(char const*, char const*, char const*, GameCore::AI::DiplomaticPreference const&&, GameCore::AI::GlobalAi::Initialize()::$_49&&, GameCore::AI::GlobalAi::Initialize()::$_50&&, GameCore::AI::GlobalAi::Initialize()::$_51&&, GameCore::AI::GlobalAi::Initialize()::$_52&&, std::__1::function<Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f77fe: lea    rdi,[rsp+0x200]
    0x20f7806: call   1e779a0 <std::__1::function<Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f780b: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x20f7810: lea    rbx,[r15+0x15a0]
    0x20f7817: mov    DWORD PTR [rsp+0x18],0x0
    0x20f781f: mov    QWORD PTR [rsp+0x20],rax
    0x20f7824: mov    QWORD PTR [rsp+0x10],rax
    0x20f7829: lea    rbp,[rsp+0x1d0]
    0x20f7831: mov    rdi,rbp
    0x20f7834: call   20f9090 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_58, void>(GameCore::AI::GlobalAi::Initialize()::$_58)>
    0x20f7839: lea    rsi,[rsp+0x18]
    0x20f783e: lea    rdx,[rsp+0x20]
    0x20f7843: lea    rcx,[rsp+0x10]
    0x20f7848: mov    rdi,rbx
    0x20f784b: mov    r8,rbp
    0x20f784e: call   20f8ed0 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_54, GameCore::AI::GlobalAi::Initialize()::$_55, GameCore::AI::GlobalAi::Initialize()::$_56, GameCore::AI::GlobalAi::Initialize()::$_57>(char const*, char const*, char const*, int const&&, GameCore::AI::GlobalAi::Initialize()::$_54&&, GameCore::AI::GlobalAi::Initialize()::$_55&&, GameCore::AI::GlobalAi::Initialize()::$_56&&, GameCore::AI::GlobalAi::Initialize()::$_57&&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f7853: lea    rdi,[rsp+0x1d0]
    0x20f785b: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7860: call   1e4e520 <GameCore::Definitions::GetPlotEvalConditionDefinitions()@plt>
    0x20f7865: mov    rbx,rax
    0x20f7868: lea    rbp,[rsp+0x20]
    0x20f786d: mov    rdi,rbp
    0x20f7870: call   1f921b0 <GameCore::AI::CitySiteEvaluation::CitySiteEvaluation()@plt>
    0x20f7875: mov    QWORD PTR [rsp+0x10],rbx
    0x20f787a: mov    QWORD PTR [rsp+0x18],rbx
    0x20f787f: mov    QWORD PTR [rsp+0xa0],rbx
    0x20f7887: lea    rbx,[rsp+0x1a0]
    0x20f788f: mov    rdi,rbx
    0x20f7892: call   20f9270 <std::__1::function<Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_63, void>(GameCore::AI::GlobalAi::Initialize()::$_63)>
    0x20f7897: lea    rdi,[r15+0x16f0]
    0x20f789e: lea    rdx,[rsp+0x10]
    0x20f78a3: lea    rcx,[rsp+0x18]
    0x20f78a8: lea    r8,[rsp+0xa0]
    0x20f78b0: mov    rsi,rbp
    0x20f78b3: mov    r9,rbx
    0x20f78b6: call   20f90a0 <void GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_59, GameCore::AI::GlobalAi::Initialize()::$_60, GameCore::AI::GlobalAi::Initialize()::$_61, GameCore::AI::GlobalAi::Initialize()::$_62>(char const*, char const*, char const*, GameCore::AI::CitySiteEvaluation const&&, GameCore::AI::GlobalAi::Initialize()::$_59&&, GameCore::AI::GlobalAi::Initialize()::$_60&&, GameCore::AI::GlobalAi::Initialize()::$_61&&, GameCore::AI::GlobalAi::Initialize()::$_62&&, std::__1::function<Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f78bb: lea    rdi,[rsp+0x1a0]
    0x20f78c3: call   1e34ec0 <std::__1::function<Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f78c8: lea    rdi,[rsp+0x20]
    0x20f78cd: call   1e81b20 <GameCore::AI::CitySiteEvaluation::~CitySiteEvaluation()@plt>
    0x20f78d2: call   1ed96d0 <GameCore::Definitions::GetBoostNameDefinitions()@plt>
    0x20f78d7: mov    rbx,rax
    0x20f78da: call   1e38170 <GameCore::Definitions::GetBoostHandlerDefinitions()@plt>
    0x20f78df: mov    rbp,rax
    0x20f78e2: lea    r14,[r15+0x12c0]
    0x20f78e9: lea    r12,[rsp+0x20]
    0x20f78ee: mov    rdi,r12
    0x20f78f1: call   1f7b6d0 <GameCore::AI::BoostSupport::BoostSupport()@plt>
    0x20f78f6: mov    QWORD PTR [rsp+0x10],rbx
    0x20f78fb: mov    QWORD PTR [rsp+0x18],rbp
    0x20f7900: mov    QWORD PTR [rsp+0xa0],rbp
    0x20f7908: mov    QWORD PTR [rsp+0x160],0x0
    0x20f7914: lea    rdx,[rsp+0x10]
    0x20f7919: lea    rcx,[rsp+0x18]
    0x20f791e: lea    r8,[rsp+0xa0]
    0x20f7926: lea    r9,[rsp+0x140]
    0x20f792e: mov    rdi,r14
    0x20f7931: mov    rsi,r12
    0x20f7934: call   20f9280 <void GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_64, GameCore::AI::GlobalAi::Initialize()::$_65, GameCore::AI::GlobalAi::Initialize()::$_66, GameCore::AI::GlobalAi::Initialize()::$_67>(char const*, char const*, char const*, GameCore::AI::BoostSupport const&&, GameCore::AI::GlobalAi::Initialize()::$_64&&, GameCore::AI::GlobalAi::Initialize()::$_65&&, GameCore::AI::GlobalAi::Initialize()::$_66&&, GameCore::AI::GlobalAi::Initialize()::$_67&&, std::__1::function<Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f7939: lea    rdi,[rsp+0x140]
    0x20f7941: call   1eabf30 <std::__1::function<Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7946: lea    rdi,[rsp+0x20]
    0x20f794b: call   1f65cd0 <GameCore::AI::BoostSupport::~BoostSupport()@plt>
    0x20f7950: call   1f00ba0 <GameCore::Definitions::GetAllowedMoveDefinitions()@plt>
    0x20f7955: mov    rbx,rax
    0x20f7958: lea    rdi,[r15+0x21e0]
    0x20f795f: mov    QWORD PTR [rsp+0x20],rbx
    0x20f7964: mov    DWORD PTR [rsp+0x18],0xffffffff
    0x20f796c: mov    QWORD PTR [rsp+0x10],rbx
    0x20f7971: mov    QWORD PTR [rsp+0x130],0x0
    0x20f797d: lea    rsi,[rsp+0x18]
    0x20f7982: lea    rdx,[rsp+0x20]
    0x20f7987: lea    rcx,[rsp+0x10]
    0x20f798c: lea    r8,[rsp+0x110]
    0x20f7994: call   20f9450 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_68, GameCore::AI::GlobalAi::Initialize()::$_69, GameCore::AI::GlobalAi::Initialize()::$_70, GameCore::AI::GlobalAi::Initialize()::$_71>(char const*, char const*, char const*, int const&&, GameCore::AI::GlobalAi::Initialize()::$_68&&, GameCore::AI::GlobalAi::Initialize()::$_69&&, GameCore::AI::GlobalAi::Initialize()::$_70&&, GameCore::AI::GlobalAi::Initialize()::$_71&&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f7999: lea    rdi,[rsp+0x110]
    0x20f79a1: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f79a6: lea    rdi,[r15+0x2480]
    0x20f79ad: mov    QWORD PTR [rsp+0x20],rbx
    0x20f79b2: mov    DWORD PTR [rsp+0x18],0xffffffff
    0x20f79ba: mov    QWORD PTR [rsp+0x10],rbx
    0x20f79bf: mov    QWORD PTR [rsp+0x100],0x0
    0x20f79cb: lea    rsi,[rsp+0x18]
    0x20f79d0: lea    rdx,[rsp+0x20]
    0x20f79d5: lea    rcx,[rsp+0x10]
    0x20f79da: lea    r8,[rsp+0xe0]
    0x20f79e2: call   20f9620 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_72, GameCore::AI::GlobalAi::Initialize()::$_73, GameCore::AI::GlobalAi::Initialize()::$_74, GameCore::AI::GlobalAi::Initialize()::$_75>(char const*, char const*, char const*, int const&&, GameCore::AI::GlobalAi::Initialize()::$_72&&, GameCore::AI::GlobalAi::Initialize()::$_73&&, GameCore::AI::GlobalAi::Initialize()::$_74&&, GameCore::AI::GlobalAi::Initialize()::$_75&&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f79e7: lea    rdi,[rsp+0xe0]
    0x20f79ef: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f79f4: call   1ed3bd0 <GameCore::Definitions::GetAiOperationTypeDefinitions()@plt>
    0x20f79f9: mov    r14,rax
    0x20f79fc: lea    rbp,[r15+0x25d0]
    0x20f7a03: mov    DWORD PTR [rsp+0x10],0x0
    0x20f7a0b: call   1ed3bd0 <GameCore::Definitions::GetAiOperationTypeDefinitions()@plt>
    0x20f7a10: mov    rbx,rax
    0x20f7a13: lea    r12,[rsp+0x20]
    0x20f7a18: mov    rdi,r12
    0x20f7a1b: call   20f97f0 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_76, void>(GameCore::AI::GlobalAi::Initialize()::$_76)>
    0x20f7a20: lea    rsi,[rip+0xd3e88a]        # 2e362b1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x691>
    0x20f7a27: lea    rdx,[rip+0xe8b0f6]        # 2f82b24 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x224>
    0x20f7a2e: lea    rcx,[rsp+0x10]
    0x20f7a33: mov    rdi,rbp
    0x20f7a36: mov    r8,rbx
    0x20f7a39: mov    r9,r12
    0x20f7a3c: call   1ef4000 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f7a41: lea    rdi,[rsp+0x20]
    0x20f7a46: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7a4b: lea    rdi,[r15+0x2720]
    0x20f7a52: mov    QWORD PTR [rsp+0x20],r14
    0x20f7a57: mov    DWORD PTR [rsp+0x18],0x0
    0x20f7a5f: mov    QWORD PTR [rsp+0x10],r14
    0x20f7a64: mov    QWORD PTR [rsp+0xd0],0x0
    0x20f7a70: lea    rsi,[rsp+0x18]
    0x20f7a75: lea    rdx,[rsp+0x20]
    0x20f7a7a: lea    rcx,[rsp+0x10]
    0x20f7a7f: lea    r8,[rsp+0xb0]
    0x20f7a87: call   20f9800 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_77, GameCore::AI::GlobalAi::Initialize()::$_78, GameCore::AI::GlobalAi::Initialize()::$_79, GameCore::AI::GlobalAi::Initialize()::$_80>(char const*, char const*, char const*, int const&&, GameCore::AI::GlobalAi::Initialize()::$_77&&, GameCore::AI::GlobalAi::Initialize()::$_78&&, GameCore::AI::GlobalAi::Initialize()::$_79&&, GameCore::AI::GlobalAi::Initialize()::$_80&&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f7a8c: lea    rdi,[rsp+0xb0]
    0x20f7a94: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7a99: lea    rbx,[r15+0x2870]
    0x20f7aa0: mov    DWORD PTR [rsp+0x10],0x0
    0x20f7aa8: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f7aad: mov    QWORD PTR [rsp+0x40],0x0
    0x20f7ab6: lea    rsi,[rip+0xe0cce9]        # 2f047a6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x266>
    0x20f7abd: lea    rdx,[rip+0xe11fb6]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x20f7ac4: lea    rcx,[rsp+0x10]
    0x20f7ac9: lea    r9,[rsp+0x20]
    0x20f7ace: mov    rdi,rbx
    0x20f7ad1: mov    r8,rax
    0x20f7ad4: call   1e05110 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f7ad9: lea    rdi,[rsp+0x20]
    0x20f7ade: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7ae3: lea    rbx,[r15+0x29c0]
    0x20f7aea: mov    DWORD PTR [rsp+0x10],0x0
    0x20f7af2: call   1e610c0 <GameCore::Definitions::GetStrategyDefinitions()@plt>
    0x20f7af7: mov    QWORD PTR [rsp+0x40],0x0
    0x20f7b00: lea    rsi,[rip+0xd4a240]        # 2e41d47 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc127>
    0x20f7b07: lea    rdx,[rip+0xd1f3a3]        # 2e16eb1 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x441>
    0x20f7b0e: lea    rcx,[rsp+0x10]
    0x20f7b13: lea    r9,[rsp+0x20]
    0x20f7b18: mov    rdi,rbx
    0x20f7b1b: mov    r8,rax
    0x20f7b1e: call   1ea6d50 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f7b23: lea    rdi,[rsp+0x20]
    0x20f7b28: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7b2d: mov    rdi,r15
    0x20f7b30: call   1e46660 <GameCore::AI::GlobalAi::InitArchive()@plt>
    0x20f7b35: mov    DWORD PTR [r15+0x2e70],0x2
    0x20f7b40: add    rsp,0x500
    0x20f7b47: pop    rbx
    0x20f7b48: pop    r12
    0x20f7b4a: pop    r14
    0x20f7b4c: pop    r15
    0x20f7b4e: pop    rbp
    0x20f7b4f: ret
    0x20f7b50: mov    r14,rax
    0x20f7b53: lea    rdi,[rsp+0x20]
    0x20f7b58: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7b5d: jmp    20f7b62
    0x20f7b5f: mov    r14,rax
    0x20f7b62: lea    rdi,[rsp+0x2c0]
    0x20f7b6a: call   1e18300 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>::~function()@plt>
    0x20f7b6f: mov    rdi,r14
    0x20f7b72: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7b77: mov    r14,rax
    0x20f7b7a: lea    rdi,[rsp+0x20]
    0x20f7b7f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7b84: jmp    20f7b89
    0x20f7b86: mov    r14,rax
    0x20f7b89: lea    rdi,[rsp+0x2f0]
    0x20f7b91: call   1e85ac0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::~function()@plt>
    0x20f7b96: mov    rdi,r14
    0x20f7b99: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7b9e: mov    r14,rax
    0x20f7ba1: lea    rdi,[rsp+0x20]
    0x20f7ba6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7bab: jmp    20f7bb0
    0x20f7bad: mov    r14,rax
    0x20f7bb0: lea    rdi,[rsp+0x320]
    0x20f7bb8: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x20f7bbd: mov    rdi,r14
    0x20f7bc0: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7bc5: mov    r14,rax
    0x20f7bc8: lea    rdi,[rsp+0x20]
    0x20f7bcd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7bd2: jmp    20f7bd7
    0x20f7bd4: mov    r14,rax
    0x20f7bd7: lea    rdi,[rsp+0x350]
    0x20f7bdf: call   1e54620 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::~function()@plt>
    0x20f7be4: mov    rdi,r14
    0x20f7be7: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7bec: mov    r14,rax
    0x20f7bef: lea    rdi,[rsp+0x20]
    0x20f7bf4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7bf9: jmp    20f7bfe
    0x20f7bfb: mov    r14,rax
    0x20f7bfe: lea    rdi,[rsp+0x380]
    0x20f7c06: call   1e49020 <std::__1::function<void (GameCore::District::Instance*)>::~function()@plt>
    0x20f7c0b: mov    rdi,r14
    0x20f7c0e: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7c13: mov    r14,rax
    0x20f7c16: lea    rdi,[rsp+0x20]
    0x20f7c1b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7c20: jmp    20f7c25
    0x20f7c22: mov    r14,rax
    0x20f7c25: lea    rdi,[rsp+0x3b0]
    0x20f7c2d: call   1ef11c0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>::~function()@plt>
    0x20f7c32: mov    rdi,r14
    0x20f7c35: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7c3a: mov    r14,rax
    0x20f7c3d: lea    rdi,[rsp+0x20]
    0x20f7c42: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7c47: jmp    20f7c4c
    0x20f7c49: mov    r14,rax
    0x20f7c4c: lea    rdi,[rsp+0x3e0]
    0x20f7c54: call   1e2a160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::~function()@plt>
    0x20f7c59: mov    rdi,r14
    0x20f7c5c: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7c61: mov    r14,rax
    0x20f7c64: lea    rdi,[rsp+0x20]
    0x20f7c69: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7c6e: jmp    20f7c73
    0x20f7c70: mov    r14,rax
    0x20f7c73: lea    rdi,[rsp+0x410]
    0x20f7c7b: call   1e34520 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::~function()@plt>
    0x20f7c80: mov    rdi,r14
    0x20f7c83: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7c88: mov    r14,rax
    0x20f7c8b: lea    rdi,[rsp+0x20]
    0x20f7c90: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7c95: jmp    20f7c9a
    0x20f7c97: mov    r14,rax
    0x20f7c9a: lea    rdi,[rsp+0x440]
    0x20f7ca2: call   1e22240 <std::__1::function<void (GameCore::Combat::Results const&)>::~function()@plt>
    0x20f7ca7: mov    rdi,r14
    0x20f7caa: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7caf: jmp    20f7e33
    0x20f7cb4: jmp    20f7e33
    0x20f7cb9: mov    r14,rax
    0x20f7cbc: lea    rdi,[rsp+0xb0]
    0x20f7cc4: jmp    20f7e3b
    0x20f7cc9: jmp    20f7e33
    0x20f7cce: mov    r14,rax
    0x20f7cd1: lea    rdi,[rsp+0xe0]
    0x20f7cd9: jmp    20f7e3b
    0x20f7cde: mov    r14,rax
    0x20f7ce1: lea    rdi,[rsp+0x110]
    0x20f7ce9: jmp    20f7e3b
    0x20f7cee: mov    r14,rax
    0x20f7cf1: lea    rdi,[rsp+0x140]
    0x20f7cf9: call   1eabf30 <std::__1::function<Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7cfe: lea    rdi,[rsp+0x20]
    0x20f7d03: call   1f65cd0 <GameCore::AI::BoostSupport::~BoostSupport()@plt>
    0x20f7d08: mov    rdi,r14
    0x20f7d0b: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7d10: mov    r14,rax
    0x20f7d13: lea    rdi,[rsp+0x1a0]
    0x20f7d1b: call   1e34ec0 <std::__1::function<Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7d20: lea    rdi,[rsp+0x20]
    0x20f7d25: call   1e81b20 <GameCore::AI::CitySiteEvaluation::~CitySiteEvaluation()@plt>
    0x20f7d2a: mov    rdi,r14
    0x20f7d2d: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7d32: mov    r14,rax
    0x20f7d35: lea    rdi,[rsp+0x1d0]
    0x20f7d3d: jmp    20f7e3b
    0x20f7d42: mov    r14,rax
    0x20f7d45: lea    rdi,[rsp+0x200]
    0x20f7d4d: call   1e779a0 <std::__1::function<Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7d52: mov    rdi,r14
    0x20f7d55: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7d5a: mov    r14,rax
    0x20f7d5d: lea    rdi,[rsp+0x230]
    0x20f7d65: jmp    20f7e3b
    0x20f7d6a: mov    r14,rax
    0x20f7d6d: lea    rdi,[rsp+0x260]
    0x20f7d75: jmp    20f7e3b
    0x20f7d7a: mov    r14,rax
    0x20f7d7d: lea    rdi,[rsp+0x170]
    0x20f7d85: jmp    20f7e3b
    0x20f7d8a: mov    r14,rax
    0x20f7d8d: lea    rdi,[rsp+0x290]
    0x20f7d95: call   1e87490 <std::__1::function<Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7d9a: lea    rdi,[rsp+0x20]
    0x20f7d9f: call   1fa1330 <GameCore::AI::TriggeredTreeInfo::~TriggeredTreeInfo()@plt>
    0x20f7da4: mov    rdi,r14
    0x20f7da7: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7dac: jmp    20f7db4
    0x20f7dae: jmp    20f7db4
    0x20f7db0: jmp    20f7db4
    0x20f7db2: jmp    20f7db4
    0x20f7db4: mov    r14,rax
    0x20f7db7: lea    rdi,[rsp+0x20]
    0x20f7dbc: call   1f47570 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7dc1: mov    rdi,r14
    0x20f7dc4: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7dc9: mov    r14,rax
    0x20f7dcc: lea    rdi,[rsp+0x470]
    0x20f7dd4: jmp    20f7e3b
    0x20f7dd6: mov    r14,rax
    0x20f7dd9: lea    rdi,[rsp+0x4a0]
    0x20f7de1: jmp    20f7e3b
    0x20f7de3: mov    r14,rax
    0x20f7de6: lea    rdi,[rsp+0x4d0]
    0x20f7dee: jmp    20f7e3b
    0x20f7df0: mov    r14,rax
    0x20f7df3: lea    rdi,[rsp+0x20]
    0x20f7df8: call   1e25300 <std::__1::function<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7dfd: jmp    20f7e02
    0x20f7dff: mov    r14,rax
    0x20f7e02: lea    rdi,[rsp+0x10]
    0x20f7e07: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f7e0c: mov    rdi,r14
    0x20f7e0f: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7e14: jmp    20f7e33
    0x20f7e16: jmp    20f7e1a
    0x20f7e18: jmp    20f7e1a
    0x20f7e1a: mov    r14,rax
    0x20f7e1d: lea    rdi,[rsp+0x20]
    0x20f7e22: call   1e06020 <std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7e27: mov    rdi,r14
    0x20f7e2a: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7e2f: jmp    20f7e33
    0x20f7e31: jmp    20f7e33
    0x20f7e33: mov    r14,rax
    0x20f7e36: lea    rdi,[rsp+0x20]
    0x20f7e3b: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7e40: mov    rdi,r14
    0x20f7e43: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7e48: mov    r14,rax
    0x20f7e4b: lea    rdx,[rip+0xd1eed7]        # 2e16d29 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x2b9>
    0x20f7e52: mov    ecx,0x216
    0x20f7e57: mov    r8d,0x33
    0x20f7e5d: xor    r9d,r9d
    0x20f7e60: mov    rdi,rbx
    0x20f7e63: mov    esi,ebp
    0x20f7e65: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f7e6a: mov    rdi,r14
    0x20f7e6d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f6b10";
}
// XP2 pending 0x20f9a10
void c6::GlobalAi::InitializeAiSystems() {
    /* XP2 assembly
    0x20f9a10: push   rbx
    0x20f9a11: mov    rbx,rdi
    0x20f9a14: lea    rdi,[rbx+0x3e8]
    0x20f9a1b: call   1eeb790 <GameCore::AI::EspionageManager::Initialize()@plt>
    0x20f9a20: add    rbx,0x408
    0x20f9a27: mov    rdi,rbx
    0x20f9a2a: pop    rbx
    0x20f9a2b: jmp    1e960d0 <GameCore::AI::ReligiousManager::Initialize()@plt>
    */
    throw "TODO: reconstruct 0x20f9a10";
}
// XP2 pending 0x20fa820
void c6::GlobalAi::Uninitialize() {
    /* XP2 assembly
    0x20fa820: push   r14
    0x20fa822: push   rbx
    0x20fa823: push   rax
    0x20fa824: mov    rbx,rdi
    0x20fa827: mov    DWORD PTR [rbx+0x2e70],0x3
    0x20fa831: call   1f4b450 <GameCore::AI::GlobalAi::WaitForJobs()@plt>
    0x20fa836: lea    rdi,[rbx+0x188]
    0x20fa83d: call   1eff370 <GameCore::AI::UnitEfficiencyManager::Uninitialize()@plt>
    0x20fa842: lea    rdi,[rbx+0x2f0]
    0x20fa849: call   1eaadc0 <GameCore::AI::BoostSupportFunctions::Uninitialize()@plt>
    0x20fa84e: lea    rdi,[rbx+0x390]
    0x20fa855: call   1f93550 <GameCore::AI::Operation::OperationConditionFunctions::Uninitialize()@plt>
    0x20fa85a: lea    rdi,[rbx+0x3b8]
    0x20fa861: call   1f1aaa0 <GameCore::AI::VictorySupportFunctions::Uninitialize()@plt>
    0x20fa866: lea    rdi,[rbx+0x368]
    0x20fa86d: call   1e66c40 <GameCore::AI::CongressSupport::Uninitialize()@plt>
    0x20fa872: lea    rdi,[rbx+0x318]
    0x20fa879: call   1e7d460 <GameCore::AI::DiplomaticSupport::Uninitialize()@plt>
    0x20fa87e: mov    rdi,QWORD PTR [rbx+0x438]
    0x20fa885: call   1e93fc0 <Platform::JobManager::FreeJobList(unsigned long)@plt>
    0x20fa88a: mov    QWORD PTR [rbx+0x438],0x0
    0x20fa895: mov    rdi,QWORD PTR [rbx+0x3e0]
    0x20fa89c: test   rdi,rdi
    0x20fa89f: je     20fa8cd
    0x20fa8a1: call   1e1f740 <GameCore::AI::DiplomaticActionEvaluators::Uninitialize()@plt>
    0x20fa8a6: mov    r14,QWORD PTR [rbx+0x3e0]
    0x20fa8ad: mov    QWORD PTR [rbx+0x3e0],0x0
    0x20fa8b8: test   r14,r14
    0x20fa8bb: je     20fa8cd
    0x20fa8bd: mov    rdi,r14
    0x20fa8c0: call   1f94ad0 <GameCore::AI::DiplomaticActionEvaluators::~DiplomaticActionEvaluators()@plt>
    0x20fa8c5: mov    rdi,r14
    0x20fa8c8: call   1e79f60 <operator delete(void*)@plt>
    0x20fa8cd: lea    rdi,[rbx+0x3e8]
    0x20fa8d4: call   1e8c100 <GameCore::AI::EspionageManager::Destroy()@plt>
    0x20fa8d9: lea    rdi,[rbx+0x408]
    0x20fa8e0: call   1e59ab0 <GameCore::AI::ReligiousManager::Destroy()@plt>
    0x20fa8e5: lea    rdi,[rbx+0x98]
    0x20fa8ec: call   1f60ad0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20fa8f1: mov    rdi,rax
    0x20fa8f4: call   1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x20fa8f9: lea    rdi,[rbx+0xc0]
    0x20fa900: call   1f60ad0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20fa905: mov    rdi,rax
    0x20fa908: call   1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x20fa90d: lea    rdi,[rbx+0x590]
    0x20fa914: call   1f7e320 <GameCore::AI::Lists::Handler<bool>::Uninitialize()@plt>
    0x20fa919: lea    rdi,[rbx+0x6e0]
    0x20fa920: call   1f7e320 <GameCore::AI::Lists::Handler<bool>::Uninitialize()@plt>
    0x20fa925: lea    rdi,[rbx+0xc20]
    0x20fa92c: call   1f7e320 <GameCore::AI::Lists::Handler<bool>::Uninitialize()@plt>
    0x20fa931: lea    rdi,[rbx+0xed0]
    0x20fa938: call   1e3eaa0 <GameCore::AI::Lists::Handler<int>::Uninitialize()@plt>
    0x20fa93d: lea    rdi,[rbx+0xd70]
    0x20fa944: call   1e77c50 <GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::Uninitialize()@plt>
    0x20fa949: lea    rdi,[rbx+0x21e0]
    0x20fa950: call   1e3eaa0 <GameCore::AI::Lists::Handler<int>::Uninitialize()@plt>
    0x20fa955: lea    rdi,[rbx+0x2330]
    0x20fa95c: call   1e3eaa0 <GameCore::AI::Lists::Handler<int>::Uninitialize()@plt>
    0x20fa961: lea    rdi,[rbx+0x2480]
    0x20fa968: call   1e3eaa0 <GameCore::AI::Lists::Handler<int>::Uninitialize()@plt>
    0x20fa96d: lea    rdi,[rbx+0x12c0]
    0x20fa974: call   1e22330 <GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::Uninitialize()@plt>
    0x20fa979: lea    rdi,[rbx+0x2b10]
    0x20fa980: call   1ef9230 <GameCore::AI::Lists::Handler<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Uninitialize()@plt>
    0x20fa985: lea    rdi,[rbx+0x1b50]
    0x20fa98c: call   1f955e0 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::Uninitialize()@plt>
    0x20fa991: lea    rdi,[rbx+0x1ca0]
    0x20fa998: call   1f955e0 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::Uninitialize()@plt>
    0x20fa99d: lea    rdi,[rbx+0x1df0]
    0x20fa9a4: call   1f955e0 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::Uninitialize()@plt>
    0x20fa9a9: call   1f2a520 <GameCore::AI::Operation::OperationEvaluator::ShutdownGame()@plt>
    0x20fa9ae: lea    rdi,[rbx+0x2de0]
    0x20fa9b5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20fa9ba: lea    rdi,[rbx+0x2e50]
    0x20fa9c1: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20fa9c6: lea    rdi,[rbx+0x2df0]
    0x20fa9cd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20fa9d2: lea    rdi,[rbx+0x2e10]
    0x20fa9d9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20fa9de: lea    rdi,[rbx+0x2e20]
    0x20fa9e5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20fa9ea: lea    rdi,[rbx+0x2e30]
    0x20fa9f1: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20fa9f6: lea    rdi,[rbx+0x2e40]
    0x20fa9fd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20faa02: lea    rdi,[rbx+0x2e00]
    0x20faa09: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20faa0e: lea    rdi,[rbx+0x2e60]
    0x20faa15: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20faa1a: mov    DWORD PTR [rbx+0x2e70],0x0
    0x20faa24: add    rsp,0x8
    0x20faa28: pop    rbx
    0x20faa29: pop    r14
    0x20faa2b: ret
    */
    throw "TODO: reconstruct 0x20fa820";
}
// XP2 pending 0x20faa70
void c6::GlobalAi::InitializeFromStartPositions() {
    /* XP2 assembly
    0x20faa70: push   rbp
    0x20faa71: push   r15
    0x20faa73: push   r14
    0x20faa75: push   r13
    0x20faa77: push   r12
    0x20faa79: push   rbx
    0x20faa7a: sub    rsp,0x98
    0x20faa81: mov    r15,rdi
    0x20faa84: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20faa89: mov    rdi,rax
    0x20faa8c: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x20faa91: mov    r13d,eax
    0x20faa94: mov    DWORD PTR [rsp+0x18],0x0
    0x20faa9c: lea    rdi,[r15+0xe8]
    0x20faaa3: lea    rsi,[rsp+0x18]
    0x20faaa8: mov    QWORD PTR [rsp+0x20],rdi
    0x20faaad: call   1e25910 <FAutoVariable<unsigned int, GameCore::AI::GlobalAi>::operator=(unsigned int&&)@plt>
    0x20faab2: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20faab7: mov    rdi,rax
    0x20faaba: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x20faabf: mov    rbp,rax
    0x20faac2: mov    rdi,rbp
    0x20faac5: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20faaca: mov    rbx,rax
    0x20faacd: mov    rdi,rbp
    0x20faad0: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20faad5: mov    r14,rax
    0x20faad8: cmp    rbx,r14
    0x20faadb: mov    QWORD PTR [rsp+0x58],r15
    0x20faae0: mov    DWORD PTR [rsp+0x8],r13d
    0x20faae5: je     20facf4
    0x20faaeb: lea    rax,[r15+0x98]
    0x20faaf2: mov    QWORD PTR [rsp+0x38],rax
    0x20faaf7: mov    eax,r13d
    0x20faafa: mov    QWORD PTR [rsp+0x40],rax
    0x20faaff: xor    eax,eax
    0x20fab01: mov    QWORD PTR [rsp+0x30],rax
    0x20fab06: lea    r12,[rsp+0x18]
    0x20fab0b: mov    QWORD PTR [rsp+0x28],r14
    0x20fab10: mov    rbp,QWORD PTR [rbx]
    0x20fab13: mov    rdi,rbp
    0x20fab16: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20fab1b: test   al,al
    0x20fab1d: jne    20fac88
    0x20fab23: mov    QWORD PTR [rsp+0x48],rbx
    0x20fab28: mov    rdi,QWORD PTR [r15+0xf0]
    0x20fab2f: test   rdi,rdi
    0x20fab32: je     20fab4d
    0x20fab34: mov    rax,QWORD PTR [rsp+0x20]
    0x20fab39: mov    QWORD PTR [rsp+0x18],rax
    0x20fab3e: add    rdi,0x38
    0x20fab42: mov    rsi,r12
    0x20fab45: mov    rdx,r12
    0x20fab48: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x20fab4d: add    DWORD PTR [r15+0xf8],0x1
    0x20fab55: mov    rdi,rbp
    0x20fab58: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20fab5d: mov    r14d,eax
    0x20fab60: mov    rdi,rbp
    0x20fab63: call   1f4eb90 <GameCore::Player::Instance::GetStartingValues()@plt>
    0x20fab68: mov    rdi,rax
    0x20fab6b: call   1ebe6b0 <GameCore::Player::StartingValues::GetLocation() const@plt>
    0x20fab70: mov    rdi,r12
    0x20fab73: mov    rsi,rax
    0x20fab76: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20fab7b: mov    r15d,0xffffffff
    0x20fab81: lea    rbp,[rsp+0x90]
    0x20fab89: nop    DWORD PTR [rax+0x0]
    0x20fab90: mov    r13d,0xffffffff
    0x20fab96: mov    DWORD PTR [rsp+0xc],r15d
    0x20fab9b: nop    DWORD PTR [rax+rax*1+0x0]
    0x20faba0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20faba5: mov    rbx,rax
    0x20faba8: mov    rdi,rbp
    0x20fabab: mov    rsi,r12
    0x20fabae: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20fabb3: mov    r8d,0x1
    0x20fabb9: mov    rdi,rbx
    0x20fabbc: mov    rsi,rbp
    0x20fabbf: mov    edx,r15d
    0x20fabc2: mov    DWORD PTR [rsp+0x10],r13d
    0x20fabc7: mov    ecx,r13d
    0x20fabca: call   1f786b0 <GameCore::Map::IInstance::GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord, int, int, int) const@plt>
    0x20fabcf: mov    rbx,rax
    0x20fabd2: test   rbx,rbx
    0x20fabd5: je     20fac53
    0x20fabd7: mov    rax,QWORD PTR [rsp+0x30]
    0x20fabdc: add    eax,0x1
    0x20fabdf: mov    QWORD PTR [rsp+0x30],rax
    0x20fabe4: cmp    DWORD PTR [rsp+0x8],0x0
    0x20fabe9: je     20fac53
    0x20fabeb: xor    r13d,r13d
    0x20fabee: mov    rbp,QWORD PTR [rsp+0x40]
    0x20fabf3: mov    r12,QWORD PTR [rsp+0x38]
    0x20fabf8: lea    r15,[rsp+0x50]
    0x20fabfd: nop    DWORD PTR [rax]
    0x20fac00: xor    ecx,ecx
    0x20fac02: mov    rdi,rbx
    0x20fac05: mov    esi,r13d
    0x20fac08: mov    edx,r14d
    0x20fac0b: call   1e71110 <GameCore::Map::Plot::Instance::GetYield(GameCore::YieldTypes, GameCore::PlayerTypes, bool) const@plt>
    0x20fac10: mov    rdi,r15
    0x20fac13: mov    esi,eax
    0x20fac15: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20fac1a: mov    rdi,r12
    0x20fac1d: call   1f60ad0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20fac22: mov    rdi,rax
    0x20fac25: mov    rsi,r13
    0x20fac28: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20fac2d: mov    rdi,rax
    0x20fac30: mov    rsi,r15
    0x20fac33: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20fac38: add    r13,0x1
    0x20fac3c: cmp    rbp,r13
    0x20fac3f: jne    20fac00
    0x20fac41: lea    r12,[rsp+0x18]
    0x20fac46: lea    rbp,[rsp+0x90]
    0x20fac4e: mov    r15d,DWORD PTR [rsp+0xc]
    0x20fac53: mov    r13d,DWORD PTR [rsp+0x10]
    0x20fac58: add    r13d,0x1
    0x20fac5c: cmp    r13d,0x2
    0x20fac60: jne    20faba0
    0x20fac66: add    r15d,0x1
    0x20fac6a: cmp    r15d,0x2
    0x20fac6e: jne    20fab90
    0x20fac74: mov    r15,QWORD PTR [rsp+0x58]
    0x20fac79: mov    rbx,QWORD PTR [rsp+0x48]
    0x20fac7e: mov    r14,QWORD PTR [rsp+0x28]
    0x20fac83: mov    r13d,DWORD PTR [rsp+0x8]
    0x20fac88: add    rbx,0x8
    0x20fac8c: cmp    rbx,r14
    0x20fac8f: jne    20fab10
    0x20fac95: mov    r12,QWORD PTR [rsp+0x30]
    0x20fac9a: test   r12d,r12d
    0x20fac9d: jle    20facfb
    0x20fac9f: test   r13d,r13d
    0x20faca2: je     20facfb
    0x20faca4: xor    ebx,ebx
    0x20faca6: lea    r14,[rsp+0x18]
    0x20facab: mov    rbp,QWORD PTR [rsp+0x40]
    0x20facb0: mov    r13,rbp
    0x20facb3: mov    rbp,QWORD PTR [rsp+0x38]
    0x20facb8: nop    DWORD PTR [rax+rax*1+0x0]
    0x20facc0: mov    rdi,r14
    0x20facc3: mov    esi,r12d
    0x20facc6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20faccb: mov    rdi,rbp
    0x20facce: call   1f60ad0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20facd3: mov    rdi,rax
    0x20facd6: mov    rsi,rbx
    0x20facd9: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20facde: mov    rdi,rax
    0x20face1: mov    rsi,r14
    0x20face4: call   1eeff40 <FixedPointT<8u>::operator/=(FixedPointT<8u> const&)@plt>
    0x20face9: add    rbx,0x1
    0x20faced: cmp    r13,rbx
    0x20facf0: jne    20facc0
    0x20facf2: jmp    20facfb
    0x20facf4: xor    eax,eax
    0x20facf6: mov    QWORD PTR [rsp+0x30],rax
    0x20facfb: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20fad00: mov    rdi,rax
    0x20fad03: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x20fad08: mov    rbx,rax
    0x20fad0b: mov    rdi,rbx
    0x20fad0e: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20fad13: mov    rbp,rax
    0x20fad16: mov    rdi,rbx
    0x20fad19: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20fad1e: mov    r14,rax
    0x20fad21: cmp    rbp,r14
    0x20fad24: je     20faef9
    0x20fad2a: lea    rax,[r15+0x98]
    0x20fad31: mov    QWORD PTR [rsp+0x40],rax
    0x20fad36: lea    rax,[r15+0xc0]
    0x20fad3d: mov    QWORD PTR [rsp+0x38],rax
    0x20fad42: mov    eax,DWORD PTR [rsp+0x8]
    0x20fad46: mov    QWORD PTR [rsp+0x48],rax
    0x20fad4b: mov    QWORD PTR [rsp+0x60],r14
    0x20fad50: mov    rbx,QWORD PTR [rbp+0x0]
    0x20fad54: mov    rdi,rbx
    0x20fad57: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20fad5c: test   al,al
    0x20fad5e: jne    20faeec
    0x20fad64: mov    QWORD PTR [rsp+0x68],rbp
    0x20fad69: mov    rdi,rbx
    0x20fad6c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20fad71: mov    DWORD PTR [rsp+0xc],eax
    0x20fad75: mov    rdi,rbx
    0x20fad78: call   1f4eb90 <GameCore::Player::Instance::GetStartingValues()@plt>
    0x20fad7d: mov    rdi,rax
    0x20fad80: call   1ebe6b0 <GameCore::Player::StartingValues::GetLocation() const@plt>
    0x20fad85: lea    rdi,[rsp+0x18]
    0x20fad8a: mov    rsi,rax
    0x20fad8d: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20fad92: mov    DWORD PTR [rsp+0x20],0xffffffff
    0x20fad9a: nop    WORD PTR [rax+rax*1+0x0]
    0x20fada0: mov    DWORD PTR [rsp+0x28],0xffffffff
    0x20fada8: nop    DWORD PTR [rax+rax*1+0x0]
    0x20fadb0: cmp    DWORD PTR [rsp+0x20],0x0
    0x20fadb5: lea    r13,[rsp+0x50]
    0x20fadba: lea    r14,[rsp+0x88]
    0x20fadc2: lea    rbp,[rsp+0x78]
    0x20fadc7: lea    r12,[rsp+0x70]
    0x20fadcc: lea    r15,[rsp+0x80]
    0x20fadd4: je     20fade4
    0x20fadd6: mov    eax,DWORD PTR [rsp+0x28]
    0x20fadda: cmp    DWORD PTR [rsp+0x20],eax
    0x20fadde: je     20faeb5
    0x20fade4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20fade9: mov    esi,DWORD PTR [rsp+0x18]
    0x20faded: add    esi,DWORD PTR [rsp+0x20]
    0x20fadf1: mov    edx,DWORD PTR [rsp+0x1c]
    0x20fadf5: add    edx,DWORD PTR [rsp+0x28]
    0x20fadf9: mov    rdi,rax
    0x20fadfc: call   1f22130 <GameCore::Map::IInstance::GetPlotAtHex(int, int) const@plt>
    0x20fae01: mov    QWORD PTR [rsp+0x10],rax
    0x20fae06: test   rax,rax
    0x20fae09: je     20faeb5
    0x20fae0f: cmp    DWORD PTR [rsp+0x8],0x0
    0x20fae14: je     20faeb5
    0x20fae1a: xor    ebx,ebx
    0x20fae1c: nop    DWORD PTR [rax+0x0]
    0x20fae20: mov    rdi,QWORD PTR [rsp+0x40]
    0x20fae25: call   1f60ad0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20fae2a: mov    rdi,rax
    0x20fae2d: mov    rsi,rbx
    0x20fae30: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20fae35: mov    rdi,r13
    0x20fae38: mov    rsi,rax
    0x20fae3b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20fae40: xor    ecx,ecx
    0x20fae42: mov    rdi,QWORD PTR [rsp+0x10]
    0x20fae47: mov    esi,ebx
    0x20fae49: mov    edx,DWORD PTR [rsp+0xc]
    0x20fae4d: call   1e71110 <GameCore::Map::Plot::Instance::GetYield(GameCore::YieldTypes, GameCore::PlayerTypes, bool) const@plt>
    0x20fae52: mov    rdi,r14
    0x20fae55: mov    esi,eax
    0x20fae57: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20fae5c: mov    rdi,rbp
    0x20fae5f: mov    rsi,r14
    0x20fae62: mov    rdx,r13
    0x20fae65: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20fae6a: mov    rdi,r12
    0x20fae6d: mov    rsi,r14
    0x20fae70: mov    rdx,r13
    0x20fae73: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20fae78: mov    rdi,r15
    0x20fae7b: mov    rsi,rbp
    0x20fae7e: mov    rdx,r12
    0x20fae81: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20fae86: mov    rdi,QWORD PTR [rsp+0x38]
    0x20fae8b: call   1f60ad0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20fae90: mov    rdi,rax
    0x20fae93: mov    rsi,rbx
    0x20fae96: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20fae9b: mov    rdi,rax
    0x20fae9e: mov    rsi,r15
    0x20faea1: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20faea6: add    rbx,0x1
    0x20faeaa: cmp    QWORD PTR [rsp+0x48],rbx
    0x20faeaf: jne    20fae20
    0x20faeb5: mov    eax,DWORD PTR [rsp+0x28]
    0x20faeb9: add    eax,0x1
    0x20faebc: mov    DWORD PTR [rsp+0x28],eax
    0x20faec0: cmp    eax,0x2
    0x20faec3: jne    20fadb0
    0x20faec9: mov    eax,DWORD PTR [rsp+0x20]
    0x20faecd: add    eax,0x1
    0x20faed0: mov    DWORD PTR [rsp+0x20],eax
    0x20faed4: cmp    eax,0x2
    0x20faed7: jne    20fada0
    0x20faedd: mov    r15,QWORD PTR [rsp+0x58]
    0x20faee2: mov    rbp,QWORD PTR [rsp+0x68]
    0x20faee7: mov    r14,QWORD PTR [rsp+0x60]
    0x20faeec: add    rbp,0x8
    0x20faef0: cmp    rbp,r14
    0x20faef3: jne    20fad50
    0x20faef9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20faefe: cmp    ecx,0x2
    0x20faf01: mov    eax,DWORD PTR [rsp+0x8]
    0x20faf05: jl     20faf95
    0x20faf0b: test   eax,eax
    0x20faf0d: je     20faf95
    0x20faf13: add    ecx,0xffffffff
    0x20faf16: cvtsi2ss xmm0,ecx
    0x20faf1a: movss  DWORD PTR [rsp+0xc],xmm0
    0x20faf20: add    r15,0xc0
    0x20faf27: mov    ebp,eax
    0x20faf29: xor    ebx,ebx
    0x20faf2b: nop    DWORD PTR [rax+rax*1+0x0]
    0x20faf30: mov    rdi,r15
    0x20faf33: call   1f60ad0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20faf38: mov    rdi,rax
    0x20faf3b: mov    rsi,rbx
    0x20faf3e: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20faf43: mov    rdi,rax
    0x20faf46: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x20faf4b: divss  xmm0,DWORD PTR [rsp+0xc]
    0x20faf51: ucomiss xmm0,DWORD PTR [rip+0xd02c28]        # 2dfdb80 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x50>
    0x20faf58: jb     20faf60
    0x20faf5a: sqrtss xmm0,xmm0
    0x20faf5e: jmp    20faf65
    0x20faf60: call   1e66db0 <sqrtf@plt>
    0x20faf65: movss  DWORD PTR [rsp+0x10],xmm0
    0x20faf6b: mov    rdi,r15
    0x20faf6e: call   1f60ad0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20faf73: mov    rdi,rax
    0x20faf76: mov    rsi,rbx
    0x20faf79: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20faf7e: mov    rdi,rax
    0x20faf81: movss  xmm0,DWORD PTR [rsp+0x10]
    0x20faf87: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20faf8c: add    rbx,0x1
    0x20faf90: cmp    rbp,rbx
    0x20faf93: jne    20faf30
    0x20faf95: add    rsp,0x98
    0x20faf9c: pop    rbx
    0x20faf9d: pop    r12
    0x20faf9f: pop    r13
    0x20fafa1: pop    r14
    0x20fafa3: pop    r15
    0x20fafa5: pop    rbp
    0x20fafa6: ret
    */
    throw "TODO: reconstruct 0x20faa70";
}
// XP2 pending 0x20fafb0
void c6::GlobalAi::InitializePostLoad() {
    /* XP2 assembly
    0x20fafb0: ret
    */
    throw "TODO: reconstruct 0x20fafb0";
}
// XP2 pending 0x20f9a30
void c6::GlobalAi::InitializeAnalyzers() {
    /* XP2 assembly
    0x20f9a30: jmp    1ea4210 <GameCore::AI::GlobalAi::InitializeModifierAnalyzers()@plt>
    */
    throw "TODO: reconstruct 0x20f9a30";
}
// XP2 pending 0x20fafc0
GameCore::FixedPoint c6::GlobalAi::GetAverageYield(GameCore::YieldTypes yield) const {
    /* XP2 assembly
    0x20fafc0: push   rbx
    0x20fafc1: mov    rbx,rdi
    0x20fafc4: lea    rdi,[rsi+0xa8]
    0x20fafcb: movsxd rsi,edx
    0x20fafce: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x20fafd3: mov    rdi,rbx
    0x20fafd6: mov    rsi,rax
    0x20fafd9: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20fafde: mov    rax,rbx
    0x20fafe1: pop    rbx
    0x20fafe2: ret
    */
    throw "TODO: reconstruct 0x20fafc0";
}
// XP2 pending 0x20faff0
GameCore::FixedPoint c6::GlobalAi::GetAverageYieldError(GameCore::YieldTypes yield) const {
    /* XP2 assembly
    0x20faff0: push   rbx
    0x20faff1: mov    rbx,rdi
    0x20faff4: lea    rdi,[rsi+0xd0]
    0x20faffb: movsxd rsi,edx
    0x20faffe: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x20fb003: mov    rdi,rbx
    0x20fb006: mov    rsi,rax
    0x20fb009: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20fb00e: mov    rax,rbx
    0x20fb011: pop    rbx
    0x20fb012: ret
    */
    throw "TODO: reconstruct 0x20faff0";
}
// XP2 pending 0x1fe5720
uint c6::GlobalAi::GetNumStartingCities() const {
    /* XP2 assembly
    0x1fe5720: mov    eax,DWORD PTR [rdi+0xf8]
    0x1fe5726: ret
    */
    throw "TODO: reconstruct 0x1fe5720";
}
// XP2 pending 0x2020cb0
void c6::GlobalAi::ProcessAi() {
    /* XP2 assembly
    0x2020cb0: push   rbx
    0x2020cb1: sub    rsp,0x10
    0x2020cb5: mov    rbx,rdi
    0x2020cb8: mov    rdi,QWORD PTR [rbx+0x108]
    0x2020cbf: test   rdi,rdi
    0x2020cc2: je     2020ce1
    0x2020cc4: lea    rax,[rbx+0x100]
    0x2020ccb: mov    QWORD PTR [rsp+0x8],rax
    0x2020cd0: add    rdi,0x38
    0x2020cd4: lea    rsi,[rsp+0x8]
    0x2020cd9: mov    rdx,rsi
    0x2020cdc: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x2020ce1: add    DWORD PTR [rbx+0x110],0x1
    0x2020ce8: add    rsp,0x10
    0x2020cec: pop    rbx
    0x2020ced: ret
    */
    throw "TODO: reconstruct 0x2020cb0";
}
// XP2 pending 0x2020e80
void c6::GlobalAi::EndAiProcessing() {
    /* XP2 assembly
    0x2020e80: push   rbx
    0x2020e81: sub    rsp,0x10
    0x2020e85: mov    rbx,rdi
    0x2020e88: mov    rdi,QWORD PTR [rbx+0x108]
    0x2020e8f: test   rdi,rdi
    0x2020e92: je     2020eb1
    0x2020e94: lea    rax,[rbx+0x100]
    0x2020e9b: mov    QWORD PTR [rsp+0x8],rax
    0x2020ea0: add    rdi,0x38
    0x2020ea4: lea    rsi,[rsp+0x8]
    0x2020ea9: mov    rdx,rsi
    0x2020eac: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x2020eb1: add    DWORD PTR [rbx+0x110],0xffffffff
    0x2020eb8: add    rsp,0x10
    0x2020ebc: pop    rbx
    0x2020ebd: ret
    */
    throw "TODO: reconstruct 0x2020e80";
}
// XP2 pending 0x20fb020
void c6::GlobalAi::SubmitJob(Platform::Job & job, const char * jobName) {
    /* XP2 assembly
    0x20fb020: push   r15
    0x20fb022: push   r14
    0x20fb024: push   rbx
    0x20fb025: sub    rsp,0x10
    0x20fb029: mov    rax,rdx
    0x20fb02c: mov    r14,rsi
    0x20fb02f: mov    rbx,QWORD PTR [rdi+0x438]
    0x20fb036: lea    r15,[rdi+0x428]
    0x20fb03d: mov    rdi,rsp
    0x20fb040: mov    edx,0x1f
    0x20fb045: mov    rsi,rax
    0x20fb048: call   1f84830 <Platform::JobID::JobID(char const*, unsigned int)@plt>
    0x20fb04d: mov    rcx,QWORD PTR [rsp]
    0x20fb051: mov    r8,QWORD PTR [rsp+0x8]
    0x20fb056: mov    rdi,rbx
    0x20fb059: mov    rsi,r14
    0x20fb05c: mov    rdx,r15
    0x20fb05f: call   1ec0f30 <Platform::JobManager::PushJobOntoList(unsigned long, Platform::Job*, Platform::JobSet*, Platform::JobID)@plt>
    0x20fb064: add    rsp,0x10
    0x20fb068: pop    rbx
    0x20fb069: pop    r14
    0x20fb06b: pop    r15
    0x20fb06d: ret
    */
    throw "TODO: reconstruct 0x20fb020";
}
// XP2 pending 0x20fb070
void c6::GlobalAi::RunJobs() {
    /* XP2 assembly
    0x20fb070: push   rbx
    0x20fb071: mov    rbx,rdi
    0x20fb074: cmp    BYTE PTR [rbx+0x2e74],0x0
    0x20fb07b: jne    20fb0aa
    0x20fb07d: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x20fb082: mov    rcx,QWORD PTR [rax]
    0x20fb085: mov    rdi,rax
    0x20fb088: call   QWORD PTR [rcx+0x30]
    0x20fb08b: mov    BYTE PTR [rbx+0x2e75],al
    0x20fb091: test   al,al
    0x20fb093: je     20fb0a3
    0x20fb095: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x20fb09a: mov    rcx,QWORD PTR [rax]
    0x20fb09d: mov    rdi,rax
    0x20fb0a0: call   QWORD PTR [rcx+0x38]
    0x20fb0a3: mov    BYTE PTR [rbx+0x2e74],0x1
    0x20fb0aa: mov    rdi,QWORD PTR [rbx+0x438]
    0x20fb0b1: pop    rbx
    0x20fb0b2: jmp    1e23470 <Platform::JobManager::SpawnList(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x20fb070";
}
// XP2 pending 0x20faa30
void c6::GlobalAi::WaitForJobs() {
    /* XP2 assembly
    0x20faa30: push   rbx
    0x20faa31: mov    rbx,rdi
    0x20faa34: lea    rdi,[rbx+0x428]
    0x20faa3b: xor    esi,esi
    0x20faa3d: xor    edx,edx
    0x20faa3f: call   1e69ea0 <Platform::JobSet::Wait(char const*, unsigned int)@plt>
    0x20faa44: mov    BYTE PTR [rbx+0x2e74],0x0
    0x20faa4b: cmp    BYTE PTR [rbx+0x2e75],0x0
    0x20faa52: je     20faa62
    0x20faa54: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x20faa59: mov    rcx,QWORD PTR [rax]
    0x20faa5c: mov    rdi,rax
    0x20faa5f: call   QWORD PTR [rcx+0x40]
    0x20faa62: mov    BYTE PTR [rbx+0x2e75],0x0
    0x20faa69: pop    rbx
    0x20faa6a: ret
    */
    throw "TODO: reconstruct 0x20faa30";
}
// XP2 pending 0x20fb0c0
bool c6::GlobalAi::AreJobsRunning() const {
    /* XP2 assembly
    0x20fb0c0: mov    al,BYTE PTR [rdi+0x2e74]
    0x20fb0c6: ret
    */
    throw "TODO: reconstruct 0x20fb0c0";
}
// XP2 pending 0x21c14b0
bool c6::GlobalAi::IsInitialized() const {
    /* XP2 assembly
    0x21c14b0: cmp    DWORD PTR [rdi+0x2e70],0x2
    0x21c14b7: sete   al
    0x21c14ba: ret
    */
    throw "TODO: reconstruct 0x21c14b0";
}
// XP2 pending 0x203af60
GameCore::AI::GameEffectAnalyzer & c6::GlobalAi::GetEffectAnalyzer() {
    /* XP2 assembly
    0x203af60: lea    rax,[rdi+0x1d0]
    0x203af67: ret
    */
    throw "TODO: reconstruct 0x203af60";
}
// XP2 pending 0x28e1440
GameCore::AI::MayhemTracker & c6::GlobalAi::GetMayhemTracker() {
    /* XP2 assembly
    0x28e1440: add    rdi,0x158
    0x28e1447: jmp    1e81460 <FAutoVariable<GameCore::AI::MayhemTracker, GameCore::AI::GlobalAi>::edit()@plt>
    */
    throw "TODO: reconstruct 0x28e1440";
}
// XP2 pending 0x21c1230
const GameCore::AI::UnitEfficiencyManager & c6::GlobalAi::GetUnitEfficiencyManager() const {
    /* XP2 assembly
    0x21c1230: lea    rax,[rdi+0x188]
    0x21c1237: ret
    */
    throw "TODO: reconstruct 0x21c1230";
}
// XP2 pending 0x201cd20
GameCore::AI::Control::Factory & c6::GlobalAi::GetControlFactory() {
    /* XP2 assembly
    0x201cd20: add    rdi,0x170
    0x201cd27: jmp    1e8a5c0 <FAutoVariable<GameCore::AI::Control::Factory, GameCore::AI::GlobalAi>::edit()@plt>
    */
    throw "TODO: reconstruct 0x201cd20";
}
// XP2 pending 0x1fcc610
GameCore::AI::BoostSupportFunctions & c6::GlobalAi::GetBoostSupport() {
    /* XP2 assembly
    0x1fcc610: lea    rax,[rdi+0x2f0]
    0x1fcc617: ret
    */
    throw "TODO: reconstruct 0x1fcc610";
}
// XP2 pending 0x2096830
const GameCore::AI::DiplomaticSupport & c6::GlobalAi::GetDiplomaticSupport() const {
    /* XP2 assembly
    0x2096830: lea    rax,[rdi+0x318]
    0x2096837: ret
    */
    throw "TODO: reconstruct 0x2096830";
}
// XP2 pending 0x2037ae0
const GameCore::AI::CongressSupport & c6::GlobalAi::GetCongressSupport() const {
    /* XP2 assembly
    0x2037ae0: lea    rax,[rdi+0x368]
    0x2037ae7: ret
    */
    throw "TODO: reconstruct 0x2037ae0";
}
// XP2 pending 0x21664a0
GameCore::AI::Operation::OperationConditionFunctions & c6::GlobalAi::GetOperationsSupport() {
    /* XP2 assembly
    0x21664a0: lea    rax,[rdi+0x390]
    0x21664a7: ret
    */
    throw "TODO: reconstruct 0x21664a0";
}
// XP2 pending 0x21dd450
GameCore::AI::VictorySupportFunctions & c6::GlobalAi::GetVictorySupport() {
    /* XP2 assembly
    0x21dd450: lea    rax,[rdi+0x3b8]
    0x21dd457: ret
    */
    throw "TODO: reconstruct 0x21dd450";
}
// XP2 pending 0x208e540
GameCore::AI::DiplomaticActionEvaluators & c6::GlobalAi::GetDiplomaticActionEvaluators() {
    /* XP2 assembly
    0x208e540: mov    rax,QWORD PTR [rdi+0x3e0]
    0x208e547: ret
    */
    throw "TODO: reconstruct 0x208e540";
}
// XP2 pending 0x2127fd0
GameCore::FixedPoint c6::GlobalAi::GetDefaultAiDiscount() const {
    /* XP2 assembly
    0x2127fd0: push   rbx
    0x2127fd1: mov    rbx,rdi
    0x2127fd4: add    rsi,0x128
    0x2127fdb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2127fe0: mov    rax,rbx
    0x2127fe3: pop    rbx
    0x2127fe4: ret
    */
    throw "TODO: reconstruct 0x2127fd0";
}
// XP2 pending 0x1fcc8e0
int c6::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon horizon) const {
    /* XP2 assembly
    0x1fcc8e0: push   rax
    0x1fcc8e1: add    rdi,0x140
    0x1fcc8e8: movsxd rsi,esi
    0x1fcc8eb: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fcc8f0: mov    eax,DWORD PTR [rax]
    0x1fcc8f2: pop    rcx
    0x1fcc8f3: ret
    */
    throw "TODO: reconstruct 0x1fcc8e0";
}
// XP2 pending 0x20fb0d0
bool c6::GlobalAi::HasAiPersonality(const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x20fb0d0: push   rbx
    0x20fb0d1: mov    rbx,rdi
    0x20fb0d4: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20fb0d9: test   al,al
    0x20fb0db: je     20fb0e1
    0x20fb0dd: mov    al,0x1
    0x20fb0df: pop    rbx
    0x20fb0e0: ret
    0x20fb0e1: mov    rdi,rbx
    0x20fb0e4: pop    rbx
    0x20fb0e5: jmp    1e29dc0 <GameCore::Player::Instance::WasEverAlive() const@plt>
    */
    throw "TODO: reconstruct 0x20fb0d0";
}
// XP2 pending 0x20fb0f0
GameCore::LeaderTypes c6::GlobalAi::GetLeaderType(const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x20fb0f0: push   r15
    0x20fb0f2: push   r14
    0x20fb0f4: push   rbx
    0x20fb0f5: mov    rbx,rdi
    0x20fb0f8: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20fb0fd: test   al,al
    0x20fb0ff: je     20fb161
    0x20fb101: mov    r15,QWORD PTR [rip+0x1a12b28]        # 3b0dc30 <GameCore::AI::GlobalAi::s_barbarianLeader-0xf2028>
    0x20fb108: cmp    DWORD PTR [r15],0x0
    0x20fb10c: jns    20fb158
    0x20fb10e: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x20fb113: mov    r14,rax
    0x20fb116: mov    rdi,r14
    0x20fb119: call   1e517d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::begin() const@plt>
    0x20fb11e: mov    rbx,rax
    0x20fb121: jmp    20fb134
    0x20fb123: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20fb130: add    rbx,0x8
    0x20fb134: mov    rdi,r14
    0x20fb137: call   1ed2bf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::end() const@plt>
    0x20fb13c: cmp    rbx,rax
    0x20fb13f: je     20fb158
    0x20fb141: mov    rdi,QWORD PTR [rbx]
    0x20fb144: call   1ea57e0 <GameCore::Definition::Leader::IsIsBarbarianLeader() const@plt>
    0x20fb149: test   al,al
    0x20fb14b: je     20fb130
    0x20fb14d: mov    rdi,QWORD PTR [rbx]
    0x20fb150: call   1e947a0 <GameCore::Definition::Leader::GetCollectionIndex() const@plt>
    0x20fb155: mov    DWORD PTR [r15],eax
    0x20fb158: mov    eax,DWORD PTR [r15]
    0x20fb15b: pop    rbx
    0x20fb15c: pop    r14
    0x20fb15e: pop    r15
    0x20fb160: ret
    0x20fb161: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x20fb166: mov    r14,rax
    0x20fb169: mov    rdi,rbx
    0x20fb16c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20fb171: mov    rdi,r14
    0x20fb174: mov    esi,eax
    0x20fb176: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x20fb17b: mov    rdi,rax
    0x20fb17e: call   1fb8a60 <GameCore::Configuration::Player::Instance::GetLeaderTypeID() const@plt>
    0x20fb183: mov    edi,eax
    0x20fb185: pop    rbx
    0x20fb186: pop    r14
    0x20fb188: pop    r15
    0x20fb18a: jmp    1ea4eb0 <GameCore::Types::GetIndex(GameCore::LeaderTypes)@plt>
    */
    throw "TODO: reconstruct 0x20fb0f0";
}
// XP2 pending 0x20fb190
GameCore::AgendaTypes c6::GlobalAi::GetHistoricalAgenda(const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x20fb190: push   r14
    0x20fb192: push   rbx
    0x20fb193: push   rax
    0x20fb194: mov    rbx,rdi
    0x20fb197: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20fb19c: test   al,al
    0x20fb19e: jne    20fb1ef
    0x20fb1a0: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x20fb1a5: mov    r14,rax
    0x20fb1a8: mov    rdi,rbx
    0x20fb1ab: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20fb1b0: mov    rdi,r14
    0x20fb1b3: mov    esi,eax
    0x20fb1b5: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x20fb1ba: mov    rdi,rax
    0x20fb1bd: call   1f81650 <GameCore::Configuration::Player::Instance::GetAgendaTypeID() const@plt>
    0x20fb1c2: mov    ebx,eax
    0x20fb1c4: lea    eax,[rbx+0x1]
    0x20fb1c7: cmp    eax,0x2
    0x20fb1ca: jb     20fb1ef
    0x20fb1cc: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x20fb1d1: mov    rdi,rax
    0x20fb1d4: mov    esi,ebx
    0x20fb1d6: call   1f39790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::Find(unsigned int) const@plt>
    0x20fb1db: test   rax,rax
    0x20fb1de: je     20fb1ef
    0x20fb1e0: mov    rdi,rax
    0x20fb1e3: add    rsp,0x8
    0x20fb1e7: pop    rbx
    0x20fb1e8: pop    r14
    0x20fb1ea: jmp    1f7d1e0 <GameCore::Definition::Agenda::GetCollectionIndex() const@plt>
    0x20fb1ef: mov    eax,0xffffffff
    0x20fb1f4: add    rsp,0x8
    0x20fb1f8: pop    rbx
    0x20fb1f9: pop    r14
    0x20fb1fb: ret
    */
    throw "TODO: reconstruct 0x20fb190";
}
// XP2 pending 0x21272d0
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetAgendaHandler() {
    /* XP2 assembly
    0x21272d0: lea    rax,[rdi+0x440]
    0x21272d7: ret
    */
    throw "TODO: reconstruct 0x21272d0";
}
// XP2 pending 0x203a900
GameCore::AI::Lists::Handler<bool> & c6::GlobalAi::GetCivicsHandler() {
    /* XP2 assembly
    0x203a900: lea    rax,[rdi+0x590]
    0x203a907: ret
    */
    throw "TODO: reconstruct 0x203a900";
}
// XP2 pending 0x203a910
GameCore::AI::Lists::Handler<bool> & c6::GlobalAi::GetPoliciesHandler() {
    /* XP2 assembly
    0x203a910: lea    rax,[rdi+0x6e0]
    0x203a917: ret
    */
    throw "TODO: reconstruct 0x203a910";
}
// XP2 pending 0x2127340
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetProjectsHandler() {
    /* XP2 assembly
    0x2127340: lea    rax,[rdi+0x830]
    0x2127347: ret
    */
    throw "TODO: reconstruct 0x2127340";
}
// XP2 pending 0x203a920
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetResolutionHandler() {
    /* XP2 assembly
    0x203a920: lea    rax,[rdi+0x980]
    0x203a927: ret
    */
    throw "TODO: reconstruct 0x203a920";
}
// XP2 pending 0x203a930
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetDiscussionHandler() {
    /* XP2 assembly
    0x203a930: lea    rax,[rdi+0xad0]
    0x203a937: ret
    */
    throw "TODO: reconstruct 0x203a930";
}
// XP2 pending 0x218a100
GameCore::AI::Lists::Handler<bool> & c6::GlobalAi::GetTechsHandler() {
    /* XP2 assembly
    0x218a100: lea    rax,[rdi+0xc20]
    0x218a107: ret
    */
    throw "TODO: reconstruct 0x218a100";
}
// XP2 pending 0x21ddad0
GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo> & c6::GlobalAi::GetTriggeredTreesHandler() {
    /* XP2 assembly
    0x21ddad0: lea    rax,[rdi+0xd70]
    0x21ddad7: ret
    */
    throw "TODO: reconstruct 0x21ddad0";
}
// XP2 pending 0x1fcc340
GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport> & c6::GlobalAi::GetTechBoostHandler() {
    /* XP2 assembly
    0x1fcc340: lea    rax,[rdi+0x12c0]
    0x1fcc347: ret
    */
    throw "TODO: reconstruct 0x1fcc340";
}
// XP2 pending 0x2126540
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetWondersHandler() {
    /* XP2 assembly
    0x2126540: lea    rax,[rdi+0xed0]
    0x2126547: ret
    */
    throw "TODO: reconstruct 0x2126540";
}
// XP2 pending 0x2126550
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetDistrictsHandler() {
    /* XP2 assembly
    0x2126550: lea    rax,[rdi+0x1020]
    0x2126557: ret
    */
    throw "TODO: reconstruct 0x2126550";
}
// XP2 pending 0x21272e0
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetCommemorationsHandler() {
    /* XP2 assembly
    0x21272e0: lea    rax,[rdi+0x1170]
    0x21272e7: ret
    */
    throw "TODO: reconstruct 0x21272e0";
}
// XP2 pending 0x206e310
GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference> & c6::GlobalAi::GetAllianceHandler() {
    /* XP2 assembly
    0x206e310: lea    rax,[rdi+0x1450]
    0x206e317: ret
    */
    throw "TODO: reconstruct 0x206e310";
}
// XP2 pending 0x206e320
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetDiploActionHandler() {
    /* XP2 assembly
    0x206e320: lea    rax,[rdi+0x15a0]
    0x206e327: ret
    */
    throw "TODO: reconstruct 0x206e320";
}
// XP2 pending 0x2126570
GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation> & c6::GlobalAi::GetCitySiteHandler() {
    /* XP2 assembly
    0x2126570: lea    rax,[rdi+0x16f0]
    0x2126577: ret
    */
    throw "TODO: reconstruct 0x2126570";
}
// XP2 pending 0x2127330
GameCore::AI::Lists::Handler<FixedPointT<8> > & c6::GlobalAi::GetPseudoYieldBonusHandler() {
    /* XP2 assembly
    0x2127330: lea    rax,[rdi+0x18b0]
    0x2127337: ret
    */
    throw "TODO: reconstruct 0x2127330";
}
// XP2 pending 0x214f650
GameCore::AI::Lists::Handler<FixedPointT<8> > & c6::GlobalAi::GetScoutUseHandler() {
    /* XP2 assembly
    0x214f650: lea    rax,[rdi+0x1a00]
    0x214f657: ret
    */
    throw "TODO: reconstruct 0x214f650";
}
// XP2 pending 0x2127310
GameCore::AI::Lists::Handler<FixedPointT<8> > & c6::GlobalAi::GetYieldBonusHandler() {
    /* XP2 assembly
    0x2127310: lea    rax,[rdi+0x1b50]
    0x2127317: ret
    */
    throw "TODO: reconstruct 0x2127310";
}
// XP2 pending 0x2127320
GameCore::AI::Lists::Handler<FixedPointT<8> > & c6::GlobalAi::GetYieldSensitivityHandler() {
    /* XP2 assembly
    0x2127320: lea    rax,[rdi+0x1ca0]
    0x2127327: ret
    */
    throw "TODO: reconstruct 0x2127320";
}
// XP2 pending 0x214f640
GameCore::AI::Lists::Handler<FixedPointT<8> > & c6::GlobalAi::GetUnitPreferenceHandler() {
    /* XP2 assembly
    0x214f640: lea    rax,[rdi+0x1df0]
    0x214f647: ret
    */
    throw "TODO: reconstruct 0x214f640";
}
// XP2 pending 0x21272f0
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetCitySettlementHandler() {
    /* XP2 assembly
    0x21272f0: lea    rax,[rdi+0x1f40]
    0x21272f7: ret
    */
    throw "TODO: reconstruct 0x21272f0";
}
// XP2 pending 0x2126560
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetCitySpecializationHandler() {
    /* XP2 assembly
    0x2126560: lea    rax,[rdi+0x2090]
    0x2126567: ret
    */
    throw "TODO: reconstruct 0x2126560";
}
// XP2 pending 0x215aa00
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetHomelandMoveHandler() {
    /* XP2 assembly
    0x215aa00: lea    rax,[rdi+0x21e0]
    0x215aa07: ret
    */
    throw "TODO: reconstruct 0x215aa00";
}
// XP2 pending 0x20a8a90
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetSavingsHandler() {
    /* XP2 assembly
    0x20a8a90: lea    rax,[rdi+0x2330]
    0x20a8a97: ret
    */
    throw "TODO: reconstruct 0x20a8a90";
}
// XP2 pending 0x215a9f0
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetTacticsMoveHandler() {
    /* XP2 assembly
    0x215a9f0: lea    rax,[rdi+0x2480]
    0x215a9f7: ret
    */
    throw "TODO: reconstruct 0x215a9f0";
}
// XP2 pending 0x214f620
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetOperationsHandler() {
    /* XP2 assembly
    0x214f620: lea    rax,[rdi+0x25d0]
    0x214f627: ret
    */
    throw "TODO: reconstruct 0x214f620";
}
// XP2 pending 0x214f630
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetPerWarOperationsHandler() {
    /* XP2 assembly
    0x214f630: lea    rax,[rdi+0x2720]
    0x214f637: ret
    */
    throw "TODO: reconstruct 0x214f630";
}
// XP2 pending 0x2127300
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetUnitPriorityHandler() {
    /* XP2 assembly
    0x2127300: lea    rax,[rdi+0x2870]
    0x2127307: ret
    */
    throw "TODO: reconstruct 0x2127300";
}
// XP2 pending 0x21dd530
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetVictoryStrategyHandler() {
    /* XP2 assembly
    0x21dd530: lea    rax,[rdi+0x29c0]
    0x21dd537: ret
    */
    throw "TODO: reconstruct 0x21dd530";
}
// XP2 pending 0x1fe4270
GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> > & c6::GlobalAi::GetCityEventHandler() {
    /* XP2 assembly
    0x1fe4270: lea    rax,[rdi+0x2b10]
    0x1fe4277: ret
    */
    throw "TODO: reconstruct 0x1fe4270";
}
// XP2 pending 0x20b9ee0
GameCore::AI::EspionageManager & c6::GlobalAi::GetEspionageManager() {
    /* XP2 assembly
    0x20b9ee0: lea    rax,[rdi+0x3e8]
    0x20b9ee7: ret
    */
    throw "TODO: reconstruct 0x20b9ee0";
}
// XP2 pending 0x2183450
GameCore::AI::ReligiousManager & c6::GlobalAi::GetReligiousManager() {
    /* XP2 assembly
    0x2183450: lea    rax,[rdi+0x408]
    0x2183457: ret
    */
    throw "TODO: reconstruct 0x2183450";
}
// XP2 pending 0x208ebb0
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetAllianceModifierAnalyzers(int allianceLevel) const {
    /* XP2 assembly
    0x208ebb0: movsxd rax,esi
    0x208ebb3: lea    rax,[rax+rax*2]
    0x208ebb7: lea    rax,[rdi+rax*8]
    0x208ebbb: add    rax,0x2c60
    0x208ebc1: ret
    */
    throw "TODO: reconstruct 0x208ebb0";
}
// XP2 pending 0x21d5230
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetBuildingModifierAnalyzers() const {
    /* XP2 assembly
    0x21d5230: lea    rax,[rdi+0x2cc0]
    0x21d5237: ret
    */
    throw "TODO: reconstruct 0x21d5230";
}
// XP2 pending 0x2127d20
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetCommemorationModifierAnalyzers() const {
    /* XP2 assembly
    0x2127d20: lea    rax,[rdi+0x2cd8]
    0x2127d27: ret
    */
    throw "TODO: reconstruct 0x2127d20";
}
// XP2 pending 0x21d6210
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetCongressResolutionOptionOneModifierAnalyzers() const {
    /* XP2 assembly
    0x21d6210: lea    rax,[rdi+0x2cf0]
    0x21d6217: ret
    */
    throw "TODO: reconstruct 0x21d6210";
}
// XP2 pending 0x21d6220
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetCongressResolutionOptionTwoModifierAnalyzers() const {
    /* XP2 assembly
    0x21d6220: lea    rax,[rdi+0x2d08]
    0x21d6227: ret
    */
    throw "TODO: reconstruct 0x21d6220";
}
// XP2 pending 0x21d5700
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetDistrictModifierAnalyzers() const {
    /* XP2 assembly
    0x21d5700: lea    rax,[rdi+0x2d20]
    0x21d5707: ret
    */
    throw "TODO: reconstruct 0x21d5700";
}
// XP2 pending 0x2118e40
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetGovernorModifierAnalyzers() const {
    /* XP2 assembly
    0x2118e40: lea    rax,[rdi+0x2d38]
    0x2118e47: ret
    */
    throw "TODO: reconstruct 0x2118e40";
}
// XP2 pending 0x2118f90
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetGovernorPromotionModifierAnalyzers() const {
    /* XP2 assembly
    0x2118f90: lea    rax,[rdi+0x2d50]
    0x2118f97: ret
    */
    throw "TODO: reconstruct 0x2118f90";
}
// XP2 pending 0x21d5d60
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetImprovementModifierAnalyzers() const {
    /* XP2 assembly
    0x21d5d60: lea    rax,[rdi+0x2d68]
    0x21d5d67: ret
    */
    throw "TODO: reconstruct 0x21d5d60";
}
// XP2 pending 0x21d6310
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetPolicyModifierAnalyzers() const {
    /* XP2 assembly
    0x21d6310: lea    rax,[rdi+0x2d98]
    0x21d6317: ret
    */
    throw "TODO: reconstruct 0x21d6310";
}
// XP2 pending 0x1fe2740
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetProjectModifierAnalyzers() const {
    /* XP2 assembly
    0x1fe2740: lea    rax,[rdi+0x2db0]
    0x1fe2747: ret
    */
    throw "TODO: reconstruct 0x1fe2740";
}
// XP2 pending 0x21d63b0
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetUnitAbilityModifierAnalyzers() const {
    /* XP2 assembly
    0x21d63b0: lea    rax,[rdi+0x2dc8]
    0x21d63b7: ret
    */
    throw "TODO: reconstruct 0x21d63b0";
}
// XP2 pending 0x20fb200
const GameCore::AI::GlobalAi & c6::GlobalAi::Get() {
    /* XP2 assembly
    0x20fb200: push   rax
    0x20fb201: call   1ee9d00 <GameCore::Game::Instance::Get()@plt>
    0x20fb206: mov    rdi,rax
    0x20fb209: call   1fb28e0 <GameCore::Game::Instance::GetGlobalAi() const@plt>
    0x20fb20e: pop    rcx
    0x20fb20f: ret
    */
    throw "TODO: reconstruct 0x20fb200";
}
// XP2 pending 0x20fb210
const GameCore::AI::GlobalAi & c6::GlobalAi::Get(const GameCore::Game::IInstance * pkGame) {
    /* XP2 assembly
    0x20fb210: push   rax
    0x20fb211: call   1fb28e0 <GameCore::Game::Instance::GetGlobalAi() const@plt>
    0x20fb216: pop    rcx
    0x20fb217: ret
    */
    throw "TODO: reconstruct 0x20fb210";
}
// XP2 pending 0x20fb220
GameCore::AI::GlobalAi & c6::GlobalAi::Edit() {
    /* XP2 assembly
    0x20fb220: push   rax
    0x20fb221: call   1f88190 <GameCore::Game::Instance::Edit()@plt>
    0x20fb226: mov    rdi,rax
    0x20fb229: call   1f3a860 <GameCore::Game::Instance::EditGlobalAi()@plt>
    0x20fb22e: pop    rcx
    0x20fb22f: ret
    */
    throw "TODO: reconstruct 0x20fb220";
}
// XP2 pending 0x20fb230
GameCore::AI::GlobalAi & c6::GlobalAi::Edit(GameCore::Game::IInstance * pkGame) {
    /* XP2 assembly
    0x20fb230: push   rax
    0x20fb231: call   1f3a860 <GameCore::Game::Instance::EditGlobalAi()@plt>
    0x20fb236: pop    rcx
    0x20fb237: ret
    */
    throw "TODO: reconstruct 0x20fb230";
}
// XP2 pending 0x20fb240
bool c6::GlobalAi::IsInstanced() {
    /* XP2 assembly
    0x20fb240: push   rax
    0x20fb241: call   1f76500 <GameCore::Game::Instance::IsInstanced()@plt>
    0x20fb246: test   al,al
    0x20fb248: je     20fb258
    0x20fb24a: call   1ee9d00 <GameCore::Game::Instance::Get()@plt>
    0x20fb24f: mov    rdi,rax
    0x20fb252: pop    rax
    0x20fb253: jmp    1ec82a0 <GameCore::Game::Instance::HasGlobalAi() const@plt>
    0x20fb258: xor    eax,eax
    0x20fb25a: pop    rcx
    0x20fb25b: ret
    */
    throw "TODO: reconstruct 0x20fb240";
}
// XP2 pending 0x20fb260
bool c6::GlobalAi::IsInstanced(const GameCore::Game::IInstance * pkGame) {
    /* XP2 assembly
    0x20fb260: test   rdi,rdi
    0x20fb263: je     20fb26a
    0x20fb265: jmp    1ec82a0 <GameCore::Game::Instance::HasGlobalAi() const@plt>
    0x20fb26a: xor    eax,eax
    0x20fb26c: ret
    */
    throw "TODO: reconstruct 0x20fb260";
}
// XP2 pending 0x20f99d0
void c6::GlobalAi::InitArchive() {
    /* XP2 assembly
    0x20f99d0: push   r14
    0x20f99d2: push   rbx
    0x20f99d3: push   rax
    0x20f99d4: mov    rbx,rdi
    0x20f99d7: mov    r14,rsp
    0x20f99da: mov    esi,0xffffffff
    0x20f99df: xor    edx,edx
    0x20f99e1: mov    ecx,0x2e
    0x20f99e6: mov    rdi,r14
    0x20f99e9: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x20f99ee: mov    rdi,r14
    0x20f99f1: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x20f99f6: mov    rdi,rbx
    0x20f99f9: mov    rsi,rax
    0x20f99fc: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x20f9a01: add    rsp,0x8
    0x20f9a05: pop    rbx
    0x20f9a06: pop    r14
    0x20f9a08: ret
    */
    throw "TODO: reconstruct 0x20f99d0";
}
// XP2 pending 0x20f42d0
void c6::GlobalAi::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x20f42d0: push   rbp
    0x20f42d1: push   r15
    0x20f42d3: push   r14
    0x20f42d5: push   r13
    0x20f42d7: push   r12
    0x20f42d9: push   rbx
    0x20f42da: sub    rsp,0x38
    0x20f42de: mov    r13,rsi
    0x20f42e1: mov    r14,rdi
    0x20f42e4: call   1fb2d50 <GameCore::AI::GlobalAi::InitializeAnalyzers()@plt>
    0x20f42e9: lea    rsi,[rsp+0xc]
    0x20f42ee: mov    rdi,r13
    0x20f42f1: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x20f42f6: lea    rsi,[r14+0xe8]
    0x20f42fd: mov    rdi,r13
    0x20f4300: call   1f49e30 <Serialization::IStream& operator>><unsigned int, GameCore::AI::GlobalAi>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::GlobalAi>&)@plt>
    0x20f4305: lea    rsi,[r14+0x158]
    0x20f430c: mov    rdi,r13
    0x20f430f: call   1fb1400 <Serialization::IStream& operator>><GameCore::AI::MayhemTracker, GameCore::AI::GlobalAi>(Serialization::IStream&, FAutoVariable<GameCore::AI::MayhemTracker, GameCore::AI::GlobalAi>&)@plt>
    0x20f4314: lea    rsi,[r14+0x170]
    0x20f431b: mov    rdi,r13
    0x20f431e: call   1e432e0 <Serialization::IStream& operator>><GameCore::AI::Control::Factory, GameCore::AI::GlobalAi>(Serialization::IStream&, FAutoVariable<GameCore::AI::Control::Factory, GameCore::AI::GlobalAi>&)@plt>
    0x20f4323: cmp    DWORD PTR [rsp+0xc],0x2
    0x20f4328: jb     20f4339
    0x20f432a: lea    rsi,[r14+0x3e8]
    0x20f4331: mov    rdi,r13
    0x20f4334: call   1f75cd0 <Serialization::operator>>(Serialization::IStream&, GameCore::AI::EspionageManager&)@plt>
    0x20f4339: lea    rsi,[r14+0x408]
    0x20f4340: mov    rdi,r13
    0x20f4343: call   1e90cd0 <Serialization::operator>>(Serialization::IStream&, GameCore::AI::ReligiousManager&)@plt>
    0x20f4348: lea    rbx,[r14+0x118]
    0x20f434f: mov    ebp,DWORD PTR [rsp+0xc]
    0x20f4353: mov    DWORD PTR [rsp+0x10],0x3
    0x20f435b: lea    r15,[rsp+0x8]
    0x20f4360: mov    esi,0x2
    0x20f4365: mov    rdi,r15
    0x20f4368: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20f436d: lea    rcx,[rsp+0x10]
    0x20f4372: mov    rdi,r13
    0x20f4375: mov    rsi,rbx
    0x20f4378: mov    edx,ebp
    0x20f437a: mov    r8,r15
    0x20f437d: call   1ee85b0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<FixedPointT<8u>, GameCore::AI::GlobalAi>, FixedPointT<8u> >(Serialization::IStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::GlobalAi>&, int, int&&, FixedPointT<8u>&&)@plt>
    0x20f4382: lea    rsi,[r14+0x130]
    0x20f4389: mov    edx,DWORD PTR [rsp+0xc]
    0x20f438d: mov    DWORD PTR [rsp+0x10],0x3
    0x20f4395: lea    rcx,[rsp+0x10]
    0x20f439a: mov    rdi,r13
    0x20f439d: mov    r8,rsi
    0x20f43a0: call   1f15340 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>&>(Serialization::IStream&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>&, int, int&&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>&)@plt>
    0x20f43a5: mov    DWORD PTR [rsp+0x10],0x0
    0x20f43ad: lea    rdi,[r14+0x100]
    0x20f43b4: lea    rsi,[rsp+0x10]
    0x20f43b9: call   1e8d600 <FAutoVariable<int, GameCore::AI::GlobalAi>::operator=(int&&)@plt>
    0x20f43be: lea    rdi,[r14+0x98]
    0x20f43c5: mov    QWORD PTR [rsp+0x30],rdi
    0x20f43ca: call   1f60ad0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20f43cf: mov    rdi,rax
    0x20f43d2: call   1e237e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::front()@plt>
    0x20f43d7: mov    r15,rax
    0x20f43da: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20f43df: mov    rbp,rax
    0x20f43e2: mov    ebx,DWORD PTR [rsp+0xc]
    0x20f43e6: mov    DWORD PTR [rsp+0x10],0x4
    0x20f43ee: lea    r12,[rsp+0x8]
    0x20f43f3: xor    esi,esi
    0x20f43f5: mov    rdi,r12
    0x20f43f8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20f43fd: lea    r8,[rsp+0x10]
    0x20f4402: mov    rdi,r13
    0x20f4405: mov    rsi,r15
    0x20f4408: mov    rdx,rbp
    0x20f440b: mov    ecx,ebx
    0x20f440d: mov    r9,r12
    0x20f4410: call   1f68520 <bool Serialization::ReadIndexHashArrayVersioned<FixedPointT<8u>, FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::IStream&, FixedPointT<8u>*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, int, int&&, FixedPointT<8u>&&)@plt>
    0x20f4415: lea    rdi,[r14+0xc0]
    0x20f441c: mov    QWORD PTR [rsp+0x28],rdi
    0x20f4421: call   1f60ad0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20f4426: mov    rdi,rax
    0x20f4429: call   1e237e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::front()@plt>
    0x20f442e: mov    r15,rax
    0x20f4431: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20f4436: mov    rbp,rax
    0x20f4439: mov    ebx,DWORD PTR [rsp+0xc]
    0x20f443d: mov    DWORD PTR [rsp+0x10],0x4
    0x20f4445: lea    r12,[rsp+0x8]
    0x20f444a: xor    esi,esi
    0x20f444c: mov    rdi,r12
    0x20f444f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20f4454: lea    r8,[rsp+0x10]
    0x20f4459: mov    rdi,r13
    0x20f445c: mov    rsi,r15
    0x20f445f: mov    rdx,rbp
    0x20f4462: mov    ecx,ebx
    0x20f4464: mov    r9,r12
    0x20f4467: call   1f68520 <bool Serialization::ReadIndexHashArrayVersioned<FixedPointT<8u>, FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::IStream&, FixedPointT<8u>*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, int, int&&, FixedPointT<8u>&&)@plt>
    0x20f446c: cmp    DWORD PTR [rsp+0xc],0x3
    0x20f4471: ja     20f45d2
    0x20f4477: lea    rdi,[rsp+0x10]
    0x20f447c: call   1e9e2d0 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20f4481: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20f4486: mov    r12,QWORD PTR [rsp+0x30]
    0x20f448b: mov    rdi,rax
    0x20f448e: call   1fb3650 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::size() const@plt>
    0x20f4493: mov    DWORD PTR [rsp+0x8],0x0
    0x20f449b: lea    rdi,[rsp+0x10]
    0x20f44a0: lea    rdx,[rsp+0x8]
    0x20f44a5: mov    esi,eax
    0x20f44a7: call   1e35830 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, float const&)@plt>
    0x20f44ac: lea    rdi,[rsp+0x10]
    0x20f44b1: call   1fb7b30 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::front()@plt>
    0x20f44b6: mov    rbx,rax
    0x20f44b9: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20f44be: mov    rdi,r13
    0x20f44c1: mov    rsi,rbx
    0x20f44c4: mov    rdx,rax
    0x20f44c7: call   1edceb0 <bool Serialization::ReadIndexHashArray<float, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::IStream&, float*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x20f44cc: lea    rdi,[rsp+0x10]
    0x20f44d1: call   1e02b60 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20f44d6: test   eax,eax
    0x20f44d8: je     20f4538
    0x20f44da: xor    ebx,ebx
    0x20f44dc: lea    rbp,[rsp+0x10]
    0x20f44e1: lea    r15,[rsp+0x8]
    0x20f44e6: cs nop WORD PTR [rax+rax*1+0x0]
    0x20f44f0: mov    rdi,rbp
    0x20f44f3: mov    rsi,rbx
    0x20f44f6: call   1ee6ff0 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20f44fb: movss  xmm0,DWORD PTR [rax]
    0x20f44ff: mov    rdi,r15
    0x20f4502: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20f4507: mov    rdi,r12
    0x20f450a: call   1f60ad0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20f450f: mov    rdi,rax
    0x20f4512: mov    rsi,rbx
    0x20f4515: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20f451a: mov    rdi,rax
    0x20f451d: mov    rsi,r15
    0x20f4520: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20f4525: add    rbx,0x1
    0x20f4529: mov    rdi,rbp
    0x20f452c: call   1e02b60 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20f4531: mov    eax,eax
    0x20f4533: cmp    rbx,rax
    0x20f4536: jb     20f44f0
    0x20f4538: lea    rdi,[rsp+0x10]
    0x20f453d: call   1fb7b30 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::front()@plt>
    0x20f4542: mov    rbx,rax
    0x20f4545: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20f454a: mov    rdi,r13
    0x20f454d: mov    rsi,rbx
    0x20f4550: mov    rdx,rax
    0x20f4553: call   1edceb0 <bool Serialization::ReadIndexHashArray<float, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::IStream&, float*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x20f4558: lea    rdi,[rsp+0x10]
    0x20f455d: call   1e02b60 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20f4562: test   eax,eax
    0x20f4564: mov    rbp,QWORD PTR [rsp+0x28]
    0x20f4569: je     20f45c8
    0x20f456b: xor    ebx,ebx
    0x20f456d: lea    r15,[rsp+0x10]
    0x20f4572: lea    r12,[rsp+0x8]
    0x20f4577: nop    WORD PTR [rax+rax*1+0x0]
    0x20f4580: mov    rdi,r15
    0x20f4583: mov    rsi,rbx
    0x20f4586: call   1ee6ff0 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20f458b: movss  xmm0,DWORD PTR [rax]
    0x20f458f: mov    rdi,r12
    0x20f4592: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20f4597: mov    rdi,rbp
    0x20f459a: call   1f60ad0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20f459f: mov    rdi,rax
    0x20f45a2: mov    rsi,rbx
    0x20f45a5: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20f45aa: mov    rdi,rax
    0x20f45ad: mov    rsi,r12
    0x20f45b0: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20f45b5: add    rbx,0x1
    0x20f45b9: mov    rdi,r15
    0x20f45bc: call   1e02b60 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20f45c1: mov    eax,eax
    0x20f45c3: cmp    rbx,rax
    0x20f45c6: jb     20f4580
    0x20f45c8: lea    rdi,[rsp+0x10]
    0x20f45cd: call   1e8b8d0 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f45d2: mov    rdi,r14
    0x20f45d5: call   1e46660 <GameCore::AI::GlobalAi::InitArchive()@plt>
    0x20f45da: add    rsp,0x38
    0x20f45de: pop    rbx
    0x20f45df: pop    r12
    0x20f45e1: pop    r13
    0x20f45e3: pop    r14
    0x20f45e5: pop    r15
    0x20f45e7: pop    rbp
    0x20f45e8: ret
    0x20f45e9: jmp    20f45ef
    0x20f45eb: jmp    20f45ef
    0x20f45ed: jmp    20f45ef
    0x20f45ef: mov    rbx,rax
    0x20f45f2: lea    rdi,[rsp+0x10]
    0x20f45f7: call   1e8b8d0 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20f45fc: mov    rdi,rbx
    0x20f45ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f42d0";
}
// XP2 pending 0x20f41d0
void c6::GlobalAi::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x20f41d0: push   r15
    0x20f41d2: push   r14
    0x20f41d4: push   rbx
    0x20f41d5: sub    rsp,0x10
    0x20f41d9: mov    r14,rsi
    0x20f41dc: mov    rbx,rdi
    0x20f41df: mov    DWORD PTR [rsp+0xc],0x4
    0x20f41e7: lea    rsi,[rsp+0xc]
    0x20f41ec: mov    rdi,r14
    0x20f41ef: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x20f41f4: lea    rsi,[rbx+0xe8]
    0x20f41fb: mov    rdi,r14
    0x20f41fe: call   1f7f220 <Serialization::OStream& operator<< <unsigned int, GameCore::AI::GlobalAi>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::GlobalAi> const&)@plt>
    0x20f4203: lea    rsi,[rbx+0x158]
    0x20f420a: mov    rdi,r14
    0x20f420d: call   1ea1560 <Serialization::OStream& operator<< <GameCore::AI::MayhemTracker, GameCore::AI::GlobalAi>(Serialization::OStream&, FAutoVariable<GameCore::AI::MayhemTracker, GameCore::AI::GlobalAi> const&)@plt>
    0x20f4212: lea    rsi,[rbx+0x170]
    0x20f4219: mov    rdi,r14
    0x20f421c: call   1f23750 <Serialization::OStream& operator<< <GameCore::AI::Control::Factory, GameCore::AI::GlobalAi>(Serialization::OStream&, FAutoVariable<GameCore::AI::Control::Factory, GameCore::AI::GlobalAi> const&)@plt>
    0x20f4221: lea    rsi,[rbx+0x3e8]
    0x20f4228: mov    rdi,r14
    0x20f422b: call   1e4c1c0 <Serialization::operator<<(Serialization::OStream&, GameCore::AI::EspionageManager const&)@plt>
    0x20f4230: lea    rsi,[rbx+0x408]
    0x20f4237: mov    rdi,r14
    0x20f423a: call   1e61130 <Serialization::operator<<(Serialization::OStream&, GameCore::AI::ReligiousManager const&)@plt>
    0x20f423f: lea    rsi,[rbx+0x118]
    0x20f4246: mov    rdi,r14
    0x20f4249: call   1e92300 <Serialization::OStream& operator<< <FixedPointT<8u>, GameCore::AI::GlobalAi>(Serialization::OStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::GlobalAi> const&)@plt>
    0x20f424e: lea    rsi,[rbx+0x130]
    0x20f4255: mov    rdi,r14
    0x20f4258: call   1f8b8c0 <Serialization::OStream& operator<< <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>(Serialization::OStream&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi> const&)@plt>
    0x20f425d: lea    rdi,[rbx+0xa8]
    0x20f4264: call   1ecad30 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::front() const@plt>
    0x20f4269: mov    r15,rax
    0x20f426c: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20f4271: mov    rdi,r14
    0x20f4274: mov    rsi,r15
    0x20f4277: mov    rdx,rax
    0x20f427a: call   1f98670 <bool Serialization::WriteIndexHashArray<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::OStream&, FixedPointT<8u> const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x20f427f: add    rbx,0xd0
    0x20f4286: mov    rdi,rbx
    0x20f4289: call   1ecad30 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::front() const@plt>
    0x20f428e: mov    rbx,rax
    0x20f4291: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20f4296: mov    rdi,r14
    0x20f4299: mov    rsi,rbx
    0x20f429c: mov    rdx,rax
    0x20f429f: call   1f98670 <bool Serialization::WriteIndexHashArray<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::OStream&, FixedPointT<8u> const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x20f42a4: add    rsp,0x10
    0x20f42a8: pop    rbx
    0x20f42a9: pop    r14
    0x20f42ab: pop    r15
    0x20f42ad: ret
    */
    throw "TODO: reconstruct 0x20f41d0";
}
// XP2 pending 0x20f9a40
void c6::GlobalAi::InitializeModifierAnalyzers() {
    /* XP2 assembly
    0x20f9a40: push   rbp
    0x20f9a41: push   r15
    0x20f9a43: push   r14
    0x20f9a45: push   r13
    0x20f9a47: push   r12
    0x20f9a49: push   rbx
    0x20f9a4a: sub    rsp,0x68
    0x20f9a4e: mov    r15,rdi
    0x20f9a51: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f9a56: test   rax,rax
    0x20f9a59: je     20fa79a
    0x20f9a5f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f9a64: mov    rdi,rax
    0x20f9a67: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x20f9a6c: mov    rdi,rax
    0x20f9a6f: call   1e02540 <GameEffects::Instance::GetDatabaseUtility()@plt>
    0x20f9a74: mov    QWORD PTR [rsp+0x38],rax
    0x20f9a79: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x20f9a7e: mov    r14,rax
    0x20f9a81: lea    rbx,[r15+0x2c60]
    0x20f9a88: mov    ebp,0x4
    0x20f9a8d: nop    DWORD PTR [rax]
    0x20f9a90: mov    rdi,r14
    0x20f9a93: call   1fae350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::GetCount() const@plt>
    0x20f9a98: mov    esi,eax
    0x20f9a9a: mov    rdi,rbx
    0x20f9a9d: call   1e9c760 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20f9aa2: add    rbx,0x18
    0x20f9aa6: add    rbp,0xffffffffffffffff
    0x20f9aaa: jne    20f9a90
    0x20f9aac: call   1f82dd0 <GameEffects::DatabaseUtility::GetAllianceModifiersSql()@plt>
    0x20f9ab1: mov    QWORD PTR [rsp+0x18],rax
    0x20f9ab6: mov    rdi,r14
    0x20f9ab9: call   1ed6ca0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::begin() const@plt>
    0x20f9abe: mov    rbx,rax
    0x20f9ac1: mov    rdi,r14
    0x20f9ac4: call   1f681e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::end() const@plt>
    0x20f9ac9: cmp    rbx,rax
    0x20f9acc: mov    QWORD PTR [rsp+0x30],r15
    0x20f9ad1: je     20f9bd8
    0x20f9ad7: lea    r13,[r15+0x1d0]
    0x20f9ade: lea    rbp,[rsp+0x50]
    0x20f9ae3: mov    QWORD PTR [rsp+0x28],rax
    0x20f9ae8: mov    rdi,rbp
    0x20f9aeb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20f9af0: xor    r14d,r14d
    0x20f9af3: mov    QWORD PTR [rsp+0x20],rbx
    0x20f9af8: lea    r12,[r14+0x1]
    0x20f9afc: xor    eax,eax
    0x20f9afe: mov    rdi,rbp
    0x20f9b01: lea    rsi,[rip+0xe3aa94]        # 2f3459c <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0x2dc>
    0x20f9b08: mov    edx,r12d
    0x20f9b0b: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x20f9b10: mov    rdi,QWORD PTR [rbx]
    0x20f9b13: call   1eefa70 <GameCore::Definition::Alliance::GetAllianceType() const@plt>
    0x20f9b18: mov    rbx,rax
    0x20f9b1b: mov    rdi,rbp
    0x20f9b1e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x20f9b23: mov    rdi,rsp
    0x20f9b26: mov    rsi,QWORD PTR [rsp+0x38]
    0x20f9b2b: mov    rdx,QWORD PTR [rsp+0x18]
    0x20f9b30: mov    rcx,rbx
    0x20f9b33: mov    r8,rax
    0x20f9b36: call   1efb2b0 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*, char const*) const@plt>
    0x20f9b3b: lea    rax,[r14+r14*2]
    0x20f9b3f: mov    rcx,QWORD PTR [rsp+0x30]
    0x20f9b44: lea    rdi,[rcx+rax*8]
    0x20f9b48: add    rdi,0x2c60
    0x20f9b4f: call   1e6dc00 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20f9b54: mov    r14,rax
    0x20f9b57: mov    rax,QWORD PTR [rsp+0x8]
    0x20f9b5c: sub    rax,QWORD PTR [rsp]
    0x20f9b60: shr    rax,0x4
    0x20f9b64: mov    esi,eax
    0x20f9b66: mov    rdi,r14
    0x20f9b69: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20f9b6e: mov    r15,QWORD PTR [rsp]
    0x20f9b72: mov    rbx,QWORD PTR [rsp+0x8]
    0x20f9b77: cmp    r15,rbx
    0x20f9b7a: je     20f9b9f
    0x20f9b7c: nop    DWORD PTR [rax+0x0]
    0x20f9b80: mov    rdi,r14
    0x20f9b83: call   1ec7930 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20f9b88: mov    rdi,r13
    0x20f9b8b: mov    rsi,r15
    0x20f9b8e: mov    rdx,rax
    0x20f9b91: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x20f9b96: add    r15,0x10
    0x20f9b9a: cmp    rbx,r15
    0x20f9b9d: jne    20f9b80
    0x20f9b9f: mov    rdi,rsp
    0x20f9ba2: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x20f9ba7: mov    r14,r12
    0x20f9baa: cmp    r12,0x4
    0x20f9bae: mov    rbx,QWORD PTR [rsp+0x20]
    0x20f9bb3: jb     20f9af8
    0x20f9bb9: mov    rdi,rbp
    0x20f9bbc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f9bc1: add    rbx,0x8
    0x20f9bc5: mov    rax,QWORD PTR [rsp+0x28]
    0x20f9bca: cmp    rbx,rax
    0x20f9bcd: mov    r15,QWORD PTR [rsp+0x30]
    0x20f9bd2: jne    20f9ae8
    0x20f9bd8: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x20f9bdd: mov    rbx,rax
    0x20f9be0: lea    r15,[r15+0x2cc0]
    0x20f9be7: mov    rdi,rbx
    0x20f9bea: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x20f9bef: mov    esi,eax
    0x20f9bf1: mov    rdi,r15
    0x20f9bf4: call   1e9c760 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20f9bf9: call   1e49a60 <GameEffects::DatabaseUtility::GetBuildingModifiersSql()@plt>
    0x20f9bfe: mov    r14,rax
    0x20f9c01: mov    rdi,rbx
    0x20f9c04: call   1eceb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin() const@plt>
    0x20f9c09: mov    r12,rax
    0x20f9c0c: mov    rdi,rbx
    0x20f9c0f: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x20f9c14: mov    QWORD PTR [rsp+0x18],rax
    0x20f9c19: cmp    r12,rax
    0x20f9c1c: je     20f9cd3
    0x20f9c22: mov    rax,QWORD PTR [rsp+0x30]
    0x20f9c27: lea    rbx,[rax+0x1d0]
    0x20f9c2e: mov    rbp,rsp
    0x20f9c31: mov    QWORD PTR [rsp+0x20],r15
    0x20f9c36: mov    QWORD PTR [rsp+0x28],r14
    0x20f9c3b: mov    rdi,QWORD PTR [r12]
    0x20f9c3f: call   1e8b210 <GameCore::Definition::Building::GetBuildingType() const@plt>
    0x20f9c44: mov    rdi,rbp
    0x20f9c47: mov    rsi,QWORD PTR [rsp+0x38]
    0x20f9c4c: mov    rdx,r14
    0x20f9c4f: mov    rcx,rax
    0x20f9c52: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x20f9c57: mov    rdi,r15
    0x20f9c5a: call   1e6dc00 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20f9c5f: mov    r13,rax
    0x20f9c62: mov    rax,QWORD PTR [rsp+0x8]
    0x20f9c67: sub    rax,QWORD PTR [rsp]
    0x20f9c6b: shr    rax,0x4
    0x20f9c6f: mov    esi,eax
    0x20f9c71: mov    rdi,r13
    0x20f9c74: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20f9c79: mov    r14,QWORD PTR [rsp]
    0x20f9c7d: mov    r15,QWORD PTR [rsp+0x8]
    0x20f9c82: cmp    r14,r15
    0x20f9c85: je     20f9caf
    0x20f9c87: nop    WORD PTR [rax+rax*1+0x0]
    0x20f9c90: mov    rdi,r13
    0x20f9c93: call   1ec7930 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20f9c98: mov    rdi,rbx
    0x20f9c9b: mov    rsi,r14
    0x20f9c9e: mov    rdx,rax
    0x20f9ca1: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x20f9ca6: add    r14,0x10
    0x20f9caa: cmp    r15,r14
    0x20f9cad: jne    20f9c90
    0x20f9caf: mov    rbp,rsp
    0x20f9cb2: mov    rdi,rbp
    0x20f9cb5: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x20f9cba: add    r12,0x8
    0x20f9cbe: cmp    r12,QWORD PTR [rsp+0x18]
    0x20f9cc3: mov    r14,QWORD PTR [rsp+0x28]
    0x20f9cc8: mov    r15,QWORD PTR [rsp+0x20]
    0x20f9ccd: jne    20f9c3b
    0x20f9cd3: call   1faa020 <GameCore::Definitions::GetCommemorationTypeDefinitions()@plt>
    0x20f9cd8: mov    rbx,rax
    0x20f9cdb: mov    rax,QWORD PTR [rsp+0x30]
    0x20f9ce0: lea    r15,[rax+0x2cd8]
    0x20f9ce7: mov    rdi,rbx
    0x20f9cea: call   1ea2800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::GetCount() const@plt>
    0x20f9cef: mov    esi,eax
    0x20f9cf1: mov    rdi,r15
    0x20f9cf4: call   1e9c760 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20f9cf9: call   1e02070 <GameEffects::DatabaseUtility::GetCommemorationModifiersSql()@plt>
    0x20f9cfe: mov    r14,rax
    0x20f9d01: mov    rdi,rbx
    0x20f9d04: call   1ed12c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::begin() const@plt>
    0x20f9d09: mov    r12,rax
    0x20f9d0c: mov    rdi,rbx
    0x20f9d0f: call   1e416c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::end() const@plt>
    0x20f9d14: mov    QWORD PTR [rsp+0x18],rax
    0x20f9d19: cmp    r12,rax
    0x20f9d1c: je     20f9dd3
    0x20f9d22: mov    rax,QWORD PTR [rsp+0x30]
    0x20f9d27: lea    rbx,[rax+0x1d0]
    0x20f9d2e: mov    rbp,rsp
    0x20f9d31: mov    QWORD PTR [rsp+0x20],r15
    0x20f9d36: mov    QWORD PTR [rsp+0x28],r14
    0x20f9d3b: mov    rdi,QWORD PTR [r12]
    0x20f9d3f: call   1e4e0c0 <GameCore::Definition::CommemorationType::GetCommemorationType() const@plt>
    0x20f9d44: mov    rdi,rbp
    0x20f9d47: mov    rsi,QWORD PTR [rsp+0x38]
    0x20f9d4c: mov    rdx,r14
    0x20f9d4f: mov    rcx,rax
    0x20f9d52: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x20f9d57: mov    rdi,r15
    0x20f9d5a: call   1e6dc00 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20f9d5f: mov    r13,rax
    0x20f9d62: mov    rax,QWORD PTR [rsp+0x8]
    0x20f9d67: sub    rax,QWORD PTR [rsp]
    0x20f9d6b: shr    rax,0x4
    0x20f9d6f: mov    esi,eax
    0x20f9d71: mov    rdi,r13
    0x20f9d74: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20f9d79: mov    r14,QWORD PTR [rsp]
    0x20f9d7d: mov    r15,QWORD PTR [rsp+0x8]
    0x20f9d82: cmp    r14,r15
    0x20f9d85: je     20f9daf
    0x20f9d87: nop    WORD PTR [rax+rax*1+0x0]
    0x20f9d90: mov    rdi,r13
    0x20f9d93: call   1ec7930 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20f9d98: mov    rdi,rbx
    0x20f9d9b: mov    rsi,r14
    0x20f9d9e: mov    rdx,rax
    0x20f9da1: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x20f9da6: add    r14,0x10
    0x20f9daa: cmp    r15,r14
    0x20f9dad: jne    20f9d90
    0x20f9daf: mov    rbp,rsp
    0x20f9db2: mov    rdi,rbp
    0x20f9db5: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x20f9dba: add    r12,0x8
    0x20f9dbe: cmp    r12,QWORD PTR [rsp+0x18]
    0x20f9dc3: mov    r14,QWORD PTR [rsp+0x28]
    0x20f9dc8: mov    r15,QWORD PTR [rsp+0x20]
    0x20f9dcd: jne    20f9d3b
    0x20f9dd3: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x20f9dd8: mov    rbx,rax
    0x20f9ddb: mov    r14,QWORD PTR [rsp+0x30]
    0x20f9de0: lea    rbp,[r14+0x2cf0]
    0x20f9de7: mov    rdi,rbx
    0x20f9dea: call   1f9d5a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::GetCount() const@plt>
    0x20f9def: mov    esi,eax
    0x20f9df1: mov    QWORD PTR [rsp+0x18],rbp
    0x20f9df6: mov    rdi,rbp
    0x20f9df9: call   1e9c760 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20f9dfe: lea    rbp,[r14+0x2d08]
    0x20f9e05: mov    rdi,rbx
    0x20f9e08: call   1f9d5a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::GetCount() const@plt>
    0x20f9e0d: mov    esi,eax
    0x20f9e0f: mov    QWORD PTR [rsp+0x20],rbp
    0x20f9e14: mov    rdi,rbp
    0x20f9e17: call   1e9c760 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20f9e1c: call   1f92ef0 <GameEffects::DatabaseUtility::GetCongressResolutionModifiersSql()@plt>
    0x20f9e21: mov    r15,rax
    0x20f9e24: mov    rdi,rbx
    0x20f9e27: call   1fb0720 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::begin() const@plt>
    0x20f9e2c: mov    r12,rax
    0x20f9e2f: mov    rdi,rbx
    0x20f9e32: call   1e1e7c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::end() const@plt>
    0x20f9e37: cmp    r12,rax
    0x20f9e3a: je     20f9f8b
    0x20f9e40: lea    r13,[r14+0x1d0]
    0x20f9e47: lea    rbx,[rip+0xda7b58]        # 2ea19a6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc276>
    0x20f9e4e: mov    rbp,rsp
    0x20f9e51: mov    QWORD PTR [rsp+0x28],r15
    0x20f9e56: mov    QWORD PTR [rsp+0x40],rax
    0x20f9e5b: mov    rdi,QWORD PTR [r12]
    0x20f9e5f: call   1f224d0 <GameCore::Definition::Resolution::GetResolutionType() const@plt>
    0x20f9e64: mov    rdi,rbp
    0x20f9e67: mov    rsi,QWORD PTR [rsp+0x38]
    0x20f9e6c: mov    rdx,r15
    0x20f9e6f: mov    rcx,rax
    0x20f9e72: mov    r8,rbx
    0x20f9e75: call   1efb2b0 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*, char const*) const@plt>
    0x20f9e7a: mov    rdi,QWORD PTR [rsp+0x18]
    0x20f9e7f: call   1e6dc00 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20f9e84: mov    rbx,rax
    0x20f9e87: mov    rax,QWORD PTR [rsp+0x8]
    0x20f9e8c: sub    rax,QWORD PTR [rsp]
    0x20f9e90: shr    rax,0x4
    0x20f9e94: mov    esi,eax
    0x20f9e96: mov    rdi,rbx
    0x20f9e99: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20f9e9e: mov    rbp,QWORD PTR [rsp]
    0x20f9ea2: mov    r14,QWORD PTR [rsp+0x8]
    0x20f9ea7: cmp    rbp,r14
    0x20f9eaa: je     20f9ecf
    0x20f9eac: nop    DWORD PTR [rax+0x0]
    0x20f9eb0: mov    rdi,rbx
    0x20f9eb3: call   1ec7930 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20f9eb8: mov    rdi,r13
    0x20f9ebb: mov    rsi,rbp
    0x20f9ebe: mov    rdx,rax
    0x20f9ec1: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x20f9ec6: add    rbp,0x10
    0x20f9eca: cmp    r14,rbp
    0x20f9ecd: jne    20f9eb0
    0x20f9ecf: mov    rdi,QWORD PTR [r12]
    0x20f9ed3: call   1f224d0 <GameCore::Definition::Resolution::GetResolutionType() const@plt>
    0x20f9ed8: mov    rdx,QWORD PTR [rsp+0x28]
    0x20f9edd: lea    rbx,[rsp+0x50]
    0x20f9ee2: mov    rdi,rbx
    0x20f9ee5: mov    rsi,QWORD PTR [rsp+0x38]
    0x20f9eea: mov    rcx,rax
    0x20f9eed: lea    r8,[rip+0xd3b3ac]        # 2e352a0 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x280>
    0x20f9ef4: call   1efb2b0 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*, char const*) const@plt>
    0x20f9ef9: mov    rdi,rsp
    0x20f9efc: mov    rsi,rbx
    0x20f9eff: call   1e8f820 <std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::__move_assign(std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >&, std::__1::integral_constant<bool, false>)@plt>
    0x20f9f04: mov    rdi,rbx
    0x20f9f07: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x20f9f0c: mov    rdi,QWORD PTR [rsp+0x20]
    0x20f9f11: call   1e6dc00 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20f9f16: mov    r14,rax
    0x20f9f19: mov    rax,QWORD PTR [rsp+0x8]
    0x20f9f1e: sub    rax,QWORD PTR [rsp]
    0x20f9f22: shr    rax,0x4
    0x20f9f26: mov    esi,eax
    0x20f9f28: mov    rdi,r14
    0x20f9f2b: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20f9f30: mov    rbp,QWORD PTR [rsp]
    0x20f9f34: mov    rbx,QWORD PTR [rsp+0x8]
    0x20f9f39: cmp    rbp,rbx
    0x20f9f3c: je     20f9f5d
    0x20f9f3e: mov    rdi,r14
    0x20f9f41: call   1ec7930 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20f9f46: mov    rdi,r13
    0x20f9f49: mov    rsi,rbp
    0x20f9f4c: mov    rdx,rax
    0x20f9f4f: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x20f9f54: add    rbp,0x10
    0x20f9f58: cmp    rbx,rbp
    0x20f9f5b: jne    20f9f3e
    0x20f9f5d: mov    rbp,rsp
    0x20f9f60: mov    rdi,rbp
    0x20f9f63: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x20f9f68: add    r12,0x8
    0x20f9f6c: mov    rax,QWORD PTR [rsp+0x40]
    0x20f9f71: cmp    r12,rax
    0x20f9f74: mov    r14,QWORD PTR [rsp+0x30]
    0x20f9f79: mov    r15,QWORD PTR [rsp+0x28]
    0x20f9f7e: lea    rbx,[rip+0xda7a21]        # 2ea19a6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc276>
    0x20f9f85: jne    20f9e5b
    0x20f9f8b: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20f9f90: mov    rbx,rax
    0x20f9f93: lea    r15,[r14+0x2d20]
    0x20f9f9a: mov    rdi,rbx
    0x20f9f9d: call   1ec7d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::GetCount() const@plt>
    0x20f9fa2: mov    esi,eax
    0x20f9fa4: mov    rdi,r15
    0x20f9fa7: call   1e9c760 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20f9fac: call   1eb8160 <GameEffects::DatabaseUtility::GetDistrictModifiersSql()@plt>
    0x20f9fb1: mov    r14,rax
    0x20f9fb4: mov    rdi,rbx
    0x20f9fb7: call   1f93850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin() const@plt>
    0x20f9fbc: mov    r12,rax
    0x20f9fbf: mov    rdi,rbx
    0x20f9fc2: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x20f9fc7: mov    QWORD PTR [rsp+0x18],rax
    0x20f9fcc: cmp    r12,rax
    0x20f9fcf: je     20fa07d
    0x20f9fd5: mov    rax,QWORD PTR [rsp+0x30]
    0x20f9fda: lea    rbx,[rax+0x1d0]
    0x20f9fe1: mov    rbp,rsp
    0x20f9fe4: mov    QWORD PTR [rsp+0x20],r15
    0x20f9fe9: mov    QWORD PTR [rsp+0x28],r14
    0x20f9fee: mov    rdi,QWORD PTR [r12]
    0x20f9ff2: call   1e5d3e0 <GameCore::Definition::District::GetDistrictType() const@plt>
    0x20f9ff7: mov    rdi,rbp
    0x20f9ffa: mov    rsi,QWORD PTR [rsp+0x38]
    0x20f9fff: mov    rdx,r14
    0x20fa002: mov    rcx,rax
    0x20fa005: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x20fa00a: mov    rdi,r15
    0x20fa00d: call   1e6dc00 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20fa012: mov    r13,rax
    0x20fa015: mov    rax,QWORD PTR [rsp+0x8]
    0x20fa01a: sub    rax,QWORD PTR [rsp]
    0x20fa01e: shr    rax,0x4
    0x20fa022: mov    esi,eax
    0x20fa024: mov    rdi,r13
    0x20fa027: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20fa02c: mov    r14,QWORD PTR [rsp]
    0x20fa030: mov    r15,QWORD PTR [rsp+0x8]
    0x20fa035: cmp    r14,r15
    0x20fa038: je     20fa059
    0x20fa03a: mov    rdi,r13
    0x20fa03d: call   1ec7930 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20fa042: mov    rdi,rbx
    0x20fa045: mov    rsi,r14
    0x20fa048: mov    rdx,rax
    0x20fa04b: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x20fa050: add    r14,0x10
    0x20fa054: cmp    r15,r14
    0x20fa057: jne    20fa03a
    0x20fa059: mov    rbp,rsp
    0x20fa05c: mov    rdi,rbp
    0x20fa05f: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x20fa064: add    r12,0x8
    0x20fa068: cmp    r12,QWORD PTR [rsp+0x18]
    0x20fa06d: mov    r14,QWORD PTR [rsp+0x28]
    0x20fa072: mov    r15,QWORD PTR [rsp+0x20]
    0x20fa077: jne    20f9fee
    0x20fa07d: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x20fa082: mov    rbx,rax
    0x20fa085: mov    rax,QWORD PTR [rsp+0x30]
    0x20fa08a: lea    r15,[rax+0x2d38]
    0x20fa091: mov    rdi,rbx
    0x20fa094: call   1e7a190 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::GetCount() const@plt>
    0x20fa099: mov    esi,eax
    0x20fa09b: mov    rdi,r15
    0x20fa09e: call   1e9c760 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20fa0a3: call   1e00060 <GameEffects::DatabaseUtility::GetGovernorModifiersSql()@plt>
    0x20fa0a8: mov    r14,rax
    0x20fa0ab: mov    rdi,rbx
    0x20fa0ae: call   1e22e40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::begin() const@plt>
    0x20fa0b3: mov    r12,rax
    0x20fa0b6: mov    rdi,rbx
    0x20fa0b9: call   1e50360 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::end() const@plt>
    0x20fa0be: mov    QWORD PTR [rsp+0x18],rax
    0x20fa0c3: cmp    r12,rax
    0x20fa0c6: je     20fa174
    0x20fa0cc: mov    rax,QWORD PTR [rsp+0x30]
    0x20fa0d1: lea    rbx,[rax+0x1d0]
    0x20fa0d8: mov    rbp,rsp
    0x20fa0db: mov    QWORD PTR [rsp+0x20],r15
    0x20fa0e0: mov    QWORD PTR [rsp+0x28],r14
    0x20fa0e5: mov    rdi,QWORD PTR [r12]
    0x20fa0e9: call   1f694b0 <GameCore::Definition::Governor::GetGovernorType() const@plt>
    0x20fa0ee: mov    rdi,rbp
    0x20fa0f1: mov    rsi,QWORD PTR [rsp+0x38]
    0x20fa0f6: mov    rdx,r14
    0x20fa0f9: mov    rcx,rax
    0x20fa0fc: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x20fa101: mov    rdi,r15
    0x20fa104: call   1e6dc00 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20fa109: mov    r13,rax
    0x20fa10c: mov    rax,QWORD PTR [rsp+0x8]
    0x20fa111: sub    rax,QWORD PTR [rsp]
    0x20fa115: shr    rax,0x4
    0x20fa119: mov    esi,eax
    0x20fa11b: mov    rdi,r13
    0x20fa11e: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20fa123: mov    r14,QWORD PTR [rsp]
    0x20fa127: mov    r15,QWORD PTR [rsp+0x8]
    0x20fa12c: cmp    r14,r15
    0x20fa12f: je     20fa150
    0x20fa131: mov    rdi,r13
    0x20fa134: call   1ec7930 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20fa139: mov    rdi,rbx
    0x20fa13c: mov    rsi,r14
    0x20fa13f: mov    rdx,rax
    0x20fa142: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x20fa147: add    r14,0x10
    0x20fa14b: cmp    r15,r14
    0x20fa14e: jne    20fa131
    0x20fa150: mov    rbp,rsp
    0x20fa153: mov    rdi,rbp
    0x20fa156: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x20fa15b: add    r12,0x8
    0x20fa15f: cmp    r12,QWORD PTR [rsp+0x18]
    0x20fa164: mov    r14,QWORD PTR [rsp+0x28]
    0x20fa169: mov    r15,QWORD PTR [rsp+0x20]
    0x20fa16e: jne    20fa0e5
    0x20fa174: call   1e47910 <GameCore::Definitions::GetGovernorPromotionDefinitions()@plt>
    0x20fa179: mov    rbx,rax
    0x20fa17c: mov    rax,QWORD PTR [rsp+0x30]
    0x20fa181: lea    r15,[rax+0x2d50]
    0x20fa188: mov    rdi,rbx
    0x20fa18b: call   1fb5180 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::GetCount() const@plt>
    0x20fa190: mov    esi,eax
    0x20fa192: mov    rdi,r15
    0x20fa195: call   1e9c760 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20fa19a: call   1fb7420 <GameEffects::DatabaseUtility::GetGovernorPromotionsModifiersSql()@plt>
    0x20fa19f: mov    r14,rax
    0x20fa1a2: mov    rdi,rbx
    0x20fa1a5: call   1f97fd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::begin() const@plt>
    0x20fa1aa: mov    r12,rax
    0x20fa1ad: mov    rdi,rbx
    0x20fa1b0: call   1e81cb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::end() const@plt>
    0x20fa1b5: mov    QWORD PTR [rsp+0x18],rax
    0x20fa1ba: cmp    r12,rax
    0x20fa1bd: je     20fa26b
    0x20fa1c3: mov    rax,QWORD PTR [rsp+0x30]
    0x20fa1c8: lea    rbx,[rax+0x1d0]
    0x20fa1cf: mov    rbp,rsp
    0x20fa1d2: mov    QWORD PTR [rsp+0x20],r15
    0x20fa1d7: mov    QWORD PTR [rsp+0x28],r14
    0x20fa1dc: mov    rdi,QWORD PTR [r12]
    0x20fa1e0: call   1ed1700 <GameCore::Definition::GovernorPromotion::GetGovernorPromotionType() const@plt>
    0x20fa1e5: mov    rdi,rbp
    0x20fa1e8: mov    rsi,QWORD PTR [rsp+0x38]
    0x20fa1ed: mov    rdx,r14
    0x20fa1f0: mov    rcx,rax
    0x20fa1f3: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x20fa1f8: mov    rdi,r15
    0x20fa1fb: call   1e6dc00 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20fa200: mov    r13,rax
    0x20fa203: mov    rax,QWORD PTR [rsp+0x8]
    0x20fa208: sub    rax,QWORD PTR [rsp]
    0x20fa20c: shr    rax,0x4
    0x20fa210: mov    esi,eax
    0x20fa212: mov    rdi,r13
    0x20fa215: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20fa21a: mov    r14,QWORD PTR [rsp]
    0x20fa21e: mov    r15,QWORD PTR [rsp+0x8]
    0x20fa223: cmp    r14,r15
    0x20fa226: je     20fa247
    0x20fa228: mov    rdi,r13
    0x20fa22b: call   1ec7930 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20fa230: mov    rdi,rbx
    0x20fa233: mov    rsi,r14
    0x20fa236: mov    rdx,rax
    0x20fa239: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x20fa23e: add    r14,0x10
    0x20fa242: cmp    r15,r14
    0x20fa245: jne    20fa228
    0x20fa247: mov    rbp,rsp
    0x20fa24a: mov    rdi,rbp
    0x20fa24d: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x20fa252: add    r12,0x8
    0x20fa256: cmp    r12,QWORD PTR [rsp+0x18]
    0x20fa25b: mov    r14,QWORD PTR [rsp+0x28]
    0x20fa260: mov    r15,QWORD PTR [rsp+0x20]
    0x20fa265: jne    20fa1dc
    0x20fa26b: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x20fa270: mov    r14,rax
    0x20fa273: mov    rax,QWORD PTR [rsp+0x30]
    0x20fa278: lea    r15,[rax+0x2d68]
    0x20fa27f: mov    rdi,r14
    0x20fa282: call   1eb3c30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::GetCount() const@plt>
    0x20fa287: mov    esi,eax
    0x20fa289: mov    rdi,r15
    0x20fa28c: call   1e9c760 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20fa291: call   1e4c140 <GameEffects::DatabaseUtility::GetImprovementModifiersSql()@plt>
    0x20fa296: mov    r13,rax
    0x20fa299: mov    rdi,r14
    0x20fa29c: call   1e7a2e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin() const@plt>
    0x20fa2a1: mov    rbx,rax
    0x20fa2a4: mov    rdi,r14
    0x20fa2a7: call   1e4bc70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end() const@plt>
    0x20fa2ac: mov    QWORD PTR [rsp+0x20],rax
    0x20fa2b1: cmp    rbx,rax
    0x20fa2b4: je     20fa36e
    0x20fa2ba: mov    rax,QWORD PTR [rsp+0x30]
    0x20fa2bf: lea    r12,[rax+0x1d0]
    0x20fa2c6: mov    rbp,rsp
    0x20fa2c9: mov    QWORD PTR [rsp+0x28],r13
    0x20fa2ce: mov    QWORD PTR [rsp+0x40],r15
    0x20fa2d3: mov    QWORD PTR [rsp+0x18],rbx
    0x20fa2d8: mov    rdi,QWORD PTR [rbx]
    0x20fa2db: call   1e05ac0 <GameCore::Definition::Improvement::GetImprovementType() const@plt>
    0x20fa2e0: mov    rbx,rbp
    0x20fa2e3: mov    rdi,rbp
    0x20fa2e6: mov    rsi,QWORD PTR [rsp+0x38]
    0x20fa2eb: mov    rdx,r13
    0x20fa2ee: mov    rcx,rax
    0x20fa2f1: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x20fa2f6: mov    rdi,r15
    0x20fa2f9: call   1e6dc00 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20fa2fe: mov    r13,rax
    0x20fa301: mov    rax,QWORD PTR [rsp+0x8]
    0x20fa306: sub    rax,QWORD PTR [rsp]
    0x20fa30a: shr    rax,0x4
    0x20fa30e: mov    esi,eax
    0x20fa310: mov    rdi,r13
    0x20fa313: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20fa318: mov    r14,QWORD PTR [rsp]
    0x20fa31c: mov    r15,QWORD PTR [rsp+0x8]
    0x20fa321: cmp    r14,r15
    0x20fa324: je     20fa345
    0x20fa326: mov    rdi,r13
    0x20fa329: call   1ec7930 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20fa32e: mov    rdi,r12
    0x20fa331: mov    rsi,r14
    0x20fa334: mov    rdx,rax
    0x20fa337: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x20fa33c: add    r14,0x10
    0x20fa340: cmp    r15,r14
    0x20fa343: jne    20fa326
    0x20fa345: mov    rbp,rbx
    0x20fa348: mov    rdi,rbp
    0x20fa34b: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x20fa350: mov    rbx,QWORD PTR [rsp+0x18]
    0x20fa355: add    rbx,0x8
    0x20fa359: cmp    rbx,QWORD PTR [rsp+0x20]
    0x20fa35e: mov    r13,QWORD PTR [rsp+0x28]
    0x20fa363: mov    r15,QWORD PTR [rsp+0x40]
    0x20fa368: jne    20fa2d3
    0x20fa36e: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x20fa373: mov    r14,rax
    0x20fa376: mov    r12,QWORD PTR [rsp+0x30]
    0x20fa37b: lea    rbx,[r12+0x2d80]
    0x20fa383: mov    rdi,r14
    0x20fa386: call   1f73800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::GetCount() const@plt>
    0x20fa38b: mov    esi,eax
    0x20fa38d: mov    rdi,rbx
    0x20fa390: call   1e9c760 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20fa395: call   1f6f7f0 <GameEffects::DatabaseUtility::GetPlayerTraitModifiersSql()@plt>
    0x20fa39a: mov    QWORD PTR [rsp+0x20],rax
    0x20fa39f: mov    rdi,r14
    0x20fa3a2: call   1e517d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::begin() const@plt>
    0x20fa3a7: mov    rbp,rax
    0x20fa3aa: mov    rdi,r14
    0x20fa3ad: call   1ed2bf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::end() const@plt>
    0x20fa3b2: mov    QWORD PTR [rsp+0x40],rax
    0x20fa3b7: cmp    rbp,rax
    0x20fa3ba: je     20fa4c0
    0x20fa3c0: lea    r14,[r12+0x1d0]
    0x20fa3c8: mov    QWORD PTR [rsp+0x48],rbx
    0x20fa3cd: mov    rdi,rbx
    0x20fa3d0: call   1e6dc00 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20fa3d5: mov    r13,rax
    0x20fa3d8: mov    QWORD PTR [rsp+0x18],rbp
    0x20fa3dd: mov    rdi,QWORD PTR [rbp+0x0]
    0x20fa3e1: call   1f13c70 <GameCore::Definition::Leader::GetCivilizationCollection() const@plt>
    0x20fa3e6: mov    rbx,rax
    0x20fa3e9: mov    rdi,rbx
    0x20fa3ec: call   1fb4440 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::begin() const@plt>
    0x20fa3f1: mov    r15,rax
    0x20fa3f4: mov    rdi,rbx
    0x20fa3f7: call   1e19fd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::end() const@plt>
    0x20fa3fc: mov    QWORD PTR [rsp+0x28],rax
    0x20fa401: cmp    r15,rax
    0x20fa404: je     20fa4a7
    0x20fa40a: xor    ebp,ebp
    0x20fa40c: test   ebp,ebp
    0x20fa40e: jne    20fa4a7
    0x20fa414: mov    rax,QWORD PTR [rsp+0x18]
    0x20fa419: mov    rdi,QWORD PTR [rax]
    0x20fa41c: call   1e61160 <GameCore::Definition::Leader::GetLeaderType() const@plt>
    0x20fa421: mov    rbx,rax
    0x20fa424: mov    rdi,QWORD PTR [r15]
    0x20fa427: call   1f72720 <GameCore::Definition::Civilization::GetCivilizationType() const@plt>
    0x20fa42c: mov    rdi,rsp
    0x20fa42f: mov    rsi,QWORD PTR [rsp+0x38]
    0x20fa434: mov    rdx,QWORD PTR [rsp+0x20]
    0x20fa439: mov    rcx,rbx
    0x20fa43c: mov    r8,rax
    0x20fa43f: call   1efb2b0 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*, char const*) const@plt>
    0x20fa444: mov    rax,QWORD PTR [rsp+0x8]
    0x20fa449: sub    rax,QWORD PTR [rsp]
    0x20fa44d: shr    rax,0x4
    0x20fa451: mov    esi,eax
    0x20fa453: mov    rdi,r13
    0x20fa456: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20fa45b: mov    r12,QWORD PTR [rsp]
    0x20fa45f: mov    rbx,QWORD PTR [rsp+0x8]
    0x20fa464: cmp    r12,rbx
    0x20fa467: je     20fa488
    0x20fa469: mov    rdi,r13
    0x20fa46c: call   1ec7930 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20fa471: mov    rdi,r14
    0x20fa474: mov    rsi,r12
    0x20fa477: mov    rdx,rax
    0x20fa47a: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x20fa47f: add    r12,0x10
    0x20fa483: cmp    rbx,r12
    0x20fa486: jne    20fa469
    0x20fa488: add    ebp,0x1
    0x20fa48b: mov    rdi,rsp
    0x20fa48e: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x20fa493: add    r15,0x8
    0x20fa497: cmp    r15,QWORD PTR [rsp+0x28]
    0x20fa49c: mov    r12,QWORD PTR [rsp+0x30]
    0x20fa4a1: jne    20fa40c
    0x20fa4a7: mov    rbp,QWORD PTR [rsp+0x18]
    0x20fa4ac: add    rbp,0x8
    0x20fa4b0: cmp    rbp,QWORD PTR [rsp+0x40]
    0x20fa4b5: mov    rbx,QWORD PTR [rsp+0x48]
    0x20fa4ba: jne    20fa3cd
    0x20fa4c0: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x20fa4c5: mov    r14,rax
    0x20fa4c8: lea    r15,[r12+0x2db0]
    0x20fa4d0: mov    rdi,r14
    0x20fa4d3: call   1eaffd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::GetCount() const@plt>
    0x20fa4d8: mov    esi,eax
    0x20fa4da: mov    rdi,r15
    0x20fa4dd: call   1e9c760 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20fa4e2: call   1e556f0 <GameEffects::DatabaseUtility::GetProjectModifiersSql()@plt>
    0x20fa4e7: mov    r13,rax
    0x20fa4ea: mov    rdi,r14
    0x20fa4ed: call   1e14930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin() const@plt>
    0x20fa4f2: mov    rbx,rax
    0x20fa4f5: mov    rdi,r14
    0x20fa4f8: call   1e2c7e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end() const@plt>
    0x20fa4fd: mov    QWORD PTR [rsp+0x20],rax
    0x20fa502: cmp    rbx,rax
    0x20fa505: je     20fa5bf
    0x20fa50b: mov    rax,QWORD PTR [rsp+0x30]
    0x20fa510: lea    r12,[rax+0x1d0]
    0x20fa517: mov    rbp,rsp
    0x20fa51a: mov    QWORD PTR [rsp+0x28],r13
    0x20fa51f: mov    QWORD PTR [rsp+0x40],r15
    0x20fa524: mov    QWORD PTR [rsp+0x18],rbx
    0x20fa529: mov    rdi,QWORD PTR [rbx]
    0x20fa52c: call   1f2e640 <GameCore::Definition::Project::GetProjectType() const@plt>
    0x20fa531: mov    rbx,rbp
    0x20fa534: mov    rdi,rbp
    0x20fa537: mov    rsi,QWORD PTR [rsp+0x38]
    0x20fa53c: mov    rdx,r13
    0x20fa53f: mov    rcx,rax
    0x20fa542: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x20fa547: mov    rdi,r15
    0x20fa54a: call   1e6dc00 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20fa54f: mov    r13,rax
    0x20fa552: mov    rax,QWORD PTR [rsp+0x8]
    0x20fa557: sub    rax,QWORD PTR [rsp]
    0x20fa55b: shr    rax,0x4
    0x20fa55f: mov    esi,eax
    0x20fa561: mov    rdi,r13
    0x20fa564: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20fa569: mov    r14,QWORD PTR [rsp]
    0x20fa56d: mov    r15,QWORD PTR [rsp+0x8]
    0x20fa572: cmp    r14,r15
    0x20fa575: je     20fa596
    0x20fa577: mov    rdi,r13
    0x20fa57a: call   1ec7930 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20fa57f: mov    rdi,r12
    0x20fa582: mov    rsi,r14
    0x20fa585: mov    rdx,rax
    0x20fa588: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x20fa58d: add    r14,0x10
    0x20fa591: cmp    r15,r14
    0x20fa594: jne    20fa577
    0x20fa596: mov    rbp,rbx
    0x20fa599: mov    rdi,rbp
    0x20fa59c: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x20fa5a1: mov    rbx,QWORD PTR [rsp+0x18]
    0x20fa5a6: add    rbx,0x8
    0x20fa5aa: cmp    rbx,QWORD PTR [rsp+0x20]
    0x20fa5af: mov    r13,QWORD PTR [rsp+0x28]
    0x20fa5b4: mov    r15,QWORD PTR [rsp+0x40]
    0x20fa5b9: jne    20fa524
    0x20fa5bf: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x20fa5c4: mov    r14,rax
    0x20fa5c7: mov    rax,QWORD PTR [rsp+0x30]
    0x20fa5cc: lea    r15,[rax+0x2d98]
    0x20fa5d3: mov    rdi,r14
    0x20fa5d6: call   1e16a70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::GetCount() const@plt>
    0x20fa5db: mov    esi,eax
    0x20fa5dd: mov    rdi,r15
    0x20fa5e0: call   1e9c760 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20fa5e5: call   1e9d530 <GameEffects::DatabaseUtility::GetPolicyModifiersSql()@plt>
    0x20fa5ea: mov    r13,rax
    0x20fa5ed: mov    rdi,r14
    0x20fa5f0: call   1e0e7d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::begin() const@plt>
    0x20fa5f5: mov    rbx,rax
    0x20fa5f8: mov    rdi,r14
    0x20fa5fb: call   1ecadc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::end() const@plt>
    0x20fa600: mov    QWORD PTR [rsp+0x20],rax
    0x20fa605: cmp    rbx,rax
    0x20fa608: je     20fa6c2
    0x20fa60e: mov    rax,QWORD PTR [rsp+0x30]
    0x20fa613: lea    r12,[rax+0x1d0]
    0x20fa61a: mov    rbp,rsp
    0x20fa61d: mov    QWORD PTR [rsp+0x28],r13
    0x20fa622: mov    QWORD PTR [rsp+0x40],r15
    0x20fa627: mov    QWORD PTR [rsp+0x18],rbx
    0x20fa62c: mov    rdi,QWORD PTR [rbx]
    0x20fa62f: call   1ed1190 <GameCore::Definition::Policy::GetPolicyType() const@plt>
    0x20fa634: mov    rbx,rbp
    0x20fa637: mov    rdi,rbp
    0x20fa63a: mov    rsi,QWORD PTR [rsp+0x38]
    0x20fa63f: mov    rdx,r13
    0x20fa642: mov    rcx,rax
    0x20fa645: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x20fa64a: mov    rdi,r15
    0x20fa64d: call   1e6dc00 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20fa652: mov    r13,rax
    0x20fa655: mov    rax,QWORD PTR [rsp+0x8]
    0x20fa65a: sub    rax,QWORD PTR [rsp]
    0x20fa65e: shr    rax,0x4
    0x20fa662: mov    esi,eax
    0x20fa664: mov    rdi,r13
    0x20fa667: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20fa66c: mov    r14,QWORD PTR [rsp]
    0x20fa670: mov    r15,QWORD PTR [rsp+0x8]
    0x20fa675: cmp    r14,r15
    0x20fa678: je     20fa699
    0x20fa67a: mov    rdi,r13
    0x20fa67d: call   1ec7930 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20fa682: mov    rdi,r12
    0x20fa685: mov    rsi,r14
    0x20fa688: mov    rdx,rax
    0x20fa68b: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x20fa690: add    r14,0x10
    0x20fa694: cmp    r15,r14
    0x20fa697: jne    20fa67a
    0x20fa699: mov    rbp,rbx
    0x20fa69c: mov    rdi,rbp
    0x20fa69f: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x20fa6a4: mov    rbx,QWORD PTR [rsp+0x18]
    0x20fa6a9: add    rbx,0x8
    0x20fa6ad: cmp    rbx,QWORD PTR [rsp+0x20]
    0x20fa6b2: mov    r13,QWORD PTR [rsp+0x28]
    0x20fa6b7: mov    r15,QWORD PTR [rsp+0x40]
    0x20fa6bc: jne    20fa627
    0x20fa6c2: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20fa6c7: mov    rbx,rax
    0x20fa6ca: mov    r15,QWORD PTR [rsp+0x30]
    0x20fa6cf: lea    r13,[r15+0x2dc8]
    0x20fa6d6: mov    rdi,rbx
    0x20fa6d9: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x20fa6de: mov    esi,eax
    0x20fa6e0: mov    rdi,r13
    0x20fa6e3: call   1e9c760 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20fa6e8: call   1f092d0 <GameEffects::DatabaseUtility::GetUnitAbilityModifiersForUnitSql()@plt>
    0x20fa6ed: mov    QWORD PTR [rsp+0x18],rax
    0x20fa6f2: mov    rdi,rbx
    0x20fa6f5: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x20fa6fa: mov    rbp,rax
    0x20fa6fd: mov    rdi,rbx
    0x20fa700: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x20fa705: mov    QWORD PTR [rsp+0x20],rax
    0x20fa70a: cmp    rbp,rax
    0x20fa70d: je     20fa79a
    0x20fa713: add    r15,0x1d0
    0x20fa71a: mov    rdi,QWORD PTR [rbp+0x0]
    0x20fa71e: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x20fa723: mov    rdi,rsp
    0x20fa726: mov    rsi,QWORD PTR [rsp+0x38]
    0x20fa72b: mov    rdx,QWORD PTR [rsp+0x18]
    0x20fa730: mov    rcx,rax
    0x20fa733: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x20fa738: mov    rdi,r13
    0x20fa73b: call   1e6dc00 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20fa740: mov    rbx,rax
    0x20fa743: mov    rax,QWORD PTR [rsp+0x8]
    0x20fa748: sub    rax,QWORD PTR [rsp]
    0x20fa74c: shr    rax,0x4
    0x20fa750: mov    esi,eax
    0x20fa752: mov    rdi,rbx
    0x20fa755: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20fa75a: mov    r12,QWORD PTR [rsp]
    0x20fa75e: mov    r14,QWORD PTR [rsp+0x8]
    0x20fa763: cmp    r12,r14
    0x20fa766: je     20fa787
    0x20fa768: mov    rdi,rbx
    0x20fa76b: call   1ec7930 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20fa770: mov    rdi,r15
    0x20fa773: mov    rsi,r12
    0x20fa776: mov    rdx,rax
    0x20fa779: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x20fa77e: add    r12,0x10
    0x20fa782: cmp    r14,r12
    0x20fa785: jne    20fa768
    0x20fa787: mov    rdi,rsp
    0x20fa78a: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x20fa78f: add    rbp,0x8
    0x20fa793: cmp    rbp,QWORD PTR [rsp+0x20]
    0x20fa798: jne    20fa71a
    0x20fa79a: add    rsp,0x68
    0x20fa79e: pop    rbx
    0x20fa79f: pop    r12
    0x20fa7a1: pop    r13
    0x20fa7a3: pop    r14
    0x20fa7a5: pop    r15
    0x20fa7a7: pop    rbp
    0x20fa7a8: ret
    0x20fa7a9: jmp    20fa7e5
    0x20fa7ab: jmp    20fa7e5
    0x20fa7ad: jmp    20fa7e5
    0x20fa7af: jmp    20fa7e5
    0x20fa7b1: jmp    20fa7e5
    0x20fa7b3: jmp    20fa7e5
    0x20fa7b5: jmp    20fa7e5
    0x20fa7b7: jmp    20fa7e5
    0x20fa7b9: jmp    20fa7e5
    0x20fa7bb: jmp    20fa7e5
    0x20fa7bd: jmp    20fa7e5
    0x20fa7bf: jmp    20fa7e5
    0x20fa7c1: jmp    20fa7e5
    0x20fa7c3: jmp    20fa7e5
    0x20fa7c5: jmp    20fa7e5
    0x20fa7c7: jmp    20fa7e5
    0x20fa7c9: jmp    20fa7e5
    0x20fa7cb: jmp    20fa7e5
    0x20fa7cd: jmp    20fa7e5
    0x20fa7cf: jmp    20fa7e5
    0x20fa7d1: jmp    20fa7e5
    0x20fa7d3: jmp    20fa7e5
    0x20fa7d5: jmp    20fa7e5
    0x20fa7d7: mov    rbx,rax
    0x20fa7da: jmp    20fa803
    0x20fa7dc: jmp    20fa7f8
    0x20fa7de: jmp    20fa7e5
    0x20fa7e0: mov    rbx,rax
    0x20fa7e3: jmp    20fa803
    0x20fa7e5: mov    rbx,rax
    0x20fa7e8: mov    rdi,rsp
    0x20fa7eb: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x20fa7f0: mov    rdi,rbx
    0x20fa7f3: call   1f76d40 <_Unwind_Resume@plt>
    0x20fa7f8: mov    rbx,rax
    0x20fa7fb: mov    rdi,rsp
    0x20fa7fe: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x20fa803: lea    rdi,[rsp+0x50]
    0x20fa808: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20fa80d: mov    rdi,rbx
    0x20fa810: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f9a40";
}
// XP2 pending 0x20f8560
void c6::GlobalAi::OnPlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes eReason) {
    /* XP2 assembly
    0x20f8560: push   r15
    0x20f8562: push   r14
    0x20f8564: push   rbx
    0x20f8565: mov    r14,rsi
    0x20f8568: mov    rbx,rdi
    0x20f856b: test   r14,r14
    0x20f856e: je     20f85a7
    0x20f8570: lea    r15,[rbx+0x3e8]
    0x20f8577: mov    rdi,r14
    0x20f857a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f857f: mov    rdi,r15
    0x20f8582: mov    esi,eax
    0x20f8584: call   1f810b0 <GameCore::AI::EspionageManager::OnPlayerIntroduced(GameCore::PlayerTypes)@plt>
    0x20f8589: add    rbx,0x408
    0x20f8590: mov    rdi,r14
    0x20f8593: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f8598: mov    rdi,rbx
    0x20f859b: mov    esi,eax
    0x20f859d: pop    rbx
    0x20f859e: pop    r14
    0x20f85a0: pop    r15
    0x20f85a2: jmp    1f4d140 <GameCore::AI::ReligiousManager::OnPlayerIntroduced(GameCore::PlayerTypes)@plt>
    0x20f85a7: pop    rbx
    0x20f85a8: pop    r14
    0x20f85aa: pop    r15
    0x20f85ac: ret
    */
    throw "TODO: reconstruct 0x20f8560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TurnPhase
// XP2 pending 0x2272e60
c6::TurnPhase::TurnPhase() {
    /* XP2 assembly
    0x2272e60: push   r15
    0x2272e62: push   r14
    0x2272e64: push   r13
    0x2272e66: push   r12
    0x2272e68: push   rbx
    0x2272e69: mov    rbx,rdi
    0x2272e6c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2272e71: mov    rax,QWORD PTR [rip+0x18a3518]        # 3b16390 <vtable for GameCore::Definition::TurnPhase+0xee6a8>
    0x2272e78: add    rax,0x10
    0x2272e7c: mov    QWORD PTR [rbx],rax
    0x2272e7f: lea    rdi,[rbx+0x2c]
    0x2272e83: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2272e88: lea    r14,[rbx+0x38]
    0x2272e8c: mov    rdi,r14
    0x2272e8f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2272e94: lea    r15,[rbx+0x40]
    0x2272e98: mov    rdi,r15
    0x2272e9b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2272ea0: lea    r13,[rbx+0x48]
    0x2272ea4: mov    rdi,r13
    0x2272ea7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2272eac: lea    rdi,[rbx+0x50]
    0x2272eb0: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2272eb5: pop    rbx
    0x2272eb6: pop    r12
    0x2272eb8: pop    r13
    0x2272eba: pop    r14
    0x2272ebc: pop    r15
    0x2272ebe: ret
    0x2272ebf: mov    r12,rax
    0x2272ec2: mov    rdi,r13
    0x2272ec5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2272eca: jmp    2272ecf
    0x2272ecc: mov    r12,rax
    0x2272ecf: mov    rdi,r15
    0x2272ed2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2272ed7: jmp    2272edc
    0x2272ed9: mov    r12,rax
    0x2272edc: mov    rdi,r14
    0x2272edf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2272ee4: jmp    2272ee9
    0x2272ee6: mov    r12,rax
    0x2272ee9: mov    rdi,rbx
    0x2272eec: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2272ef1: mov    rdi,r12
    0x2272ef4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2272e60";
}
// XP2 pending 0x2281020
c6::TurnPhase::~TurnPhase() {
    /* XP2 assembly
    0x2281020: push   rbx
    0x2281021: mov    rbx,rdi
    0x2281024: mov    rax,QWORD PTR [rip+0x1895365]        # 3b16390 <vtable for GameCore::Definition::TurnPhase+0xee6a8>
    0x228102b: add    rax,0x10
    0x228102f: mov    QWORD PTR [rbx],rax
    0x2281032: lea    rdi,[rbx+0x50]
    0x2281036: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228103b: lea    rdi,[rbx+0x48]
    0x228103f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281044: lea    rdi,[rbx+0x40]
    0x2281048: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228104d: lea    rdi,[rbx+0x38]
    0x2281051: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281056: mov    rdi,rbx
    0x2281059: pop    rbx
    0x228105a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2281020";
}
// XP2 pending 0x2281060
c6::TurnPhase::~TurnPhase() {
    /* XP2 assembly
    0x2281060: push   rbx
    0x2281061: mov    rbx,rdi
    0x2281064: call   1f02060 <GameCore::Definition::TurnPhase::~TurnPhase()@plt>
    0x2281069: mov    rdi,rbx
    0x228106c: pop    rbx
    0x228106d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281060";
}
// XP2 pending 0x23237a0
int32 c6::TurnPhase::GetDatabaseRowId() const {
    /* XP2 assembly
    0x23237a0: mov    eax,DWORD PTR [rdi+0x10]
    0x23237a3: ret
    */
    throw "TODO: reconstruct 0x23237a0";
}
// XP2 pending 0x2272f00
void c6::TurnPhase::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2272f00: mov    DWORD PTR [rdi+0x10],esi
    0x2272f03: ret
    */
    throw "TODO: reconstruct 0x2272f00";
}
// XP2 pending 0x230db30
void c6::TurnPhase::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x230db30: mov    DWORD PTR [rdi+0x14],esi
    0x230db33: ret
    */
    throw "TODO: reconstruct 0x230db30";
}
// XP2 pending 0x221a6e0
void c6::TurnPhase::SetActiveSegmentType(const char * activeSegmentType) {
    /* XP2 assembly
    0x221a6e0: push   r14
    0x221a6e2: push   rbx
    0x221a6e3: push   rax
    0x221a6e4: mov    rbx,rsi
    0x221a6e7: mov    r14,rdi
    0x221a6ea: lea    rdi,[r14+0x38]
    0x221a6ee: test   rbx,rbx
    0x221a6f1: je     221a705
    0x221a6f3: mov    rsi,rbx
    0x221a6f6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221a6fb: mov    rdi,rbx
    0x221a6fe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221a703: jmp    221a70c
    0x221a705: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221a70a: xor    eax,eax
    0x221a70c: mov    DWORD PTR [r14+0x18],eax
    0x221a710: add    rsp,0x8
    0x221a714: pop    rbx
    0x221a715: pop    r14
    0x221a717: ret
    */
    throw "TODO: reconstruct 0x221a6e0";
}
// XP2 pending 0x2272f10
void c6::TurnPhase::SetID(const GameCore::Optional<int> & iD) {
    /* XP2 assembly
    0x2272f10: add    rdi,0x2c
    0x2272f14: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2272f10";
}
// XP2 pending 0x221a720
void c6::TurnPhase::SetInactiveSegmentType(const char * inactiveSegmentType) {
    /* XP2 assembly
    0x221a720: push   r15
    0x221a722: push   r14
    0x221a724: push   rbx
    0x221a725: sub    rsp,0x10
    0x221a729: mov    rbx,rsi
    0x221a72c: mov    r14,rdi
    0x221a72f: test   rbx,rbx
    0x221a732: je     221a764
    0x221a734: lea    r15,[rsp+0x8]
    0x221a739: mov    rdi,r15
    0x221a73c: mov    rsi,rbx
    0x221a73f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221a744: lea    rdi,[r14+0x50]
    0x221a748: mov    rsi,r15
    0x221a74b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221a750: lea    rdi,[rsp+0x8]
    0x221a755: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221a75a: mov    rdi,rbx
    0x221a75d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221a762: jmp    221a76f
    0x221a764: lea    rdi,[r14+0x50]
    0x221a768: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221a76d: xor    eax,eax
    0x221a76f: mov    DWORD PTR [r14+0x24],eax
    0x221a773: add    rsp,0x10
    0x221a777: pop    rbx
    0x221a778: pop    r14
    0x221a77a: pop    r15
    0x221a77c: ret
    0x221a77d: mov    rbx,rax
    0x221a780: lea    rdi,[rsp+0x8]
    0x221a785: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221a78a: mov    rdi,rbx
    0x221a78d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221a720";
}
// XP2 pending 0x2272f20
void c6::TurnPhase::SetPhaseOrder(int32 phaseOrder) {
    /* XP2 assembly
    0x2272f20: mov    DWORD PTR [rdi+0x28],esi
    0x2272f23: ret
    */
    throw "TODO: reconstruct 0x2272f20";
}
// XP2 pending 0x221a7a0
void c6::TurnPhase::SetTurnMode(const char * turnMode) {
    /* XP2 assembly
    0x221a7a0: push   r14
    0x221a7a2: push   rbx
    0x221a7a3: push   rax
    0x221a7a4: mov    rbx,rsi
    0x221a7a7: mov    r14,rdi
    0x221a7aa: lea    rdi,[r14+0x40]
    0x221a7ae: test   rbx,rbx
    0x221a7b1: je     221a7c5
    0x221a7b3: mov    rsi,rbx
    0x221a7b6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221a7bb: mov    rdi,rbx
    0x221a7be: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221a7c3: jmp    221a7cc
    0x221a7c5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221a7ca: xor    eax,eax
    0x221a7cc: mov    DWORD PTR [r14+0x1c],eax
    0x221a7d0: add    rsp,0x8
    0x221a7d4: pop    rbx
    0x221a7d5: pop    r14
    0x221a7d7: ret
    */
    throw "TODO: reconstruct 0x221a7a0";
}
// XP2 pending 0x221a7e0
void c6::TurnPhase::SetTurnPhaseType(const char * turnPhaseType) {
    /* XP2 assembly
    0x221a7e0: push   r14
    0x221a7e2: push   rbx
    0x221a7e3: push   rax
    0x221a7e4: mov    rbx,rsi
    0x221a7e7: mov    r14,rdi
    0x221a7ea: lea    rdi,[r14+0x48]
    0x221a7ee: test   rbx,rbx
    0x221a7f1: je     221a805
    0x221a7f3: mov    rsi,rbx
    0x221a7f6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221a7fb: mov    rdi,rbx
    0x221a7fe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221a803: jmp    221a80c
    0x221a805: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221a80a: xor    eax,eax
    0x221a80c: mov    DWORD PTR [r14+0x20],eax
    0x221a810: add    rsp,0x8
    0x221a814: pop    rbx
    0x221a815: pop    r14
    0x221a817: ret
    */
    throw "TODO: reconstruct 0x221a7e0";
}
// XP2 pending 0x2323820
void c6::TurnPhase::SetActiveSegment(const GameCore::Definition::TurnSegment * activeSegment) {
    /* XP2 assembly
    0x2323820: mov    QWORD PTR [rdi+0x60],rsi
    0x2323824: ret
    */
    throw "TODO: reconstruct 0x2323820";
}
// XP2 pending 0x2323850
void c6::TurnPhase::SetInactiveSegment(const GameCore::Definition::TurnSegment * inactiveSegment) {
    /* XP2 assembly
    0x2323850: mov    QWORD PTR [rdi+0x68],rsi
    0x2323854: ret
    */
    throw "TODO: reconstruct 0x2323850";
}
// XP2 pending 0x231eb50
void c6::TurnPhase::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231eb50: ret
    */
    throw "TODO: reconstruct 0x231eb50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TurnSegment
// XP2 pending 0x2273130
c6::TurnSegment::TurnSegment() {
    /* XP2 assembly
    0x2273130: push   r15
    0x2273132: push   r14
    0x2273134: push   r12
    0x2273136: push   rbx
    0x2273137: push   rax
    0x2273138: mov    rbx,rdi
    0x227313b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2273140: mov    rax,QWORD PTR [rip+0x18aad29]        # 3b1de70 <vtable for GameCore::Definition::TurnSegment+0xf6148>
    0x2273147: add    rax,0x10
    0x227314b: mov    QWORD PTR [rbx],rax
    0x227314e: lea    r14,[rbx+0x28]
    0x2273152: mov    rdi,r14
    0x2273155: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x227315a: lea    r12,[rbx+0x30]
    0x227315e: mov    rdi,r12
    0x2273161: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2273166: lea    rdi,[rbx+0x40]
    0x227316a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227316f: add    rsp,0x8
    0x2273173: pop    rbx
    0x2273174: pop    r12
    0x2273176: pop    r14
    0x2273178: pop    r15
    0x227317a: ret
    0x227317b: mov    r15,rax
    0x227317e: mov    rdi,r12
    0x2273181: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2273186: jmp    227318b
    0x2273188: mov    r15,rax
    0x227318b: mov    rdi,r14
    0x227318e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2273193: jmp    2273198
    0x2273195: mov    r15,rax
    0x2273198: mov    rdi,rbx
    0x227319b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22731a0: mov    rdi,r15
    0x22731a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2273130";
}
// XP2 pending 0x2281080
c6::TurnSegment::~TurnSegment() {
    /* XP2 assembly
    0x2281080: push   rbx
    0x2281081: mov    rbx,rdi
    0x2281084: mov    rax,QWORD PTR [rip+0x189cde5]        # 3b1de70 <vtable for GameCore::Definition::TurnSegment+0xf6148>
    0x228108b: add    rax,0x10
    0x228108f: mov    QWORD PTR [rbx],rax
    0x2281092: lea    rdi,[rbx+0x40]
    0x2281096: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228109b: lea    rdi,[rbx+0x30]
    0x228109f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22810a4: lea    rdi,[rbx+0x28]
    0x22810a8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22810ad: mov    rdi,rbx
    0x22810b0: pop    rbx
    0x22810b1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2281080";
}
// XP2 pending 0x22810c0
c6::TurnSegment::~TurnSegment() {
    /* XP2 assembly
    0x22810c0: push   rbx
    0x22810c1: mov    rbx,rdi
    0x22810c4: call   1f18ec0 <GameCore::Definition::TurnSegment::~TurnSegment()@plt>
    0x22810c9: mov    rdi,rbx
    0x22810cc: pop    rbx
    0x22810cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22810c0";
}
// XP2 pending 0x2323810
int32 c6::TurnSegment::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2323810: mov    eax,DWORD PTR [rdi+0x10]
    0x2323813: ret
    */
    throw "TODO: reconstruct 0x2323810";
}
// XP2 pending 0x22731b0
void c6::TurnSegment::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22731b0: mov    DWORD PTR [rdi+0x10],esi
    0x22731b3: ret
    */
    throw "TODO: reconstruct 0x22731b0";
}
// XP2 pending 0x230de50
void c6::TurnSegment::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x230de50: mov    DWORD PTR [rdi+0x14],esi
    0x230de53: ret
    */
    throw "TODO: reconstruct 0x230de50";
}
// XP2 pending 0x231ebb0
const char * c6::TurnSegment::GetTypeName() const {
    /* XP2 assembly
    0x231ebb0: add    rdi,0x28
    0x231ebb4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231ebb0";
}
// XP2 pending 0x22731c0
void c6::TurnSegment::SetIsAllowStrategicCommands(bool allowStrategicCommands) {
    /* XP2 assembly
    0x22731c0: mov    al,BYTE PTR [rdi+0x50]
    0x22731c3: and    al,0xfe
    0x22731c5: or     al,sil
    0x22731c8: mov    BYTE PTR [rdi+0x50],al
    0x22731cb: ret
    */
    throw "TODO: reconstruct 0x22731c0";
}
// XP2 pending 0x22731d0
void c6::TurnSegment::SetIsAllowTacticalCommands(bool allowTacticalCommands) {
    /* XP2 assembly
    0x22731d0: mov    al,BYTE PTR [rdi+0x50]
    0x22731d3: add    sil,sil
    0x22731d6: and    al,0xfd
    0x22731d8: or     al,sil
    0x22731db: mov    BYTE PTR [rdi+0x50],al
    0x22731de: ret
    */
    throw "TODO: reconstruct 0x22731d0";
}
// XP2 pending 0x22731e0
void c6::TurnSegment::SetIsAllowTurnUnready(bool allowTurnUnready) {
    /* XP2 assembly
    0x22731e0: mov    al,BYTE PTR [rdi+0x50]
    0x22731e3: shl    sil,0x2
    0x22731e7: and    al,0xfb
    0x22731e9: or     al,sil
    0x22731ec: mov    BYTE PTR [rdi+0x50],al
    0x22731ef: ret
    */
    throw "TODO: reconstruct 0x22731e0";
}
// XP2 pending 0x221a9d0
void c6::TurnSegment::SetName(const char * name) {
    /* XP2 assembly
    0x221a9d0: push   r14
    0x221a9d2: push   rbx
    0x221a9d3: push   rax
    0x221a9d4: mov    rbx,rdi
    0x221a9d7: test   rsi,rsi
    0x221a9da: je     221aa06
    0x221a9dc: mov    r14,rsp
    0x221a9df: mov    rdi,r14
    0x221a9e2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221a9e7: add    rbx,0x30
    0x221a9eb: mov    rdi,rbx
    0x221a9ee: mov    rsi,r14
    0x221a9f1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221a9f6: mov    rdi,rsp
    0x221a9f9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221a9fe: add    rsp,0x8
    0x221aa02: pop    rbx
    0x221aa03: pop    r14
    0x221aa05: ret
    0x221aa06: add    rbx,0x30
    0x221aa0a: mov    rdi,rbx
    0x221aa0d: add    rsp,0x8
    0x221aa11: pop    rbx
    0x221aa12: pop    r14
    0x221aa14: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221aa19: mov    rbx,rax
    0x221aa1c: mov    rdi,rsp
    0x221aa1f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221aa24: mov    rdi,rbx
    0x221aa27: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221a9d0";
}
// XP2 pending 0x2a55bf0
const char * c6::TurnSegment::GetSound() const {
    /* XP2 assembly
    0x2a55bf0: push   rbx
    0x2a55bf1: mov    rbx,rdi
    0x2a55bf4: add    rbx,0x40
    0x2a55bf8: mov    rdi,rbx
    0x2a55bfb: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x2a55c00: test   al,al
    0x2a55c02: je     2a55c15
    0x2a55c04: mov    rdi,rbx
    0x2a55c07: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x2a55c0c: mov    rdi,rax
    0x2a55c0f: pop    rbx
    0x2a55c10: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a55c15: xor    eax,eax
    0x2a55c17: pop    rbx
    0x2a55c18: ret
    */
    throw "TODO: reconstruct 0x2a55bf0";
}
// XP2 pending 0x221aa30
void c6::TurnSegment::SetSound(const char * sound) {
    /* XP2 assembly
    0x221aa30: push   r14
    0x221aa32: push   rbx
    0x221aa33: push   rax
    0x221aa34: mov    rbx,rdi
    0x221aa37: test   rsi,rsi
    0x221aa3a: je     221aa66
    0x221aa3c: mov    r14,rsp
    0x221aa3f: mov    rdi,r14
    0x221aa42: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221aa47: add    rbx,0x40
    0x221aa4b: mov    rdi,rbx
    0x221aa4e: mov    rsi,r14
    0x221aa51: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221aa56: mov    rdi,rsp
    0x221aa59: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221aa5e: add    rsp,0x8
    0x221aa62: pop    rbx
    0x221aa63: pop    r14
    0x221aa65: ret
    0x221aa66: add    rbx,0x40
    0x221aa6a: mov    rdi,rbx
    0x221aa6d: add    rsp,0x8
    0x221aa71: pop    rbx
    0x221aa72: pop    r14
    0x221aa74: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221aa79: mov    rbx,rax
    0x221aa7c: mov    rdi,rsp
    0x221aa7f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221aa84: mov    rdi,rbx
    0x221aa87: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221aa30";
}
// XP2 pending 0x22731f0
void c6::TurnSegment::SetTimeLimit_Base(int32 timeLimit_Base) {
    /* XP2 assembly
    0x22731f0: mov    DWORD PTR [rdi+0x1c],esi
    0x22731f3: ret
    */
    throw "TODO: reconstruct 0x22731f0";
}
// XP2 pending 0x2273200
void c6::TurnSegment::SetTimeLimit_PerCity(int32 timeLimit_PerCity) {
    /* XP2 assembly
    0x2273200: mov    DWORD PTR [rdi+0x20],esi
    0x2273203: ret
    */
    throw "TODO: reconstruct 0x2273200";
}
// XP2 pending 0x2273210
void c6::TurnSegment::SetTimeLimit_PerUnit(int32 timeLimit_PerUnit) {
    /* XP2 assembly
    0x2273210: mov    DWORD PTR [rdi+0x24],esi
    0x2273213: ret
    */
    throw "TODO: reconstruct 0x2273210";
}
// XP2 pending 0x221aa90
void c6::TurnSegment::SetTurnSegmentType(const char * turnSegmentType) {
    /* XP2 assembly
    0x221aa90: push   r14
    0x221aa92: push   rbx
    0x221aa93: push   rax
    0x221aa94: mov    rbx,rsi
    0x221aa97: mov    r14,rdi
    0x221aa9a: lea    rdi,[r14+0x28]
    0x221aa9e: test   rbx,rbx
    0x221aaa1: je     221aab5
    0x221aaa3: mov    rsi,rbx
    0x221aaa6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221aaab: mov    rdi,rbx
    0x221aaae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221aab3: jmp    221aabc
    0x221aab5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221aaba: xor    eax,eax
    0x221aabc: mov    DWORD PTR [r14+0x18],eax
    0x221aac0: add    rsp,0x8
    0x221aac4: pop    rbx
    0x221aac5: pop    r14
    0x221aac7: ret
    */
    throw "TODO: reconstruct 0x221aa90";
}
// XP2 pending 0x231eb80
void c6::TurnSegment::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231eb80: push   r14
    0x231eb82: push   rbx
    0x231eb83: push   rax
    0x231eb84: mov    r14,rsi
    0x231eb87: mov    rbx,rdi
    0x231eb8a: call   1f25850 <GameCore::Definition::TurnSegment::GetTypeName() const@plt>
    0x231eb8f: mov    rdi,rbx
    0x231eb92: mov    rsi,r14
    0x231eb95: mov    rdx,rax
    0x231eb98: add    rsp,0x8
    0x231eb9c: pop    rbx
    0x231eb9d: pop    r14
    0x231eb9f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231eb80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Autoplay::Manager
// XP2 pending 0x2ca07b0
int c6::Autoplay::GetTurns() {
    /* XP2 assembly
    0x2ca07b0: mov    rax,QWORD PTR [rip+0xe6dcb1]        # 3b0e468 <GameCore::Game::Autoplay::Manager::m_iTurns-0xf5640>
    0x2ca07b7: mov    eax,DWORD PTR [rax]
    0x2ca07b9: ret
    */
    throw "TODO: reconstruct 0x2ca07b0";
}
// XP2 pending 0x2ca07c0
GameCore::PlayerTypes c6::Autoplay::GetReturnAsPlayer() {
    /* XP2 assembly
    0x2ca07c0: mov    rax,QWORD PTR [rip+0xe660d9]        # 3b068a0 <GameCore::Game::Autoplay::Manager::m_eLocalPlayerResumeAs-0xf94f0>
    0x2ca07c7: mov    eax,DWORD PTR [rax]
    0x2ca07c9: ret
    */
    throw "TODO: reconstruct 0x2ca07c0";
}
// XP2 pending 0x2ca07d0
GameCore::PlayerTypes c6::Autoplay::GetObserveAsPlayer() {
    /* XP2 assembly
    0x2ca07d0: mov    rax,QWORD PTR [rip+0xe79c51]        # 3b1a428 <GameCore::Game::Autoplay::Manager::m_eLocalObserveAs-0xe596c>
    0x2ca07d7: mov    eax,DWORD PTR [rax]
    0x2ca07d9: ret
    */
    throw "TODO: reconstruct 0x2ca07d0";
}
// XP2 pending 0x2a26a20
bool c6::Autoplay::IsActive() {
    /* XP2 assembly
    0x2a26a20: mov    rax,QWORD PTR [rip+0x10eea11]        # 3b15438 <GameCore::Game::Autoplay::Manager::m_bActive-0xee674>
    0x2a26a27: mov    al,BYTE PTR [rax]
    0x2a26a29: ret
    */
    throw "TODO: reconstruct 0x2a26a20";
}
// XP2 pending 0x28248f0
void c6::Autoplay::SetDisableAssertsForAutoplay(bool bState) {
    /* XP2 assembly
    0x28248f0: mov    rax,QWORD PTR [rip+0x12f0b41]        # 3b15438 <GameCore::Game::Autoplay::Manager::m_bActive-0xee674>
    0x28248f7: cmp    BYTE PTR [rax],0x0
    0x28248fa: je     28248fd
    0x28248fc: ret
    0x28248fd: mov    rax,QWORD PTR [rip+0x12fd1bc]        # 3b21ac0 <GameCore::Game::Autoplay::Manager::m_bDisableAssertsWhileActive-0xe1fef>
    0x2824904: mov    BYTE PTR [rax],dil
    0x2824907: ret
    */
    throw "TODO: reconstruct 0x28248f0";
}
// XP2 pending 0x2ca07e0
bool c6::Autoplay::GetDisableAssertsForAutoplay() {
    /* XP2 assembly
    0x2ca07e0: mov    rax,QWORD PTR [rip+0xe812d9]        # 3b21ac0 <GameCore::Game::Autoplay::Manager::m_bDisableAssertsWhileActive-0xe1fef>
    0x2ca07e7: mov    al,BYTE PTR [rax]
    0x2ca07e9: ret
    */
    throw "TODO: reconstruct 0x2ca07e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::GameTurnComplete
// XP2 pending 0x2d23360
c6::GameTurnComplete::~GameTurnComplete() {
    /* XP2 assembly
    0x2d23360: push   rbx
    0x2d23361: mov    rbx,rdi
    0x2d23364: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2d23369: mov    rdi,rbx
    0x2d2336c: pop    rbx
    0x2d2336d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d23360";
}
// XP2 pending 0x2d23330
void c6::GameTurnComplete::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d23330: mov    ecx,DWORD PTR [rdi+0x18]
    0x2d23333: lea    r8,[rip+0x261908]        # 2f84c42 <typeinfo name for GameCore::Messages::GamePaused+0x32>
    0x2d2333a: xor    eax,eax
    0x2d2333c: mov    rdi,rsi
    0x2d2333f: mov    rsi,rdx
    0x2d23342: mov    rdx,r8
    0x2d23345: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2d23330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerTurnComplete
// XP2 pending 0x2d280d0
c6::PlayerTurnComplete::~PlayerTurnComplete() {
    /* XP2 assembly
    0x2d280d0: push   rbx
    0x2d280d1: mov    rbx,rdi
    0x2d280d4: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2d280d9: mov    rdi,rbx
    0x2d280dc: pop    rbx
    0x2d280dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d280d0";
}
// XP2 pending 0x2d28060
void c6::PlayerTurnComplete::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d28060: mov    ecx,DWORD PTR [rdi+0x18]
    0x2d28063: mov    r8d,DWORD PTR [rdi+0x1c]
    0x2d28067: lea    r9,[rip+0x25d501]        # 2f8556f <typeinfo name for GameCore::Messages::PlayerSwap+0x10f>
    0x2d2806e: xor    eax,eax
    0x2d28070: mov    rdi,rsi
    0x2d28073: mov    rsi,rdx
    0x2d28076: mov    rdx,r9
    0x2d28079: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2d28060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerTurnUnready
// XP2 pending 0x2d284c0
c6::PlayerTurnUnready::~PlayerTurnUnready() {
    /* XP2 assembly
    0x2d284c0: push   rbx
    0x2d284c1: mov    rbx,rdi
    0x2d284c4: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2d284c9: mov    rdi,rbx
    0x2d284cc: pop    rbx
    0x2d284cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d284c0";
}
// XP2 pending 0x2d28490
void c6::PlayerTurnUnready::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d28490: mov    ecx,DWORD PTR [rdi+0x18]
    0x2d28493: lea    r8,[rip+0x25c7a8]        # 2f84c42 <typeinfo name for GameCore::Messages::GamePaused+0x32>
    0x2d2849a: xor    eax,eax
    0x2d2849c: mov    rdi,rsi
    0x2d2849f: mov    rsi,rdx
    0x2d284a2: mov    rdx,r8
    0x2d284a5: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2d28490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Phase::Processor
// XP2 pending 0x2a54850
void GameCore::Phase::Processor::Uninitialize() {
    /* XP2 assembly
    0x2a54850: ret
    */
    throw "TODO: reconstruct 0x2a54850";
}
// XP2 pending 0x2a55340
const char * GameCore::Phase::Processor::GetPhaseSound() {
    /* XP2 assembly
    0x2a55340: push   rax
    0x2a55341: call   1f26780 <GameCore::Phase::Processor::GetCurrentPhaseDefinition()@plt>
    0x2a55346: test   rax,rax
    0x2a55349: je     2a55361
    0x2a5534b: mov    rdi,rax
    0x2a5534e: call   1f2dc70 <GameCore::Definition::TurnPhase::GetActiveSegment() const@plt>
    0x2a55353: test   rax,rax
    0x2a55356: je     2a55361
    0x2a55358: mov    rdi,rax
    0x2a5535b: pop    rax
    0x2a5535c: jmp    1e0d3d0 <GameCore::Definition::TurnSegment::GetSound() const@plt>
    0x2a55361: xor    eax,eax
    0x2a55363: pop    rcx
    0x2a55364: ret
    */
    throw "TODO: reconstruct 0x2a55340";
}
// XP2 pending 0x2a553d0
const char * GameCore::Phase::Processor::GetCurrentTurnSegmentName() {
    /* XP2 assembly
    0x2a553d0: push   rax
    0x2a553d1: call   1f26780 <GameCore::Phase::Processor::GetCurrentPhaseDefinition()@plt>
    0x2a553d6: test   rax,rax
    0x2a553d9: je     2a553f1
    0x2a553db: mov    rdi,rax
    0x2a553de: call   1f2dc70 <GameCore::Definition::TurnPhase::GetActiveSegment() const@plt>
    0x2a553e3: test   rax,rax
    0x2a553e6: je     2a553f1
    0x2a553e8: mov    rdi,rax
    0x2a553eb: pop    rax
    0x2a553ec: jmp    1f25890 <GameCore::Definition::TurnSegment::GetName() const@plt>
    0x2a553f1: xor    eax,eax
    0x2a553f3: pop    rcx
    0x2a553f4: ret
    */
    throw "TODO: reconstruct 0x2a553d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::TurnManager
// XP2 pending 0x2ba0b20
c6::PlayerTurnManager::~PlayerTurnManager() {
    /* XP2 assembly
    0x2ba0b20: ret
    */
    throw "TODO: reconstruct 0x2ba0b20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<int, 1>::WeightedElement
// XP2 pending 0x263ece0
GameCore::Utilities::WeightedVector<int, 1>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x263ece0: mov    QWORD PTR [rdi],0x0
    0x263ece7: ret
    */
    throw "TODO: reconstruct 0x263ece0";
}
// XP2 pending 0x263ee60
GameCore::Utilities::WeightedVector<int, 1>::WeightedElement::WeightedElement(const GameCore::Utilities::WeightedVector<int, 1>::WeightedElement & source) {
    /* XP2 assembly
    0x263ee60: mov    eax,DWORD PTR [rsi]
    0x263ee62: mov    DWORD PTR [rdi],eax
    0x263ee64: mov    eax,DWORD PTR [rsi+0x4]
    0x263ee67: mov    DWORD PTR [rdi+0x4],eax
    0x263ee6a: ret
    */
    throw "TODO: reconstruct 0x263ee60";
}
#endif // XP2 scaffold
