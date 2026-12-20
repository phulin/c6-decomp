#include "GameEffects/Effects/AdjustPlayerImprovedRouteLevel.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234ebd0
const char * AdjustPlayerImprovedRouteLevel::GetTypeName() { return "EFFECT_ADJUST_PLAYER_IMPROVED_ROUTE_LEVEL"; }

// Linux XP2 RVA 0x234ebe0
void AdjustPlayerImprovedRouteLevel::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234ec70
bool AdjustPlayerImprovedRouteLevel::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeImprovedRouteLevel(m_iImprovedRouteLevel);
    return true;
}

// Linux XP2 RVA 0x234ec90
bool AdjustPlayerImprovedRouteLevel::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeImprovedRouteLevel(static_cast<int>(0u - m_iImprovedRouteLevel));
    return true;
}

} // namespace GameEffects::Effects
