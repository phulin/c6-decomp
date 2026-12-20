#include "GameEffects/Effects/AdjustPlayerBanPolicy.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23d2af0
bool GameEffects::Effects::AdjustPlayerBanPolicy::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d2a20
const char * AdjustPlayerBanPolicy::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BAN_POLICY"; }

// Linux XP2 RVA 0x23d2a30
void AdjustPlayerBanPolicy::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
