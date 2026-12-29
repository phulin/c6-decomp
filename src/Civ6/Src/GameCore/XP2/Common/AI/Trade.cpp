#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }

namespace GameCore::AI::Trade {

class TradeAiRecruiter : public GameCore::AI::Control::UnitEvaluator {
public:
    // XP2 declaration 0x21b6ff0
    virtual bool ChooseUnitsFrom(::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & availableUnits);
};

} // namespace GameCore::AI::Trade

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Utilities_FixedPointBufferVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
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
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include <algorithm>
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.h"

namespace GameCore::AI::Trade {
inline bool TradeAiRecruiter::ChooseUnitsFrom(
    ::Types::Vector<GameCore::Unit::Instance *,
                    ::Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    // XP2 backs up before erase so the loop increment revisits the shifted unit.
    // Removing the first entry temporarily forms an iterator before begin().
    for (auto it = availableUnits.begin(); it != availableUnits.end(); ++it) {
        const GameCore::Definition::Unit * const & unitDef =
            GameCore::Definitions::GetUnitDefinitions().At(
                static_cast<uint32_t>((*it)->GetType()));

        if (!unitDef->IsMakeTradeRoute() || (*it)->GetTrade().IsOnActiveRoute()) {
            auto cur = it;
            --it;
            availableUnits.erase(cur);
        }
    }

    return availableUnits.size() != 0;
}
}

namespace Serialization {

// Linux XP2 RVA 0x21b4620
OStream& operator<<(OStream& stream, const GameCore::AI::Trade::City& value) {
    const int version = 3;
    stream << version;
    stream << value.m_city->GetComponentID();
    stream << value.m_curTradeRoutes;
    stream << value.m_curTradeUnits;
    stream << value.m_tradeConnectedCities;
    stream << value.m_knownFailedConnections;
    return stream;
}

// Linux XP2 RVA 0x21b46a0
IStream& operator>>(IStream& stream, GameCore::AI::Trade::City& value) {
    int version;
    stream >> version;
    GameCore::Player::CityID city;
    stream >> city;
    value.m_city = GameCore::City::CManager::EditCity(city);
    stream >> value.m_curTradeRoutes;
    stream >> value.m_curTradeUnits;
    if (version <= 2) {
        decltype(value.m_knownFailedConnections) connectedCities;
        stream >> connectedCities;
    } else {
        stream >> value.m_tradeConnectedCities;
    }
    ReadVersioned(stream, value.m_knownFailedConnections, version, 2, value.m_knownFailedConnections);
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace Serialization {

// Linux XP2 RVA 0x21b4770
OStream& operator<<(OStream& stream, const GameCore::AI::Trade::Player& value) {
    const int version = 3;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_controlId;
    stream << value.m_bestTechDrivenRoad;
    stream << value.m_turnsSinceRailroadTree;
    return stream;
}

// Linux XP2 RVA 0x21b47e0
IStream& operator>>(IStream& stream, GameCore::AI::Trade::Player& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player;
    EnumFromStream(stream, player);
    value.m_player = &GameCore::Context::Globals::GetPlayer(player);
    stream >> value.m_controlId;
    ReadVersioned(stream, value.m_bestTechDrivenRoad, version, 2, GameCore::RouteTypes(-1));
    ReadVersioned(stream, value.m_turnsSinceRailroadTree, version, 3, -1);
    value.m_Initialized = true;
    return stream;
}

} // namespace Serialization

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

// Linux XP2 RVA 0x21b49d0
City::City()
    : m_city(nullptr), m_curTradeRoutes(0), m_curTradeUnits(0) {}

// Linux XP2 RVA 0x21b4a30
void City::Initialize(GameCore::City::Instance * city) { this->m_city = city; }

// Linux XP2 RVA 0x21b4a40
void City::Update() {
    const GameCore::Player::Instance & owningPlayer =
        GameCore::Context::Globals::GetPlayer(m_city->GetOwner());
    const auto & cityKnowedge = owningPlayer.GetTargets().GetKnowledgeBase().GetKnownCities();
    const auto & cityLocation = m_city->GetLocation();
    const auto & visibility = owningPlayer.GetVisibility();
    const bool checkAllCities = m_tradeConnectedCities.size() == 0;
    const int RAILROAD_PLACEMENT_VALUE = 5;
    int checkedPaths = 0;
    const GameCore::Trade::Manager & tradeManager = GameCore::Trade::Manager::Get();

    for (const auto & knownCity : cityKnowedge) {
        auto it = std::find_if(m_tradeConnectedCities.begin(), m_tradeConnectedCities.end(),
            [knownCity](const CityTradeConnection & connection) {
                return connection.TradeCity == knownCity.GetId();
            });
        auto knownFailure = std::find(m_knownFailedConnections.begin(), m_knownFailedConnections.end(),
                                      knownCity.GetId());
        if (m_knownFailedConnections.end() != knownFailure) continue;

        if (it == m_tradeConnectedCities.end()) {
            const GameCore::City::Instance * const otherCity =
                GameCore::City::CManager::GetCity(knownCity.GetId());
            if (otherCity == m_city) continue;
            if (!otherCity) {
                m_tradeConnectedCities.erase(
                    std::remove_if(m_tradeConnectedCities.begin(), m_tradeConnectedCities.end(),
                        [knownCity](const CityTradeConnection & connection) {
                            return connection.TradeCity == knownCity.GetId();
                        }),
                    m_tradeConnectedCities.end());
                continue;
            }
            if (!visibility.IsRevealed(otherCity->GetLocation())) continue;
            if (!checkAllCities && checkedPaths++ > PATH_CHECKS_PER_TURN - 1) continue;

            if (GameCore::Trade::Movement::TestPath(
                    owningPlayer.GetID(), cityLocation, otherCity->GetLocation(), 1, nullptr)) {
                m_tradeConnectedCities.push_back(CityTradeConnection(knownCity.GetId()));
            } else {
                m_knownFailedConnections.push_back(knownCity.GetId());
            }
        } else {
            if (knownCity.GetOwner() == m_city->GetOwner()
                && knownCity.GetId() != m_city->GetComponentID() && !it->RailConnection) {
                if (tradeManager.BestPathConnectingValue(m_city->GetComponentID(), knownCity.GetId()) >=
                    RAILROAD_PLACEMENT_VALUE) {
                    it->RailConnection = true;
                    it->RailValue = 0;
                } else {
                    const int population = std::max(m_city->GetPopulation(), knownCity.GetPopulation());
                    it->RailValue = int(unsigned(population) * 100);
                }
            }
        }
    }

    if (checkedPaths == 0) m_knownFailedConnections.clear();
}

// Linux XP2 RVA 0x21b4fa0
bool City::HasTradePathTo(const GameCore::Player::CityID & city) const {
    return std::find_if(m_tradeConnectedCities.begin(), m_tradeConnectedCities.end(),
        // Linux XP2 RVA 0x21b5f20
        [city](const CityTradeConnection& connection) { return connection.TradeCity == city; })
        != m_tradeConnectedCities.end();
}

// Linux XP2 RVA 0x21b5020
void City::StartTradeRouteFrom(const GameCore::Player::CityID & origin, const GameCore::Player::CityID &) {
    if (origin == m_city->GetComponentID()) m_curTradeRoutes = int(unsigned(m_curTradeRoutes) + 1);
}

// Linux XP2 RVA 0x21b5060
void City::EndTradeRouteFrom(const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Player::CityID cityID) {
    if (m_city && m_city->GetComponentID() == cityID) m_curTradeRoutes = int(unsigned(m_curTradeRoutes) - 1);
}

// Linux XP2 RVA 0x21b48e0
AutoVariableString City::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("Trade Routes: %i, Cities: ", m_curTradeRoutes);
    return AutoVariableString("");
}

} // namespace GameCore::AI::Trade

// Linux XP2 RVA 0x21b4890
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Trade::City & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI::Trade {
City::~City() = default;
}

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x21b4580
OStream& operator<<(OStream& stream, const GameCore::AI::Trade::CityTradeConnection& value) {
    const int version = 1;
    stream << version;
    stream << value.TradeCity;
    stream << value.RailConnection;
    stream << value.RailValue;
    return stream;
}

// Linux XP2 RVA 0x21b45d0
IStream& operator>>(IStream& stream, GameCore::AI::Trade::CityTradeConnection& value) {
    int version;
    stream >> version;
    stream >> value.TradeCity;
    stream >> value.RailConnection;
    stream >> value.RailValue;
    return stream;
}

} // namespace Serialization

namespace GameCore::AI::Trade {

// Linux XP2 RVA 0x21b49b0
AutoVariableString Player::toString() const {
    AutoVariableString text("");
    return text;
}

} // namespace GameCore::AI::Trade
