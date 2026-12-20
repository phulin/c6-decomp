#include "GameEffects/Effects/AdjustGovernmentSlots.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d0a30
const char * AdjustGovernmentSlots::GetTypeName() { return "EFFECT_ADJUST_GOVERNMENT_SLOTS"; }

// Linux XP2 RVA 0x23d0a40
void AdjustGovernmentSlots::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
