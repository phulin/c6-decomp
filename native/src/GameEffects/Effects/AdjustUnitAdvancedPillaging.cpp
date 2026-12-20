#include "GameEffects/Effects/AdjustUnitAdvancedPillaging.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2355260
const char * AdjustUnitAdvancedPillaging::GetTypeName() { return "EFFECT_ADJUST_UNIT_ADVANCED_PILLAGING"; }

// Linux XP2 RVA 0x2355270
void AdjustUnitAdvancedPillaging::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2355280
bool AdjustUnitAdvancedPillaging::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_UseAdvancedPillaging = args.GetBooleanValue("UseAdvancedPillaging", false);
    return true;
}

} // namespace GameEffects::Effects
