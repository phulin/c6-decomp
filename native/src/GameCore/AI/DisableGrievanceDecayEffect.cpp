#include "Platform/Memory.hpp"
#include "GameCore/AI/DisableGrievanceDecayEffect.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d17f0
GameCore::AI::GameEffectAnalysis::AnalysisData * DisableGrievanceDecayEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    if (!processor.GetBooleanValue("Disable", false)) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5870, 0x33, 0) GrievanceDecayData;
    data->m_disable = true;
    return data;
}

} // namespace GameCore::AI
