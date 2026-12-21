#include "GameCore/Game/History/CombatOccurredMomentDispatcher.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/History/IHistoricMomentDispatcher.inl"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/MomentDataTypes.hpp"
#include "GameCore/MomentTypes.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/UnitAbilityTypes.hpp"
#include "GameCore/UnitTypes.hpp"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5580
bool CombatOccurredMomentDispatcher::Initialize() {
    const auto & units = Definitions::GetUnitDefinitions();
    const auto & abilities = Definitions::GetUnitAbilityDefinitions();
    const int generalUnit = units.FindIndex("UNIT_GREAT_GENERAL");
    const int admiralUnit = units.FindIndex("UNIT_GREAT_ADMIRAL");
    const int comandanteUnit = units.FindIndex("UNIT_COMANDANTE_GENERAL");
    const int generalAbility = abilities.FindIndex("ABILITY_GREAT_GENERAL_STRENGTH");
    const int admiralAbility = abilities.FindIndex("ABILITY_GREAT_ADMIRAL_STRENGTH");
    const int comandanteAbility = abilities.FindIndex("ABILITY_COMANDANTE_AOE_STRENGTH");

    if (auto * game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCombatOccurred,
            // Linux XP2 RVA 0x29e92b0
            [=](const Combat::Results & results) {
                const auto * attackerMember = results.GetCombatMember(Combat::MEMBER_ATTACKER);
                const auto * defenderMember = results.GetCombatMember(Combat::MEMBER_DEFENDER);
                if (!attackerMember || !defenderMember) return;

                auto & playerManager = Player::Manager::GetInstance();
                if (!playerManager.IsValid(defenderMember->GetPlayer())) return;

                auto * attackerPlayer = &Context::Globals::GetPlayer(attackerMember->GetPlayer());
                auto * defenderPlayer = &Context::Globals::GetPlayer(defenderMember->GetPlayer());
                auto * attacker = results.GetUnit(Combat::MEMBER_ATTACKER);
                auto * defender = results.GetUnit(Combat::MEMBER_DEFENDER);
                if (attacker && defender && defenderMember->GetFinalDamageTo() >= 100) {
                    const auto attackerFormation = attacker->GetMilitaryFormation();
                    const auto defenderFormation = defender->GetMilitaryFormation();
                    auto award = MomentTypes::NO_MOMENT;
                    if (attackerFormation != MilitaryFormationTypes::NO_MILITARY_FORMATION &&
                        defenderFormation != MilitaryFormationTypes::NO_MILITARY_FORMATION &&
                        ((attackerFormation == MilitaryFormationTypes::STANDARD_MILITARY_FORMATION &&
                          defenderFormation != MilitaryFormationTypes::STANDARD_MILITARY_FORMATION) ||
                         (attackerFormation == MilitaryFormationTypes::CORPS_MILITARY_FORMATION &&
                          defenderFormation == MilitaryFormationTypes::ARMY_MILITARY_FORMATION))) {
                        award = MomentTypes::MOMENT_UNIT_KILLED_UNDERDOG_MILITARY_FORMATION;
                    }

                    if (attacker->GetExperience().GetLevel() + 2 <= defender->GetExperience().GetLevel())
                        award = MomentTypes::MOMENT_UNIT_KILLED_UNDERDOG_PROMOTIONS;

                    auto * map = Context::Globals::GetMap();
                    const auto location = attacker->GetLocation();
                    const auto owner = attacker->GetOwner();
                    const auto other = defender->GetOwner();
                    int individual = -1;
                    if (map && location.IsValid()) {
                        if (attacker->HasAbility(static_cast<UnitAbilityTypes>(admiralAbility))) {
                            const auto & playerUnits = Context::Globals::GetPlayer(owner).GetUnits();
                            auto it = playerUnits.begin();
                            const auto end = playerUnits.end();
                            if (it != end) {
                                int nearest = 3;
                                do {
                                    const auto & candidate = *it;
                                    if (candidate.GetType() == static_cast<UnitTypes>(admiralUnit) &&
                                        candidate.GetLocation().IsValid()) {
                                        const int distance = map->GetPlotDistance(location, candidate.GetLocation());
                                        const int value = static_cast<int>(candidate.GetGreatPerson().GetIndividual());
                                        if (distance < nearest &&
                                            !HasMomentWithData(MomentTypes::MOMENT_UNIT_KILLED_ASSISTED_BY_ADMIRAL,
                                                MomentDataTypes::MOMENT_DATA_GREAT_PERSON_INDIVIDUAL,
                                                value, owner)) {
                                            nearest = distance;
                                            individual = value;
                                        }
                                    }
                                    ++it;
                                } while (it != end);
                                if (individual != -1)
                                    award = MomentTypes::MOMENT_UNIT_KILLED_ASSISTED_BY_ADMIRAL;
                            }
                        }
                        if (attacker->HasAbility(static_cast<UnitAbilityTypes>(generalAbility))) {
                            const auto & playerUnits = Context::Globals::GetPlayer(owner).GetUnits();
                            auto it = playerUnits.begin();
                            const auto end = playerUnits.end();
                            if (it != end) {
                                int nearest = 3;
                                do {
                                    const auto & candidate = *it;
                                    if (candidate.GetType() == static_cast<UnitTypes>(generalUnit) &&
                                        candidate.GetLocation().IsValid()) {
                                        const int distance = map->GetPlotDistance(location, candidate.GetLocation());
                                        const int value = static_cast<int>(candidate.GetGreatPerson().GetIndividual());
                                        if (distance < nearest &&
                                            !HasMomentWithData(MomentTypes::MOMENT_UNIT_KILLED_ASSISTED_BY_GENERAL,
                                                MomentDataTypes::MOMENT_DATA_GREAT_PERSON_INDIVIDUAL,
                                                value, owner)) {
                                            nearest = distance;
                                            individual = value;
                                        }
                                    }
                                    ++it;
                                } while (it != end);
                                if (individual != -1)
                                    award = MomentTypes::MOMENT_UNIT_KILLED_ASSISTED_BY_GENERAL;
                            }
                        } else if (attacker->HasAbility(static_cast<UnitAbilityTypes>(comandanteAbility))) {
                            const auto & playerUnits = Context::Globals::GetPlayer(owner).GetUnits();
                            auto it = playerUnits.begin();
                            const auto end = playerUnits.end();
                            if (it != end) {
                                int nearest = 3;
                                do {
                                    const auto & candidate = *it;
                                    if (candidate.GetType() == static_cast<UnitTypes>(comandanteUnit) &&
                                        candidate.GetLocation().IsValid()) {
                                        const int distance = map->GetPlotDistance(location, candidate.GetLocation());
                                        const int value = static_cast<int>(candidate.GetGreatPerson().GetIndividual());
                                        if (distance < nearest &&
                                            !HasMomentWithData(MomentTypes::MOMENT_UNIT_KILLED_ASSISTED_BY_GENERAL,
                                                MomentDataTypes::MOMENT_DATA_GREAT_PERSON_INDIVIDUAL,
                                                value, owner)) {
                                            nearest = distance;
                                            individual = value;
                                        }
                                    }
                                    ++it;
                                } while (it != end);
                                if (individual != -1)
                                    award = MomentTypes::MOMENT_UNIT_KILLED_ASSISTED_BY_GENERAL;
                            }
                        }
                    }

                    if (award != MomentTypes::NO_MOMENT) {
                        Moment moment(award, owner, location);
                        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_UNIT,
                                            static_cast<int>(attacker->GetType()));
                        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER,
                                            static_cast<int>(other));
                        if (individual != -1)
                            moment.SetExtraData(MomentDataTypes::MOMENT_DATA_GREAT_PERSON_INDIVIDUAL,
                                                individual);
                        HandleMoment(moment);
                    }
                }

                const auto * map = Context::Globals::GetMap();
                const auto * plot = map->GetPlot(results.GetLocation());
                if (plot->IsWater() &&
                    (defenderMember->GetFinalDamageTo() >= 100 ||
                     attackerMember->GetFinalDamageTo() >= 100)) {
                    Moment moment(MomentTypes::MOMENT_SHIP_SUNK,
                                  attackerPlayer->GetID(), results.GetLocation());
                    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PLAYER_ERA,
                                        static_cast<int>(attackerPlayer->GetEra()));
                    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER,
                                        static_cast<int>(defenderPlayer->GetID()));
                    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER_ERA,
                                        static_cast<int>(defenderPlayer->GetEra()));
                    HandleMoment(moment);
                } else {
                    Moment moment(MomentTypes::MOMENT_BATTLE_FOUGHT,
                                  attackerPlayer->GetID(), results.GetLocation());
                    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PLAYER_ERA,
                                        static_cast<int>(attackerPlayer->GetEra()));
                    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER,
                                        static_cast<int>(defenderPlayer->GetID()));
                    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER_ERA,
                                        static_cast<int>(defenderPlayer->GetEra()));
                    HandleMoment(moment);
                }
            });
    }
    return true;
}

} // namespace GameCore::Game::History
