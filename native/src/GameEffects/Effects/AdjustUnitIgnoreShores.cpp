#include "GameEffects/Effects/AdjustUnitIgnoreShores.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358b30
const char * AdjustUnitIgnoreShores::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_SHORES"; }

// Linux XP2 RVA 0x2358b40
void AdjustUnitIgnoreShores::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2358b50
bool AdjustUnitIgnoreShores::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Ignore = args.GetBooleanValue("Ignore", false);
    return true;
}

} // namespace GameEffects::Effects
