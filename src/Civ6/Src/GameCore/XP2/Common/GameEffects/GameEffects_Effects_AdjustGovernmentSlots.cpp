#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustGovernmentSlots.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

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
    auto & culture = object->EditCulture();
    for (int i = 0; i < static_cast<int>(m_GovernmentSlotTypes.size()); ++i) {
        const auto slot = m_GovernmentSlotTypes[i];
        const auto amount = m_Amounts[i];
        const bool add = amount > 0;
        const int total = std::abs(amount);
        for (int count = 0; count < total; ++count)
            culture.SetGovernmentTypeSlotModifier(m_GovernmentType, slot, add);
    }
    return true;
}

// Linux XP2 RVA 0x23d0cb0
bool AdjustGovernmentSlots::Remove(GameEffects::PlayerReference object) {
    auto & culture = object->EditCulture();
    for (int i = 0; i < static_cast<int>(m_GovernmentSlotTypes.size()); ++i) {
        const auto slot = m_GovernmentSlotTypes[i];
        const int amount = m_Amounts[i];
        const bool added = amount > 0;
        const int total = std::abs(amount);
        for (int count = 0; count < total; ++count)
            culture.RemoveGovernmentTypeSlotModifier(m_GovernmentType, slot, added);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlots>> autoregAdjustGovernmentSlots;
}
