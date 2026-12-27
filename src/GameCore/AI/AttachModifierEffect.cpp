#include "Platform/Memory.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/AI/AttachModifierEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/AI/GameEffectAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GlobalAi.inl"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameEffects/ArgumentProcessor.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/AI/AttachModifierEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bd430
GameEffectAnalysis::AnalysisData* AttachModifierEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    ModifierData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto id = processor.GetStringValue("ModifierId", nullptr);
    if (!id.empty()) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            355, 0x33, 0) ModifierData;
        const auto definition = Context::Globals::GetGame()->GetGameEffects()
            ->GetModifierSystem().GetModifierDefinition(id);
        if (definition) {
            Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer().InitializeModifierAnalysis(
                definition, data->m_subModifier);
        }
    }
    return data;
}

// Linux XP2 RVA 0x20bd5d0
bool AttachModifierEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const {
    if (!baseData) return false;
    const auto* data = static_cast<const ModifierData*>(baseData);
    GameModifierAnalysis newModifierAnalysis(analysis);
    if (Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer()
            .AnalyzeModifier(newModifierAnalysis, data->m_subModifier, changes)) {
        analysis.ExpectedBonusValue = newModifierAnalysis.ExpectedBonusValue;
        return true;
    }
    return false;
}

} // namespace GameCore::AI
