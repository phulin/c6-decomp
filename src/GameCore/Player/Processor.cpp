#include "Simulation/TurnEffects.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/Components/Game.hpp"
#include "Simulation/PlayerDecisions.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Game/Calendar/TurnDates.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Game/WorldTurn.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/City/BuildQueue.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <iterator>
#include <stdexcept>
#include <vector>

namespace Simulation {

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

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b31590
bool TurnManager::IsBarbarian() const noexcept {
    return player.civilization_level == 0xd959ec24u;
}

// Linux XP2 RVA 0x2c27eb0
void TurnManager::SetAttacksRemaining(Simulation::Movement::Id id, std::int32_t value) {
    auto& unit = player.units.at(id);
    if (unit.attacks_remaining != value) {
        unit.attacks_remaining = value;
        effects.ReportAttacksRemaining(id, unit.attacks_remaining);
    }
}

// Linux XP2 RVA 0x26af860
void TurnManager::RestoreAttacksRemaining(Simulation::Movement::Id id) {
    SetAttacksRemaining(id, player.units.at(id).GetMaxNumAttacks());
}

// Linux XP2 RVA 0x2c27f70
void TurnManager::SetProcessedTurn(Simulation::Movement::Id id, bool processed) {
    auto& flag = effects.ProcessedTurn(id);
    if (flag != processed) {
        flag = processed;
        if (flag) {
            effects.ReportProcessedTurn(id);
        }
    }
}

} // namespace GameCore::Player

namespace Simulation {

// Linux XP2 RVA 0x2a5b250
void PlayerCities::DoTurnActivate(std::int32_t player) noexcept {
    ImprovementCapture::HandleImprovementVisResets(player);
}

// Linux XP2 RVA 0x269be70
void PlayerHeroes::DoTurn() noexcept {}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba0b10
TurnManager::TurnManager(Simulation::Movement::Player& owner, Simulation::ActivationEffects& effects,
                                     Simulation::PlayerUpkeep* upkeep) noexcept
    : player(owner), effects(effects), upkeep(upkeep) {}

// Linux XP2 RVA 0x2ba0b30
TurnManager TurnManager::Initialize(Simulation::Movement::Player& owner, Simulation::ActivationEffects& effects) {
    return {owner, effects};
}

// Linux XP2 RVA 0x2ba0b40
void TurnManager::Uninitialize() noexcept {}

// Linux XP2 RVA 0x2ba0b50
void TurnManager::Reset() noexcept {}

} // namespace GameCore::Player

namespace Simulation {

// Local owner lookup for the shared first-activation signal. A roster and
// diplomacy state can both expose the same player and signal collection.
namespace {
struct ActivationOwner {
    GameCore::Game::Signals& signals;
    std::int32_t id;
};

std::optional<ActivationOwner> activation_owner(const GameCore::Player::TurnManager& manager) {
    if (auto* owner = manager.city_transfers)
        return ActivationOwner{owner->world.cities.grants.game.GetSignals(), owner->owner};
    auto* diplomacy = manager.upkeep ? manager.upkeep->diplomacy : nullptr;
    if (!diplomacy || !diplomacy->state) return {};
    return ActivationOwner{diplomacy->state->contacts.game.GetSignals(), diplomacy->player};
}
} // namespace

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba0b60
void TurnManager::DoTurnActivate(bool first, const std::function<void()>& on_activation) {
    using enum Simulation::ActivationStep;
    if (first) {
        effects.Run(begin_signal);
        if (auto owner = Simulation::activation_owner(*this)) owner->signals.player_turn_start.Emit(owner->id);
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
                    if (improvements) Simulation::PlayerCities::DoTurnActivate(improvements->player);
                    else effects.Run(step);
                    break;
                case heroes:
                    Simulation::PlayerHeroes::DoTurn();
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

        const auto activate = [&](Simulation::Movement::Id id) {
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

} // namespace GameCore::Player

namespace Simulation {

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
void TurnUnit::Heal(Combat::HealthEffects& effects) {
    health.eligible_to_heal = movement.eligible_to_heal;
    healing.has_plot = plot != nullptr;
    Combat::HealUnit(&health, healing, effects);
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2da1840
void TurnManager::SetActivityType(Simulation::TurnUnit& unit, std::uint32_t activity, Simulation::UnitEndEffects& end) {
    if (unit.GetActivityType() != activity) {
        unit.movement.activity = activity;
        end.ReportActivity(unit.health.id, activity);
    }
}

} // namespace GameCore::Player

namespace Simulation {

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
    Combat::ChangeDamage(unit.health, amount, -1, end);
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

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba79e0
void TurnManager::UnitsDoEndTurn(std::int32_t turn, Simulation::UnitEndEffects& end,
                                       const GameCore::Game::Fallout::Manager* fallout) {
    if (effects.UnitOrder().empty()) {
        return;
    }
    const auto water_damage = end.WaterDamage();
    std::vector<Simulation::Movement::Id> deferred;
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
                Simulation::apply_plot_damage(unit, end, Simulation::UnitLoss::fallout,
                    Simulation::resisted_damage(damage, unit.GetWMDFalloutResistance()), owner, location);
            }
            if (water_damage != 0 && plot->water) {
                Simulation::apply_plot_damage(unit, end, Simulation::UnitLoss::water,
                    Simulation::resisted_damage(water_damage, unit.GetWaterDamageResistance()), owner, location);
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
                    end.NotifyLoss({id, Simulation::UnitLoss::hero_expired, 0xd1b78a2b, owner, location,
                                    unit.hero_class});
                } else {
                    end.NotifyLoss({id, Simulation::UnitLoss::expired, 0x3f11d594, owner, location});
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
            if (hero_manager) Simulation::Heroes::Hero{&unit, *hero_manager}.DoEndTurn();
            else end.EndHeroTurn(id);
            if (live_hero) live_hero->hero_ranged_modifier = unit.ranged_modifier;
        }
        unit.Heal(end);
        const auto activity = unit.GetActivityType();
        if ((activity == Simulation::SkipTurn::hold && (unit.human || Simulation::Fortify::GetFortifyTurns(unit.operations) == 0)) ||
            (activity == Simulation::Fortify::heal && (!unit.human || unit.IsAutomated() || unit.health.damage == 0))) {
            SetActivityType(unit, Simulation::SkipTurn::awake, end);
        }
    }
    // Only units already marked on entry to their visit are destroyed here.
    for (const auto id : deferred) {
        end.Destroy(id);
    }
}

// Linux XP2 RVA 0x2b315c0
bool TurnManager::IsMajor() const noexcept {
    return player.civilization_level == 0x253718b0u;
}

GameCore::Random& TurnManager::Gameplay() const {
    if (!gameplay) throw std::logic_error("AI control needs the world gameplay stream");
    return *gameplay;
}

// Linux XP2 RVA 0x2ba1750
void TurnManager::DoBeginTurn() {
    if (ai_control) ai_control->BeginTurn();
    else effects.Run(Simulation::ActivationStep::begin_ai_turn);
}

// Linux XP2 RVA 0x2ba16c0
void TurnManager::DoTurn(const Simulation::PlayerTurn& owner) {
    if (!owner.human) {
        if (ai_control) ai_control->DoTurn(owner.active, Gameplay());
        else effects.Run(Simulation::ActivationStep::ai_turn);
    }
}

// Linux XP2 RVA 0x2ba16f0
void TurnManager::DoTurnDeactivate(const Simulation::PlayerTurn& owner) {
    if (IsMajor()) {
        if (gossip) {
            if (!upkeep || !upkeep->diplomacy)
                throw std::logic_error("Recording gossip requires the player diplomacy manager");
            upkeep->diplomacy->RecordVisibilityLevels(*gossip);
        } else effects.Run(Simulation::ActivationStep::record_visibility);
    }
    if (ai_control) ai_control->DoTurnDeactivate(true);
    else effects.Run(Simulation::ActivationStep::deactivate_ai_control);
    if (city_end) {
        Simulation::CityEndTurn{effects, *city_end}.DoTurnDeactivate(owner);
    } else {
        effects.Run(Simulation::ActivationStep::deactivate_cities);
    }
    if (upkeep) {
        upkeep->resources.DoTurnDeactivate(upkeep->resource_effects);
    } else {
        effects.Run(Simulation::ActivationStep::deactivate_resources);
    }
}

// Linux XP2 RVA 0x2ba1770
void TurnManager::DoEndTurn(std::int32_t turn, const GameCore::Game::Fallout::Manager* fallout) {
    if (unit_end) {
        UnitsDoEndTurn(turn, *unit_end, fallout);
    } else {
        effects.Run(Simulation::ActivationStep::end_units);
    }
    if (city_end) {
        Simulation::CityEndTurn{effects, *city_end}.DoEndTurn(turn);
    } else {
        effects.Run(Simulation::ActivationStep::end_cities);
    }
    if (upkeep) {
        upkeep->culture.DoEndTurn();
    } else {
        effects.Run(Simulation::ActivationStep::end_culture);
    }
}

} // namespace GameCore::Player

namespace Simulation::World {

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
    return GameCore::Utilities::WeightedVector<Id, 1>::Total(weights);
}

// Linux XP2 RVA 0x263ce80
Id EventChoices::ChooseByWeight(GameCore::Random& gameplay) const noexcept {
    const auto roll = gameplay.Get(static_cast<std::uint16_t>(GetTotalWeight()));
    return GameCore::Utilities::WeightedVector<Id, 1>::Select(weights, roll, &WeightedIndex::index);
}

// Linux XP2 RVA 0x2a0f990
PossibleEvent EventChoices::ChooseEvent(GameCore::Random& gameplay) const {
    return events.at(ChooseByWeight(gameplay));
}

} // namespace Simulation::World

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd9a50
bool Volcano::IsActive() const noexcept {
    return active_since > 0;
}

// Linux XP2 RVA 0x2dd9a90
bool NaturalWonderVolcano::IsActive() const noexcept {
    return true;
}

} // namespace GameCore::Map::Feature

namespace Simulation {

namespace World {

// Linux XP2 RVA 0x2dd6550
std::int32_t Volcanoes::GetNumNormalVolcanoes(bool named_only) const noexcept {
    return std::ranges::count_if(normal, [named_only](const auto& v) {
        return !named_only || v.type != -1;
    });
}

// Linux XP2 RVA 0x2dd6490
std::int32_t Volcanoes::GetNumActiveVolcanoes() const noexcept {
    return std::ranges::count_if(normal, &GameCore::Map::Feature::Volcano::IsActive);
}

// Linux XP2 RVA 0x2dd63a0
std::int32_t Volcanoes::GetPercentVolcanoesActive() const noexcept {
    const auto total = static_cast<std::uint32_t>(normal.size() + wonders.size());
    const auto active = static_cast<std::uint32_t>(
        GetNumActiveVolcanoes() + std::ranges::count_if(wonders, &GameCore::Map::Feature::NaturalWonderVolcano::IsActive));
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
void Volcanoes::SetVolcanoActive(bool named_only, std::int32_t turn, GameCore::Random& gameplay,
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
void Volcanoes::SetVolcanoInactive(bool named_only, GameCore::Random& gameplay, Effects& effects) {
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
bool RandomEvents::ChangeVolcanoStatus(Id setting, std::int32_t turn, GameCore::Random& gameplay,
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
void RandomEvents::DoTurn(std::int32_t turn, GameCore::Random& gameplay, Effects& effects) {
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

} // namespace World

// Linux XP2 RVA 0x2a480e0
void WorldTurnManager::MapDoTurn(std::int32_t turn) {
    if (game) {
        features = {};
        rivers = {};
    }
    for (std::uint32_t i = 0; i < effects.MapComponentCount(); ++i) {
        if (game) {
            auto* slot = game->components->map->EditComponentByIndex(i);
            if (auto* feature = dynamic_cast<Components::FeatureComponent*>(slot))
                features = {i, &feature->manager};
            else if (auto* river = dynamic_cast<Components::RiverComponent*>(slot))
                rivers = {i, &river->manager};
            else if (slot) {
                slot->DoTurn();
                continue;
            }
        }
        if (features.manager && i == features.index) {
            auto* events = game ? Simulation::RandomEvents::Component::Get(*game->components) : nullptr;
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
        effects.Run(World::Step::temp_routes_cleared);
    }
}

// Linux XP2 RVA 0x29cf480
void WorldTurnManager::GreatPeopleDoTurn() {
    if (great_people) great_people->gameplay = &gameplay;
    if (great_people) timeline_initialized = great_people->timeline_initialized;
    if (!timeline_initialized) {
        if (great_people) great_people->InitializeTimeline(false);
        else effects.Run(World::Step::initialize_timeline);
        timeline_initialized = true;
        if (great_people) great_people->timeline_initialized = true;
    }
    if (great_people && great_people->grants) great_people->CheckGuarantees(-1, -1);
    else effects.CheckGuarantees(-1, -1);
    if (great_people) great_people->CheckLapsedClaims();
    else effects.Run(World::Step::check_lapsed_claims);
}

// Linux XP2 RVA 0x29a8670
void WorldTurnManager::FalloutDoTurn() {
    if (fallout) {
        fallout->UpdateFallout();
        fallout->UpdateNuclearReactorStatus();
        return;
    }
    effects.Run(World::Step::update_fallout);
    effects.Run(World::Step::update_reactor_status);
}

// Linux XP2 RVA 0x26472b0
void WorldTurnManager::EconomicDoTurn() {
    if (economy) economy->RecalculateValues();
    else effects.Run(World::Step::recalculate_values);
}

// Linux XP2 RVA 0x2661e40
void WorldTurnManager::BaseDoBeginTurn() noexcept {}

namespace {

// The standalone managers take a Random reference. Propagate nested draws
// to the owning game's sync flag, including when a later callback throws.
struct WorldDraws {
    Initialization::Initializer* game;
    std::uint32_t calls;
    ~WorldDraws() {
        if (game && calls != game->gameplay.GetCallCount()) Initialization::EditGameplay(*game);
    }
};

void update_event_inputs(Initialization::Initializer& game, World::RandomEvents& events) {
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

void update_climate_players(Initialization::Initializer& game, GameCore::Game::Climate::Manager& manager) {
    manager.ever_alive = game.GetWasEverAlive();
    manager.EditValues().ever_alive_majors = game.GetWasEverAliveMajors();
    manager.alive_barbarians.clear();
    for (const auto id : game.GetAliveBarbarians()) {
        if (auto* owner = game.GetPlayer(id))
            if (auto* stats = owner->GetStats()) manager.alive_barbarians.push_back(stats);
    }
}

} // namespace

// Linux XP2 RVA 0x2d77fa0
void WorldTurnManager::DoBeginTurn(std::int32_t turn) {
    using enum Simulation::World::Step;
    auto* registry = game ? game->components : nullptr;
    WorldDraws draws{game, gameplay.GetCallCount()};
    if (!registry && quest_manager) quest_manager->turn = turn;
    MapDoTurn(turn);
    if (registry) climate_manager = GameCore::Game::Climate::Manager::Edit(*registry);
    auto* atmosphere = climate_manager;
    auto* event_slot = registry ? Simulation::RandomEvents::Component::Get(*registry) : nullptr;
    auto& settings = event_slot ? event_slot->world : random_events;
    if (settings.manager && (!registry || !atmosphere)) atmosphere = &settings.manager->climate;
    if (atmosphere) {
        if (game) update_climate_players(*game, *atmosphere);
        atmosphere->DoTurn(turn, effects.AliveMajors(), settings.GetRealism());
    } else effects.Run(climate);

    if (registry) trade = Components::TradeComponent::Edit(*registry);
    if (trade) {
        trade->turn = turn;
        if (game) trade->ever_alive = game->GetWasEverAlive();
    }
    TradeDoTurn();
    if (registry) great_people = Components::GreatPeopleComponent::Edit(*registry);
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
    auto* faith = registry ? Simulation::Religion::GameReligionComponent::Edit(*registry) : nullptr;
    (faith ? faith->world : religion).DoTurn(effects.AliveMajors());

    if (registry) {
        quest_manager = Components::QuestsComponent::Edit(*registry);
        if (quest_manager) {
            quest_manager->turn = turn;
            quest_manager->ever_alive = game->GetWasEverAlive();
        }
    }
    (quest_manager ? quest_manager->records : quests).DoTurn();

    auto* slot = registry ? Simulation::RandomEvents::Component::Edit(*registry) : nullptr;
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
    if (registry) relations = GameCore::Game::DiplomaticRelations::Edit(*registry);
    if (relations) {
        if (game) {
            relations->ever_alive_majors = game->GetWasEverAliveMajors();
            relations->trade = trade;
        }
        relations->DoTurn(turn, effects.AliveMajors());
    } else effects.Run(diplomatic_relations);
    if (registry) game_eras = Components::ErasComponent::Edit(*registry);
    if (game_eras) {
        game_eras->DoTurn(turn);
        congress.era = game_eras->GetCurrentEra();
    } else effects.Run(eras);

    auto* emergencies = registry ? Components::EmergencyComponent::Edit(*registry)
                                : congress.manager ? congress.manager->emergency_manager : nullptr;
    if (emergencies) {
        auto& session = emergencies->congress;
        session.current_turn = turn;
        const auto living = effects.AliveMajors();
        session.alive_majors.assign(living.begin(), living.end());
        emergencies->DoTurn(turn);
    } else effects.Run(emergency);
    if (registry) {
        congress.manager = Components::CongressComponent::Edit(*registry);
        congress.capabilities = game->capability_manager;
        congress.diplomacy_rules = GameCore::Rules::Diplomacy::Instance::Get(*registry->rules);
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
    if (registry) economy = GameCore::Game::Economic::Manager::Edit(*registry);
    EconomicDoTurn();
    if (registry) hero_manager = Components::HeroesComponent::Edit(*registry);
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

}

namespace GameCore::Game::Autoplay {

// Linux XP2 RVA 0x2824880
void Manager::SetActive(bool value) noexcept {
    if (active != value) {
        pending_change = true;
        pending_state = value;
    }
}

// Linux XP2 RVA 0x2824910
void Manager::EndTurn(Simulation::TurnEffects& effects) {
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

} // namespace GameCore::Game::Autoplay

namespace GameCore::Phase {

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
    return std::ranges::any_of(players, &Simulation::PlayerTurn::NeedsTurnActivate);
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

void Processor::SyncDiplomacy(Simulation::TurnEffects& effects) const {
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
void Processor::SetTurnActive(std::int32_t id, bool active, Simulation::TurnEffects& effects) {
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
    using enum Simulation::TurnReport::Type;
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

} // namespace GameCore::Phase

namespace GameCore::Definition {

// Linux XP2 RVA 0x295d230
std::uint32_t TurnSegment::GetCollectionIndex() const { return collection_index; }

// Linux XP2 RVA 0x230e380
std::uint32_t TurnSegment::GetTypeHash() const { return hash; }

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

} // namespace GameCore::Definition

namespace GameCore::Phase {

// Linux XP2 RVA 0x2a54700
void Processor::InitializeTurnPhaseData(std::span<const GameCore::Definition::TurnPhase> definitions, std::uint32_t type) {
    phases.clear();
    for (const auto& row : definitions)
        if (row.GetTurnPhaseTypeHash() == type) phases.push_back(row);
    std::stable_sort(phases.begin(), phases.end(),
        // Linux XP2 RVA 0x2a55800
        [](const GameCore::Definition::TurnPhase& a, const GameCore::Definition::TurnPhase& b) { return a.GetPhaseOrder() < b.GetPhaseOrder(); });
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
const std::vector<GameCore::Definition::TurnPhase>& Processor::GetTurnPhases() const noexcept {
    return phases;
}

// Linux XP2 RVA 0x2a55230
const GameCore::Definition::TurnPhase* Processor::GetCurrentPhaseDefinition() const {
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
    return def ? def->GetTurnModeHash() : GameCore::Definition::TurnPhase::sequential;
}

// Linux XP2 RVA 0x2a552c0
bool Processor::HasDynamicTurnPhases() const {
    return std::ranges::any_of(phases, [](const auto& def) { return def.mode == GameCore::Definition::TurnPhase::dynamic; });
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

Simulation::PlayerDecisions Processor::CurrentDecisions(std::int32_t id, const Simulation::TurnNotifications& binding) const {
    auto current = binding.decisions;
    current.player = id;
    current.human = players.at(id).human;
    current.turn = turn;
    current.strategic_commands = IsAllowStrategicCommands(id);
    current.tactical_commands = IsAllowTacticalCommands(id);
    return current;
}

// Linux XP2 RVA 0x2a55010
std::int32_t Processor::CalcPhaseTimeLimit(Simulation::TurnEffects& effects) const {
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

} // namespace GameCore::Phase

namespace Simulation {

// Linux XP2 RVA 0x2b316a0
bool PlayerTurn::IsSimultaneousTurns(std::uint32_t mode) const noexcept {
    return human && (mode == GameCore::Definition::TurnPhase::dynamic ? simultaneous : mode == GameCore::Definition::TurnPhase::simultaneous);
}

// Linux XP2 RVA 0x2b5bcb0
bool PlayerTurn::NeedsSimultaneousActivate(bool simultaneous_turns) const noexcept {
    return NeedsTurnActivate() && simultaneous_turns;
}

}

namespace GameCore::Phase {

// Linux XP2 RVA 0x2b5be80
void Processor::SetSimultaneousTurns(std::int32_t id, bool value, Simulation::TurnEffects& effects) {
    auto& p = players.at(id);
    if (p.simultaneous == value) return;
    p.simultaneous = value;
    if (HasDynamicTurnPhases()) effects.TurnModeNotification(id, value ? 0x2f25b411 : 0x798f27ff);
}

// Linux XP2 RVA 0x2a0bef0
void Processor::ActivatePlayersAtTurnStart(Simulation::TurnEffects& effects) {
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
void Processor::BeginPhase(std::uint32_t previous, Simulation::TurnEffects& effects) {
    BeginPlayerPhase(effects);
    if (effects.world && effects.world->congress.manager) {
        auto& session = *effects.world->congress.manager;
        session.current_turn = turn;
        session.segment = GetCurrentTurnSegment();
        Simulation::WorldDraws draws{effects.world->game, effects.world->gameplay.GetCallCount()};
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
void Processor::DoAutomation(Simulation::TurnEffects& effects) {
    for (auto id : turn_order) {
        const auto& p = players.at(id);
        if (!p.valid) continue;
        DoAutomation(id, effects);
        if (!p.IsSimultaneousTurns(GetPhaseTurnMode()) && (p.active || !p.HasProcessedAutomation())) break;
    }
}

// Linux XP2 RVA 0x2a54880
bool Processor::ActivateNextTurnPhase(bool& changed, Simulation::TurnEffects& effects) {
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
bool Processor::ActivateNextPlayer(Simulation::TurnEffects& effects) {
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

} // namespace GameCore::Phase

namespace Simulation {

static GameCore::AI::Control::Manager* bind_control(TurnEffects& effects, const PlayerTurn& player, std::int32_t id) {
    auto* manager = effects.managers[id];
    if (!manager || !manager->ai_control) return nullptr;
    auto* ai = manager->ai_control;
    ai->player = id;
    ai->human = player.human;
    ai->timing = &effects;
    if (effects.world) manager->gameplay = &effects.world->gameplay;
    return ai;
}

}

namespace GameCore::Phase {

// Linux XP2 RVA 0x2b5a8c0
void Processor::BeginPlayerTurns(Simulation::TurnEffects& effects) {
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
                Simulation::bind_control(effects, player, id);
                manager->DoBeginTurn();
            } else {
                effects.BeginPlayerTurn(id);
            }
        }
    }
}

// Linux XP2 RVA 0x2a0c460
void Processor::BeginTurn(Simulation::TurnEffects& effects) {
    ValidateRoster();
    if (effects.world && effects.world->game && &effects.world->game->processor != this)
        throw std::invalid_argument("world belongs to another processor");
    if (!IsNewTurn() || ActivePlayer() != -1 || phase != -1) {
        throw std::invalid_argument("cannot begin turn during an activation or phase");
    }
    const auto upcoming = [&] {
        return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(turn) + unsigned(advance_turn));
    };
    effects.ReportRound({Simulation::RoundReport::Type::upcoming_turn, upcoming()});
    BeginPlayerTurns(effects);
    BeginPhaseTurn();
    if (advance_turn) turn = upcoming();
    SyncDiplomacy(effects);
    if (effects.world) {
        effects.world->DoBeginTurn(turn);
    }
    effects.ReportRound({Simulation::RoundReport::Type::begin_turn, turn});
    if (effects.world && effects.world->game)
        effects.world->game->GetSignals().turn_started.Emit(turn);
    effects.BeginWorldTurn(turn);
    ActivatePlayersAtTurnStart(effects);
    turn_complete = false;
    advance_turn = false;
    new_game = false;
}

// Linux XP2 RVA 0x2b5ab10
void Processor::BeginPlayerPhase(Simulation::TurnEffects& effects) {
    for (auto& player : players) {
        if (player.alive && player.human) {
            player.SetNeedsTurnActivate(true);
        }
    }
    for (auto& player : players) {
        player.phase_updates = 0;
    }
    effects.ReportRound({Simulation::RoundReport::Type::begin_phase, GetCurrentPhase()});
}

// Linux XP2 RVA 0x2b5abe0
void Processor::EndPlayerPhase(Simulation::TurnEffects& effects) {
    effects.ReportRound({Simulation::RoundReport::Type::end_phase, GetCurrentPhase()});
}

// Linux XP2 RVA 0x2a0ca90
void Processor::EndPhase(Simulation::TurnEffects& effects) {
    if (effects.world && effects.world->congress.manager) {
        effects.world->congress.manager->OnPhaseEnded();
    }
    effects.EndPhase(GetCurrentPhase());
    EndPlayerPhase(effects);
}

// Linux XP2 RVA 0x2b5aa00
void Processor::EndPlayerTurns(Simulation::TurnEffects& effects) {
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
    effects.ReportRound({Simulation::RoundReport::Type::timing, static_cast<std::int32_t>(elapsed),
                         static_cast<std::int32_t>(ai)});
    effects.BroadcastGameTurnComplete(GameCore::Messages::GameTurnComplete{local_player});
}

// Linux XP2 RVA 0x2a0c750
void Processor::EndTurn(Simulation::TurnEffects& effects) {
    ValidateRoster();
    if (phase < 0 || phase >= std::ssize(phases) || IsNewTurn() || active_count || AnyNeedTurnActivate()) {
        throw std::invalid_argument("cannot end turn with outstanding player activations");
    }

    advance_turn = true;
    turn_complete = true;
    EndPlayerTurns(effects);
    EndPhaseTurn();
    effects.ReportRound({Simulation::RoundReport::Type::end_turn, turn});
    if (effects.diplomacy) Simulation::Diplomacy::SessionSetup::TurnEnded{*effects.diplomacy}(turn);
    if (effects.world && effects.world->game)
        effects.world->game->GetSignals().turn_ended.Emit(turn);
    effects.EndWorldTurn(turn);
    autoplay.EndTurn(effects);
}

// Linux XP2 RVA 0x2b5c3d0
void Processor::DoOverstackedCheck(std::int32_t id, GameCore::Unit::Manager& manager,
                                   const GameCore::Rules::Players::Shared::Instance& rules) const {
    if (players.at(id).human) return;
    auto& grants = manager.world.grants;
    auto player = grants.players.find(id);
    if (player == grants.players.end()) return;
    auto& roster = player->second;
    std::vector<Simulation::Movement::Id> ids;
    roster.GetUnitIDs(ids);
    for (auto key : ids) {
        auto* unit = roster.FindByID(key);
        if (!unit) continue;
        const auto turns = Simulation::Fortify::GetFortifyTurns(unit->operations);
        (void)unit->GetPlot(rules.map);
        const auto location = unit->GetLayeredLocation(grants.occupants);
        const auto& residents = grants.occupants.GetUnits(location);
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
                Simulation::Fortify::GetFortifyTurns(other->operations) >= turns) over_limit = true;
        }
        if (over_limit) {
            (void)rules.ValidateRange(&moving, 1, true);
            return;
        }
        manager.DoDelayedDeath(*unit);
    }
}

// Linux XP2 RVA 0x2b5ac00
void Processor::DoTurnActivate(std::int32_t id, Simulation::TurnEffects& effects) {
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
        if (first && effects.world && effects.world->game && !(manager && Simulation::activation_owner(*manager)))
            effects.world->game->GetSignals().player_turn_start.Emit(id);
        if (manager) {
            Simulation::bind_control(effects, player, id);
            manager->DoTurnActivate(first, on_activation);
        } else {
            effects.DoTurnActivate(id, first);
            on_activation();
        }
        effects.ReportTurn({Simulation::TurnReport::Type::activated, id, first});
    }
}

// Linux XP2 RVA 0x2b5acb0
void Processor::DoTurn(std::int32_t id, Simulation::TurnEffects& effects) {
    auto& player = players.at(id);
    if (auto* manager = effects.managers[id]) {
        Simulation::bind_control(effects, player, id);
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
void Processor::UpdatePlayer(std::int32_t id, Simulation::TurnEffects& effects) {
    auto& player = players.at(id);
    if (!player.active) {
        if (auto* ai = Simulation::bind_control(effects, player, id)) {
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

void Processor::UpdateEndTurnBlockingState(std::int32_t id, Simulation::TurnEffects& effects) {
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

} // namespace GameCore::Phase

namespace Simulation {

// Linux XP2 RVA 0x2b5b7d0
void PlayerTurn::SetNeedsTurnActivate(bool value) noexcept {
    needs_activation = value;
}

}

namespace GameCore::Phase {

// Linux XP2 RVA 0x2b5b7f0
void Processor::SetPlayerRevived(std::int32_t id, Simulation::TurnEffects& effects) {
    SetTurnComplete(id, true, 0xb6fa1284, effects);
    players.at(id).automation_processed = true;
    players[id].SetNeedsTurnActivate(false);
}

} // namespace GameCore::Phase

namespace Simulation {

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

}

namespace GameCore::Phase {

// Linux XP2 RVA 0x2b5b1a0
void Processor::DoAutomation(std::int32_t id, Simulation::TurnEffects& effects) {
    auto& player = players.at(id);
    if (player.HasProcessedAutomation()) return;
    if (!IsAllowTacticalCommands(id) || !player.alive) {
        player.automation_processed = true;
        return;
    }
    const bool human = player.human;
    auto* live = Simulation::live_units(effects, id);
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
    auto process = [&](GameCore::Unit::Operations::Manager& bound) {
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
        GameCore::Unit::Operations::Manager manager{bound.unit, bound.operations, bound.cache, ctx, bound.effects,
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

    const bool diplomacy = Simulation::automation_diplomacy(effects, id) && !any_multiplayer;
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
void Processor::DeactivatePlayer(std::int32_t id, Simulation::TurnEffects& effects) {
    auto& player = players.at(id);
    SetTurnActive(id, false, effects);
    DoAutomation(id, effects);
    if (player.active) {
        // Automation reactivated the player in the same activation.
        player.needs_activation_event = false;
        effects.ReportTurn({Simulation::TurnReport::Type::activated, id, false, 0x07085d90});
    } else {
        if (auto* manager = effects.managers[id]) {
            Simulation::bind_control(effects, player, id);
            manager->DoTurnDeactivate(player);
        } else {
            effects.DoTurnDeactivate(id);
        }
        effects.ReportTurn({Simulation::TurnReport::Type::deactivated, id});
    }
}

// Linux XP2 RVA 0x2a0beb0
void Processor::SetAIProcessed(Simulation::TurnEffects& effects) {
    const auto current = turn;
    if (last_ai_turn != current) {
        effects.EngineRequest(0x4fc6296a);
        last_ai_turn = current;
    }
}

// Linux XP2 RVA 0x2a0b2e0
void Processor::SetInitialAIProcessed(std::int32_t id, Simulation::TurnEffects& effects) {
    const auto current = turn;
    if (last_initial_ai.at(id) == current) return;
    const auto& player = players[id];
    Simulation::UnitCounts counts;
    if (auto* live = Simulation::live_units(effects, id)) live->GetUnitCounts(player.human, counts);
    else Simulation::GetUnitCounts(effects.Decisions(id), player.human, counts);
    if (player.active && counts.excluded) return;
    last_initial_ai[id] = current;
    if (id == local_player) effects.EngineRequest(0x91d5ac36);
}

// Linux XP2 RVA 0x2a0c0c0
std::vector<std::int32_t> Processor::GetPlayersToProcess(Simulation::TurnEffects& effects) {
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
            auto* ai = Simulation::bind_control(effects, p, id);
            if (!(ai ? ai->HasOutOfTurnProcessing() : effects.HasOutOfTurnProcessing(id))) continue;
            selected.push_back(id);
            skip_inactive = true;
        }
    }
    return selected;
}

} // namespace GameCore::Phase

namespace Simulation {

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

}

namespace GameCore::Phase {

// Linux XP2 RVA 0x2a0c2b0
std::vector<std::int32_t> Processor::GetPlayersToDeactivate(Simulation::TurnEffects& effects) {
    std::vector<std::int32_t> selected;
    for (auto id : turn_order) {
        const auto& p = players.at(id);
        if (!p.valid || !p.active) continue;
        if (p.IsTurnComplete() || p.IsGameTurnComplete()) {
            auto_player_game = false;
        } else {
            if (p.human) continue;
            auto* ai = Simulation::bind_control(effects, p, id);
            if (!(ai ? ai->IsDoneTurn() : effects.IsDoneTurn(id))) continue;
            if (effects.diplomacy) effects.diplomacy->ValidatePending(id);
            else effects.ValidatePending(id);
            if (Simulation::pending_diplomacy(effects, id, false) && !any_multiplayer) continue;
            Simulation::UnitCounts counts;
            if (auto* live = Simulation::live_units(effects, id)) live->GetUnitCounts(p.human, counts);
            else Simulation::GetUnitCounts(effects.Decisions(id), p.human, counts);
        }
        selected.push_back(id);
    }
    return selected;
}

// Linux XP2 RVA 0x2a0cb70
void Processor::Update(Simulation::TurnEffects& effects) {
    ValidateRoster();
    if (active_count != std::ranges::count(players, true, &Simulation::PlayerTurn::active) ||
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
                if (players.at(id).active && Simulation::pending_diplomacy(effects, id, true)) {
                    yield = true;
                    break;
                }
            }
        }
    }
    autoplay.Update(*this, effects.autoplay_effects);
}

} // namespace GameCore::Phase

namespace Simulation {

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

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba17b0
void TurnManager::DoSetTurnComplete(Simulation::PlayerCities& cities, std::uint32_t reason) {
    cities.DoSetTurnComplete(reason);
}

} // namespace GameCore::Player

namespace GameCore::Phase {

// Linux XP2 RVA 0x2b5b840
bool Processor::SetTurnComplete(std::int32_t id, bool complete, std::uint32_t reason,
                                Simulation::TurnEffects& effects) {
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

// Linux XP2 RVA 0x2661bc0
bool Processor::IsAiProcessing(Simulation::TurnEffects& effects) const {
    if (!effects.global_ai.IsProcessingAi()) return false;
    const auto waiting = [&](std::int32_t id, auto& diplomacy_state) {
        const auto& player = id == std::ssize(players) && effects.scratch_turn
            ? *effects.scratch_turn : players.at(id);
        if (player.human || !player.IsTurnActive() || any_multiplayer) return false;
        // The two session tests are global to control type 1, even for another NPC.
        return diplomacy_state.HasPendingControlStatements(1, Simulation::Diplomacy::either) ||
               diplomacy_state.HasOpenControlSession(1) ||
               diplomacy_state.HasPendingAction(id, Simulation::Diplomacy::either) ||
               diplomacy_state.HasPendingDeal(id, Simulation::Diplomacy::either);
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
void Processor::GameUpdate(Simulation::TurnEffects& effects) {
    Update(effects);
    if (effects.diplomacy) effects.diplomacy->ProcessPending();
    else effects.ProcessPendingDiplomacy();
}

// Linux XP2 RVA 0x2a0d4c0
bool Processor::NeedsTurnAdvance() const noexcept {
    return advance_turn;
}

// Linux XP2 RVA 0x2b5bb00
bool Processor::RequestTurnUnready(const Simulation::PlayerTurn& player, std::uint32_t reason,
                                   Simulation::TurnEffects& effects) const {
    auto id = static_cast<std::int32_t>(std::ssize(players));
    if (&player != effects.scratch_turn) {
        const auto it = std::ranges::find_if(players, [&](const auto& p) { return &p == &player; });
        if (it == players.end()) throw std::invalid_argument("unbound player");
        id = static_cast<std::int32_t>(it - players.begin());
    }
    return IsAllowTurnUnready(id) && effects.ApproveTurnUnready(id, reason);
}

// Linux XP2 RVA 0x2b5b8d0
bool Processor::RequestTurnUnready(std::int32_t id, std::uint32_t reason, Simulation::TurnEffects& effects) const {
    if (static_cast<std::uint32_t>(id) > players.size()) return false;
    const auto* player = id == std::ssize(players) ? effects.scratch_turn : &players[id];
    return player && RequestTurnUnready(*player, reason, effects);
}

// Linux XP2 RVA 0x2d24090
bool Processor::HandleSendTurnUnready(bool unreadies, Simulation::TurnEffects& effects,
                                      const std::function<void(GameCore::Messages::PlayerTurnUnready)>& send) const {
    const auto id = local_player;
    if (!unreadies || id < 0 || id >= std::ssize(players)) return false;
    const auto& p = players[id];
    if (!p.CanUnreadyTurn(GetPhaseTurnMode(), IsTurnProcessing()) ||
        !RequestTurnUnready(p, 0xd60b7e54, effects)) return false;
    send(GameCore::Messages::PlayerTurnUnready{id});
    return true;
}

} // namespace GameCore::Phase

namespace GameCore::Messages {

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
void PlayerTurnUnready::Execute(GameCore::Phase::Processor& processor, Simulation::TurnEffects& effects) const {
    if (player < 0 || player >= std::ssize(processor.players)) return;
    const auto& p = processor.players[player];
    if (!p.CanUnreadyTurn(processor.GetPhaseTurnMode(), processor.IsTurnProcessing()) ||
        !processor.RequestTurnUnready(p, 0x0a99df6c, effects)) return;
    processor.SetTurnComplete(player, false, 0xb6fa1284, effects);
    processor.SetTurnActive(player, true, effects);
    using enum Simulation::TurnReport::Type;
    effects.ReportTurn({player == processor.local_player ? local_unready : other_unready, player});
}

// Linux XP2 RVA 0x2d27b50
void PlayerTurnComplete::Execute(GameCore::Phase::Processor& processor, bool paused, Simulation::TurnEffects& effects) const {
    if (player < 0 || player >= std::ssize(processor.players)) {
        return;
    }
    const auto& sender = processor.players[player];
    if (sender.human && paused) {
        effects.ReportTurn({Simulation::TurnReport::Type::paused_completion, player});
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
void GameTurnComplete::Execute(GameCore::Phase::Processor& processor, Simulation::TurnEffects& effects) const {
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

} // namespace GameCore::Messages

namespace GameCore::Phase {

void Processor::ExecutePlayerTurnComplete(std::int32_t id, std::uint32_t reason, bool paused,
                                          Simulation::TurnEffects& effects) {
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
    GameCore::Messages::PlayerTurnComplete{id, reason}.Execute(*this, paused, effects);
}

} // namespace GameCore::Phase

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a6e0
void TurnPhase::SetActiveSegmentType(const char* value) {
    active_segment_type = value ? value : "";
    segment_type = value ? GameCore::Utilities::MakeHash(active_segment_type.c_str()) : 0;
}

// Linux XP2 RVA 0x221a720
void TurnPhase::SetInactiveSegmentType(const char* value) {
    if (value) inactive_segment_type = value;
    else inactive_segment_type.reset();
    inactive_segment_type_hash = value ? GameCore::Utilities::MakeHash(inactive_segment_type->c_str()) : 0;
}

// Linux XP2 RVA 0x221a7a0
void TurnPhase::SetTurnMode(const char* value) {
    turn_mode = value ? value : "";
    mode = value ? GameCore::Utilities::MakeHash(turn_mode.c_str()) : 0;
}

// Linux XP2 RVA 0x221a7e0
void TurnPhase::SetTurnPhaseType(const char* value) {
    turn_phase_type = value ? value : "";
    type = value ? GameCore::Utilities::MakeHash(turn_phase_type.c_str()) : 0;
}

// XP2 pending 0x2272e60
void TurnPhase::Construct() {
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
    ::xp2::unimplemented(0x2272e60);
}

// Linux XP2 RVA 0x2272f00
void TurnPhase::SetDatabaseRowId(std::int32_t value) {
    database_row_id = value;
}

// Linux XP2 RVA 0x2272f10
void TurnPhase::SetID(const std::optional<int>& value) {
    id = value;
}

// Linux XP2 RVA 0x2272f20
void TurnPhase::SetPhaseOrder(std::int32_t value) {
    order = value;
}

// XP2 pending 0x2281020
// XP2 pending 0x2281060
void TurnPhase::Destruct() {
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
    /* XP2 assembly
    0x2281060: push   rbx
    0x2281061: mov    rbx,rdi
    0x2281064: call   1f02060 <GameCore::Definition::TurnPhase::~TurnPhase()@plt>
    0x2281069: mov    rdi,rbx
    0x228106c: pop    rbx
    0x228106d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2281020);
}

// Linux XP2 RVA 0x230db30
void TurnPhase::SetCollectionIndex(std::uint32_t value) {
    collection_index = value;
}

// Linux XP2 RVA 0x231eb50
void TurnPhase::ResolveProperties(Database::IDatabaseQuery1*) {}

// Linux XP2 RVA 0x23237a0
std::int32_t TurnPhase::GetDatabaseRowId() const {
    return database_row_id;
}

// Linux XP2 RVA 0x2323820
void TurnPhase::SetActiveSegment(const GameCore::Definition::TurnSegment* value) {
    if (value) segment = *value;
    else segment.reset();
}

// Linux XP2 RVA 0x2323850
void TurnPhase::SetInactiveSegment(const GameCore::Definition::TurnSegment * inactiveSegment) {
    inactive_segment = inactiveSegment;
}

// Linux XP2 RVA 0x221a9d0
void TurnSegment::SetName(const char* value) {
    if (value) name = value;
    else name.reset();
}

// Linux XP2 RVA 0x221aa30
void TurnSegment::SetSound(const char* value) {
    if (value) sound = value;
    else sound.reset();
}

// Linux XP2 RVA 0x221aa90
void TurnSegment::SetTurnSegmentType(const char* value) {
    m_TurnSegmentType = value ? value : "";
    hash = value ? GameCore::Utilities::MakeHash(m_TurnSegmentType.c_str()) : 0;
}

// XP2 pending 0x2273130
void TurnSegment::Construct() {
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
    ::xp2::unimplemented(0x2273130);
}

// Linux XP2 RVA 0x22731b0
void TurnSegment::SetDatabaseRowId(std::int32_t value) {
    database_row_id = value;
}

// Linux XP2 RVA 0x22731c0
void TurnSegment::SetIsAllowStrategicCommands(bool value) {
    strategic = value;
}

// Linux XP2 RVA 0x22731d0
void TurnSegment::SetIsAllowTacticalCommands(bool value) {
    tactical = value;
}

// Linux XP2 RVA 0x22731e0
void TurnSegment::SetIsAllowTurnUnready(bool value) {
    unready = value;
}

// Linux XP2 RVA 0x22731f0
void TurnSegment::SetTimeLimit_Base(std::int32_t value) {
    base = value;
}

// Linux XP2 RVA 0x2273200
void TurnSegment::SetTimeLimit_PerCity(std::int32_t value) {
    per_city = value;
}

// Linux XP2 RVA 0x2273210
void TurnSegment::SetTimeLimit_PerUnit(std::int32_t value) {
    per_unit = value;
}

// XP2 pending 0x2281080
// XP2 pending 0x22810c0
void TurnSegment::Destruct() {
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
    /* XP2 assembly
    0x22810c0: push   rbx
    0x22810c1: mov    rbx,rdi
    0x22810c4: call   1f18ec0 <GameCore::Definition::TurnSegment::~TurnSegment()@plt>
    0x22810c9: mov    rdi,rbx
    0x22810cc: pop    rbx
    0x22810cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2281080);
}

// Linux XP2 RVA 0x230de50
void TurnSegment::SetCollectionIndex(std::uint32_t value) {
    collection_index = value;
}

// Linux XP2 RVA 0x231eb80
void TurnSegment::ResolveProperties(Database::IDatabaseQuery1* query) {
    GameCore::Definition::ResolveViewProperties(definition_properties, query, GetTypeName());
}

// Linux XP2 RVA 0x231ebb0
const char* TurnSegment::GetTypeName() const {
    return m_TurnSegmentType.c_str();
}

// Linux XP2 RVA 0x2323810
std::int32_t TurnSegment::GetDatabaseRowId() const {
    return database_row_id;
}

// Linux XP2 RVA 0x2a55bf0
const char* TurnSegment::GetSound() const {
    return sound ? sound->c_str() : nullptr;
}

} // namespace GameCore::Definition

namespace GameCore::Game::Autoplay {

// XP2 pending 0x28248f0
void Manager::SetDisableAssertsForAutoplay(bool bState) {
    /* XP2 assembly
    0x28248f0: mov    rax,QWORD PTR [rip+0x12f0b41]        # 3b15438 <GameCore::Game::Autoplay::Manager::m_bActive-0xee674>
    0x28248f7: cmp    BYTE PTR [rax],0x0
    0x28248fa: je     28248fd
    0x28248fc: ret
    0x28248fd: mov    rax,QWORD PTR [rip+0x12fd1bc]        # 3b21ac0 <GameCore::Game::Autoplay::Manager::m_bDisableAssertsWhileActive-0xe1fef>
    0x2824904: mov    BYTE PTR [rax],dil
    0x2824907: ret
    */
    ::xp2::unimplemented(0x28248f0);
}

// XP2 pending 0x2a26a20
bool Manager::IsActive() {
    /* XP2 assembly
    0x2a26a20: mov    rax,QWORD PTR [rip+0x10eea11]        # 3b15438 <GameCore::Game::Autoplay::Manager::m_bActive-0xee674>
    0x2a26a27: mov    al,BYTE PTR [rax]
    0x2a26a29: ret
    */
    ::xp2::unimplemented(0x2a26a20);
}

// XP2 pending 0x2ca07b0
int Manager::GetTurns() {
    /* XP2 assembly
    0x2ca07b0: mov    rax,QWORD PTR [rip+0xe6dcb1]        # 3b0e468 <GameCore::Game::Autoplay::Manager::m_iTurns-0xf5640>
    0x2ca07b7: mov    eax,DWORD PTR [rax]
    0x2ca07b9: ret
    */
    ::xp2::unimplemented(0x2ca07b0);
}

// XP2 pending 0x2ca07c0
GameCore::PlayerTypes Manager::GetReturnAsPlayer() {
    /* XP2 assembly
    0x2ca07c0: mov    rax,QWORD PTR [rip+0xe660d9]        # 3b068a0 <GameCore::Game::Autoplay::Manager::m_eLocalPlayerResumeAs-0xf94f0>
    0x2ca07c7: mov    eax,DWORD PTR [rax]
    0x2ca07c9: ret
    */
    ::xp2::unimplemented(0x2ca07c0);
}

// XP2 pending 0x2ca07d0
GameCore::PlayerTypes Manager::GetObserveAsPlayer() {
    /* XP2 assembly
    0x2ca07d0: mov    rax,QWORD PTR [rip+0xe79c51]        # 3b1a428 <GameCore::Game::Autoplay::Manager::m_eLocalObserveAs-0xe596c>
    0x2ca07d7: mov    eax,DWORD PTR [rax]
    0x2ca07d9: ret
    */
    ::xp2::unimplemented(0x2ca07d0);
}

// XP2 pending 0x2ca07e0
bool Manager::GetDisableAssertsForAutoplay() {
    /* XP2 assembly
    0x2ca07e0: mov    rax,QWORD PTR [rip+0xe812d9]        # 3b21ac0 <GameCore::Game::Autoplay::Manager::m_bDisableAssertsWhileActive-0xe1fef>
    0x2ca07e7: mov    al,BYTE PTR [rax]
    0x2ca07e9: ret
    */
    ::xp2::unimplemented(0x2ca07e0);
}

} // namespace GameCore::Game::Autoplay

namespace GameCore::Messages {

// XP2 pending 0x2d23330
void GameTurnComplete::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d23330: mov    ecx,DWORD PTR [rdi+0x18]
    0x2d23333: lea    r8,[rip+0x261908]        # 2f84c42 <typeinfo name for GameCore::Messages::GamePaused+0x32>
    0x2d2333a: xor    eax,eax
    0x2d2333c: mov    rdi,rsi
    0x2d2333f: mov    rsi,rdx
    0x2d23342: mov    rdx,r8
    0x2d23345: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    ::xp2::unimplemented(0x2d23330);
}

// XP2 pending 0x2d23360
void GameTurnComplete::Destruct() {
    /* XP2 assembly
    0x2d23360: push   rbx
    0x2d23361: mov    rbx,rdi
    0x2d23364: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2d23369: mov    rdi,rbx
    0x2d2336c: pop    rbx
    0x2d2336d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d23360);
}

// XP2 pending 0x2d28060
void PlayerTurnComplete::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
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
    ::xp2::unimplemented(0x2d28060);
}

// XP2 pending 0x2d280d0
void PlayerTurnComplete::Destruct() {
    /* XP2 assembly
    0x2d280d0: push   rbx
    0x2d280d1: mov    rbx,rdi
    0x2d280d4: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2d280d9: mov    rdi,rbx
    0x2d280dc: pop    rbx
    0x2d280dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d280d0);
}

// XP2 pending 0x2d28490
void PlayerTurnUnready::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d28490: mov    ecx,DWORD PTR [rdi+0x18]
    0x2d28493: lea    r8,[rip+0x25c7a8]        # 2f84c42 <typeinfo name for GameCore::Messages::GamePaused+0x32>
    0x2d2849a: xor    eax,eax
    0x2d2849c: mov    rdi,rsi
    0x2d2849f: mov    rsi,rdx
    0x2d284a2: mov    rdx,r8
    0x2d284a5: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    ::xp2::unimplemented(0x2d28490);
}

// XP2 pending 0x2d284c0
void PlayerTurnUnready::Destruct() {
    /* XP2 assembly
    0x2d284c0: push   rbx
    0x2d284c1: mov    rbx,rdi
    0x2d284c4: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2d284c9: mov    rdi,rbx
    0x2d284cc: pop    rbx
    0x2d284cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d284c0);
}

} // namespace GameCore::Messages

namespace GameCore::Phase {

// XP2 pending 0x2a54850
void Processor::Uninitialize() {
    /* XP2 assembly
    0x2a54850: ret
    */
    ::xp2::unimplemented(0x2a54850);
}

// XP2 pending 0x2a55340
const char * Processor::GetPhaseSound() {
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
    ::xp2::unimplemented(0x2a55340);
}

// Linux XP2 RVA 0x2a553d0
const char* Processor::GetCurrentTurnSegmentName() const {
    const auto* phaseDef = GetCurrentPhaseDefinition();
    const auto* segment = phaseDef ? phaseDef->GetActiveSegment() : nullptr;
    return segment ? segment->GetName() : nullptr;
}

} // namespace GameCore::Phase

namespace GameCore::Player {

// XP2 pending 0x2ba0b20
void TurnManager::Destruct() {
    /* XP2 assembly
    0x2ba0b20: ret
    */
    ::xp2::unimplemented(0x2ba0b20);
}

} // namespace GameCore::Player
