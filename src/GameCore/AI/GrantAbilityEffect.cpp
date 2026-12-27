#include "Platform/Memory.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/AI/GrantAbilityEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/AI/GameEffectAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GlobalAi.inl"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/UnitAbility.inl"
#include "GameCore/Definition/UnitAbilityModifier.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameEffects/ArgumentProcessor.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "Types/Vector.inl"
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
