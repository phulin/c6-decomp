#include "GameEffects/Effects/AdjustDiplomaticActionPreference.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2349e90
const char * AdjustDiplomaticActionPreference::GetTypeName() { return "EFFECT_ADJUST_DIPLOMATIC_ACTION_PREFERENCE"; }

// Linux XP2 RVA 0x2349ea0
void AdjustDiplomaticActionPreference::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
