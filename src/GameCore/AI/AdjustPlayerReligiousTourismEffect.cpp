#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustPlayerReligiousTourismEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "au/GameCore/AI/AdjustPlayerReligiousTourismEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9ed0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPlayerReligiousTourismEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TourismData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool value = processor.GetBooleanValue("Enable", false);
    if (!value) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3854, 0x33, 0) TourismData;
    data->m_enable = value;
    return data;
}

// Linux XP2 RVA 0x20c9fa0
bool AdjustPlayerReligiousTourismEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;

    int religiousTourism = 0;
    for (const GameCore::City::Instance& city : analysis.Player->GetCities()) {
        religiousTourism += city.GetCulture().GetReligiousTourism();
    }

    const FixedPoint income = ValueManager::NormalizePseudoYields(
        FixedPoint{float(religiousTourism) * 0.5f}, GameCore::PSEUDOYIELD_TOURISM,
        analysis.Player, static_cast<PlayerTypes>(-1));
    const FixedPoint discounted = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += discounted.AsInt();
    return true;
}

} // namespace GameCore::AI
