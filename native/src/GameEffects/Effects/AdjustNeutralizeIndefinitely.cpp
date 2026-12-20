#include "GameEffects/Effects/AdjustNeutralizeIndefinitely.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5600
const char * AdjustNeutralizeIndefinitely::GetTypeName() { return "EFFECT_ADJUST_NEUTRALIZE_INDEFINITELY"; }

// Linux XP2 RVA 0x23a5610
void AdjustNeutralizeIndefinitely::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a5620
bool AdjustNeutralizeIndefinitely::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bNeutralizedIndefinitely = args.GetBooleanValue("Neutralize", false);
    return true;
}

} // namespace GameEffects::Effects
