#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustAllianceYieldFromReligionEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20dc5e0
GameEffectAnalysis::AnalysisData* AdjustAllianceYieldFromReligionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    AllianceYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const float amount = processor.GetNumericValue("Amount", 0).AsFloat();
    if (amount != 0.0f) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8920, 0x33, 0) AllianceYieldData;
        data->m_Amount = amount;
    }
    return data;
}

} // namespace GameCore::AI
