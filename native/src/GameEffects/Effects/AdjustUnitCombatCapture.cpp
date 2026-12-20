#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitCombatCapture.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2355cc0
const char * AdjustUnitCombatCapture::GetTypeName() { return "EFFECT_ADJUST_UNIT_COMBAT_CAPTURE"; }

// Linux XP2 RVA 0x2355cd0
void AdjustUnitCombatCapture::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2355ce0
bool AdjustUnitCombatCapture::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_bCanCaptureCombatUnits = args.GetBooleanValue("CanCapture", false);
    m_eCapturedUnitType = GameCore::UnitTypes(args.GetDefinitionIndex(
        "UnitType", GameCore::Definitions::GetUnitDefinitions(), -1));
    return true;
}

} // namespace GameEffects::Effects
