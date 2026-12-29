#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityTourismImprovementsEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c2bc0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityTourismImprovementsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CityTourismImprovementData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1918, 0x33, 0) CityTourismImprovementData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c2cb0
bool AdjustCityTourismImprovementsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (analysis.City && analysis.Player) {
        const auto* data = static_cast<const CityTourismImprovementData*>(baseData);
        FixedPoint tourism{0};
        tourism += FixedPoint{analysis.City->GetCulture().GetTourismFromImprovements() + data->m_amount};
        const auto income = ValueManager::NormalizePseudoYields(
            tourism, GameCore::PSEUDOYIELD_TOURISM, analysis.Player, static_cast<PlayerTypes>(-1));
        const auto value = ValueManager::DiscountTimedIncomeStream(
            income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += value.AsInt();
    }
    return true;
}

} // namespace GameCore::AI
