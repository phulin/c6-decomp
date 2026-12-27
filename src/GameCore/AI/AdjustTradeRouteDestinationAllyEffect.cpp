#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustTradeRouteDestinationAllyEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustTradeRouteDestinationAllyEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d9920
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustTradeRouteDestinationAllyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TradeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8148, 0x33, 0) TradeData;
    data->m_amount = amount;
    data->m_Yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20d9a50
bool AdjustTradeRouteDestinationAllyEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const TradeData*>(baseData);
    if (analysis.Player &&
        (analysis.Yield == static_cast<YieldTypes>(-1) || analysis.Yield == data->m_Yield)) {
        const auto& tradeManager = GameCore::Trade::Manager::Get();
        for (const GameCore::City::Instance& city : analysis.Player->GetCities()) {
            tradeManager.IterateIncomingRoutes(city.GetComponentID(),
                // Linux XP2 RVA 0x20dd000
                [&analysis, &data](const GameCore::Trade::Route& route) {
                    const auto* originCity = GameCore::City::CManager::GetCity(route.GetOriginCity());
                    const auto originOwner = originCity->GetOwner();
                    if (originOwner == analysis.Player->GetID()) return;
                    if (!analysis.Player->GetDiplomacy().HasAllied(originOwner)) return;
                    const auto value = ValueManager::DiscountTimedIncomeStream(
                        ValueManager::NormalizeYields(
                            FixedPoint{data->m_amount}, data->m_Yield, analysis.Player),
                        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
                    analysis.ExpectedBonusValue += value.AsInt();
                });
        }
    }
    return true;
}

} // namespace GameCore::AI
