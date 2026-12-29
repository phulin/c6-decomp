#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Utilities_FixedPointBufferVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "au/GameCore/AI/TradeKnowledge.cpp.h"

// XP2 has the archived player ID accessor before it emits GetID.
template const GameCore::PlayerTypes& FAutoVariable<GameCore::PlayerTypes,GameCore::Player::Instance>::get() const;

namespace GameCore::AI {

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

    for (const auto& city : player->GetCities().GetList()) {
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
    }
}

} // namespace GameCore::AI
