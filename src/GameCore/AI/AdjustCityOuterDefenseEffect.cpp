#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityOuterDefenseEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityOuterDefenseEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1720
GameEffectAnalysis::AnalysisData* AdjustCityOuterDefenseEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    OuterDefenseData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5214, 0x33, 0) OuterDefenseData;
        data->m_multiplier = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c1810
bool AdjustCityOuterDefenseEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (analysis.City && analysis.City->GetDistrict().HasWalls()) {
        analysis.ExpectedBonusValue += static_cast<const OuterDefenseData*>(baseData)->m_multiplier;
    }
    return true;
}

} // namespace GameCore::AI
