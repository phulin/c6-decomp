#include "GameEffects/Effects/AdjustUnitHeal.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2358150
bool GameEffects::Effects::AdjustUnitHeal::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358060
const char * AdjustUnitHeal::GetTypeName() { return "EFFECT_ADJUST_UNIT_HEAL"; }

// Linux XP2 RVA 0x2358070
void AdjustUnitHeal::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
