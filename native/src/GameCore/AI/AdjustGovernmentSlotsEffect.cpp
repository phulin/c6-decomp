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
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto slot = processor.GetDefinitionIndex("GovernmentSlotType", Definitions::GetGovernmentSlotDefinitions(),
                                                   UINT32_MAX);
    if (slot == UINT32_MAX) return nullptr;
    auto data = std::make_unique<GovernmentData>();
    data->m_slotType = GovernmentSlotTypes(slot);
    return data.release();
}

} // namespace GameCore::AI
