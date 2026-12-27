#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustGovernmentSlotType.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustGovernmentSlotType.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234cea0
const char * AdjustGovernmentSlotType::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GOVERNMENT_SLOT_TYPE"; }

// Linux XP2 RVA 0x234ceb0
void AdjustGovernmentSlotType::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234cec0
bool AdjustGovernmentSlotType::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_GovernmentSlotType = GameCore::GovernmentSlotTypes(
        args.GetDefinitionIndex("GovernmentSlotType", GameCore::Definitions::GetGovernmentSlotDefinitions(), -1));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustGovernmentSlotType.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotType>> autoregAdjustGovernmentSlotType;
}
