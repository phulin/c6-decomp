#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustParadropEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cec00
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustParadropEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5144, 0x33, 0) ParadropData;
    data->m_paradrop = processor.GetBooleanValue("CanDrop", false);
    return data;
}

} // namespace GameCore::AI
