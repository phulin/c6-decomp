#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustPurchasePlotEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustPurchasePlotEffect.cpp.h"
#include <cmath>

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d6a60
GameEffectAnalysis::AnalysisData* AdjustPurchasePlotEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    PurchasePlotData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6694, 0x33, 0) PurchasePlotData;
        data->m_multiplier = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d6b50
bool AdjustPurchasePlotEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;

    analysis.Yield = GameCore::YIELD_GOLD;
    if (analysis.City) {
        if (analysis.City->GetCityBuildAI().GetBestPlotToBuy().IsValid()) {
            const int baseCost = analysis.City->GetGold().GetPlotPurchaseCost(
                analysis.City->GetCityBuildAI().GetBestPlotToBuy(), false);
            const auto earning = analysis.Player->GetTreasury().GetGoldYield();
            if (earning.AsInt() > 0) {
                const int turnsToEarnPlot = baseCost / earning.AsInt();
                const float discount = std::pow(
                    1.0f + analysis.DiscountRate, static_cast<float>(turnsToEarnPlot));
                if (discount != 0.0f) {
                    analysis.ExpectedBonusValue +=
                        static_cast<int>(static_cast<float>(baseCost) / discount);
                }
            }
        }
    }
    return true;
}

} // namespace GameCore::AI
