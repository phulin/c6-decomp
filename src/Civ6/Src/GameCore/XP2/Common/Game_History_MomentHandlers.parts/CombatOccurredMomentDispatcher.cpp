#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CombatOccurredMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/IHistoricMomentDispatcher.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "au/GameCore/Game/History/CombatOccurredMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5580
bool CombatOccurredMomentDispatcher::Initialize() {
    const auto & units = Definitions::GetUnitDefinitions();
    const auto & abilities = Definitions::GetUnitAbilityDefinitions();
    const int generalUnit = units.FindIndex("UNIT_GREAT_GENERAL");
    const int admiralUnit = units.FindIndex("UNIT_GREAT_ADMIRAL");
    const int comandanteUnit = units.FindIndex("UNIT_COMANDANTE_GENERAL");
    const int generalAbility = abilities.FindIndex("ABILITY_GREAT_GENERAL_STRENGTH");
    const int comandanteAbility = abilities.FindIndex("ABILITY_COMANDANTE_AOE_STRENGTH");

    if (auto * game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCombatOccurred,
            // Linux XP2 RVA 0x29e92b0
            [=](const Combat::Results & results) {
                const Combat::Member * const attackerMember =
                    results.GetCombatMember(Combat::MEMBER_ATTACKER);
                const Combat::Member * const defenderMember =
                    results.GetCombatMember(Combat::MEMBER_DEFENDER);
                if (!attackerMember || !defenderMember) return;

                auto & playerManager = Player::Manager::GetInstance();
                if (!playerManager.IsValid(defenderMember->GetPlayer())) return;

                const Player::Instance & attackerPlayer =
                    Context::Globals::GetPlayer(attackerMember->GetPlayer());
                const Player::Instance & defenderPlayer =
                    Context::Globals::GetPlayer(defenderMember->GetPlayer());
                Unit::Instance * const attacker = results.GetUnit(Combat::MEMBER_ATTACKER);
                Unit::Instance * const defender = results.GetUnit(Combat::MEMBER_DEFENDER);
                if (attacker && defender && defenderMember->GetFinalDamageTo() >= 100) {
                    const MilitaryFormationTypes attackerFormation = attacker->GetMilitaryFormation();
                    const MilitaryFormationTypes defenderFormation = defender->GetMilitaryFormation();
                    MomentTypes award = MomentTypes::NO_MOMENT;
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

                    const Map::Instance * const map = Context::Globals::GetMap();
                    const PlotCoord location = attacker->GetLocation();
                    const PlayerTypes attackerOwner = attacker->GetOwner();
                    const PlayerTypes defenderOwner = defender->GetOwner();
                    GreatPersonIndividualTypes individual =
                        GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL;
                    if (map && location.IsValid()) {
                        if (attacker->HasAbility(static_cast<UnitAbilityTypes>(abilities.FindIndex("ABILITY_GREAT_ADMIRAL_STRENGTH")))) {
                            int nearest = 3;
                            const Player::Instance & attackingPlayer =
                                Context::Globals::GetPlayer(attackerOwner);
                            for (const Unit::Instance & candidate : attackingPlayer.GetUnits()) {
                                if (candidate.GetType() == static_cast<UnitTypes>(admiralUnit) &&
                                    candidate.GetLocation().IsValid()) {
                                    const int distance = map->GetPlotDistance(location, candidate.GetLocation());
                                    const GreatPersonIndividualTypes value =
                                        candidate.GetGreatPerson().GetIndividual();
                                    if (distance < nearest &&
                                        !HasMomentWithData(MomentTypes::MOMENT_UNIT_KILLED_ASSISTED_BY_ADMIRAL,
                                            MomentDataTypes::MOMENT_DATA_GREAT_PERSON_INDIVIDUAL,
                                            static_cast<int>(value), attackerOwner)) {
                                        nearest = distance;
                                        individual = value;
                                    }
                                }
                            }
                            if (individual != GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL)
                                award = MomentTypes::MOMENT_UNIT_KILLED_ASSISTED_BY_ADMIRAL;
                        }
                        if (attacker->HasAbility(static_cast<UnitAbilityTypes>(generalAbility))) {
                            int nearest = 3;
                            const Player::Instance & attackingPlayer =
                                Context::Globals::GetPlayer(attackerOwner);
                            for (const Unit::Instance & candidate : attackingPlayer.GetUnits()) {
                                if (candidate.GetType() == static_cast<UnitTypes>(generalUnit) &&
                                    candidate.GetLocation().IsValid()) {
                                    const int distance = map->GetPlotDistance(location, candidate.GetLocation());
                                    const GreatPersonIndividualTypes value =
                                        candidate.GetGreatPerson().GetIndividual();
                                    if (distance < nearest &&
                                        !HasMomentWithData(MomentTypes::MOMENT_UNIT_KILLED_ASSISTED_BY_GENERAL,
                                            MomentDataTypes::MOMENT_DATA_GREAT_PERSON_INDIVIDUAL,
                                            static_cast<int>(value), attackerOwner)) {
                                        nearest = distance;
                                        individual = value;
                                    }
                                }
                            }
                            if (individual != GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL)
                                award = MomentTypes::MOMENT_UNIT_KILLED_ASSISTED_BY_GENERAL;
                        } else if (attacker->HasAbility(static_cast<UnitAbilityTypes>(comandanteAbility))) {
                            int nearest = 3;
                            const Player::Instance & attackingPlayer =
                                Context::Globals::GetPlayer(attackerOwner);
                            for (const Unit::Instance & candidate : attackingPlayer.GetUnits()) {
                                if (candidate.GetType() == static_cast<UnitTypes>(comandanteUnit) &&
                                    candidate.GetLocation().IsValid()) {
                                    const int distance = map->GetPlotDistance(location, candidate.GetLocation());
                                    const GreatPersonIndividualTypes value =
                                        candidate.GetGreatPerson().GetIndividual();
                                    if (distance < nearest &&
                                        !HasMomentWithData(MomentTypes::MOMENT_UNIT_KILLED_ASSISTED_BY_GENERAL,
                                            MomentDataTypes::MOMENT_DATA_GREAT_PERSON_INDIVIDUAL,
                                            static_cast<int>(value), attackerOwner)) {
                                        nearest = distance;
                                        individual = value;
                                    }
                                }
                            }
                            if (individual != GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL)
                                award = MomentTypes::MOMENT_UNIT_KILLED_ASSISTED_BY_GENERAL;
                        }
                    }

                    if (award != MomentTypes::NO_MOMENT) {
                        Moment moment(award, attackerOwner, location);
                        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_UNIT,
                                            static_cast<int>(attacker->GetType()));
                        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER,
                                            static_cast<int>(defenderOwner));
                        if (individual != GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL)
                            moment.SetExtraData(MomentDataTypes::MOMENT_DATA_GREAT_PERSON_INDIVIDUAL,
                                                static_cast<int>(individual));
                        HandleMoment(moment);
                    }
                }

                const Map::Instance * const map = Context::Globals::GetMap();
                const Map::Plot::Instance * const plot = map->GetPlot(results.GetLocation());
                if (plot->IsWater() &&
                    (defenderMember->GetFinalDamageTo() >= 100 ||
                     attackerMember->GetFinalDamageTo() >= 100)) {
                    Moment moment(MomentTypes::MOMENT_SHIP_SUNK,
                                  attackerPlayer.GetID(), results.GetLocation());
                    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PLAYER_ERA,
                                        static_cast<int>(attackerPlayer.GetEra()));
                    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER,
                                        static_cast<int>(defenderPlayer.GetID()));
                    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER_ERA,
                                        static_cast<int>(defenderPlayer.GetEra()));
                    HandleMoment(moment);
                } else {
                    Moment moment(MomentTypes::MOMENT_BATTLE_FOUGHT,
                                  attackerPlayer.GetID(), results.GetLocation());
                    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PLAYER_ERA,
                                        static_cast<int>(attackerPlayer.GetEra()));
                    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER,
                                        static_cast<int>(defenderPlayer.GetID()));
                    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER_ERA,
                                        static_cast<int>(defenderPlayer.GetEra()));
                    HandleMoment(moment);
                }
            });
    }
    return true;
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::CombatOccurredMomentDispatcher> autoregCombatOccurredMomentDispatcher;
}
