#include "GameEffects/Effects/AdjustUnitEnterForeignLands.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357040
const char * AdjustUnitEnterForeignLands::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENTER_FOREIGN_LANDS"; }

// Linux XP2 RVA 0x2357050
void AdjustUnitEnterForeignLands::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2357060
bool AdjustUnitEnterForeignLands::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Enter = args.GetBooleanValue("Enter", false);
    return true;
}

} // namespace GameEffects::Effects
