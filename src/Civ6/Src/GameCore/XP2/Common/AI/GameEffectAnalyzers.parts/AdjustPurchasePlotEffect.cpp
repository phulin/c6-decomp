#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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
