#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityFreePowerEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityFreePowerEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c0c50
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityFreePowerEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    FreePowerData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1330, 0x33, 0) FreePowerData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c0d40
bool AdjustCityFreePowerEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    if (analysis.City) {
        const auto value = ValueManager::PowerValue(*analysis.Player, *analysis.City,
            static_cast<const FreePowerData*>(baseData)->m_amount, FixedPoint{analysis.DiscountRate},
            analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += unsigned(value.AsInt());
        return true;
    }
    return true;
}

} // namespace GameCore::AI
