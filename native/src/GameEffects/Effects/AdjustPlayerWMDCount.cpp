#include "GameEffects/Effects/AdjustPlayerWMDCount.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2352510
bool GameEffects::Effects::AdjustPlayerWMDCount::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23523d0
const char * AdjustPlayerWMDCount::GetTypeName() { return "EFFECT_ADJUST_PLAYER_WMD_COUNT"; }

// Linux XP2 RVA 0x23523e0
void AdjustPlayerWMDCount::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
