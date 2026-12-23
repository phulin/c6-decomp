#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustAllianceTourismEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20dc3a0
GameEffectAnalysis::AnalysisData* AdjustAllianceTourismEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    AllianceTourismData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const float amount = processor.GetNumericValue("Amount", 0).AsFloat();
    if (amount != 0.0f) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8885, 0x33, 0) AllianceTourismData;
        data->m_Amount = amount;
    }
    return data;
}

} // namespace GameCore::AI
