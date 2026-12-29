#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.parts/GovernmentSlot.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustGovernmentSlotsAllPlayersEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c6690
GameEffectAnalysis::AnalysisData* AdjustGovernmentSlotsAllPlayersEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    GovernmentData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto slot = processor.GetDefinitionIndex("GovernmentSlotType", Definitions::GetGovernmentSlotDefinitions(),
                                                   UINT32_MAX);
    if (slot != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5386, 0x33, 0) GovernmentData;
        data->m_slotType = GovernmentSlotTypes(slot);
        data->m_amount = processor.GetNumericValue("Amount", 0).AsInt();
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20c67c0
bool AdjustGovernmentSlotsAllPlayersEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const GovernmentData* data = static_cast<const GovernmentData*>(baseData);
    if (!data) return false;

    if (!analysis.Player || analysis.Government == GovernmentTypes(-1)) return true;

    const Player::Culture& playerCulture = analysis.Player->GetCulture();
    const GovernmentTypes ourGovt = analysis.Player->GetCulture().GetCurrentGovernment();
    FixedPoint bestValue(0);

    if (data->m_amount < 0 && analysis.Opponent == analysis.Player->GetID() &&
        ourGovt == analysis.Government) {
        analysis.ExpectedBonusValue = 0;
    } else if ((data->m_amount > 0 && analysis.Opponent == analysis.Player->GetID() &&
                ourGovt == analysis.Government) ||
               (data->m_amount < 0 && ourGovt == analysis.Government)) {
        const auto& policyDefs = Definitions::GetPolicyDefinitions();
        const auto* slot = Definitions::GetGovernmentSlotDefinitions().At(
            static_cast<unsigned int>(data->m_slotType));
        const bool isWildSlot = slot->IsAllowsAnyPolicy();
        for (const auto& policy : policyDefs) {
            const PolicyTypes policyType = PolicyTypes(policy->GetCollectionIndex());
            if (playerCulture.IsPolicyObsolete(policyType) ||
                playerCulture.IsPolicyBanned(policyType) ||
                !playerCulture.IsPolicyUnlocked(policyType) ||
                playerCulture.IsPolicyActive(policyType)) {
                continue;
            }
            if (!isWildSlot && policy->GetSlotReference()->GetCollectionIndex() !=
                                   static_cast<unsigned int>(data->m_slotType)) {
                continue;
            }
            bestValue = bestValue >
                                analysis.Player->GetCultureAI().GetValueOfPolicy(
                                    PolicyTypes(policy->GetCollectionIndex()))
                            ? bestValue
                            : analysis.Player->GetCultureAI().GetValueOfPolicy(
                                  PolicyTypes(policy->GetCollectionIndex()));
        }
    }

    const int bestValueAsInt = bestValue.AsInt();
    const int amount = data->m_amount;
    const unsigned int absoluteAmount =
        amount < 0 ? 0u - static_cast<unsigned int>(amount) : static_cast<unsigned int>(amount);
    analysis.ExpectedBonusValue = static_cast<int>(
        static_cast<unsigned int>(analysis.ExpectedBonusValue) +
        absoluteAmount * static_cast<unsigned int>(bestValueAsInt));
    return true;
}

} // namespace GameCore::AI
