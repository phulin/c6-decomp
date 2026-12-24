#include "GameCore/AI/CivKnowledge.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/Player/Cities.inl"
#include "Types/Vector.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/City/Instance.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "GameCore/AI/TradeKnowledge.hpp"
#include "FixedPointT.inl"
#include "Types/BufferVector.inl"
#include "AutoVariableString.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/FixedPointBufferVector.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fffc90
TradeKnowledge::TradeKnowledge()
    : m_owner{-1} {}

// Linux XP2 RVA 0x1fffcc0
void TradeKnowledge::Initialize(GameCore::PlayerTypes player) {
    m_owner = player;
}

// Linux XP2 RVA 0x1fffcd0
void TradeKnowledge::Uninitialize() {
    m_owner = PlayerTypes{-1};
}

// Linux XP2 RVA 0x1fffce0
void TradeKnowledge::IncrementTurn() {
    CalculateBestTradeRouteValue();
}

// Linux XP2 RVA 0x2000340
void TradeKnowledge::DoTurnActivate() {
    CalculateBestTradeRouteValue();
}

// Linux XP2 RVA 0x2000350
void TradeKnowledge::Reset() {
    m_bestTradeCity.Clear();
}

// Linux XP2 RVA 0x2004750
const GameCore::AI::CityTradeInfo & TradeKnowledge::GetBestTradeCity() const {
    return m_bestTradeCity;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x1fffcb0
TradeKnowledge::~TradeKnowledge() = default;

// Linux XP2 RVA 0x1fffcf0
void TradeKnowledge::CalculateBestTradeRouteValue() {
    m_bestTradeCity.Clear();
    const GameCore::Player::Instance* player = GameCore::Player::Manager::GetInstance().GetValidPlayer(m_owner);
    if (!player) return;

    uint uiYieldCount = GameCore::Definitions::GetYieldDefinitions().GetCount();
    GameCore::FixedPointBufferVector aTradeRouteOriginYields(
        static_cast<GameCore::FixedPoint*>(
            __builtin_alloca(sizeof(GameCore::FixedPoint) * uiYieldCount)),
        uiYieldCount);
    GameCore::FixedPointBufferVector aTradeRouteDestinationYields(
        static_cast<GameCore::FixedPoint*>(
            __builtin_alloca(sizeof(GameCore::FixedPoint) * uiYieldCount)),
        uiYieldCount);
    GameCore::AI::CityTradeInfo kTemp;

    const auto& cities = player->GetCities().GetList();
    auto cityIt = cities.begin();
    const auto cityEnd = cities.end();
    if (cityIt != cityEnd) {
        do {
            const auto& city = *cityIt;
            const auto& cityTrade = city.GetCityBuildAI().GetTrade();
            for (const auto& cityKnowledge : player->GetTargets().GetKnowledgeBase().GetKnownCities()) {
                if (!cityTrade.HasTradePathTo(cityKnowledge.GetId())) continue;

                kTemp.Clear();
                GameCore::FixedPoint xValue{0};
                GameCore::FixedPoint xHighestOriginValue{0};
                GameCore::FixedPoint xHighestDestinationValue{0};
                if (cityKnowledge.GetOwner() != player->GetID() &&
                    !player->IsAtWarWith(cityKnowledge.GetOwner())) {
                    GameCore::Rules::Economic::Get().CalculateTradeRouteOriginYields(
                        city.GetComponentID(), cityKnowledge.GetId(), &aTradeRouteOriginYields,
                        static_cast<GameCore::ResourceTypes>(-1), true);

                    for (const auto& yield : GameCore::Definitions::GetYieldDefinitions()) {
                        const auto yieldType = static_cast<GameCore::YieldTypes>(yield->GetCollectionIndex());
                        xValue = GameCore::AI::ValueManager::NormalizeYields(
                            aTradeRouteOriginYields[static_cast<size_t>(yieldType)], yieldType, player);
                        kTemp.m_kTradeYieldValuesForOriginCity[static_cast<unsigned int>(yieldType)] = xValue;
                        kTemp.m_xTotalValue += xValue;
                        if (xValue >= xHighestOriginValue) {
                            xHighestOriginValue = xValue;
                            kTemp.m_eBestYieldForOriginCity = yieldType;
                        }
                    }
                } else if (cityKnowledge.GetOwner() == player->GetID()) {
                    GameCore::Rules::Economic::Get().CalculateTradeRouteOriginYields(
                        city.GetComponentID(), cityKnowledge.GetId(), &aTradeRouteOriginYields,
                        static_cast<GameCore::ResourceTypes>(-1), true);
                    GameCore::Rules::Economic::Get().CalculateTradeRouteDestinationYields(
                        city.GetComponentID(), cityKnowledge.GetId(), &aTradeRouteDestinationYields,
                        static_cast<GameCore::ResourceTypes>(-1), true);

                    for (const auto& yield : GameCore::Definitions::GetYieldDefinitions()) {
                        const auto yieldType = static_cast<GameCore::YieldTypes>(yield->GetCollectionIndex());
                        xValue = GameCore::AI::ValueManager::NormalizeYields(
                            aTradeRouteOriginYields[static_cast<size_t>(yieldType)], yieldType, player);
                        kTemp.m_kTradeYieldValuesForOriginCity[static_cast<unsigned int>(yieldType)] = xValue;
                        kTemp.m_xTotalValue += xValue;
                        if (xValue >= xHighestOriginValue) {
                            xHighestOriginValue = xValue;
                            kTemp.m_eBestYieldForOriginCity = yieldType;
                        }

                        xValue = GameCore::AI::ValueManager::NormalizeYields(
                            aTradeRouteDestinationYields[static_cast<size_t>(yieldType)], yieldType, player);
                        kTemp.m_kTradeYieldValuesForDestinationCity[static_cast<unsigned int>(yieldType)] = xValue;
                        kTemp.m_xTotalValue += xValue;
                        if (xValue >= xHighestDestinationValue) {
                            xHighestDestinationValue = xValue;
                            kTemp.m_eBestYieldForDestinationCity = yieldType;
                        }
                    }
                }

                if (m_bestTradeCity.m_xTotalValue < kTemp.m_xTotalValue)
                    m_bestTradeCity = std::move(kTemp);
            }
            ++cityIt;
        } while (cityIt != cityEnd);
    }
}

} // namespace GameCore::AI
