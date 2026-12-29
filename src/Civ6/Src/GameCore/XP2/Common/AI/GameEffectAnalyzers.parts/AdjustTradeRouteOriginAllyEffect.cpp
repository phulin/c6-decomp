#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustTradeRouteOriginAllyEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d9b90
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustTradeRouteOriginAllyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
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

// Linux XP2 RVA 0x20d9cc0
bool AdjustTradeRouteOriginAllyEffect::Analyze(
    GameModifierAnalysis & analysis,
    const GameEffectAnalysis::AnalysisData * baseData,
    AiMapChanges &) const {
    if (!baseData) return false;
    const auto * data = static_cast<const TradeData *>(baseData);
    if (analysis.Player &&
        (analysis.Yield == static_cast<YieldTypes>(-1) || analysis.Yield == data->m_Yield)) {
        const auto & tradeManager = GameCore::Trade::Manager::Get();
        for (const GameCore::City::Instance & city : analysis.Player->GetCities()) {
            tradeManager.IterateOutgoingRoutes(city.GetComponentID(),
                // Linux XP2 RVA 0x20dd1d0
                [&analysis, &data](const GameCore::Trade::Route & route) {
                    const auto * destinationCity =
                        GameCore::City::CManager::GetCity(route.GetDestinationCity());
                    const auto owner = destinationCity->GetOwner();
                    if (owner == analysis.Player->GetID()) return;
                    if (!analysis.Player->GetDiplomacy().HasAllied(owner)) return;
                    const auto value = GameCore::AI::ValueManager::DiscountTimedIncomeStream(
                        GameCore::AI::ValueManager::NormalizeYields(
                            GameCore::FixedPoint{data->m_amount}, data->m_Yield, analysis.Player),
                        GameCore::FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
                    analysis.ExpectedBonusValue += value.AsInt();
                });
        }
    }
    return true;
}

} // namespace GameCore::AI
