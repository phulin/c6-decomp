#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustPlayerTargetCitySpyYieldPercent.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerTargetCitySpyYieldPercent.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2350990
const char * AdjustPlayerTargetCitySpyYieldPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TARGET_CITY_SPY_YIELD_PERCENT"; }

// Linux XP2 RVA 0x23509a0
void AdjustPlayerTargetCitySpyYieldPercent::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23509b0
bool AdjustPlayerTargetCitySpyYieldPercent::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Percent = args.GetNumericValue("Percent", 0).AsInt();
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2350a70
bool AdjustPlayerTargetCitySpyYieldPercent::Apply(GameEffects::PlayerReference object) {
    object->EditEspionage().ChangeTargetCitySpyYieldPercent(m_Yield, m_Percent);
    return true;
}

// Linux XP2 RVA 0x2350a90
bool AdjustPlayerTargetCitySpyYieldPercent::Remove(GameEffects::PlayerReference object) {
    object->EditEspionage().ChangeTargetCitySpyYieldPercent(m_Yield, static_cast<int>(0u - m_Percent));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerTargetCitySpyYieldPercent.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent>> autoregAdjustPlayerTargetCitySpyYieldPercent;
}
