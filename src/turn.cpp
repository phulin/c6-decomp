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
            if (auto* feature = dynamic_cast<components::FeatureComponent*>(slot))
                features = {i, &feature->manager};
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
        congress.diplomacy_rules = dynamic_cast<diplomacy::DiplomacyRules*>(
            registry->rules.GetRules(initialization::MakeHash("DIPLOMACY")));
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
    throw "TODO: reconstruct 0x20f59a0";
}
// XP2 pending 0x20f6760
c6::GlobalAi::~GlobalAi() {
    throw "TODO: reconstruct 0x20f6760";
}
// XP2 pending 0x20f6b10
void c6::GlobalAi::Initialize() {
    throw "TODO: reconstruct 0x20f6b10";
}
// XP2 pending 0x20f9a10
void c6::GlobalAi::InitializeAiSystems() {
    throw "TODO: reconstruct 0x20f9a10";
}
// XP2 pending 0x20fa820
void c6::GlobalAi::Uninitialize() {
    throw "TODO: reconstruct 0x20fa820";
}
// XP2 pending 0x20faa70
void c6::GlobalAi::InitializeFromStartPositions() {
    throw "TODO: reconstruct 0x20faa70";
}
// XP2 pending 0x20fafb0
void c6::GlobalAi::InitializePostLoad() {
    throw "TODO: reconstruct 0x20fafb0";
}
// XP2 pending 0x20f9a30
void c6::GlobalAi::InitializeAnalyzers() {
    throw "TODO: reconstruct 0x20f9a30";
}
// XP2 pending 0x20fafc0
GameCore::FixedPoint c6::GlobalAi::GetAverageYield(GameCore::YieldTypes yield) const {
    throw "TODO: reconstruct 0x20fafc0";
}
// XP2 pending 0x20faff0
GameCore::FixedPoint c6::GlobalAi::GetAverageYieldError(GameCore::YieldTypes yield) const {
    throw "TODO: reconstruct 0x20faff0";
}
// XP2 pending 0x1fe5720
uint c6::GlobalAi::GetNumStartingCities() const {
    throw "TODO: reconstruct 0x1fe5720";
}
// XP2 pending 0x2020cb0
void c6::GlobalAi::ProcessAi() {
    throw "TODO: reconstruct 0x2020cb0";
}
// XP2 pending 0x2020e80
void c6::GlobalAi::EndAiProcessing() {
    throw "TODO: reconstruct 0x2020e80";
}
// XP2 pending 0x20fb020
void c6::GlobalAi::SubmitJob(Platform::Job & job, const char * jobName) {
    throw "TODO: reconstruct 0x20fb020";
}
// XP2 pending 0x20fb070
void c6::GlobalAi::RunJobs() {
    throw "TODO: reconstruct 0x20fb070";
}
// XP2 pending 0x20faa30
void c6::GlobalAi::WaitForJobs() {
    throw "TODO: reconstruct 0x20faa30";
}
// XP2 pending 0x20fb0c0
bool c6::GlobalAi::AreJobsRunning() const {
    throw "TODO: reconstruct 0x20fb0c0";
}
// XP2 pending 0x21c14b0
bool c6::GlobalAi::IsInitialized() const {
    throw "TODO: reconstruct 0x21c14b0";
}
// XP2 pending 0x203af60
GameCore::AI::GameEffectAnalyzer & c6::GlobalAi::GetEffectAnalyzer() {
    throw "TODO: reconstruct 0x203af60";
}
// XP2 pending 0x28e1440
GameCore::AI::MayhemTracker & c6::GlobalAi::GetMayhemTracker() {
    throw "TODO: reconstruct 0x28e1440";
}
// XP2 pending 0x21c1230
const GameCore::AI::UnitEfficiencyManager & c6::GlobalAi::GetUnitEfficiencyManager() const {
    throw "TODO: reconstruct 0x21c1230";
}
// XP2 pending 0x201cd20
GameCore::AI::Control::Factory & c6::GlobalAi::GetControlFactory() {
    throw "TODO: reconstruct 0x201cd20";
}
// XP2 pending 0x1fcc610
GameCore::AI::BoostSupportFunctions & c6::GlobalAi::GetBoostSupport() {
    throw "TODO: reconstruct 0x1fcc610";
}
// XP2 pending 0x2096830
const GameCore::AI::DiplomaticSupport & c6::GlobalAi::GetDiplomaticSupport() const {
    throw "TODO: reconstruct 0x2096830";
}
// XP2 pending 0x2037ae0
const GameCore::AI::CongressSupport & c6::GlobalAi::GetCongressSupport() const {
    throw "TODO: reconstruct 0x2037ae0";
}
// XP2 pending 0x21664a0
GameCore::AI::Operation::OperationConditionFunctions & c6::GlobalAi::GetOperationsSupport() {
    throw "TODO: reconstruct 0x21664a0";
}
// XP2 pending 0x21dd450
GameCore::AI::VictorySupportFunctions & c6::GlobalAi::GetVictorySupport() {
    throw "TODO: reconstruct 0x21dd450";
}
// XP2 pending 0x208e540
GameCore::AI::DiplomaticActionEvaluators & c6::GlobalAi::GetDiplomaticActionEvaluators() {
    throw "TODO: reconstruct 0x208e540";
}
// XP2 pending 0x2127fd0
GameCore::FixedPoint c6::GlobalAi::GetDefaultAiDiscount() const {
    throw "TODO: reconstruct 0x2127fd0";
}
// XP2 pending 0x1fcc8e0
int c6::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon horizon) const {
    throw "TODO: reconstruct 0x1fcc8e0";
}
// XP2 pending 0x20fb0d0
bool c6::GlobalAi::HasAiPersonality(const GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x20fb0d0";
}
// XP2 pending 0x20fb0f0
GameCore::LeaderTypes c6::GlobalAi::GetLeaderType(const GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x20fb0f0";
}
// XP2 pending 0x20fb190
GameCore::AgendaTypes c6::GlobalAi::GetHistoricalAgenda(const GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x20fb190";
}
// XP2 pending 0x21272d0
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetAgendaHandler() {
    throw "TODO: reconstruct 0x21272d0";
}
// XP2 pending 0x203a900
GameCore::AI::Lists::Handler<bool> & c6::GlobalAi::GetCivicsHandler() {
    throw "TODO: reconstruct 0x203a900";
}
// XP2 pending 0x203a910
GameCore::AI::Lists::Handler<bool> & c6::GlobalAi::GetPoliciesHandler() {
    throw "TODO: reconstruct 0x203a910";
}
// XP2 pending 0x2127340
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetProjectsHandler() {
    throw "TODO: reconstruct 0x2127340";
}
// XP2 pending 0x203a920
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetResolutionHandler() {
    throw "TODO: reconstruct 0x203a920";
}
// XP2 pending 0x203a930
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetDiscussionHandler() {
    throw "TODO: reconstruct 0x203a930";
}
// XP2 pending 0x218a100
GameCore::AI::Lists::Handler<bool> & c6::GlobalAi::GetTechsHandler() {
    throw "TODO: reconstruct 0x218a100";
}
// XP2 pending 0x21ddad0
GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo> & c6::GlobalAi::GetTriggeredTreesHandler() {
    throw "TODO: reconstruct 0x21ddad0";
}
// XP2 pending 0x1fcc340
GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport> & c6::GlobalAi::GetTechBoostHandler() {
    throw "TODO: reconstruct 0x1fcc340";
}
// XP2 pending 0x2126540
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetWondersHandler() {
    throw "TODO: reconstruct 0x2126540";
}
// XP2 pending 0x2126550
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetDistrictsHandler() {
    throw "TODO: reconstruct 0x2126550";
}
// XP2 pending 0x21272e0
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetCommemorationsHandler() {
    throw "TODO: reconstruct 0x21272e0";
}
// XP2 pending 0x206e310
GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference> & c6::GlobalAi::GetAllianceHandler() {
    throw "TODO: reconstruct 0x206e310";
}
// XP2 pending 0x206e320
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetDiploActionHandler() {
    throw "TODO: reconstruct 0x206e320";
}
// XP2 pending 0x2126570
GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation> & c6::GlobalAi::GetCitySiteHandler() {
    throw "TODO: reconstruct 0x2126570";
}
// XP2 pending 0x2127330
GameCore::AI::Lists::Handler<FixedPointT<8> > & c6::GlobalAi::GetPseudoYieldBonusHandler() {
    throw "TODO: reconstruct 0x2127330";
}
// XP2 pending 0x214f650
GameCore::AI::Lists::Handler<FixedPointT<8> > & c6::GlobalAi::GetScoutUseHandler() {
    throw "TODO: reconstruct 0x214f650";
}
// XP2 pending 0x2127310
GameCore::AI::Lists::Handler<FixedPointT<8> > & c6::GlobalAi::GetYieldBonusHandler() {
    throw "TODO: reconstruct 0x2127310";
}
// XP2 pending 0x2127320
GameCore::AI::Lists::Handler<FixedPointT<8> > & c6::GlobalAi::GetYieldSensitivityHandler() {
    throw "TODO: reconstruct 0x2127320";
}
// XP2 pending 0x214f640
GameCore::AI::Lists::Handler<FixedPointT<8> > & c6::GlobalAi::GetUnitPreferenceHandler() {
    throw "TODO: reconstruct 0x214f640";
}
// XP2 pending 0x21272f0
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetCitySettlementHandler() {
    throw "TODO: reconstruct 0x21272f0";
}
// XP2 pending 0x2126560
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetCitySpecializationHandler() {
    throw "TODO: reconstruct 0x2126560";
}
// XP2 pending 0x215aa00
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetHomelandMoveHandler() {
    throw "TODO: reconstruct 0x215aa00";
}
// XP2 pending 0x20a8a90
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetSavingsHandler() {
    throw "TODO: reconstruct 0x20a8a90";
}
// XP2 pending 0x215a9f0
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetTacticsMoveHandler() {
    throw "TODO: reconstruct 0x215a9f0";
}
// XP2 pending 0x214f620
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetOperationsHandler() {
    throw "TODO: reconstruct 0x214f620";
}
// XP2 pending 0x214f630
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetPerWarOperationsHandler() {
    throw "TODO: reconstruct 0x214f630";
}
// XP2 pending 0x2127300
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetUnitPriorityHandler() {
    throw "TODO: reconstruct 0x2127300";
}
// XP2 pending 0x21dd530
GameCore::AI::Lists::Handler<int> & c6::GlobalAi::GetVictoryStrategyHandler() {
    throw "TODO: reconstruct 0x21dd530";
}
// XP2 pending 0x1fe4270
GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> > & c6::GlobalAi::GetCityEventHandler() {
    throw "TODO: reconstruct 0x1fe4270";
}
// XP2 pending 0x20b9ee0
GameCore::AI::EspionageManager & c6::GlobalAi::GetEspionageManager() {
    throw "TODO: reconstruct 0x20b9ee0";
}
// XP2 pending 0x2183450
GameCore::AI::ReligiousManager & c6::GlobalAi::GetReligiousManager() {
    throw "TODO: reconstruct 0x2183450";
}
// XP2 pending 0x208ebb0
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetAllianceModifierAnalyzers(int allianceLevel) const {
    throw "TODO: reconstruct 0x208ebb0";
}
// XP2 pending 0x21d5230
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetBuildingModifierAnalyzers() const {
    throw "TODO: reconstruct 0x21d5230";
}
// XP2 pending 0x2127d20
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetCommemorationModifierAnalyzers() const {
    throw "TODO: reconstruct 0x2127d20";
}
// XP2 pending 0x21d6210
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetCongressResolutionOptionOneModifierAnalyzers() const {
    throw "TODO: reconstruct 0x21d6210";
}
// XP2 pending 0x21d6220
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetCongressResolutionOptionTwoModifierAnalyzers() const {
    throw "TODO: reconstruct 0x21d6220";
}
// XP2 pending 0x21d5700
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetDistrictModifierAnalyzers() const {
    throw "TODO: reconstruct 0x21d5700";
}
// XP2 pending 0x2118e40
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetGovernorModifierAnalyzers() const {
    throw "TODO: reconstruct 0x2118e40";
}
// XP2 pending 0x2118f90
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetGovernorPromotionModifierAnalyzers() const {
    throw "TODO: reconstruct 0x2118f90";
}
// XP2 pending 0x21d5d60
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetImprovementModifierAnalyzers() const {
    throw "TODO: reconstruct 0x21d5d60";
}
// XP2 pending 0x21d6310
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetPolicyModifierAnalyzers() const {
    throw "TODO: reconstruct 0x21d6310";
}
// XP2 pending 0x1fe2740
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetProjectModifierAnalyzers() const {
    throw "TODO: reconstruct 0x1fe2740";
}
// XP2 pending 0x21d63b0
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & c6::GlobalAi::GetUnitAbilityModifierAnalyzers() const {
    throw "TODO: reconstruct 0x21d63b0";
}
// XP2 pending 0x20fb200
const GameCore::AI::GlobalAi & c6::GlobalAi::Get() {
    throw "TODO: reconstruct 0x20fb200";
}
// XP2 pending 0x20fb210
const GameCore::AI::GlobalAi & c6::GlobalAi::Get(const GameCore::Game::IInstance * pkGame) {
    throw "TODO: reconstruct 0x20fb210";
}
// XP2 pending 0x20fb220
GameCore::AI::GlobalAi & c6::GlobalAi::Edit() {
    throw "TODO: reconstruct 0x20fb220";
}
// XP2 pending 0x20fb230
GameCore::AI::GlobalAi & c6::GlobalAi::Edit(GameCore::Game::IInstance * pkGame) {
    throw "TODO: reconstruct 0x20fb230";
}
// XP2 pending 0x20fb240
bool c6::GlobalAi::IsInstanced() {
    throw "TODO: reconstruct 0x20fb240";
}
// XP2 pending 0x20fb260
bool c6::GlobalAi::IsInstanced(const GameCore::Game::IInstance * pkGame) {
    throw "TODO: reconstruct 0x20fb260";
}
// XP2 pending 0x20f99d0
void c6::GlobalAi::InitArchive() {
    throw "TODO: reconstruct 0x20f99d0";
}
// XP2 pending 0x20f42d0
void c6::GlobalAi::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x20f42d0";
}
// XP2 pending 0x20f41d0
void c6::GlobalAi::Write(Serialization::OStream & stream) const {
    throw "TODO: reconstruct 0x20f41d0";
}
// XP2 pending 0x20f9a40
void c6::GlobalAi::InitializeModifierAnalyzers() {
    throw "TODO: reconstruct 0x20f9a40";
}
// XP2 pending 0x20f8560
void c6::GlobalAi::OnPlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes eReason) {
    throw "TODO: reconstruct 0x20f8560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TurnPhase
// XP2 pending 0x2272e60
c6::TurnPhase::TurnPhase() {
    throw "TODO: reconstruct 0x2272e60";
}
// XP2 pending 0x2281020
c6::TurnPhase::~TurnPhase() {
    throw "TODO: reconstruct 0x2281020";
}
// XP2 pending 0x2281060
c6::TurnPhase::~TurnPhase() {
    throw "TODO: reconstruct 0x2281060";
}
// XP2 pending 0x23237a0
int32 c6::TurnPhase::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x23237a0";
}
// XP2 pending 0x2272f00
void c6::TurnPhase::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x2272f00";
}
// XP2 pending 0x230db30
void c6::TurnPhase::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x230db30";
}
// XP2 pending 0x221a6e0
void c6::TurnPhase::SetActiveSegmentType(const char * activeSegmentType) {
    throw "TODO: reconstruct 0x221a6e0";
}
// XP2 pending 0x2272f10
void c6::TurnPhase::SetID(const GameCore::Optional<int> & iD) {
    throw "TODO: reconstruct 0x2272f10";
}
// XP2 pending 0x221a720
void c6::TurnPhase::SetInactiveSegmentType(const char * inactiveSegmentType) {
    throw "TODO: reconstruct 0x221a720";
}
// XP2 pending 0x2272f20
void c6::TurnPhase::SetPhaseOrder(int32 phaseOrder) {
    throw "TODO: reconstruct 0x2272f20";
}
// XP2 pending 0x221a7a0
void c6::TurnPhase::SetTurnMode(const char * turnMode) {
    throw "TODO: reconstruct 0x221a7a0";
}
// XP2 pending 0x221a7e0
void c6::TurnPhase::SetTurnPhaseType(const char * turnPhaseType) {
    throw "TODO: reconstruct 0x221a7e0";
}
// XP2 pending 0x2323820
void c6::TurnPhase::SetActiveSegment(const GameCore::Definition::TurnSegment * activeSegment) {
    throw "TODO: reconstruct 0x2323820";
}
// XP2 pending 0x2323850
void c6::TurnPhase::SetInactiveSegment(const GameCore::Definition::TurnSegment * inactiveSegment) {
    throw "TODO: reconstruct 0x2323850";
}
// XP2 pending 0x231eb50
void c6::TurnPhase::ResolveProperties(Database::IDatabaseQuery1 * db) {
    throw "TODO: reconstruct 0x231eb50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TurnSegment
// XP2 pending 0x2273130
c6::TurnSegment::TurnSegment() {
    throw "TODO: reconstruct 0x2273130";
}
// XP2 pending 0x2281080
c6::TurnSegment::~TurnSegment() {
    throw "TODO: reconstruct 0x2281080";
}
// XP2 pending 0x22810c0
c6::TurnSegment::~TurnSegment() {
    throw "TODO: reconstruct 0x22810c0";
}
// XP2 pending 0x2323810
int32 c6::TurnSegment::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x2323810";
}
// XP2 pending 0x22731b0
void c6::TurnSegment::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x22731b0";
}
// XP2 pending 0x295d230
uint32 c6::TurnSegment::GetCollectionIndex() const {
    throw "TODO: reconstruct 0x295d230";
}
// XP2 pending 0x230de50
void c6::TurnSegment::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x230de50";
}
// XP2 pending 0x230e380
uint32 c6::TurnSegment::GetTypeHash() const {
    throw "TODO: reconstruct 0x230e380";
}
// XP2 pending 0x231ebb0
const char * c6::TurnSegment::GetTypeName() const {
    throw "TODO: reconstruct 0x231ebb0";
}
// XP2 pending 0x22731c0
void c6::TurnSegment::SetIsAllowStrategicCommands(bool allowStrategicCommands) {
    throw "TODO: reconstruct 0x22731c0";
}
// XP2 pending 0x22731d0
void c6::TurnSegment::SetIsAllowTacticalCommands(bool allowTacticalCommands) {
    throw "TODO: reconstruct 0x22731d0";
}
// XP2 pending 0x22731e0
void c6::TurnSegment::SetIsAllowTurnUnready(bool allowTurnUnready) {
    throw "TODO: reconstruct 0x22731e0";
}
// XP2 pending 0x221a9d0
void c6::TurnSegment::SetName(const char * name) {
    throw "TODO: reconstruct 0x221a9d0";
}
// XP2 pending 0x2a55bf0
const char * c6::TurnSegment::GetSound() const {
    throw "TODO: reconstruct 0x2a55bf0";
}
// XP2 pending 0x221aa30
void c6::TurnSegment::SetSound(const char * sound) {
    throw "TODO: reconstruct 0x221aa30";
}
// XP2 pending 0x22731f0
void c6::TurnSegment::SetTimeLimit_Base(int32 timeLimit_Base) {
    throw "TODO: reconstruct 0x22731f0";
}
// XP2 pending 0x2273200
void c6::TurnSegment::SetTimeLimit_PerCity(int32 timeLimit_PerCity) {
    throw "TODO: reconstruct 0x2273200";
}
// XP2 pending 0x2273210
void c6::TurnSegment::SetTimeLimit_PerUnit(int32 timeLimit_PerUnit) {
    throw "TODO: reconstruct 0x2273210";
}
// XP2 pending 0x221aa90
void c6::TurnSegment::SetTurnSegmentType(const char * turnSegmentType) {
    throw "TODO: reconstruct 0x221aa90";
}
// XP2 pending 0x231eb80
void c6::TurnSegment::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231eb80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Autoplay::Manager
// XP2 pending 0x2ca07b0
int c6::Autoplay::GetTurns() {
    throw "TODO: reconstruct 0x2ca07b0";
}
// XP2 pending 0x2ca07c0
GameCore::PlayerTypes c6::Autoplay::GetReturnAsPlayer() {
    throw "TODO: reconstruct 0x2ca07c0";
}
// XP2 pending 0x2ca07d0
GameCore::PlayerTypes c6::Autoplay::GetObserveAsPlayer() {
    throw "TODO: reconstruct 0x2ca07d0";
}
// XP2 pending 0x2a26a20
bool c6::Autoplay::IsActive() {
    throw "TODO: reconstruct 0x2a26a20";
}
// XP2 pending 0x28248f0
void c6::Autoplay::SetDisableAssertsForAutoplay(bool bState) {
    throw "TODO: reconstruct 0x28248f0";
}
// XP2 pending 0x2ca07e0
bool c6::Autoplay::GetDisableAssertsForAutoplay() {
    throw "TODO: reconstruct 0x2ca07e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::GameTurnComplete
// XP2 pending 0x2d23360
c6::GameTurnComplete::~GameTurnComplete() {
    throw "TODO: reconstruct 0x2d23360";
}
// XP2 pending 0x2d23330
void c6::GameTurnComplete::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    throw "TODO: reconstruct 0x2d23330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerTurnComplete
// XP2 pending 0x2d280d0
c6::PlayerTurnComplete::~PlayerTurnComplete() {
    throw "TODO: reconstruct 0x2d280d0";
}
// XP2 pending 0x2d28060
void c6::PlayerTurnComplete::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    throw "TODO: reconstruct 0x2d28060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerTurnUnready
// XP2 pending 0x2d284c0
c6::PlayerTurnUnready::~PlayerTurnUnready() {
    throw "TODO: reconstruct 0x2d284c0";
}
// XP2 pending 0x2d28490
void c6::PlayerTurnUnready::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    throw "TODO: reconstruct 0x2d28490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Phase::Processor
// XP2 pending 0x2a54850
void GameCore::Phase::Processor::Uninitialize() {
    throw "TODO: reconstruct 0x2a54850";
}
// XP2 pending 0x2a55340
const char * GameCore::Phase::Processor::GetPhaseSound() {
    throw "TODO: reconstruct 0x2a55340";
}
// XP2 pending 0x2a553d0
const char * GameCore::Phase::Processor::GetCurrentTurnSegmentName() {
    throw "TODO: reconstruct 0x2a553d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::TurnManager
// XP2 pending 0x2ba0b20
c6::PlayerTurnManager::~PlayerTurnManager() {
    throw "TODO: reconstruct 0x2ba0b20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<int, 1>::WeightedElement
// XP2 pending 0x263ece0
GameCore::Utilities::WeightedVector<int, 1>::WeightedElement::WeightedElement() {
    throw "TODO: reconstruct 0x263ece0";
}
// XP2 pending 0x263ee60
GameCore::Utilities::WeightedVector<int, 1>::WeightedElement::WeightedElement(const GameCore::Utilities::WeightedVector<int, 1>::WeightedElement & source) {
    throw "TODO: reconstruct 0x263ee60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold: outside stock definitions
// XP2 pending 0x2a56070
// DWARF xutility.h:799
const GameCore::Definition::TurnPhase ** eastl::move_backward<GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**>(GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**) {
    throw "TODO: reconstruct 0x2a56070";
}
// XP2 pending 0x2a560c0
// DWARF memory.h:335
const GameCore::Definition::TurnPhase ** eastl::uninitialized_move_ptr<GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**>(GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**) {
    throw "TODO: reconstruct 0x2a560c0";
}
// XP2 pending 0x2a56150
// DWARF xutility.h:747
const GameCore::Definition::TurnPhase ** eastl::move_backward_generic_iterator<false, false>::do_move<GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**>(GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**) {
    throw "TODO: reconstruct 0x2a56150";
}
// XP2 pending 0x2a56160
// DWARF xutility.h:722
const GameCore::Definition::TurnPhase ** eastl::move_backward_chooser<GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**>(GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**) {
    throw "TODO: reconstruct 0x2a56160";
}
// XP2 pending 0x2a56170
// DWARF xutility.h:712
const GameCore::Definition::TurnPhase ** eastl::move_backward_impl<true, std::random_access_iterator_tag>::do_move<GameCore::Definition::TurnPhase const*>(GameCore::Definition::TurnPhase const* const*, GameCore::Definition::TurnPhase const* const*, GameCore::Definition::TurnPhase const**) {
    throw "TODO: reconstruct 0x2a56170";
}
#endif // XP2 scaffold: outside stock definitions
