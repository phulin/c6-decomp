#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustAlliancePlayerStrengthEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20dbdb0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustAlliancePlayerStrengthEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8773, 0x33, 0) AllianceStrengthData;
    data->m_Amount = amount;
    return data;
}

} // namespace GameCore::AI
