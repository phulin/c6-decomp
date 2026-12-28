#include "Types/Vector.inl"
#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustGovernmentSlots.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustGovernmentSlots.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d0a30
const char * AdjustGovernmentSlots::GetTypeName() { return "EFFECT_ADJUST_GOVERNMENT_SLOTS"; }

// Linux XP2 RVA 0x23d0a40
void AdjustGovernmentSlots::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d0a50
bool AdjustGovernmentSlots::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_GovernmentType = GameCore::GovernmentTypes(args.GetDefinitionIndex(
        "GovernmentType", GameCore::Definitions::GetGovernmentDefinitions(), UINT32_MAX));

    std::array<unsigned int, 32> slots;
    const auto end = args.GetDefinitionIndices(
        "GovernmentSlotType", GameCore::Definitions::GetGovernmentSlotDefinitions(), slots);
    m_GovernmentSlotTypes.clear();
    m_GovernmentSlotTypes.reserve(slots.size());
    for (auto it = slots.begin(); it != end; ++it)
        m_GovernmentSlotTypes.push_back(GameCore::GovernmentSlotTypes(*it));

    std::array<FixedPointT<8>, 32> amounts;
    const auto last = args.GetNumericValues("Amount", amounts);
    m_Amounts.clear();
    m_Amounts.reserve(amounts.size());
    for (auto it = amounts.begin(); it != last; ++it)
        m_Amounts.push_back(it->AsInt());
    return true;
}

// Linux XP2 RVA 0x23d0bf0
bool AdjustGovernmentSlots::Apply(GameEffects::PlayerReference object) {
    auto * culture = &object->EditCulture();
    for (std::int64_t i = 0; i < static_cast<int>(m_GovernmentSlotTypes.size()); ++i) {
        const auto slot = m_GovernmentSlotTypes[i];
        const int amount = m_Amounts[i];
        for (int count = 0; count < std::abs(amount); ++count)
            culture->SetGovernmentTypeSlotModifier(m_GovernmentType, slot, amount > 0);
    }
    return true;
}

// Linux XP2 RVA 0x23d0cb0
bool AdjustGovernmentSlots::Remove(GameEffects::PlayerReference object) {
    auto * culture = &object->EditCulture();
    for (std::int64_t i = 0; i < static_cast<int>(m_GovernmentSlotTypes.size()); ++i) {
        const auto slot = m_GovernmentSlotTypes[i];
        const int amount = m_Amounts[i];
        for (int count = 0; count < std::abs(amount); ++count)
            culture->RemoveGovernmentTypeSlotModifier(m_GovernmentType, slot, amount > 0);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustGovernmentSlots.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlots>> autoregAdjustGovernmentSlots;
}
