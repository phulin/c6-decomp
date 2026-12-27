#include "GameCore/ParentPtr.inl"
#include "Types/Vector.inl"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityTradeYieldPerDestStrategicInternational.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityTradeYieldPerDestStrategicInternational.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d83d0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityTradeYieldPerDestStrategicInternational::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CityTradeYieldChangeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7757, 0x33, 0) CityTradeYieldChangeData;
    data->m_Amount = amount;
    data->m_YieldType = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20d8500
bool AdjustCityTradeYieldPerDestStrategicInternational::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const CityTradeYieldChangeData*>(baseData);
    if (analysis.City &&
        (analysis.Yield == static_cast<YieldTypes>(-1) || analysis.Yield == data->m_YieldType)) {
        GameCore::City::Trade CityTrade = analysis.City->GetTrade();
        CityTrade.IterateOutgoingRoutes(std::function<void(const GameCore::Trade::Route&)>(
            // Linux XP2 RVA 0x20dce50
            [&data, &analysis](const GameCore::Trade::Route& route) {
                const GameCore::Player::CityID cityID = route.GetDestinationCity();
                const GameCore::City::Instance* DestCity = GameCore::City::CManager::GetCity(cityID);
                const int numResources = DestCity->GetResources().CountLocalResources(
                    GameCore::ResourceClassTypes::RESOURCECLASS_STRATEGIC);
                const GameCore::FixedPoint value = GameCore::AI::ValueManager::NormalizeYields(
                    GameCore::FixedPoint{numResources * data->m_Amount}, data->m_YieldType, analysis.Player);
                analysis.ExpectedBonusValue += GameCore::AI::ValueManager::DiscountTimedIncomeStream(
                    value, GameCore::FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon).AsInt();
            }));
    }
    return true;
}

} // namespace GameCore::AI
