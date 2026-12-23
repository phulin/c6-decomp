#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustPlayerWarWearinessModEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20db8c0
GameEffectAnalysis::AnalysisData* AdjustPlayerWarWearinessModEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool enemy = processor.GetBooleanValue("Enemy", false);
    const bool domestic = processor.GetBooleanValue("Domestic", false);
    const bool overall = processor.GetBooleanValue("Overall", false);
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!(enemy || domestic || overall) || !amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8695, 0x33, 0) WarWearinessData;
    data->m_Amount = amount;
    data->m_Halved = !overall && (enemy != domestic);
    return data;
}

} // namespace GameCore::AI
