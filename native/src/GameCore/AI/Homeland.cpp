#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Signals.hpp"
#include "FixedPointT.inl"
#include "FAutoVariableAccess.inl"
#include "Types/Vector.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/AI/AiTargetType.hpp"
#include "GameCore/AI/MoveType.hpp"
#include "GameCore/AI/Move.hpp"
#include "GameCore/AI/Control/Instance.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/AiTarget.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/HomelandAiRecruiter.hpp"
#include "GameCore/AI/HomelandUnit.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Planning/PlotsOnly.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/InvalidID.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Commands/PlunderTradeRoute.hpp"
#include "GameCore/Unit/Operations/BuildImprovement.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Random.hpp"
#include "fastdelegate/FastDelegate2.inl"
#include "fastdelegate/MakeDelegate.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "Serialization/OStream.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include <algorithm>
#include <utility>

namespace GameCore::AI {
extern MoveType MOVE_ATTACK_CIVILIANS;
extern MoveType MOVE_EXPLORE;
extern MoveType MOVE_END_TURN;
extern MoveType MOVE_FIRST_TURN_SETTLER;
extern MoveType MOVE_GREAT_PERSON;
extern MoveType MOVE_GATHER_GOODY_HUT;
extern MoveType MOVE_MISSIONARIES;
extern MoveType MOVE_PLUNDER_TRADER;
extern MoveType MOVE_PROMOTE_UNIT;
extern MoveType MOVE_RELIGIOUS_COMBAT;
extern MoveType MOVE_RELIGIOUS_HEAL;
extern MoveType MOVE_ROCKBAND;
extern MoveType MOVE_TO_SAFETY;
extern MoveType MOVE_FOUND_NATIONAL_PARK;
extern MoveType MOVE_WANDER;
extern MoveType MOVE_ATTACK_SUPPORT_FORMATION;
extern MoveType MOVE_BUILDER_OUTSIDE_RING;
extern AiTargetType TARGET_TRADER;
}

// Linux XP2 RVA 0x21354c0
bool GameCore::AI::Homeland::IsInitialized() const {
    return m_Initialized;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21355a0
void Homeland::EstablishPriorities() { m_prioritizedMoves.edit().Update(); }

// Linux XP2 RVA 0x2135460
void Homeland::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    m_prioritizedMoves.edit().Modify(agenda, MoveListType::HOMELAND_MOVE_LIST,
                                    m_pPlayer->GetHandicap());
    m_prioritizedMoves.edit().Update();
}

// Linux XP2 RVA 0x21351c0
void Homeland::InitArchive() {
    m_syncArchive.SetID(m_pPlayer->IsParticipant()
        ? Player::ComponentID{m_pPlayer->GetID(), 0, Player::ComponentID::AI_HOMELAND}.GetBits()
        : UINT32_MAX);
}

// Linux XP2 RVA 0x2134910
void Homeland::Read(Serialization::IStream & stream) {
    unsigned int version;
    int owner;
    stream >> version;
    stream >> owner;
    m_pPlayer = &Context::Globals::GetPlayer(static_cast<GameCore::PlayerTypes>(owner));
    stream >> m_controlId;
    Serialization::EnumFromStream(stream, m_additionalPriority.edit());
    stream >> m_prioritizedMoves;
    if (m_controlId != GameCore::INVALID_ID) {
        GameCore::AI::Control::Instance * controller =
            m_pPlayer->GetAiControlManager().Find(m_controlId.get());
        controller->Initialize(m_controlId.get(), &m_callbacks);
    }

    m_turnActivatedSignal = m_pPlayer->GetSignals().OnTurnActivate.Subscribe(
        Message::Slot(this, &Homeland::DoTurnActivate));
    m_turnSignal = m_pPlayer->GetSignals().OnDoTurn.Subscribe(
        Message::Slot(this, &Homeland::DoTurn));
    m_turnEndSignal = m_pPlayer->GetSignals().OnDoTurnEnd.Subscribe(
        Message::Slot(this, &Homeland::DoTurnEnd));
    InitArchive();
}

// Linux XP2 RVA 0x2134f20
bool Homeland::Initialize(GameCore::Player::Instance * pPlayer) {
    if (!m_Initialized) {
        m_pPlayer = pPlayer;
        InitArchive();
        if (GlobalAi::HasAiPersonality(pPlayer)) {
            const GameCore::LeaderTypes type = GlobalAi::GetLeaderType(pPlayer);
            if (type != static_cast<GameCore::LeaderTypes>(-1)) {
                const GameCore::Definition::Leader * leader =
                    Definitions::GetLeaderDefinitions().At(static_cast<unsigned int>(type));
                const char * leaderName = leader->GetLeaderType();
                m_prioritizedMoves.edit().Initialize(
                    leaderName, pPlayer->GetCivilizationType(), MoveListType::HOMELAND_MOVE_LIST,
                    pPlayer->GetHandicap());
            }
            m_prioritizedMoves.edit().Update();
        }
        GameCore::AI::Control::Instance * controller =
            m_pPlayer->GetAiControlManager().CreateController(&m_callbacks);
        if (controller) {
            controller->SetRunPriority(GameCore::AI::Control::ControlPriority::CP_DEFAULT_PRIORITY);
            m_controlId = controller->GetID();
        }
        m_turnActivatedSignal = m_pPlayer->GetSignals().OnTurnActivate.Subscribe(
            Message::Slot(this, &Homeland::DoTurnActivate));
        m_turnSignal = m_pPlayer->GetSignals().OnDoTurn.Subscribe(
            Message::Slot(this, &Homeland::DoTurn));
        m_turnEndSignal = m_pPlayer->GetSignals().OnDoTurnEnd.Subscribe(
            Message::Slot(this, &Homeland::DoTurnEnd));
        m_additionalPriority = GameCore::AI::Control::ControlPriority::CP_INVALID_PRIORITY;
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x2135330
bool Homeland::DoTurn(GameCore::AI::Control::ControlPriority priority) {
    if (m_priority == priority || m_additionalPriority == priority) {
        if (!m_pPlayer->IsHuman()) {
            RecruitUnits();
            AssignMoves();
        }
    }
    return true;
}

// Linux XP2 RVA 0x21355c0
void Homeland::RecruitUnits() {
    m_CurrentTurnUnits.clear();
    HomelandAiRecruiter recruiter;
    m_pPlayer->GetAiControlManager().RecruitUnits(
        GameCore::AI::Control::ControlPriority{3}, m_controlId.get(), &recruiter, 0, false);
    m_pPlayer->GetAiControlManager().GetMyUnits(m_controlId.get(), m_CurrentTurnUnits);
}

// Linux XP2 RVA 0x2135390
void Homeland::DoTurnEnd(GameCore::AI::Control::ControlPriority) {
    GameCore::IdList myUnits;
    m_pPlayer->GetAiControlManager().GetMyUnits(m_controlId.get(), myUnits);
    for (GameCore::IdList::iterator it = myUnits.begin(); it != myUnits.end(); ++it) {
        GameCore::Unit::Instance* unit = m_pPlayer->GetUnits().Find(*it);
        if (unit) unit->SetAiController(UINT32_MAX);
    }
}

// Linux XP2 RVA 0x2135230
void Homeland::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    if (!(m_priority == priority) || !firstActivation) return;
    if (!m_pPlayer->IsBarbarian()) {
        const auto& moves = m_prioritizedMoves.get();
        const auto firstSettler = std::find_if(moves.begin(), moves.end(), [](const Move& move) {
            return move.GetType() == MOVE_FIRST_TURN_SETTLER;
        });
        if (firstSettler != moves.end() && m_pPlayer->GetCities().GetList().Size() == 0) {
            m_additionalPriority = GameCore::AI::Control::ControlPriority{3};
        } else {
            m_additionalPriority = GameCore::AI::Control::ControlPriority{-1};
        }
    } else {
        m_additionalPriority = GameCore::AI::Control::ControlPriority{-1};
    }
    EstablishPriorities();
}

// Linux XP2 RVA 0x2135640
void Homeland::AssignMoves() {
    const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    const int release = m_pPlayer->GetTargets().GetReleaseTurn();
    const auto& moves = m_prioritizedMoves.get();
    for (auto it = moves.begin(); it != moves.end(); ++it) {
        m_currentMoves.clear();
        const MoveType currentMove = it->GetType();
        if (currentMove == MOVE_ATTACK_CIVILIANS) PlotUnescortedCivilianAttackMoves();
        else if (currentMove == MOVE_EXPLORE) PlotExplorerMoves(turn >= release);
        else if (currentMove == MOVE_END_TURN) PlotEndTurnMoves();
        else if (currentMove == MOVE_FIRST_TURN_SETTLER) PlotFirstTurnSettlerMoves();
        else if (currentMove == MOVE_GREAT_PERSON) PlotGreatPersonMoves();
        else if (currentMove == MOVE_GATHER_GOODY_HUT) PlotGoodyHutMoves();
        else if (currentMove == MOVE_MISSIONARIES) PlotMissionaryMoves();
        else if (currentMove == MOVE_PLUNDER_TRADER) PlotPlunderTraderMoves();
        else if (currentMove == MOVE_PROMOTE_UNIT) PlotPromotionMoves();
        else if (currentMove == MOVE_RELIGIOUS_COMBAT) PlotReligiousCombatMoves();
        else if (currentMove == MOVE_RELIGIOUS_HEAL) PlotReligiousHealMoves();
        else if (currentMove == MOVE_ROCKBAND) PlotRockbandMoves();
        else if (currentMove == MOVE_TO_SAFETY) PlotMoveToSafety();
        else if (currentMove == MOVE_FOUND_NATIONAL_PARK) PlotFoundNationalPark();
        else if (currentMove == MOVE_WANDER) PlotWanderMoves();
        else if (currentMove == MOVE_ATTACK_SUPPORT_FORMATION) PlotSupportFormationMoves();
        else if (currentMove == MOVE_BUILDER_OUTSIDE_RING) PlotBuilderResourceGrab();
    }
}

// Linux XP2 RVA 0x21377e0
void Homeland::PlotPlunderTraderMoves() {
    constexpr int TURNS_TO_PILLAGE = 1;
    const GameCore::Map::Instance* map = GameCore::Context::Globals::GetMap();
    GameCore::Interfaces::ILogFile1* log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    HomelandUnit order;
    for (auto it = m_pPlayer->GetTargets().begin(); it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != TARGET_TRADER) continue;
        const GameCore::PlotCoord& location = it->Location;
        const GameCore::Map::Plot::Instance* plot = map->GetPlot(location);
        (void)plot;
        for (unsigned int& unitId : m_CurrentTurnUnits) {
            GameCore::AI::HomelandUnit* const usedUnit = std::find_if(
                m_currentMoves.begin(), m_currentMoves.end(), [unitId](const HomelandUnit& planned) {
                    return planned.GetID() == unitId;
                });
            if (usedUnit != m_currentMoves.end()) continue;
            const GameCore::Unit::Instance* unit = m_pPlayer->GetUnits().Find(unitId);
            if (!unit || unit->IsDelayedDeath()) continue;
            if (!unit->GetAiPlanner() ||
                !unit->GetAiPlanner()->CanReach(location, TURNS_TO_PILLAGE, false, 0, nullptr)) continue;
            if (log && log->IsEnabled()) {
                const int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
                const GameCore::PlayerTypes player = m_pPlayer->GetID();
                const char * targetName = GameCore::AI::Targets::TargetName(TARGET_TRADER);
                const char * unitTypeName = GameCore::Definitions::GetUnitDefinitions().At(
                    static_cast<unsigned>(unit->GetType()))->GetUnitType();
                const int unitId = unit->GetID();
                log->Message("%d, %d, %s, %s, %s, %s (%d), Available Units: %d",
                    gameTurn, player, "Plunder Trader", targetName, unitTypeName, "?",
                    unitId, 1);
            }
            GameCore::Unit::Operations::Request moveRequest;
            GameCore::Unit::Operations::MoveTo::MakeRequest(location, &moveRequest);
            order.SetID(unitId);
            order.SetMarkComplete(true);
            order.SetUnitOrder(moveRequest);
            GameCore::Unit::Commands::Request plunderRequest =
                GameCore::Unit::Commands::PlunderTradeRoute::MakeRequest();
            order.SetUnitCommand(plunderRequest);
            m_currentMoves.push_back(order);
        }
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x2136150
void Homeland::PlotFirstTurnSettlerMoves() {
    HomelandUnit order;
    const auto& units = GameCore::Definitions::GetUnitDefinitions();
    if (m_pPlayer->GetCities().GetList().Size() > 0) {
        const GameCore::Map::Instance* const map = GameCore::Context::Globals::GetMap();
        for (auto it = m_CurrentTurnUnits.begin(); it != m_CurrentTurnUnits.end(); ++it) {
            GameCore::Unit::Instance* unit = m_pPlayer->GetUnits().Find(*it);
            if (!unit || unit->IsHuman() || unit->GetAIType() != GameCore::UnitAITypes{0}) continue;
            GameCore::PlotCoord nearestLocation;
            int bestDistance = 0;
            bool shouldMove = true;
            for (auto cityIt = m_pPlayer->GetCities().begin(); cityIt != m_pPlayer->GetCities().end(); ++cityIt) {
                const GameCore::City::Instance& city = *cityIt;
                const int curDistToCity = map->GetPlotDistance(unit->GetLocation(), city.GetLocation());
                const GameCore::Map::Plot::Instance* bestPlot =
                    GameCore::Unit::Placement::FindAlternateLocation(unit, city.GetLocation(), 3, false, {});
                if (!bestPlot) continue;
                const int distance = map->GetPlotDistance(city.GetLocation(), bestPlot->GetLocation());
                if (!nearestLocation.IsValid() || distance < bestDistance) {
                    nearestLocation = bestPlot->GetLocation();
                    shouldMove = distance < curDistToCity;
                    bestDistance = distance;
                }
            }
            if (shouldMove && nearestLocation.IsValid()) {
                order.SetID(*it);
                order.SetMarkComplete(false);
                GameCore::Unit::Operations::Request moveRequest =
                    GameCore::Unit::Operations::MoveTo::MakeRequest(
                    nearestLocation.x, nearestLocation.y, 0x1000);
                order.SetUnitOrder(moveRequest);
                m_currentMoves.push_back(order);
            }
        }
    } else {
        GameCore::Interfaces::ILogFile1* log =
            GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
        for (auto it = m_CurrentTurnUnits.begin(); it != m_CurrentTurnUnits.end(); ++it) {
            GameCore::Unit::Instance* unit = m_pPlayer->GetUnits().Find(*it);
            if (!unit || unit->IsHuman()) continue;
            if (!units.At(static_cast<unsigned>(unit->GetType()))->IsFoundCity()) continue;
            const GameCore::AI::GrandStrategic& strategicAi = m_pPlayer->GetGrandStrategicAI();
            const GameCore::AI::Planning::Instance* const& unitPlanning = unit->GetAiPlanner();
            GameCore::PlotCoord bestSpot;
            GameCore::FixedPoint bestScore{0};
            const GameCore::Map::Plot::Instance* const plot = unit->GetPlot();
            const bool waterUnit = plot && plot->IsWater();
            for (const auto& location : *unitPlanning) {
                if (location.NumTurns > 1) continue;
                const GameCore::FixedPoint score = strategicAi.GetSettleScoreFor(location.ReachablePosition);
                if (score > bestScore) {
                    bestScore = score;
                    bestSpot = location.ReachablePosition;
                }
            }
            if (waterUnit) strategicAi.GetBestSettleLocation(bestSpot, GameCore::PlotCoord{});
            if (bestSpot.IsValid()) {
                order.SetID(*it);
                order.SetMarkComplete(false);
                GameCore::Unit::Operations::Request moveRequest =
                    GameCore::Unit::Operations::MoveTo::MakeRequest(
                    bestSpot.x, bestSpot.y, 0);
                order.SetUnitOrder(moveRequest);
                m_currentMoves.push_back(order);
                if (log && log->IsEnabled()) {
                    log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d",
                        GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                        m_pPlayer->GetID(), "HL: First turn settler",
                        GameCore::Definitions::GetUnitDefinitions().At(
                            static_cast<unsigned>(unit->GetType()))->GetUnitType(),
                        unit->GetID(), bestSpot.x, bestSpot.y);
                }
            }
            bool bGoingToSettle = bestSpot.IsValid();
            if (!bGoingToSettle)
                bGoingToSettle = GameCore::City::Placement::IsValidFoundLocation(
                    unit->GetOwner(), unit->GetLocation());
            if (bGoingToSettle) {
                order.SetID(*it);
                order.SetMarkComplete(true);
                GameCore::Unit::Operations::Request request;
                GameCore::Unit::Operations::FoundCity::MakeRequest(unit->GetComponentID(), &request);
                order.SetUnitOrder(request);
                m_currentMoves.push_back(order);
                if (log && log->IsEnabled()) {
                    log->Message("%d, %d, %s, , , %s (%d)",
                        GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                        m_pPlayer->GetID(), "HL: First turn settler",
                        GameCore::Definitions::GetUnitDefinitions().At(
                            static_cast<unsigned>(unit->GetType()))->GetUnitType(), unit->GetID());
                }
                continue;
            }
            GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1> randomMoves;
            randomMoves.reserve(36);
            const GameCore::Map::Instance* const map = GameCore::Context::Globals::GetMap();
            bool knowsValidLocation = false;
            for (const auto& location : *unitPlanning) {
                if (location.NumTurns <= 1) {
                    const GameCore::Map::Plot::Instance* const plot = map->GetPlot(location.ReachablePosition);
                    const int distance = map->GetPlotDistance(location.ReachablePosition, unit->GetLocation());
                    const int weight = plot->GetOwner() == GameCore::PlayerTypes{-1} ? 5 * distance : distance;
                    randomMoves.push_back(location.ReachablePosition, weight);
                } else if (GameCore::City::Placement::IsValidFoundLocation(unit->GetOwner(), location.ReachablePosition)) {
                    if (!knowsValidLocation) randomMoves.clear();
                    knowsValidLocation = true;
                    randomMoves.push_back(location.ReachablePosition, 100 / location.NumTurns);
                }
            }
            if (randomMoves.size() > 0) {
                GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
                    GameCore::Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
                const GameCore::PlotCoord target = randomMoves.ChooseByWeight(&fcn, "First Turn Settler Fallback");
                order.SetID(*it);
                order.SetMarkComplete(true);
                GameCore::Unit::Operations::Request moveRequest =
                    GameCore::Unit::Operations::MoveTo::MakeRequest(target.x, target.y, 0);
                order.SetUnitOrder(moveRequest);
                m_currentMoves.push_back(order);
                if (log && log->IsEnabled()) {
                    log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d",
                        GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                        m_pPlayer->GetID(), "HL: First turn settler",
                        GameCore::Definitions::GetUnitDefinitions().At(
                            static_cast<unsigned>(unit->GetType()))->GetUnitType(),
                        unit->GetID(), target.x, target.y);
                }
            }
        }
    }
    ExecuteCurrentMoves();
}

} // namespace GameCore::AI
