#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource_XP1.parts/DiplomaticVisibilitySource_XP1.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.parts/DiplomaticVisibilitySource.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"

#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/TradeAiRecruiter.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Utilities_FixedPointBufferVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "au/GameCore/AI/Trade/Player.cpp.h"

#include <algorithm>

namespace GameCore::AI {
extern AiEvent AI_EVENT_NEEDS_RAILROAD;
extern GameCore::RouteTypes ROUTE_RAILROAD;
}

namespace GameCore::AI::Trade {

// Linux XP2 RVA 0x21b50b0
Player::Player() {
    m_Initialized = false;
    m_player = nullptr;
    m_controlId = UINT32_MAX;
    m_turnsSinceRailroadTree = -1;
    m_bestTechDrivenRoad = static_cast<RouteTypes>(-1);
}

// Linux XP2 RVA 0x21b50e0
bool Player::Initialize(GameCore::Player::Instance * player, GameCore::IDType econControlId) {
    if (!m_Initialized) {
        m_player = player;
        m_controlId = econControlId;
        m_turnsSinceRailroadTree = -1;
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x21b5100
void Player::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    m_player = nullptr;
    m_controlId = UINT32_MAX;
}

// Linux XP2 RVA 0x21b5120
void Player::AddNewTradeUnit(GameCore::Unit::Instance * unit) {
    const auto* unitDef = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<uint32_t>(unit->GetType()));
    if (!unitDef) return;
    if (!unitDef->IsMakeTradeRoute()) return;
    unit->SetAiController(m_controlId);
    unit->GetMovesRemaining() > GameCore::FixedPoint(0);
}

// Linux XP2 RVA 0x21b51b0
void Player::ManageTradeRoutes(GameCore::AI::Economic*) {
    if (m_player->IsHuman()) return;

    GameCore::IdList tradeUnits;
    {
        GameCore::AI::Trade::TradeAiRecruiter evaluator;
        m_player->GetAiControlManager().RecruitUnits(
            GameCore::AI::Control::ControlPriority::CP_LOW_PRIORITY, m_controlId, &evaluator, 0, false);
        m_player->GetAiControlManager().GetMyUnits(m_controlId, tradeUnits);
    }

    int bonusVisLevels = 0;
    const auto& visSourcesXP1 = GameCore::Definitions::GetDiplomaticVisibilitySource_XP1Definitions();
    const auto& visSources = GameCore::Definitions::GetDiplomaticVisibilitySourceDefinitions();
    for (const auto& source : visSources) {
        const auto* visSourceXP1 = visSourcesXP1.Find(source->GetTypeHash());
        if (!visSourceXP1) continue;
        if (!visSourceXP1->GetTradePostTraitReference()) continue;
        GameCore::DiplomaticVisibilitySources sourceType =
            static_cast<GameCore::DiplomaticVisibilitySources>(source->GetCollectionIndex());
        auto visibilityList = m_player->GetDiplomacy().GetDynamicVisibility(sourceType);
        for (const GameCore::Player::DiploVisibilityAddition& visibilitySource : visibilityList)
            bonusVisLevels += visibilitySource.m_iAmount;
    }

    GameCore::Trade::Manager& tradeManager = GameCore::Trade::Manager::Edit();
    struct TradeRanking {
        GameCore::Player::CityID CityId;
        GameCore::FixedPoint Value;

        // Linux XP2 RVA 0x21b5dd0
        TradeRanking(GameCore::Player::CityID city, GameCore::FixedPoint value) : CityId(city), Value(value) {}
        // Linux XP2 RVA 0x21b60e0
        TradeRanking(TradeRanking&&) = default;
        // Linux XP2 RVA 0x21b6740
        TradeRanking& operator=(TradeRanking&&) = default;
        // Linux XP2 RVA 0x21b6900
        TradeRanking(const TradeRanking&) = default;
        // Linux XP2 RVA 0x21b6930
        TradeRanking& operator=(const TradeRanking&) = default;
    };

    for (unsigned int unitId : tradeUnits) {
        GameCore::Unit::Instance* unit = m_player->GetUnits().Find(unitId);
        if (!unit || unit->IsDelayedDeath()) continue;
        const GameCore::City::Instance* unitCity = GameCore::City::CManager::GetCityAt(unit->GetLocation());
        if (!unitCity || unit->GetTrade().IsOnActiveRoute()) continue;

        const GameCore::AI::Trade::City& cityTrade = unitCity->GetCityBuildAI().GetTrade();
        ::Types::Vector<TradeRanking, ::Types::LinearAlloc::Default<1, 0> > tradeRankings;
        const auto& knowledge = m_player->GetTargets().GetKnowledgeBase();
        tradeRankings.reserve(knowledge.GetKnownCities().size());
        for (const GameCore::AI::CityKnowledge& knownCity : knowledge.GetKnownCities()) {
            if (!cityTrade.HasTradePathTo(knownCity.GetId())) continue;
            if (knownCity.GetOwner() == m_player->GetID()) {
                if (knownCity.GetId() != unitCity->GetComponentID()) {
                    GameCore::FixedPoint tradeRouteYield(0);
                    {
                        uint uiYieldCount = GameCore::Definitions::GetYieldDefinitions().GetCount();
                        auto* originStorage = static_cast<GameCore::FixedPoint *>(
                            __builtin_alloca(sizeof(GameCore::FixedPoint) * uiYieldCount));
                        GameCore::FixedPointBufferVector aTradeRouteOriginYields(originStorage, uiYieldCount);
                        GameCore::Rules::Economic::Get().CalculateTradeRouteOriginYields(
                            unitCity->GetComponentID(), knownCity.GetId(), &aTradeRouteOriginYields,
                            static_cast<GameCore::ResourceTypes>(-1), false);
                        auto* destinationStorage = static_cast<GameCore::FixedPoint *>(
                            __builtin_alloca(sizeof(GameCore::FixedPoint) * uiYieldCount));
                        GameCore::FixedPointBufferVector aTradeRouteDestinationYields(destinationStorage, uiYieldCount);
                        GameCore::Rules::Economic::Get().CalculateTradeRouteDestinationYields(
                            unitCity->GetComponentID(), knownCity.GetId(), &aTradeRouteDestinationYields,
                            static_cast<GameCore::ResourceTypes>(-1), false);
                        for (uint uiYield = 0; uiYield < uiYieldCount; ++uiYield) {
                            const GameCore::YieldTypes yieldType = static_cast<GameCore::YieldTypes>(uiYield);
                            tradeRouteYield += GameCore::AI::ValueManager::NormalizeYields(
                                aTradeRouteOriginYields[static_cast<int>(yieldType)], yieldType, m_player);
                            tradeRouteYield += GameCore::AI::ValueManager::NormalizeYields(
                                aTradeRouteDestinationYields[static_cast<int>(yieldType)], yieldType, m_player);
                        }
                    }
                    if (tradeManager.BestPathConnectingValue(unitCity->GetComponentID(), knownCity.GetId()) == 0) {
                        tradeRouteYield *= GameCore::FixedPoint(3);
                    }
                    tradeRankings.push_back(TradeRanking(knownCity.GetId(), tradeRouteYield));
                }
            } else {
                if (m_player->IsAtWarWith(knownCity.GetOwner())) continue;
                GameCore::FixedPoint tradeRouteYield(0);
                {
                    uint uiYieldCount = GameCore::Definitions::GetYieldDefinitions().GetCount();
                    auto* originStorage = static_cast<GameCore::FixedPoint *>(
                        __builtin_alloca(sizeof(GameCore::FixedPoint) * uiYieldCount));
                    GameCore::FixedPointBufferVector aTradeRouteOriginYields(originStorage, uiYieldCount);
                    GameCore::Rules::Economic::Get().CalculateTradeRouteOriginYields(
                        unitCity->GetComponentID(), knownCity.GetId(), &aTradeRouteOriginYields,
                        static_cast<GameCore::ResourceTypes>(-1), false);
                    for (uint uiYield = 0; uiYield < uiYieldCount; ++uiYield) {
                        const GameCore::YieldTypes yieldType = static_cast<GameCore::YieldTypes>(uiYield);
                        tradeRouteYield += GameCore::AI::ValueManager::NormalizeYields(
                            aTradeRouteOriginYields[static_cast<int>(yieldType)], yieldType, m_player);
                    }
                }
                int bonusMultiplier = 1;
                if (m_player->GetDiplomaticAI().WantsToBefriend(knownCity.GetOwner()))
                    bonusMultiplier += 2;
                if (!m_player->GetTrade().HasTradingPostInOpponentCity(knownCity.GetOwner(), false))
                    bonusMultiplier += 1 + bonusVisLevels;
                tradeRouteYield *= GameCore::FixedPoint(bonusMultiplier);
                tradeRankings.push_back(TradeRanking(knownCity.GetId(), tradeRouteYield));
            }
        }

        ASL::StdLib::Sort::sort(tradeRankings.begin(), tradeRankings.end(),
            // Linux XP2 RVA 0x21b6670
            [](const TradeRanking& lhs, const TradeRanking& rhs) { return lhs.Value > rhs.Value; });
        for (const TradeRanking& ranking : tradeRankings) {
            if (!tradeManager.CanStartRoute(unitCity->GetComponentID(), ranking.CityId, false)) continue;
            GameCore::Unit::Operations::Request request;
            GameCore::ResourceTypes bestResource = static_cast<GameCore::ResourceTypes>(-1);
            GameCore::Unit::Operations::MakeTradeRoute::MakeRequest(
                unitCity->GetLocation(), GameCore::City::CManager::GetCity(ranking.CityId)->GetLocation(),
                bestResource, &request);
            GameCore::Unit::Operations::Manager::Edit().Add(
                unit, request, GameCore::Unit::Operations::USE_REQUEST);
            break;
        }
        unit->SetProcessedTurn(true);
    }

    --m_turnsSinceRailroadTree;
    const int TURNS_BETWEEN_RR_STARTS = 10;
    if (m_bestTechDrivenRoad >= GameCore::AI::ROUTE_RAILROAD && m_turnsSinceRailroadTree < 0) {
        const auto bestCityRoute = [](const GameCore::AI::Trade::City& cityTrade) {
            return std::max_element(cityTrade.begin(), cityTrade.end(),
                // Linux XP2 RVA 0x21b5eb0
                [](const GameCore::AI::Trade::CityTradeConnection& lhs,
                   const GameCore::AI::Trade::CityTradeConnection& rhs) { return lhs.RailValue < rhs.RailValue; });
        };
        GameCore::AI::GameModifierAnalysis treeTrigger;
        for (const GameCore::City::Instance& city : m_player->GetCities()) {
            const GameCore::AI::Trade::City& cityTradeAi = city.GetCityBuildAI().GetTrade();
            const auto bestTrade = bestCityRoute(cityTradeAi);
            if (bestTrade != cityTradeAi.end() && bestTrade->RailValue > GameCore::FixedPoint(treeTrigger.Count)) {
                treeTrigger.Count = bestTrade->RailValue.AsInt();
                treeTrigger.City = &city;
                treeTrigger.CityId = bestTrade->TradeCity;
            }
        }
        if (treeTrigger.Count > 0) {
            m_player->GetSignals().OnAiUnitEvent.Dispatch(GameCore::AI::AI_EVENT_NEEDS_RAILROAD, &treeTrigger);
            m_turnsSinceRailroadTree = GameCore::Rules::Economic::Get().AdjustForGameSpeed(TURNS_BETWEEN_RR_STARTS);
        }
    }
}

// Linux XP2 RVA 0x21b51a0
void Player::UnlockNewRoute(GameCore::RouteTypes route) {
    m_bestTechDrivenRoad = std::max(m_bestTechDrivenRoad, route);
}

} // namespace GameCore::AI::Trade

// Linux XP2 RVA 0x21b4960
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Trade::Player & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI::Trade {

Player::~Player() = default;

} // namespace GameCore::AI::Trade
