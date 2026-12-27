#include "GameEffects/Effects/AdjustCityAlwaysLoyal.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityAlwaysLoyal.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a28e0
const char * AdjustCityAlwaysLoyal::GetTypeName() { return "EFFECT_ADJUST_CITY_ALWAYS_LOYAL"; }

// Linux XP2 RVA 0x23a28f0
void AdjustCityAlwaysLoyal::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a2900
bool AdjustCityAlwaysLoyal::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    b_AlwaysLoyal = args.GetBooleanValue("AlwaysLoyal", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityAlwaysLoyal.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAlwaysLoyal>> autoregAdjustCityAlwaysLoyal;
}
