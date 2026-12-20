#include "GameEffects/Effects/AdjustUnitIgnoreCliffWalls.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358850
const char * AdjustUnitIgnoreCliffWalls::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_CLIFF_WALLS"; }

// Linux XP2 RVA 0x2358860
void AdjustUnitIgnoreCliffWalls::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2358870
bool AdjustUnitIgnoreCliffWalls::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Ignore = args.GetBooleanValue("Ignore", false);
    return true;
}

} // namespace GameEffects::Effects
