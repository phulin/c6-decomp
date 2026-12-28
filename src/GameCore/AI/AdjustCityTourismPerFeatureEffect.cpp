#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityTourismPerFeatureEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityTourismPerFeatureEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c3090
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityTourismPerFeatureEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CityTourismFeatureData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1995, 0x33, 0) CityTourismFeatureData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c3180
bool AdjustCityTourismPerFeatureEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const CityTourismFeatureData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;

    int iNumFeatures = 0;
    const int iNumPlotsAroundCity = City::CityHexspace::GetNumPlots();
    for (int iI = 0; iI < iNumPlotsAroundCity; ++iI) {
        const Map::Plot::Instance* pPlot =
            City::CityHexspace::GetPlotFromCityIndex(analysis.City, iI);
        if (pPlot && pPlot->GetFeatureType() != FeatureTypes::NO_FEATURE) ++iNumFeatures;
    }

    FixedPoint extraTourism{0};
    extraTourism += FixedPoint{iNumFeatures + data->m_Amount};
    const FixedPoint tourismBonus = ValueManager::NormalizePseudoYields(
        extraTourism, GameCore::PSEUDOYIELD_TOURISM, analysis.Player, static_cast<PlayerTypes>(-1));
    const FixedPoint discounted = ValueManager::DiscountTimedIncomeStream(
        tourismBonus, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += discounted.AsInt();
    return true;
}

} // namespace GameCore::AI
