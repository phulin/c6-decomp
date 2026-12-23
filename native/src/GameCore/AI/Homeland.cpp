#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Signals.hpp"
#include "FixedPointT.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "Types/Vector.inl"
#include "AutoVariable/Functions.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/AI/AiTargetType.hpp"
#include "GameCore/AI/CombatOrders.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/MoveType.hpp"
#include "GameCore/AI/Move.hpp"
#include "GameCore/AI/RockBandAnalysis.hpp"
#include "GameCore/AI/TargetList.inl"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/AI/Control/Instance.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/AiTarget.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/HomelandAiRecruiter.hpp"
#include "GameCore/AI/HomelandUnit.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Planning/PlotsOnly.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueHorizon.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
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
#include "GameCore/Map/Plot/CityAttributes.hpp"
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
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Commands/PlunderTradeRoute.hpp"
#include "GameCore/Unit/Commands/Promote.hpp"
#include "GameCore/Unit/Commands/ActivateGreatPerson.hpp"
#include "GameCore/Unit/Commands/EnterFormation.hpp"
#include "GameCore/Unit/Commands/SpreadDissent.hpp"
#include "GameCore/Unit/Operations/DesignatePark.hpp"
#include "GameCore/Unit/Operations/EvangelizeBelief.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Unit/Operations/BuildImprovement.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/Operations/ReligiousHeal.hpp"
#include "GameCore/Unit/Operations/RemoveHeresy.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/Operations/SpreadReligion.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Operations/XP2/TourismBomb.hpp"
#include "GameCore/Rules/Tourism.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameEffects/DatabaseUtility.hpp"
#include "GameEffects/Instance.hpp"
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
extern AiTargetType TARGET_CIVILIAN;
extern AiTargetType TARGET_GOODY_HUT;
extern AiTargetType TARGET_RELIGIOUS_UNIT;
}

extern template const char* const String::Base<String::UTF8>::EmptyString;

// Linux XP2 RVA 0x2134c00
GameCore::AI::Homeland::Homeland()
    : m_syncArchive(*this, AutoVariableString("AI::Homeland"),
                    AutoVariable::GetSyncManager()),
      m_Initialized(false),
      m_pPlayer(nullptr),
      m_controlId(AutoVariableString("m_controlId"), m_syncArchive,
                  GameCore::INVALID_ID, false),
      m_callbacks(this),
      m_priority(AutoVariableString("m_priority"), m_syncArchive,
                 Control::ControlPriority{0}, false),
      m_additionalPriority(AutoVariableString("m_additionalPriority"), m_syncArchive,
                           Control::ControlPriority{-1}, false),
      m_prioritizedMoves(AutoVariableString("m_prioritizedMoves"), m_syncArchive) {}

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

// Linux XP2 RVA 0x2135c60
void Homeland::PlotExplorerMoves(bool hasBeenReleased) {
    GameCore::Game::Instance *const game = GameCore::Context::Globals::GetGame();
    GameCore::Map::Instance & map = game->GetMap();
    const GameCore::Player::Units & unitList = m_pPlayer->GetUnits();
    const GameCore::AI::InfluenceMap & influenceMap = m_pPlayer->GetInfluenceMap();
    HomelandUnit order;
    ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> > startLocations;
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    const unsigned int moveFlags = hasBeenReleased ? 0x40u : 0x42u;
    int processingTimes = 0;
    bool hasExplorerMovesRemaining = false;
    bool hasProcessedExploreMoves = false;
    (void)map;
    (void)influenceMap;

    while (true) {
        hasExplorerMovesRemaining = false;
        for (unsigned int & unitId : m_CurrentTurnUnits) {
            GameCore::Unit::Instance * unit = unitList.Find(unitId);
            if (!unit || unit->IsDelayedDeath()) continue;
            if (hasProcessedExploreMoves &&
                GameCore::Formation::Movement::IsInZOC(unit->GetFormation())) continue;
            if (unit->GetMovesRemaining() == GameCore::FixedPoint{0}) continue;
            if (unit->GetAIType() != GameCore::UnitAITypes{2}) continue;
            if (unit->GetDamage() > (unit->GetMaxDamage() >> 1)) continue;

            GameCore::PlotCoord exploreLocation = FindExplorationPoint(
                unit, moveFlags, *m_pPlayer, startLocations, processingTimes == 0, log);
            if (!exploreLocation.IsValid()) continue;
            startLocations.push_back(exploreLocation);
            order.SetID(unit->GetID());
            order.SetMarkComplete(false);
            {
                GameCore::Unit::Operations::Request moveRequest =
                    GameCore::Unit::Operations::MoveTo::MakeRequest(
                        exploreLocation.x, exploreLocation.y, static_cast<int>(moveFlags));
                order.SetUnitOrder(moveRequest);
            }
            hasExplorerMovesRemaining = true;
            m_currentMoves.push_back(order);
        }
        ExecuteCurrentMoves();
        ++processingTimes;
        if (processingTimes > 2) break;
        hasProcessedExploreMoves = true;
        if (!hasExplorerMovesRemaining) break;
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

// Linux XP2 RVA 0x2137b80
void Homeland::PlotPromotionMoves() {
    HomelandUnit order;
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    for (unsigned int & unitId : m_CurrentTurnUnits) {
        const GameCore::Unit::Instance * unit = m_pPlayer->GetUnits().Find(unitId);
        if (!unit || unit->IsDelayedDeath()) continue;
        if (!unit->GetExperience().CanPromote()) continue;
        if (log && log->IsEnabled()) {
            const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
            const GameCore::PlayerTypes player = m_pPlayer->GetID();
            const char * unitType = GameCore::Definitions::GetUnitDefinitions().At(
                static_cast<unsigned int>(unit->GetType()))->GetUnitType();
            log->Message("%d, %d, %s, , , %s (%d), ", turn, player, "Promote",
                         unitType, unit->GetID());
        }

        GameEffects::DatabaseUtility & databaseUtility =
            GameCore::Context::Globals::GetGame()->GetGameEffects()->GetDatabaseUtility();
        const char * const modifierQuery =
            GameEffects::DatabaseUtility::GetUnitPromotionModifiersSql();
        const GameCore::Unit::Experience & experience = unit->GetExperience();
        GameCore::FixedPoint bestValue(0);
        const GameCore::FixedPoint discount = m_pPlayer->GetGrandStrategicAI().GetPlayerDiscount();
        const GameCore::Definition::UnitPromotionCollection & promotions =
            GameCore::Definitions::GetUnitPromotionDefinitions();
        auto promotionIt = promotions.begin();
        const auto promotionEnd = promotions.end();
        if (promotionIt != promotionEnd) {
            GameCore::UnitPromotionTypes bestPromotion =
                static_cast<GameCore::UnitPromotionTypes>(-1);
            for (; promotionIt != promotionEnd; ++promotionIt) {
                const GameCore::Definition::UnitPromotion * promotion = *promotionIt;
                const GameCore::UnitPromotionTypes promotionType =
                    static_cast<GameCore::UnitPromotionTypes>(promotion->GetCollectionIndex());
                if (!experience.CanEarnPromotion(promotionType, false)) continue;
                GameEffects::ModifierDefinitionReferenceList modifiers =
                    databaseUtility.GetModifierDefinitions(
                        modifierQuery, promotion->GetUnitPromotionType());
                ::Types::Vector<GameCore::AI::ModifierAnalyzer,
                                ::Types::LinearAlloc::Default<1, 0> > modifierList;
                modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
                for (auto modifierIt = modifiers.begin(); modifierIt != modifiers.end(); ++modifierIt) {
                    GameCore::AI::ModifierAnalyzer & analyzer = modifierList.emplace_back();
                    GameCore::Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer()
                        .InitializeModifierAnalysis(*modifierIt, analyzer);
                }
                const int horizon = GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(
                    GameCore::AI::ValueHorizon::SHORT);
                const GameCore::FixedPoint value = GameCore::AI::ValueManager::Value(
                    promotionType, discount, 0, horizon, *unit, &modifierList);
                if (value > bestValue) {
                    bestValue = value;
                    bestPromotion = promotionType;
                }
            }
            if (bestPromotion != static_cast<GameCore::UnitPromotionTypes>(-1)) {
                GameCore::Unit::Commands::Request request;
                GameCore::Unit::Commands::Promote::MakeRequests(bestPromotion, &request);
                order.SetID(unitId);
                order.SetMarkComplete(true);
                order.SetUnitCommand(request);
                m_currentMoves.push_back(order);
            }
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

// Linux XP2 RVA 0x2139dd0
void Homeland::PlotBuilderResourceGrab() {
    HomelandUnit order;
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    for (unsigned int & unitId : m_CurrentTurnUnits) {
        GameCore::Unit::Instance * unit = m_pPlayer->GetUnits().Find(unitId);
        if (!unit || unit->HasProcessedTurn() || !unit->GetBuildCharges()) continue;
        const GameCore::Map::Plot::Instance * unitPlot = unit->GetPlot();
        if (!unitPlot) continue;
        const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
        const int SEARCH_DISTANCE = 10;
        int bestDistance = SEARCH_DISTANCE + 1;
        GameCore::PlotCoord bestPlot;
        GameCore::PlotCoord homePlot;
        const GameCore::PlayerTypes owner = m_pPlayer->GetID();
        const GameCore::PlotCoord & unitLocation = unit->GetLocation();
        const auto search = [owner, this, map, unitLocation,
                             &bestDistance, &bestPlot, &homePlot](
                                const GameCore::Map::Plot::Instance * plot) {
            if (plot->GetOwner() != owner ||
                plot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1)) return;
            const GameCore::ResourceTypes resource = plot->GetResourceType();
            if (resource == static_cast<GameCore::ResourceTypes>(-1)) return;
            if (!GameCore::Definition::Utility::IsResourceLuxury(resource) &&
                !GameCore::Definition::Utility::IsResourceStrategic(resource)) return;

            GameCore::City::Instance * city = m_pPlayer->GetCities().Find(
                plot->GetCityAttributes().GetOwningCity().GetID());
            if (city && city->GetOwner() == owner) {
                const GameCore::PlotCoord cityLocation = city->GetPlot()->GetLocation();
                const GameCore::PlotCoord plotLocation = plot->GetLocation();
                const int ringDistance = map->GetPlotDistance(cityLocation, plotLocation);
                const int unitDistance = map->GetPlotDistance(plotLocation, unitLocation);
                if (ringDistance >= 4 && unitDistance < bestDistance) {
                    bestDistance = unitDistance;
                    bestPlot = plot->GetLocation();
                }
            }
            if (plot->GetOwner() == owner) homePlot = plot->GetLocation();
        };
        map->IterateNeighbors(unitPlot, SEARCH_DISTANCE, search);

        if (!bestPlot.IsValid()) {
            if (!homePlot.IsValid() || unitPlot->GetOwner() == owner) continue;
            order.SetID(unitId);
            order.SetMarkComplete(true);
            GameCore::Unit::Operations::Request moveRequest =
                GameCore::Unit::Operations::MoveTo::MakeRequest(homePlot.x, homePlot.y, 0);
            order.SetUnitOrder(moveRequest);
            GameCore::Interfaces::ILogFile1 * fallbackLog =
                GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
            if (fallbackLog && fallbackLog->IsEnabled()) {
                const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
                const char * unitType = GameCore::Definitions::GetUnitDefinitions().At(
                    static_cast<unsigned int>(unit->GetType()))->GetUnitType();
                fallbackLog->Message("%d, %d, %s, , , %s, Move %d %d", turn, owner,
                                     "HL: Build Improvement", unitType, homePlot.x, homePlot.y);
            }
            m_currentMoves.push_back(order);
            continue;
        }

        order.SetID(unitId);
        order.SetMarkComplete(true);
        if (unit->GetLocation() != bestPlot) {
            GameCore::Unit::Operations::Request moveRequest =
                GameCore::Unit::Operations::MoveTo::MakeRequest(bestPlot.x, bestPlot.y, 8);
            order.SetUnitOrder(moveRequest);
            if (log && log->IsEnabled()) {
                const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
                const char * unitType = GameCore::Definitions::GetUnitDefinitions().At(
                    static_cast<unsigned int>(unit->GetType()))->GetUnitType();
                log->Message("%d, %d, %s, , , %s, Move %d %d", turn, owner,
                             "HL: Build Improvement", unitType, bestPlot.x, bestPlot.y);
            }
        } else {
            GameCore::Unit::Operations::Request request;
            const GameCore::ImprovementTypes improvement =
                GameCore::Unit::Operations::BuildImprovement::GetBestValidImprovement(
                    unitPlot, unit, owner);
            if (improvement != static_cast<GameCore::ImprovementTypes>(-1)) {
                GameCore::Unit::Operations::BuildImprovement::MakeRequest(improvement, &request);
                order.SetUnitOrder(request);
                if (log && log->IsEnabled()) {
                    const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
                    const char * unitType = GameCore::Definitions::GetUnitDefinitions().At(
                        static_cast<unsigned int>(unit->GetType()))->GetUnitType();
                    const char * improvementType =
                        GameCore::Definitions::GetImprovementDefinitions().At(
                            static_cast<unsigned int>(improvement))->GetImprovementType();
                    log->Message("%d, %d, %s, , , %s, Improvement %s", turn, owner,
                                 "HL: Build Improvement", unitType, improvementType);
                }
            }
        }
        m_currentMoves.push_back(order);
    }
    ExecuteCurrentMoves();
}

} // namespace GameCore::AI

#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Climate/StormModel.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Operations/InsertMode.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2134880
void Homeland::Write(Serialization::OStream & stream) const {
    unsigned int version = 1;
    stream << version;
    const GameCore::PlayerTypes owner = m_pPlayer->GetID();
    stream << owner;
    stream << m_controlId;
    Serialization::EnumToStream(stream, m_additionalPriority.get());
    stream << m_prioritizedMoves;
}

// Linux XP2 RVA 0x2134ea0
Homeland::~Homeland() {}

// Linux XP2 RVA 0x21354d0
void Homeland::Uninitialize() {
    m_Initialized = false;
    m_syncArchive.SetID(GameCore::INVALID_ID);
    if (m_controlId != GameCore::INVALID_ID) {
        m_pPlayer->GetAiControlManager().DestroyController(m_controlId.get());
        m_controlId = GameCore::INVALID_ID;
    }
    if (m_pPlayer) {
        m_pPlayer->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivatedSignal);
        m_pPlayer->GetSignals().OnDoTurn.Unsubscribe(m_turnSignal);
        m_pPlayer->GetSignals().OnDoTurnEnd.Unsubscribe(m_turnEndSignal);
    }
}

// Linux XP2 RVA 0x2135f40
void Homeland::PlotEndTurnMoves() {
    HomelandUnit order;
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    for (auto it = m_CurrentTurnUnits.begin(); it != m_CurrentTurnUnits.end(); ++it) {
        GameCore::Unit::Instance * unit = m_pPlayer->GetUnits().Find(*it);
        if (!unit || unit->HasProcessedTurn() || unit->IsDelayedDeath()) continue;
        order.SetID(*it);
        order.SetMarkComplete(true);
        {
            GameCore::Unit::Operations::Request request =
                GameCore::Unit::Operations::SkipTurn::MakeRequest();
            order.SetUnitOrder(request);
        }
        m_currentMoves.push_back(order);
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, , , %s (%d)",
                GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                m_pPlayer->GetID(), "HL: End Turn",
                GameCore::Definitions::GetUnitDefinitions().At(
                    static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                unit->GetID());
        }
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x2138f60
void Homeland::PlotMoveToSafety() {
    ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> > usedSafetyPoints;
    usedSafetyPoints.reserve(m_CurrentTurnUnits.size());
    for (auto it = m_CurrentTurnUnits.begin(); it != m_CurrentTurnUnits.end(); ++it) {
        GameCore::Unit::Instance * unit = m_pPlayer->GetUnits().Find(*it);
        if (!unit || unit->HasProcessedTurn() || unit->IsDelayedDeath()) continue;
        if (!unit->GetPlot()) continue;
        const int dangerLevel = m_pPlayer->GetInfluenceMap().GetInfluence(
            unit->GetPlot()->GetIndex());
        if (dangerLevel <= 0) continue;
        bool shouldFlee = true;
        if (unit->IsCombat() && !unit->IsEmbarked()) {
            if (unit->GetDamage() > 0) {
                if (!unit->IsBarbarian() ||
                    unit->GetDomain() != static_cast<GameCore::DomainTypes>(0)) {
                    shouldFlee = unit->GetDamage() * 4 >= unit->GetMaxDamage();
                }
            } else {
                if (unit->IsBarbarian()) {
                    shouldFlee = false;
                } else {
                    int acceptableDanger;
                    if (unit->GetBombardCombat() > 0) {
                        const int combat = unit->GetCombat(false);
                        const int bombardCombat = unit->GetBombardCombat() -
                            GameCore::Context::Globals::GetParameters()->
                                COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER();
                        if (combat > bombardCombat) {
                            acceptableDanger = unit->GetCombat(false);
                        } else {
                            acceptableDanger = unit->GetBombardCombat() -
                                GameCore::Context::Globals::GetParameters()->
                                    COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER();
                        }
                    } else {
                        const int combat = unit->GetCombat(false);
                        const int rangedCombat = unit->GetRangedCombat();
                        if (combat > rangedCombat) {
                            acceptableDanger = unit->GetCombat(false);
                        } else {
                            acceptableDanger = unit->GetRangedCombat();
                        }
                    }
                    shouldFlee = dangerLevel > acceptableDanger + 15;
                }
            }
        }
        if (shouldFlee) MoveToSafestPoint(unit, usedSafetyPoints);
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x213a3a0
void Homeland::ExecuteCurrentMoves() {
    for (auto it = m_currentMoves.begin(); it != m_currentMoves.end(); ++it) {
        const HomelandUnit & move = *it;
        GameCore::Unit::Instance * unit = m_pPlayer->GetUnits().Find(move.GetID());
        if (!unit) continue;

        if (move.GetUnitOrder().eOperation !=
            static_cast<GameCore::UnitOperationTypes>(-1)) {
            GameCore::Unit::Operations::Manager::Edit().Add(
                unit, move.GetUnitOrder(), GameCore::Unit::Operations::USE_REQUEST);
            if (move.MarkComplete()) {
                unit->SetProcessedTurn(true);
                auto unitIt = std::find(
                    m_CurrentTurnUnits.begin(), m_CurrentTurnUnits.end(), move.GetID());
                if (unitIt != m_CurrentTurnUnits.end()) m_CurrentTurnUnits.erase(unitIt);
            }
        }

        if (move.GetUnitCommand().eCommand !=
            static_cast<GameCore::UnitCommandTypes>(-1) &&
            GameCore::Unit::Commands::Manager::Edit().CanStart(
                unit, move.GetUnitCommand(), false, nullptr)) {
            GameCore::Unit::Commands::Manager::Edit().Start(unit, move.GetUnitCommand());
            if (move.MarkComplete()) {
                unit->SetProcessedTurn(true);
                auto unitIt = std::find(
                    m_CurrentTurnUnits.begin(), m_CurrentTurnUnits.end(), move.GetID());
                if (unitIt != m_CurrentTurnUnits.end()) m_CurrentTurnUnits.erase(unitIt);
            }
        }
    }
    m_currentMoves.clear();
}

// Linux XP2 RVA 0x213be90
void Homeland::MoveToSafestPoint(
    GameCore::Unit::Instance * unit,
    ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> > & usedSafetyPoints) {
    const GameCore::AI::InfluenceMap & influenceMap = m_pPlayer->GetInfluenceMap();
    const GameCore::Formation::Instance * formation = unit->GetFormation();
    const GameCore::Map::Plot::Instance * bestPlot = influenceMap.GetSafestMovePlotFor(
        unit, formation->GetMovesRemaining(), &usedSafetyPoints, false, GameCore::PlotCoord(), 0);
    if (bestPlot) {
        GameCore::PlotCoord location = bestPlot->GetLocation();
        usedSafetyPoints.push_back(std::move(location));
        HomelandUnit order;
        order.SetID(unit->GetID());
        order.SetMarkComplete(true);
        GameCore::Unit::Operations::Request request =
            GameCore::Unit::Operations::MoveTo::MakeRequest(
                bestPlot->GetX(), bestPlot->GetY(), 0);
        order.SetUnitOrder(request);
        m_currentMoves.push_back(order);

        GameCore::Interfaces::ILogFile1 * log =
            GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
        if (log && log->IsEnabled()) {
            const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
            const GameCore::PlayerTypes player = m_pPlayer->GetID();
            const char * unitType = GameCore::Definitions::GetUnitDefinitions().At(
                static_cast<unsigned int>(unit->GetType()))->GetUnitType();
            log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d", turn, player,
                         "HL: Move To Safety", unitType, unit->GetID(),
                         bestPlot->GetLocation().x, bestPlot->GetLocation().y);
        }
    } else if (unit->IsBarbarian()) {
        HomelandUnit order;
        order.SetID(unit->GetID());
        order.SetMarkComplete(true);
        GameCore::Unit::Operations::Request request =
            GameCore::Unit::Operations::Fortify::MakeRequest();
        order.SetUnitOrder(request);
        m_currentMoves.push_back(order);

        GameCore::Interfaces::ILogFile1 * log =
            GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
        if (log && log->IsEnabled()) {
            const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
            const GameCore::PlayerTypes player = m_pPlayer->GetID();
            const char * unitType = GameCore::Definitions::GetUnitDefinitions().At(
                static_cast<unsigned int>(unit->GetType()))->GetUnitType();
            log->Message("%d, %d, %s, , , %s (%d), Fortify in place", turn, player,
                         "HL: Move To Safety", unitType, unit->GetID());
        }
    }
}

// Linux XP2 RVA 0x213a5d0
GameCore::PlotCoord Homeland::FindExplorationPoint(
    const GameCore::Unit::Instance * unit, unsigned int moveFlags,
    const GameCore::Player::Instance & unitOwner,
    ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> > & forbiddenLocations,
    bool isFirstExploreMove, GameCore::Interfaces::ILogFile1 * log) {
    GameCore::Context::Globals::GetMap();
    const GameCore::AI::InfluenceMap & influenceMap = unitOwner.GetInfluenceMap();
    GameCore::PlotCoord moveCoordinate;
    if (!unit) return moveCoordinate;

    GameCore::AI::Planning::PlotsOnly movablePlots;
    movablePlots.Initialize(unit, false, 1);
    GameCore::Formation::Movement::BreadthFirstSearch(
        unit->GetFormation(), movablePlots, false, 1, moveFlags);
    GameCore::PlotCoord bestLocation;
    GameCore::PlotCoord bestFallbackLocation;
    int maxUnrevealedTiles = 0;
    int maxUnseenTiles = 0;
    bool hasGoodyHut = false;
    bool bestSpotHasRoad = false;
    for (const GameCore::PlotCoord & location : movablePlots) {
        moveCoordinate = location;
        const GameCore::Map::Plot::Instance * evalPlot =
            GameCore::Context::Globals::GetMap()->GetPlot(moveCoordinate);
        if (!evalPlot) continue;
        if (influenceMap.GetInfluence(evalPlot->GetIndex()) > 0) continue;
        if (std::find(forbiddenLocations.begin(), forbiddenLocations.end(), moveCoordinate) !=
            forbiddenLocations.end()) continue;
        if (!IsValidExplorerEndTurnPlot(unit, evalPlot)) continue;

        bool hasRoad = false;
        const int numUnrevealedTiles = ExpectedNumRevealedTiles(
            evalPlot, unitOwner.GetID(), unit->GetSightRange(), hasGoodyHut, hasRoad);
        const int numUnseenTiles = ExpectedNumUnseenTiles(
            evalPlot, unitOwner.GetID(), unit->GetSightRange());
        if (hasGoodyHut && unitOwner.IsMajor()) {
            bestLocation = moveCoordinate;
            break;
        }
        if (!bestSpotHasRoad && numUnrevealedTiles > 0 && hasRoad) {
            bestLocation = moveCoordinate;
            bestSpotHasRoad = true;
        } else if (numUnrevealedTiles > maxUnrevealedTiles) {
            maxUnrevealedTiles = numUnrevealedTiles;
            bestLocation = moveCoordinate;
        }
        if (numUnseenTiles > maxUnseenTiles || !bestFallbackLocation.IsValid()) {
            maxUnseenTiles = numUnseenTiles;
            bestFallbackLocation = moveCoordinate;
        }
    }

    forbiddenLocations.push_back(unit->GetLocation());
    if (bestLocation.IsValid()) {
        if (log && log->IsEnabled()) {
            const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
            const GameCore::PlayerTypes player = unitOwner.GetID();
            const char * unitType = GameCore::Definitions::GetUnitDefinitions().At(
                static_cast<unsigned int>(unit->GetType()))->GetUnitType();
            log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d", turn, player,
                         "HL: Explore", unitType, unit->GetID(), bestLocation.x, bestLocation.y);
        }
        return bestLocation;
    }
    if (!isFirstExploreMove || !unit->GetLocation().IsValid()) return moveCoordinate;

    const GameCore::AI::Targets & targets = unitOwner.GetTargets();
    const GameCore::Map::Plot::Instance * currentPlot = unit->GetPlot();
    const GameCore::Map::Region::Instance * curRegion = currentPlot->GetRegion();
    const unsigned int curRegionId = curRegion
        ? curRegion->GetID() : static_cast<unsigned int>(-1);
    const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & primaryRegions =
        unitOwner.GetGrandStrategicAI().GetPrimaryRegions();
    const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & secondaryRegions =
        unitOwner.GetGrandStrategicAI().GetSecondaryRegions();
    const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & tertiaryRegions =
        unitOwner.GetGrandStrategicAI().GetTertiaryRegions();
    const GameCore::Formation::Instance * unitFormation = unit->GetFormation();

    if (curRegion) {
        if (targets.GetRegionPercentRevealed(curRegion->GetID()) < 1.0f) {
            GameCore::IdList curRegionList(1, curRegionId);
            const GameCore::Map::Plot::Instance * closestPlot =
                GetClosestUnrevealedPlotInRegions(unit->GetLocation(), curRegionList, unit);
            if (closestPlot) {
                const GameCore::PlotCoord location = closestPlot->GetLocation();
                if (std::find(forbiddenLocations.begin(), forbiddenLocations.end(), location) ==
                        forbiddenLocations.end() &&
                    GameCore::Formation::Movement::TestMoveTo(unitFormation, location, 0)) {
                    if (log && log->IsEnabled()) {
                        const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
                        const GameCore::PlayerTypes player = unitOwner.GetID();
                        const char * unitType = GameCore::Definitions::GetUnitDefinitions().At(
                            static_cast<unsigned int>(unit->GetType()))->GetUnitType();
                        log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d", turn, player,
                                     "HL: Explore cur region", unitType, unit->GetID(),
                                     location.x, location.y);
                    }
                    return location;
                }
            }
        }
    } else {
        const unsigned int areaId = currentPlot->GetArea()->GetID();
        const GameCore::Map::Plot::Instance * closestPlot =
            GetClosestUnrevealedPlotInArea(unit->GetLocation(), areaId, unit);
        if (closestPlot) {
            const GameCore::PlotCoord location = closestPlot->GetLocation();
            if (std::find(forbiddenLocations.begin(), forbiddenLocations.end(), location) ==
                    forbiddenLocations.end() &&
                GameCore::Formation::Movement::TestMoveTo(unitFormation, location, 0)) {
                if (log && log->IsEnabled()) {
                    const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
                    const GameCore::PlayerTypes player = unitOwner.GetID();
                    const char * unitType = GameCore::Definitions::GetUnitDefinitions().At(
                        static_cast<unsigned int>(unit->GetType()))->GetUnitType();
                    log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d", turn, player,
                                 "HL: Explore cur area", unitType, unit->GetID(),
                                 location.x, location.y);
                }
                return location;
            }
        }
    }

    if (primaryRegions.size() != 0) {
        const GameCore::Map::Plot::Instance * closestPlot =
            GetClosestUnrevealedPlotInRegions(unit->GetLocation(), primaryRegions, unit);
        if (closestPlot) {
            const GameCore::PlotCoord location = closestPlot->GetLocation();
            if (std::find(forbiddenLocations.begin(), forbiddenLocations.end(), location) ==
                    forbiddenLocations.end() &&
                GameCore::Formation::Movement::TestMoveTo(unitFormation, location, 0)) {
                if (log && log->IsEnabled()) {
                    const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
                    const GameCore::PlayerTypes player = unitOwner.GetID();
                    const char * unitType = GameCore::Definitions::GetUnitDefinitions().At(
                        static_cast<unsigned int>(unit->GetType()))->GetUnitType();
                    log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d", turn, player,
                                 "HL: Explore primary regions", unitType, unit->GetID(),
                                 location.x, location.y);
                }
                return location;
            }
        }
    }
    if (secondaryRegions.size() != 0) {
        const GameCore::Map::Plot::Instance * closestPlot =
            GetClosestUnrevealedPlotInRegions(unit->GetLocation(), secondaryRegions, unit);
        if (closestPlot) {
            const GameCore::PlotCoord location = closestPlot->GetLocation();
            if (std::find(forbiddenLocations.begin(), forbiddenLocations.end(), location) ==
                    forbiddenLocations.end() &&
                GameCore::Formation::Movement::TestMoveTo(unitFormation, location, 0)) {
                if (log && log->IsEnabled()) {
                    const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
                    const GameCore::PlayerTypes player = unitOwner.GetID();
                    const char * unitType = GameCore::Definitions::GetUnitDefinitions().At(
                        static_cast<unsigned int>(unit->GetType()))->GetUnitType();
                    log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d", turn, player,
                                 "HL: Explore secondary regions", unitType, unit->GetID(),
                                 location.x, location.y);
                }
                return location;
            }
        }
    }
    if (tertiaryRegions.size() != 0) {
        const GameCore::Map::Plot::Instance * closestPlot =
            GetClosestUnrevealedPlotInRegions(unit->GetLocation(), tertiaryRegions, unit);
        if (closestPlot) {
            const GameCore::PlotCoord location = closestPlot->GetLocation();
            if (std::find(forbiddenLocations.begin(), forbiddenLocations.end(), location) ==
                    forbiddenLocations.end() &&
                GameCore::Formation::Movement::TestMoveTo(unitFormation, location, 0)) {
                if (log && log->IsEnabled()) {
                    const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
                    const GameCore::PlayerTypes player = unitOwner.GetID();
                    const char * unitType = GameCore::Definitions::GetUnitDefinitions().At(
                        static_cast<unsigned int>(unit->GetType()))->GetUnitType();
                    log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d", turn, player,
                                 "HL: Explore tertiary regions", unitType, unit->GetID(),
                                 location.x, location.y);
                }
                return location;
            }
        }
    }

    if (bestFallbackLocation.IsValid() && log && log->IsEnabled()) {
        const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        const GameCore::PlayerTypes player = unitOwner.GetID();
        const char * unitType = GameCore::Definitions::GetUnitDefinitions().At(
            static_cast<unsigned int>(unit->GetType()))->GetUnitType();
        log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d", turn, player,
                     "HL: Explore fallback", unitType, unit->GetID(),
                     bestFallbackLocation.x, bestFallbackLocation.y);
    }
    return bestFallbackLocation;
}

// Linux XP2 RVA 0x213b490
bool Homeland::IsValidExplorerEndTurnPlot(
    const GameCore::Unit::Instance * unit, const GameCore::Map::Plot::Instance * plot) {
    GameCore::Player::Instance *const player =
        &GameCore::Player::Manager::GetInstance().GetPlayer(unit->GetOwner());
    const GameCore::Map::Player::Visibility::Instance & visibility =
        GameCore::Context::Globals::GetPlayerVisibility(player->GetID());
    const bool released = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() <
        player->GetTargets().GetReleaseTurn();
    const GameCore::Game::Climate::StormModel & storm =
        GameCore::Game::Climate::Manager::Get().GetStormModel();
    if (storm.GetActiveStormAtPlot(plot->GetIndex())) return false;
    if (unit->GetLocation() == plot->GetLocation()) return false;
    if (!visibility.IsRevealed(plot->GetLocation())) return false;
    if (plot->IsOwned() && plot->GetOwner() != player->GetID()) {
        if (player->IsAtWarWith(plot->GetOwner())) return released;
        if (!player->GetDiplomacy().HasOpenBordersFrom(plot->GetOwner()) &&
            !player->GetDiplomacy().HasAllied(plot->GetOwner())) return false;
    }
    if (plot->GetUnitCount() > 0) return false;
    const GameCore::DomainTypes domain = unit->GetDomain();
    const GameCore::Map::Plot::Instance *const unitPlot = unit->GetPlot();
    if (plot->GetArea() != unitPlot->GetArea() && !unit->CanEmbark()) {
        if (domain != static_cast<GameCore::DomainTypes>(0) || !plot->IsWater())
            return false;
    }
    if (plot->GetCityAttributes().GetDistrictType() ==
        static_cast<GameCore::DistrictTypes>(-1)) return true;
    return plot->GetCityAttributes().GetOwningCity().GetOwner() == unit->GetOwner();
}

// Linux XP2 RVA 0x213b6e0
int Homeland::ExpectedNumRevealedTiles(
    const GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes player,
    int baseVisibility, bool & hasGoodyHut, bool & hasRoad) {
    hasGoodyHut = false;
    hasRoad = false;
    int numUnrevealedNeighbors = 0;
    if (!plot) return numUnrevealedNeighbors;
    const GameCore::Map::Player::Visibility::Instance & visibility =
        GameCore::Context::Globals::GetPlayerVisibility(player);
    if (plot->IsGoodyHut() && visibility.IsRevealed(plot->GetIndex())) {
        hasGoodyHut = true;
        return numUnrevealedNeighbors;
    }
    const GameCore::Map::Instance *const map = GameCore::Context::Globals::GetMap();
    const int visRange = baseVisibility;
    const GameCore::PlotCoord origin = plot->GetLocation();
    static GameCore::Unit::Sight::PlotArray visiblePlots;
    visiblePlots.clear();
    visiblePlots.reserve(0x40);
    GameCore::Unit::Sight::Manager::GetSightPlots(
        player, visRange, origin.x, origin.y, false, false, visiblePlots);
    for (const GameCore::Unit::Sight::PlotEntry & visiblePlot : visiblePlots) {
        if (visibility.IsRevealed(visiblePlot.m_uiIndex)) {
            if (!hasRoad && map->GetPlot(visiblePlot.m_uiIndex)->IsRoute()) hasRoad = true;
        } else {
            ++numUnrevealedNeighbors;
        }
    }
    return numUnrevealedNeighbors;
}

// Linux XP2 RVA 0x213b8a0
int Homeland::ExpectedNumUnseenTiles(
    const GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes player,
    int baseVisibility) {
    int numUnrevealedNeighbors = 0;
    if (!plot) return numUnrevealedNeighbors;
    const GameCore::Map::Player::Visibility::Instance & visibility =
        GameCore::Context::Globals::GetPlayerVisibility(player);
    const GameCore::Map::Instance *const map = GameCore::Context::Globals::GetMap();
    const int visRange = baseVisibility;
    const GameCore::PlotCoord origin = plot->GetLocation();
    static GameCore::Unit::Sight::PlotArray visiblePlots;
    visiblePlots.clear();
    visiblePlots.reserve(0x40);
    GameCore::Unit::Sight::Manager::GetSightPlots(
        player, visRange, origin.x, origin.y, false, false, visiblePlots);
    for (const GameCore::Unit::Sight::PlotEntry & visiblePlot : visiblePlots) {
        if (!visibility.IsVisible(visiblePlot.m_uiIndex)) ++numUnrevealedNeighbors;
    }
    return numUnrevealedNeighbors;
}

// Linux XP2 RVA 0x213b9f0
const GameCore::Map::Plot::Instance * Homeland::GetClosestUnrevealedPlotInRegions(
    const GameCore::PlotCoord & origin, const GameCore::IdList & regionIds,
    const GameCore::Unit::Instance * unit) {
    const GameCore::Map::Instance *const map = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Player::Visibility::Instance & visibility =
        GameCore::Context::Globals::GetPlayerVisibility(
            static_cast<GameCore::PlayerTypes>(unit->GetOwner()));
    const int numPlots = map->GetPlotCount();
    const GameCore::Map::Plot::Instance * bestPlot = nullptr;
    int bestDistance = 0;
    for (int i = 0; i < numPlots; ++i) {
        const GameCore::Map::Plot::Instance * plot = map->GetPlotUnchecked(i);
        const unsigned int plotRegion = plot->GetRegion()
            ? plot->GetRegion()->GetID() : static_cast<unsigned int>(-1);
        if (std::find(regionIds.begin(), regionIds.end(), plotRegion) == regionIds.end())
            continue;
        if (visibility.IsRevealed(static_cast<unsigned int>(i))) continue;
        if (bestPlot && map->GetPlotDistance(origin, plot->GetLocation()) >= bestDistance)
            continue;
        if (plot->GetUnitCount() != 0) continue;
        if (!GameCore::Unit::Placement::IsValidLocation(
                unit, plot->GetLocation(), 0, nullptr, 0x7fffffff, {})) continue;
        if (plot->GetUnitCount() != 0) continue;
        bestDistance = map->GetPlotDistance(origin, plot->GetLocation());
        bestPlot = plot;
    }
    return bestPlot;
}

// Linux XP2 RVA 0x213bc10
const GameCore::Map::Plot::Instance * Homeland::GetClosestUnrevealedPlotInArea(
    const GameCore::PlotCoord & origin, GameCore::IDType areaId,
    const GameCore::Unit::Instance * unit) {
    const GameCore::Map::Instance *const map = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Player::Visibility::Instance & visibility =
        GameCore::Context::Globals::GetPlayerVisibility(
            static_cast<GameCore::PlayerTypes>(unit->GetOwner()));
    const int numPlots = map->GetPlotCount();
    const GameCore::Map::Plot::Instance * bestPlot = nullptr;
    int bestDistance = 0;
    for (int i = 0; i < numPlots; ++i) {
        const GameCore::Map::Plot::Instance * plot = map->GetPlotUnchecked(i);
        if (!plot) continue;
        const unsigned int plotArea = plot->GetArea()
            ? static_cast<unsigned int>(plot->GetArea()->GetID())
            : static_cast<unsigned int>(-1);
        if (plotArea != areaId || visibility.IsRevealed(static_cast<unsigned int>(i))) continue;
        const bool closer = !bestPlot ||
            map->GetPlotDistance(origin, plot->GetLocation()) < bestDistance;
        if (plot->GetUnitCount() != 0) continue;
        if (!GameCore::Unit::Placement::IsValidLocation(
                unit, plot->GetLocation(), 0, nullptr, 0x7fffffff, {})) continue;
        if (!closer) continue;
        bestDistance = map->GetPlotDistance(origin, plot->GetLocation());
        bestPlot = plot;
    }
    return bestPlot;
}

// Linux XP2 RVA 0x21358a0
void Homeland::PlotUnescortedCivilianAttackMoves() {
    const int TURNS_TO_ATTACK = 2;
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    for (auto it = m_pPlayer->GetTargets().begin(); it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != TARGET_CIVILIAN) continue;
        const GameCore::Unit::Instance * enemyCivilian =
            GameCore::Unit::CManager::GetUnit(it->TargetId);
        if (!enemyCivilian || enemyCivilian->IsDelayedDeath()) continue;
        for (unsigned int & unitId : m_CurrentTurnUnits) {
            // Linux XP2 RVA 0x213c590
            GameCore::AI::HomelandUnit * const usedUnit = std::find_if(
                m_currentMoves.begin(), m_currentMoves.end(),
                [unitId](const GameCore::AI::HomelandUnit & planned) {
                    return planned.GetID() == unitId;
                });
            if (usedUnit != m_currentMoves.end()) continue;
            const GameCore::Unit::Instance * unit = m_pPlayer->GetUnits().Find(unitId);
            if (!unit || unit->IsDelayedDeath() || unit->IsHuman()) continue;
            if (!unit->GetFormation()->CanCapture()) continue;
            if (!unit->GetAiPlanner()) break;
            if (!unit->GetAiPlanner()->CanReach(
                    enemyCivilian->GetLocation(), TURNS_TO_ATTACK, false, 0, nullptr)) break;

            GameCore::AI::HomelandUnit order;
            order.SetID(unit->GetID());
            order.SetMarkComplete(true);
            GameCore::Unit::Operations::Request moveRequest =
                GameCore::Unit::Operations::MoveTo::MakeRequest(
                    enemyCivilian->GetLocation().x, enemyCivilian->GetLocation().y, 0x10);
            order.SetUnitOrder(moveRequest);
            m_currentMoves.push_back(order);
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, %s, , %s (%d), %s (%d)",
                    GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                    m_pPlayer->GetID(), "HL: Capture Civilian",
                    GameCore::Definitions::GetUnitDefinitions().At(
                        static_cast<unsigned int>(enemyCivilian->GetType()))->GetUnitType(),
                    enemyCivilian->GetID(),
                    GameCore::Definitions::GetUnitDefinitions().At(
                        static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                    unit->GetID());
            }
            break;
        }
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x2136af0
void Homeland::PlotGreatPersonMoves() {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & units =
        GameCore::Definitions::GetUnitDefinitions();
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    for (unsigned int unitId : m_CurrentTurnUnits) {
        GameCore::Unit::Instance * curUnit = m_pPlayer->GetUnits().Find(unitId);
        if (!curUnit || curUnit->IsDelayedDeath() || curUnit->IsHuman() ||
            !curUnit->IsGreatPerson()) continue;

        GameCore::Unit::Commands::Request request =
            GameCore::Unit::Commands::ActivateGreatPerson::MakeRequest();
        GameCore::Unit::Operations::Request religionRequest =
            GameCore::Unit::Operations::FoundReligion::MakeRequest();
        if (GameCore::Unit::Commands::Manager::Edit().CanStart(
                curUnit, request, false, nullptr)) {
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, %s, , , %s (%d)",
                    GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                    m_pPlayer->GetID(), "HL: Use Great Person",
                    units.At(static_cast<unsigned int>(curUnit->GetType()))->GetUnitType(),
                    curUnit->GetID());
            }
            GameCore::Unit::Commands::Manager::Edit().Start(curUnit, request);
        } else if (GameCore::Unit::Operations::Manager::Get().CanStart(
                       curUnit, religionRequest, nullptr, false, nullptr)) {
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, %s, , , %s (%d)",
                    GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                    m_pPlayer->GetID(), "HL: Found Religion",
                    units.At(static_cast<unsigned int>(curUnit->GetType()))->GetUnitType(),
                    curUnit->GetID());
            }
            GameCore::Unit::Operations::Manager::Edit().Add(
                curUnit, religionRequest, GameCore::Unit::Operations::USE_REQUEST);
        }
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x2136de0
void Homeland::PlotGoodyHutMoves() {
    const int TURNS_TO_ATTACK = 2;
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    for (auto it = m_pPlayer->GetTargets().begin(); it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != TARGET_GOODY_HUT) continue;
        GameCore::IDType bestUnit = static_cast<GameCore::IDType>(-1);
        int closestDistance = 0;
        bool foundUnit = false;
        for (unsigned int unitId : m_CurrentTurnUnits) {
            GameCore::Unit::Instance * unit = m_pPlayer->GetUnits().Find(unitId);
            if (!unit || unit->IsDelayedDeath() ||
                !(unit->GetMovesRemaining() > GameCore::FixedPoint{0})) continue;
            if (unit->GetAiPlanner() && unit->GetAiPlanner()->CanReach(
                    it->Location, TURNS_TO_ATTACK, false, 0, nullptr)) {
                GameCore::AI::HomelandUnit order;
                order.SetID(unitId);
                order.SetMarkComplete(false);
                GameCore::Unit::Operations::Request moveRequest =
                    GameCore::Unit::Operations::MoveTo::MakeRequest(
                        it->Location.x, it->Location.y, 0);
                order.SetUnitOrder(moveRequest);
                m_currentMoves.push_back(order);
                foundUnit = true;
            } else {
                const int distance = map->GetPlotDistance(unit->GetLocation(), it->Location);
                if (bestUnit == static_cast<GameCore::IDType>(-1) || distance < closestDistance) {
                    closestDistance = distance;
                    bestUnit = unitId;
                }
            }
        }
        if (!foundUnit && bestUnit != static_cast<GameCore::IDType>(-1)) {
            GameCore::AI::HomelandUnit order;
            order.SetID(bestUnit);
            order.SetMarkComplete(true);
            GameCore::Unit::Operations::Request moveRequest =
                GameCore::Unit::Operations::MoveTo::MakeRequest(
                    it->Location.x, it->Location.y, 0);
            order.SetUnitOrder(moveRequest);
            m_currentMoves.push_back(order);
        }
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x2137110
void Homeland::PlotMissionaryMoves() {
    GameCore::AI::HomelandUnit order;
    const GameCore::AI::Religious & religiousAi = m_pPlayer->GetReligiousAI();
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    for (unsigned int unitId : m_CurrentTurnUnits) {
        GameCore::Unit::Instance * curUnit = m_pPlayer->GetUnits().Find(unitId);
        if (!curUnit || curUnit->IsDelayedDeath() || curUnit->IsHuman()) continue;
        if (curUnit->GetReligion().GetSpreadCharges() <= 0 && curUnit->GetActionCharges() <= 0)
            continue;
        if (curUnit->GetDefinition()->IsEvangelizeBelief()) {
            GameCore::Unit::Operations::Request evangelize(
                GameCore::Unit::Operations::EvangelizeBelief::GetOperationType());
            if (GameCore::Unit::Operations::Manager::Get().CanStart(
                    curUnit, evangelize, nullptr, false, nullptr)) {
                order.SetID(unitId);
                order.SetMarkComplete(true);
                order.SetUnitOrder(evangelize);
                m_currentMoves.push_back(order);
                if (log && log->IsEnabled()) {
                    log->Message("%d, %d, %s, , , %s (%d)",
                        GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                        m_pPlayer->GetID(), "HL: Evangelize Belief",
                        GameCore::Definitions::GetUnitDefinitions().At(
                            static_cast<unsigned int>(curUnit->GetType()))->GetUnitType(),
                        curUnit->GetID());
                }
                continue;
            }
        }

        GameCore::PlotCoord goalLocation = religiousAi.GetBestCityForMissionary(curUnit);
        if (!goalLocation.IsValid()) continue;
        order.SetID(unitId);
        order.SetMarkComplete(true);
        const int distance = map->GetPlotDistance(curUnit->GetLocation(), goalLocation);
        if (distance <= 1) {
            order.SetUnitOrder(GameCore::Unit::Operations::SpreadReligion::MakeRequest());
        } else {
            GameCore::PlotCoord ringLocation;
            if (curUnit->GetAiPlanner() && curUnit->GetAiPlanner()->CanReach(
                    goalLocation, 2, false, 1, &ringLocation)) {
                goalLocation = ringLocation;
            } else {
                if (GameCore::Unit::Placement::IsValidLocation(
                        curUnit, goalLocation, 0x10, &ringLocation, 2, {}))
                    goalLocation = ringLocation;
            }
            order.SetUnitOrder(GameCore::Unit::Operations::MoveTo::MakeRequest(
                goalLocation.x, goalLocation.y, 0x1008));
            if (curUnit->GetAiPlanner() && curUnit->GetAiPlanner()->CanReach(
                    goalLocation, 1, true, 1, nullptr)) {
                m_currentMoves.push_back(order);
                if (curUnit->GetReligion().GetSpreadCharges() > 0) {
                    if (curUnit->GetReligion().GetEvictPercent() > 0 &&
                        map->GetPlot(goalLocation)->GetOwner() == m_pPlayer->GetID()) {
                        order.SetUnitOrder(
                            GameCore::Unit::Operations::RemoveHeresy::MakeRequest());
                    } else {
                        order.SetUnitOrder(
                            GameCore::Unit::Operations::SpreadReligion::MakeRequest());
                    }
                } else if (curUnit->GetActionCharges() > 0) {
                    GameCore::Unit::Commands::Request dissentRequest;
                    GameCore::Unit::Commands::SpreadDissent::MakeRequests(
                        goalLocation, &dissentRequest);
                    order.SetUnitCommand(dissentRequest);
                }
            }
        }
        m_currentMoves.push_back(order);
        if (log && log->IsEnabled()) {
            const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
            const GameCore::PlayerTypes owner = m_pPlayer->GetID();
            const char * unitType = GameCore::Definitions::GetUnitDefinitions().At(
                static_cast<unsigned int>(curUnit->GetType()))->GetUnitType();
            const int id = curUnit->GetID();
            const int distanceToTarget = map->GetPlotDistance(
                curUnit->GetX(), curUnit->GetY(), goalLocation.x, goalLocation.y);
            log->Message("%d, %d, %s, , , %s (%d), Move: %d %d -> %d %d Dist: %d",
                turn, owner, "HL: Move Missionary", unitType, id,
                curUnit->GetX(), curUnit->GetY(), goalLocation.x, goalLocation.y,
                distanceToTarget);
        }
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x2138010
void Homeland::PlotReligiousCombatMoves() {
    GameCore::AI::HomelandUnit order;
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    const GameCore::ReligionTypes favoredReligion =
        m_pPlayer->GetReligiousAI().GetFavoredReligion();
    if (favoredReligion != static_cast<GameCore::ReligionTypes>(-1)) {
        for (auto it = m_pPlayer->GetTargets().begin(); it != m_pPlayer->GetTargets().end(); ++it) {
            if (it->TargetType != TARGET_RELIGIOUS_UNIT) continue;
            const GameCore::Unit::Instance * religiousUnit =
                GameCore::Unit::CManager::GetUnit(it->TargetId);
            if (!religiousUnit ||
                religiousUnit->GetReligion().GetReligionType() == favoredReligion) continue;
            ::Types::Vector<const GameCore::Unit::Instance *,
                            ::Types::LinearAlloc::Default<1, 0> > availableUnits;
            for (unsigned int & unitId : m_CurrentTurnUnits) {
                const GameCore::Unit::Instance * unit = m_pPlayer->GetUnits().Find(unitId);
                if (!unit || unit->IsDelayedDeath() || unit->IsHuman() ||
                    unit->GetReligion().GetReligiousStrength() <= 0 ||
                    unit->GetCombatModifiers().IsCannotAttack()) continue;
                if (!unit->GetAiPlanner()) continue;
                if (unit->GetAiPlanner()->CanReach(
                        religiousUnit->GetLocation(), 2, true, 1, nullptr))
                    availableUnits.push_back(unit);
            }
            ::Types::Vector<GameCore::AI::CombatOrders,
                            ::Types::LinearAlloc::Default<1, 0> > orders;
            GameCore::AI::Tactical & tactical = m_pPlayer->GetTacticalAI();
            // Linux XP2 RVA 0x213c1f0
            const GameCore::AI::TargetList religiousTargets =
                m_pPlayer->GetTargets().GetTargetList().Filter(
                    // Linux XP2 RVA 0x213c570
                    [](const GameCore::AI::AiTarget & target) {
                        return target.TargetType == TARGET_RELIGIOUS_UNIT;
                    });
            tactical.PlanCombatMoves(availableUnits, religiousTargets, orders, true, true);
            if (log && log->IsEnabled()) {
                for (GameCore::AI::CombatOrders & combatOrder : orders) {
                    if (combatOrder.MoveIndex < 0) continue;
                    const GameCore::Unit::Instance * attacker =
                        m_pPlayer->GetUnits().Find(combatOrder.SourceUnit.GetID());
                    log->Message(
                        "%d, %d, %s, %s (%d), %s (%d), Expected Damage: %d, Move %d %d Attack %d %d",
                        GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                        m_pPlayer->GetID(),
                        GameCore::AI::Targets::TargetName(TARGET_RELIGIOUS_UNIT),
                        GameCore::Definitions::GetUnitDefinitions().At(
                            static_cast<unsigned int>(religiousUnit->GetType()))->GetUnitType(),
                        religiousUnit->GetID(),
                        GameCore::Definitions::GetUnitDefinitions().At(
                            static_cast<unsigned int>(attacker->GetType()))->GetUnitType(),
                        attacker->GetID(), combatOrder.ExpectedDamage,
                        combatOrder.MovePosition.x, combatOrder.MovePosition.y,
                        combatOrder.AttackPosition.x, combatOrder.AttackPosition.y);
                }
            }
            tactical.ExecuteAttack(orders);
            ::Types::Vector<GameCore::PlotCoord,
                            ::Types::LinearAlloc::Default<1, 0> > usedSafetyPoints;
            usedSafetyPoints.reserve(availableUnits.size());
            for (const GameCore::Unit::Instance * unit : availableUnits) {
                if (unit->HasMoved() || unit->HasAttacked()) continue;
                GameCore::Unit::Instance * mutableUnit =
                    m_pPlayer->GetUnits().Find(unit->GetID());
                MoveToSafestPoint(mutableUnit, usedSafetyPoints);
            }
        }
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x21385c0
void Homeland::PlotReligiousHealMoves() {
    const GameCore::ReligionTypes favoredReligion =
        m_pPlayer->GetReligiousAI().GetFavoredReligion();
    if (favoredReligion == static_cast<GameCore::ReligionTypes>(-1)) return;
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    for (unsigned int unitId : m_CurrentTurnUnits) {
        const GameCore::Unit::Instance * unit = m_pPlayer->GetUnits().Find(unitId);
        if (!unit || unit->IsDelayedDeath() || unit->IsHuman() ||
            unit->GetReligion().GetReligiousHealCharges() <= 0) continue;
        const GameCore::Unit::Instance * nearestWoundedUnit = nullptr;
        int nearestWoundedUnitDist = 0;
        const GameCore::Unit::Instance * nearestReligiousUnit = nullptr;
        int nearestReligiousUnitDist = 0;
        for (const GameCore::Unit::Instance & myUnit : m_pPlayer->GetUnits()) {
            if (myUnit.GetID() == unit->GetID() || myUnit.IsDelayedDeath() ||
                myUnit.GetReligion().GetReligiousStrength() <= 0) continue;
            const int distance = map->GetPlotDistance(unit->GetLocation(), myUnit.GetLocation());
            if (myUnit.GetDamage() > 0) {
                if (nearestWoundedUnit && distance >= nearestWoundedUnitDist) continue;
                nearestWoundedUnit = &myUnit;
                nearestWoundedUnitDist = distance;
            } else {
                if (nearestReligiousUnit && distance >= nearestReligiousUnitDist) continue;
                nearestReligiousUnit = &myUnit;
                nearestReligiousUnitDist = distance;
            }
        }
        GameCore::PlotCoord goal;
        if (nearestWoundedUnit && unit->GetAiPlanner()->CanReach(
                nearestWoundedUnit->GetLocation(), 1, true, 1, &goal)) {
            GameCore::AI::HomelandUnit order;
            order.SetID(unit->GetID());
            order.SetMarkComplete(true);
            order.SetUnitOrder(GameCore::Unit::Operations::MoveTo::MakeRequest(
                goal.x, goal.y, 0));
            m_currentMoves.push_back(order);
            order.SetUnitOrder(GameCore::Unit::Operations::ReligiousHeal::MakeRequest());
            m_currentMoves.push_back(order);
        } else if (nearestReligiousUnit &&
                   nearestReligiousUnitDist < nearestWoundedUnitDist * 2) {
            GameCore::AI::HomelandUnit order;
            order.SetID(unit->GetID());
            order.SetMarkComplete(true);
            order.SetUnitOrder(GameCore::Unit::Operations::MoveTo::MakeRequest(
                nearestReligiousUnit->GetLocation().x,
                nearestReligiousUnit->GetLocation().y, 0x1000));
            m_currentMoves.push_back(order);
        } else if (nearestWoundedUnit) {
            GameCore::AI::HomelandUnit order;
            order.SetID(unit->GetID());
            order.SetMarkComplete(true);
            order.SetUnitOrder(GameCore::Unit::Operations::MoveTo::MakeRequest(
                nearestWoundedUnit->GetLocation().x,
                nearestWoundedUnit->GetLocation().y, 0x1000));
            m_currentMoves.push_back(order);
        } else if (nearestReligiousUnit) {
            GameCore::AI::HomelandUnit order;
            order.SetID(unit->GetID());
            order.SetMarkComplete(true);
            order.SetUnitOrder(GameCore::Unit::Operations::MoveTo::MakeRequest(
                nearestReligiousUnit->GetLocation().x,
                nearestReligiousUnit->GetLocation().y, 0x1000));
            m_currentMoves.push_back(order);
        } else {
            GameCore::AI::HomelandUnit order;
            order.SetID(unit->GetID());
            order.SetMarkComplete(true);
            order.SetUnitOrder(GameCore::Unit::Operations::Fortify::MakeRequest());
            m_currentMoves.push_back(order);
        }
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x2138af0
void Homeland::PlotRockbandMoves() {
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    for (unsigned int & unitId : m_CurrentTurnUnits) {
        GameCore::Unit::Instance * unit = m_pPlayer->GetUnits().Find(unitId);
        if (!unit || unit->IsDelayedDeath() || unit->IsHuman() ||
            !GameCore::Rules::Tourism::CanEverTourismBomb(unit)) continue;
        if (unit->GetExperience().GetVeteranName() ==
            String::Base<String::UTF8>::EmptyString) {
            GameCore::LocalizationString unitName;
            GameCore::Random::RandomNumberDelegate random = fastdelegate::MakeDelegate(
                GameCore::Context::Globals::GetGame(),
                &GameCore::Game::Instance::GetRandNum);
            if (GameCore::Game::NameManager::Edit().GenerateUnitName(
                    *unit, unitName, random)) {
                GameCore::Unit::Experience::NameString veteranName(unitName.c_str());
                unit->EditExperience().SetVeteranName(veteranName);
            }
        }
        GameCore::PlotCoord destination;
        const ::Types::Vector<GameCore::AI::RockBandAnalysis,
                              ::Types::LinearAlloc::Default<1, 0> > & destinations =
            m_pPlayer->GetCultureAI().GetRockBandDestinations();
        for (const GameCore::AI::RockBandAnalysis & dest : destinations) {
            if (dest.BestUnit() == unit->GetID()) destination = dest.Location();
        }
        if (!destination.IsValid()) continue;
        GameCore::AI::HomelandUnit order;
        order.SetID(unit->GetID());
        order.SetMarkComplete(false);
        order.SetUnitOrder(GameCore::Unit::Operations::MoveTo::MakeRequest(
            destination.x, destination.y, 0x1000));
        m_currentMoves.push_back(order);
        GameCore::AI::HomelandUnit command;
        command.SetID(unit->GetID());
        command.SetMarkComplete(true);
        command.SetUnitOrder(GameCore::Unit::Operations::XP2::TourismBomb::MakeRequest(destination));
        m_currentMoves.push_back(command);
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, , , %s (%d), Move: %d %d -> %d %d",
                GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                m_pPlayer->GetID(), "HL: Rock Band Move",
                GameCore::Definitions::GetUnitDefinitions().At(
                    static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                unit->GetID(), unit->GetLocation().x, unit->GetLocation().y,
                destination.x, destination.y);
        }
        (void)map;
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x21391d0
void Homeland::PlotFoundNationalPark() {
    GameCore::AI::HomelandUnit order;
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & units =
        GameCore::Definitions::GetUnitDefinitions();
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    for (unsigned int unitId : m_CurrentTurnUnits) {
        GameCore::Unit::Instance * curUnit = m_pPlayer->GetUnits().Find(unitId);
        if (!curUnit || curUnit->IsDelayedDeath() || curUnit->IsHuman() ||
            curUnit->GetDefinition()->GetParkCharges() <= 0) continue;
        const int bestSpot = m_pPlayer->GetCultureAI().GetBestParkSpot();
        if (bestSpot < 0) continue;
        const GameCore::Map::Plot::Instance * parkPlot = map->GetPlot(bestSpot);
        if (parkPlot->IsImpassable()) {
            const GameCore::Map::Plot::Instance * neighborPlot =
                map->GetAdjacentPlot(parkPlot->GetLocation(), GameCore::DirectionTypes{0});
            if (neighborPlot && !neighborPlot->IsImpassable()) {
                parkPlot = neighborPlot;
            } else {
                neighborPlot = map->GetAdjacentPlot(
                    parkPlot->GetLocation(), GameCore::DirectionTypes{5});
                if (neighborPlot && !neighborPlot->IsImpassable()) parkPlot = neighborPlot;
            }
        }
        const GameCore::PlotCoord bestLocation = parkPlot->GetLocation();
        const GameCore::AI::Planning::Instance * const unitPlanner =
            curUnit->GetAiPlanner();
        const bool canFoundParkThisTurn = unitPlanner &&
            unitPlanner->CanReach(bestLocation, 1, true, 1, nullptr);
        order.SetID(unitId);
        order.SetMarkComplete(!canFoundParkThisTurn);
        GameCore::Unit::Operations::Request moveRequest =
            GameCore::Unit::Operations::MoveTo::MakeRequest(
                bestLocation.x, bestLocation.y, 0);
        order.SetUnitOrder(moveRequest);
        m_currentMoves.push_back(order);
        if (canFoundParkThisTurn) {
            order.SetMarkComplete(true);
            {
                GameCore::Unit::Operations::Request designateRequest =
                    GameCore::Unit::Operations::DesignatePark::MakeRequest(
                        bestLocation.x, bestLocation.y);
                order.SetUnitOrder(designateRequest);
                m_currentMoves.push_back(order);
            }
        }
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x21394e0
void Homeland::PlotWanderMoves() {
    const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
    GameCore::Player::Units & unitList = m_pPlayer->EditUnits();
    const GameCore::AI::InfluenceMap & influenceMap = m_pPlayer->GetInfluenceMap();
    const GameCore::Map::Player::Visibility::Instance & visibility =
        GameCore::Context::Globals::GetPlayerVisibility(m_pPlayer->GetID());
    GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
        GameCore::Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    GameCore::AI::HomelandUnit order;
    for (unsigned int & unitId : m_CurrentTurnUnits) {
        GameCore::Unit::Instance * unit = unitList.Find(unitId);
        if (!unit || unit->HasProcessedTurn() || unit->IsDelayedDeath()) continue;
        GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1> targetList;
        const GameCore::AI::Planning::Instance * planning = unit->GetAiPlanner();
        if (planning) {
            const unsigned int uiLayerID = unit->GetLocationLayer();
            for (const GameCore::AI::Planning::Instance::MoveInformation & goal : *planning) {
                const GameCore::Map::ComponentIDFixedVector & plotUnits =
                    GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(
                        goal.ReachablePosition, uiLayerID);
                if (GameCore::Unit::Placement::HasVisibleEnemyUnit(
                        m_pPlayer->GetID(), plotUnits)) continue;
                if (GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(
                        unit->GetFormation(), plotUnits, false)) continue;
                if (goal.NumTurns != 1) continue;
                int weight;
                if (influenceMap.GetInfluence(goal.ReachablePosition))
                    weight = plotUnits.size() ? 4 : 1;
                else
                    weight = 2;
                if (visibility.IsRevealed(goal.ReachablePosition) && !plotUnits.size()) continue;
                targetList.push_back(goal.ReachablePosition, weight * 2);
            }
        }
        if (targetList.size() > 0) {
            const GameCore::PlotCoord kTarget =
                targetList.ChooseAtRandom(&fcn, "Random Direction");
            order.SetID(unit->GetID());
            order.SetMarkComplete(false);
            order.SetUnitOrder(GameCore::Unit::Operations::MoveTo::MakeRequest(
                kTarget.x, kTarget.y, 0));
            m_currentMoves.push_back(order);
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d",
                    GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                    m_pPlayer->GetID(), "HL: Wander",
                    GameCore::Definitions::GetUnitDefinitions().At(
                        static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                    unit->GetID(), kTarget.x, kTarget.y);
            }
        }
    }
    (void)map;
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x2139860
void Homeland::PlotSupportFormationMoves() {
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    for (unsigned int & unitId : m_CurrentTurnUnits) {
        const GameCore::Unit::Instance * unit = m_pPlayer->GetUnits().Find(unitId);
        if (!unit || unit->IsDelayedDeath()) continue;
        if (unit->GetFormationClass() != GameCore::FormationClassTypes{2} &&
            !unit->GetDefinition()->IsFoundCity()) continue;
        if (unit->GetFormation()->GetUnits().size() != 1) continue;
        const GameCore::AI::Planning::Instance * const & aiPlanner = unit->GetAiPlanner();
        if (!aiPlanner) continue;
        const GameCore::Unit::Instance * bestUnit = nullptr;
        const GameCore::Map::Plot::Instance * bestPlot = nullptr;
        int bestCombatValue = 0;
        int bestDistance = 0;
        for (const GameCore::Unit::Instance & combatUnit : m_pPlayer->GetUnits()) {
            if (combatUnit.IsDelayedDeath() || !combatUnit.GetLocation().IsValid()) continue;
            if (combatUnit.GetAiController() != GameCore::INVALID_ID &&
                combatUnit.GetAiController() != m_controlId.get()) continue;
            if (combatUnit.GetDomain() != unit->GetDomain() ||
                combatUnit.GetCombat(false) <= 0) continue;
            if (combatUnit.GetFormation()->IncludesUnitOfClass(unit->GetFormationClass())) continue;
            if (aiPlanner->CanReach(combatUnit.GetLocation(), 2, false, 0, nullptr)) {
                const int combat = combatUnit.GetCombat(false);
                if (bestUnit && combat <= bestCombatValue) continue;
                bestCombatValue = combat;
                bestUnit = &combatUnit;
                bestPlot = combatUnit.GetPlot();
            } else {
                if (bestUnit && bestCombatValue != 0) continue;
                const int distance = GameCore::Context::Globals::GetMap()->GetPlotDistance(
                    combatUnit.GetLocation(), unit->GetLocation());
                if (bestUnit && distance >= bestDistance) continue;
                bestDistance = distance;
                bestUnit = &combatUnit;
                bestPlot = combatUnit.GetPlot();
            }
        }
        if (!bestUnit) continue;
        GameCore::AI::HomelandUnit order;
        order.SetID(unit->GetID());
        order.SetUnitOrder(GameCore::Unit::Operations::MoveTo::MakeRequest(
            bestPlot->GetX(), bestPlot->GetY(), 0));
        m_currentMoves.push_back(order);
        GameCore::AI::HomelandUnit formOrder;
        GameCore::Unit::Commands::Request formCommand;
        GameCore::Unit::Commands::EnterFormation::MakeRequests(
            GameCore::Player::UnitID(m_pPlayer->GetID(), unit->GetID()), &formCommand);
        formOrder.SetID(bestUnit->GetID());
        formOrder.SetUnitCommand(formCommand);
        m_currentMoves.push_back(formOrder);
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, , , %s (%d), %d %d",
                GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                m_pPlayer->GetID(), "Support Formation",
                GameCore::Definitions::GetUnitDefinitions().At(
                    static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                unit->GetID(), bestPlot->GetX(), bestPlot->GetY());
        }
    }
    ExecuteCurrentMoves();
}

} // namespace GameCore::AI
