#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustGrievanceGenerationEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c8330
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustGrievanceGenerationEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3487, 0x33, 0) GrievanceData;
    data->m_amount = amount;
    return data;
}

} // namespace GameCore::AI
