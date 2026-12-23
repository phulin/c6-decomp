#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustGovernmentSlotsAllPlayersEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GovernmentSlot.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c6690
GameEffectAnalysis::AnalysisData* AdjustGovernmentSlotsAllPlayersEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    GovernmentData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto slot = processor.GetDefinitionIndex("GovernmentSlotType", Definitions::GetGovernmentSlotDefinitions(),
                                                   UINT32_MAX);
    if (slot == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3012, 0x33, 0) GovernmentData;
    data->m_slotType = GovernmentSlotTypes(slot);
    data->m_amount = processor.GetNumericValue("Amount", 0).AsInt();
    return data;
}

} // namespace GameCore::AI
