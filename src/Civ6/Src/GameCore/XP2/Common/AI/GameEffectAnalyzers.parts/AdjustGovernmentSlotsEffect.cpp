#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.parts/GovernmentSlot.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustGovernmentSlotsEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c7ec0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustGovernmentSlotsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    GovernmentData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto slot = processor.GetDefinitionIndex("GovernmentSlotType", Definitions::GetGovernmentSlotDefinitions(),
                                                   UINT32_MAX);
    if (slot != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3402, 0x33, 0) GovernmentData;
        data->m_slotType = GovernmentSlotTypes(slot);
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20c7f90
bool AdjustGovernmentSlotsEffect::Analyze(GameModifierAnalysis& analysis,
                                          const GameEffectAnalysis::AnalysisData* baseData,
                                          AiMapChanges&) const {
    const auto* data = static_cast<const GovernmentData*>(baseData);
    if (data == nullptr) return false;

    if (analysis.Player == nullptr) return true;

    const auto& policyDefs = Definitions::GetPolicyDefinitions();
    GameCore::FixedPoint bestValue(0);
    for (GameCore::Definition::Policy* const& policy : policyDefs) {
        if (analysis.Player->GetCulture().IsPolicyActive(
                GameCore::PolicyTypes(policy->GetCollectionIndex())))
            continue;
        if (data->m_slotType != GameCore::GovernmentSlotTypes::NO_SLOT &&
            policy->GetSlotReference()->GetCollectionIndex() !=
                static_cast<uint32>(data->m_slotType))
            continue;

        bestValue = bestValue > analysis.Player->GetCultureAI().GetValueOfPolicy(
                                      GameCore::PolicyTypes(policy->GetCollectionIndex()))
                        ? bestValue
                        : analysis.Player->GetCultureAI().GetValueOfPolicy(
                              GameCore::PolicyTypes(policy->GetCollectionIndex()));
    }

    analysis.ExpectedBonusValue += bestValue.AsInt();
    return true;
}

} // namespace GameCore::AI
