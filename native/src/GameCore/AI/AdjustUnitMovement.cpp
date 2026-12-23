#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustUnitMovement.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ce3b0
GameEffectAnalysis::AnalysisData* AdjustUnitMovement::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5022, 0x33, 0) MoveData;
    data->m_amount = processor.GetNumericValue("Amount", 0).AsInt();
    return data;
}

} // namespace GameCore::AI
