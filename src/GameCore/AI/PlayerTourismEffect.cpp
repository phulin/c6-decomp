#include "Platform/Memory.hpp"
#include "GameCore/AI/PlayerTourismEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/PlayerTourismEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20caf70
GameEffectAnalysis::AnalysisData* PlayerTourismEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    TourismData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4162, 0x33, 0) TourismData;
        data->m_amount = float(amount) * 0.01f;
    }
    return data;
}

// Linux XP2 RVA 0x20cb0b0
bool PlayerTourismEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const TourismData*>(baseData);
    if (!analysis.Player) return true;

    int currentCultureGeneration = 0;
    for (const GameCore::City::Instance& city : analysis.Player->GetCities()) {
        currentCultureGeneration += city.GetCulture().GetTourism();
    }

    const FixedPoint discounted = ValueManager::DiscountTimedIncomeStream(
        ValueManager::NormalizePseudoYields(
            data->m_amount * FixedPoint{currentCultureGeneration},
            PSEUDOYIELD_TOURISM, analysis.Player, static_cast<PlayerTypes>(-1)),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += discounted.AsInt();
    return true;
}

} // namespace GameCore::AI
