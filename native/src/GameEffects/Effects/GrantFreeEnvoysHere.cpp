#include "GameEffects/Effects/GrantFreeEnvoysHere.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x236ab30
bool GameEffects::Effects::GrantFreeEnvoysHere::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236a990
const char * GrantFreeEnvoysHere::GetTypeName() { return "EFFECT_GRANT_FREE_ENVOYS_HERE"; }

// Linux XP2 RVA 0x236a9a0
void GrantFreeEnvoysHere::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
