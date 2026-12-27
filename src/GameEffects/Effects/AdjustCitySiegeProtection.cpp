#include "GameCore/City/Combat.hpp"
#include "GameEffects/Effects/AdjustCitySiegeProtection.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCitySiegeProtection.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a3b40
const char * AdjustCitySiegeProtection::GetTypeName() { return "EFFECT_ADJUST_CITY_SIEGE_PROTECTION"; }

// Linux XP2 RVA 0x23a3b50
void AdjustCitySiegeProtection::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a3b60
bool AdjustCitySiegeProtection::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    b_Protected = args.GetBooleanValue("Protected", false);
    return true;
}

// Linux XP2 RVA 0x23a3bc0
bool AdjustCitySiegeProtection::Apply(GameEffects::CityReference object) {
    object->EditCombat().SetSiegeProtection(b_Protected);
    return true;
}

// Linux XP2 RVA 0x23a3be0
bool AdjustCitySiegeProtection::Remove(GameEffects::CityReference object) {
    object->EditCombat().SetSiegeProtection(!b_Protected);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCitySiegeProtection.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySiegeProtection>> autoregAdjustCitySiegeProtection;
}
