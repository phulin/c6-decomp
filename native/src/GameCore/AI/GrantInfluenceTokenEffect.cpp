#include "Platform/Memory.hpp"
#include "GameCore/AI/GrantInfluenceTokenEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d54f0
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantInfluenceTokenEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6953, 0x33, 0) GrantInfluenceTokenData;
    data->m_amount = amount;
    return data;
}

} // namespace GameCore::AI
