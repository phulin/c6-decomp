#include "FixedPointT.inl"
#include "GameCore/City/Power.hpp"
#include "GameEffects/Effects/AdjustCityRequiredPower.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.inl"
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
#include "au/GameEffects/Effects/AdjustCityRequiredPower.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cf2a0
const char * AdjustCityRequiredPower::GetTypeName() { return "EFFECT_ADJUST_CITY_REQUIRED_POWER"; }

// Linux XP2 RVA 0x23cf2b0
void AdjustCityRequiredPower::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cf2c0
bool AdjustCityRequiredPower::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23cf340
bool AdjustCityRequiredPower::Apply(GameEffects::CityReference object) {
    object->EditPower().ChangeRequiredPowerFromModifiers(GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23cf380
bool AdjustCityRequiredPower::Remove(GameEffects::CityReference object) {
    object->EditPower().ChangeRequiredPowerFromModifiers(GameCore::FixedPoint(static_cast<int>(0u - m_Amount)));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityRequiredPower.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRequiredPower>> autoregAdjustCityRequiredPower;
}
