#include "GameEffects/Effects/AdjustCitySettlerConsumePop.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCitySettlerConsumePop.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a3a80
const char * AdjustCitySettlerConsumePop::GetTypeName() { return "EFFECT_ADJUST_CITY_SETTLER_CONSUME_POP"; }

// Linux XP2 RVA 0x23a3a90
void AdjustCitySettlerConsumePop::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a3aa0
bool AdjustCitySettlerConsumePop::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    b_Consume = args.GetBooleanValue("Enabled", false);
    return true;
}

// Linux XP2 RVA 0x23a3b00
bool AdjustCitySettlerConsumePop::Apply(GameEffects::CityReference object) {
    object->SetSettlerConsumePop(b_Consume);
    return true;
}

// Linux XP2 RVA 0x23a3b20
bool AdjustCitySettlerConsumePop::Remove(GameEffects::CityReference object) {
    object->SetSettlerConsumePop(!b_Consume);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCitySettlerConsumePop.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySettlerConsumePop>> autoregAdjustCitySettlerConsumePop;
}
