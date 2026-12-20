#include "GameEffects/Effects/AdjustPlayerFullAccessOneStrategic.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234e9a0
const char * AdjustPlayerFullAccessOneStrategic::GetTypeName() { return "EFFECT_ADJUST_FULL_ACCESS_ONE_STRATEGIC"; }

// Linux XP2 RVA 0x234e9b0
void AdjustPlayerFullAccessOneStrategic::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Access")
        .ArgumentType("bool");
}

// Linux XP2 RVA 0x234e9d0
bool AdjustPlayerFullAccessOneStrategic::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Access = args.GetBooleanValue("Access", false);
    return true;
}

} // namespace GameEffects::Effects
