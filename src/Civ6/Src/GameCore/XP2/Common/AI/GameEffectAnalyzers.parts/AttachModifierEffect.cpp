#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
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
            928, 0x33, 0) ModifierData;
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
