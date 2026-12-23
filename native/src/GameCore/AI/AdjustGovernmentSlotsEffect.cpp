#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustGovernmentSlotsEffect.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GovernmentSlot.inl"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c7ec0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustGovernmentSlotsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    GovernmentData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto slot = processor.GetDefinitionIndex("GovernmentSlotType", Definitions::GetGovernmentSlotDefinitions(),
                                                   UINT32_MAX);
    if (slot == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3402, 0x33, 0) GovernmentData;
    data->m_slotType = GovernmentSlotTypes(slot);
    return data;
}

} // namespace GameCore::AI
