#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbility.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbilityModifier.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/AI/GrantAbilityEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d2a50
GameEffectAnalysis::AnalysisData* GrantAbilityEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    AbilityData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex("AbilityType", Definitions::GetUnitAbilityDefinitions(), UINT32_MAX);
    if (type != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6138, 0x33, 0) AbilityData;
        const auto& ability = Definitions::GetUnitAbilityDefinitions().At(type);
        data->m_subModifiers.reserve(ability->GetUnitAbilityModifierCollection().GetCount());
        for (const auto& row : ability->GetUnitAbilityModifierCollection()) {
            if (row) {
                const auto definition = Context::Globals::GetGame()->GetGameEffects()
                    ->GetModifierSystem().GetModifierDefinition(row->GetModifierId());
                if (definition) {
                    data->m_subModifiers.push_back();
                    Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer().InitializeModifierAnalysis(
                        definition, data->m_subModifiers.back());
                }
            }
        }
    }
    return data;
}

// Linux XP2 RVA 0x20d2cb0
bool GrantAbilityEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const AbilityData*>(baseData);
    GameModifierAnalysis newModifierAnalysis(analysis);
    GameEffectAnalyzer& kAnalyzer = Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer();
    for (const auto& modifier : data->m_subModifiers) {
        AiMapChanges changes;
        if (kAnalyzer.AnalyzeModifier(newModifierAnalysis, modifier, changes))
            analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(newModifierAnalysis.ExpectedBonusValue));
    }
    return true;
}

} // namespace GameCore::AI
