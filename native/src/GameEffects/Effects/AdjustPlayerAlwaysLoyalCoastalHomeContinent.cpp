#include "GameEffects/Effects/AdjustPlayerAlwaysLoyalCoastalHomeContinent.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d26b0
const char * AdjustPlayerAlwaysLoyalCoastalHomeContinent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALWAYS_LOYAL_COASTAL_HOME_CONTINENT"; }

// Linux XP2 RVA 0x23d26c0
void AdjustPlayerAlwaysLoyalCoastalHomeContinent::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d26d0
bool AdjustPlayerAlwaysLoyalCoastalHomeContinent::Initialize(const GameEffects::EffectParameters &) {
    return true;
}

} // namespace GameEffects::Effects
