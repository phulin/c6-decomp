#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustSpaceRaceProductionEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cc220
GameEffectAnalysis::AnalysisData* AdjustSpaceRaceProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4448, 0x33, 0) AdjustSpaceRaceData;
    data->m_amount = float(amount) * 0.01f;
    return data;
}

} // namespace GameCore::AI
