#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustNumberStolenTechsEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d91d0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustNumberStolenTechsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8031, 0x33, 0) SpyBonusData;
    data->m_Amount = amount;
    return data;
}

} // namespace GameCore::AI
