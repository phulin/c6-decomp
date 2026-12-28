#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustDiplomacyEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDiplomacyEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c4f20
GameEffectAnalysis::AnalysisData* AdjustDiplomacyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    DiplomacyData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            2601, 0x33, 0) DiplomacyData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c5010
bool AdjustDiplomacyEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

} // namespace GameCore::AI
