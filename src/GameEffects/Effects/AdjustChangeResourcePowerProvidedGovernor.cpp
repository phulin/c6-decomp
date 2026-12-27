#include "FixedPointT.inl"
#include "GameCore/Governor/Instance.hpp"
#include "GameEffects/Effects/AdjustChangeResourcePowerProvidedGovernor.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "RecycledIDContainer.hpp"
#include "au/GameEffects/Effects/AdjustChangeResourcePowerProvidedGovernor.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ce520
const char * AdjustChangeResourcePowerProvidedGovernor::GetTypeName() { return "EFFECT_ADJUST_RESOURCE_POWER_PROVIDED_GOVERNOR"; }

// Linux XP2 RVA 0x23ce530
void AdjustChangeResourcePowerProvidedGovernor::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ce540
bool AdjustChangeResourcePowerProvidedGovernor::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23ce5c0
bool AdjustChangeResourcePowerProvidedGovernor::Apply(GameEffects::GovernorReference object) {
    object->ChangeResourcePowerProvidedChange(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23ce5e0
bool AdjustChangeResourcePowerProvidedGovernor::Remove(GameEffects::GovernorReference object) {
    object->ChangeResourcePowerProvidedChange(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustChangeResourcePowerProvidedGovernor.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor>> autoregAdjustChangeResourcePowerProvidedGovernor;
}
