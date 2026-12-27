#include "GameCore/Player/CulturalIdentity.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustPlayerAlwaysLoyalCoastalHomeContinent.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerAlwaysLoyalCoastalHomeContinent.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d26b0
const char * AdjustPlayerAlwaysLoyalCoastalHomeContinent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALWAYS_LOYAL_COASTAL_HOME_CONTINENT"; }

// Linux XP2 RVA 0x23d26c0
void AdjustPlayerAlwaysLoyalCoastalHomeContinent::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d26d0
bool AdjustPlayerAlwaysLoyalCoastalHomeContinent::Initialize(const GameEffects::EffectParameters &) {
    return true;
}

// Linux XP2 RVA 0x23d26e0
bool AdjustPlayerAlwaysLoyalCoastalHomeContinent::Apply(GameEffects::PlayerReference object) {
    object->EditCulturalIdentity().ChangeAlwaysLoyalCoastalHomeContinentCount(1);
    return true;
}

// Linux XP2 RVA 0x23d2700
bool AdjustPlayerAlwaysLoyalCoastalHomeContinent::Remove(GameEffects::PlayerReference object) {
    object->EditCulturalIdentity().ChangeAlwaysLoyalCoastalHomeContinentCount(-1);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerAlwaysLoyalCoastalHomeContinent.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent>> autoregAdjustPlayerAlwaysLoyalCoastalHomeContinent;
}
