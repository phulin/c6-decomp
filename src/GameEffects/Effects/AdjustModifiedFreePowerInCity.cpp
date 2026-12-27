#include "FixedPointT.inl"
#include "GameCore/City/Power.hpp"
#include "GameEffects/Effects/AdjustModifiedFreePowerInCity.hpp"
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
#include "au/GameEffects/Effects/AdjustModifiedFreePowerInCity.cpp.h"

// Linux XP2 RVA 0x23d1ea0
bool GameEffects::Effects::AdjustModifiedFreePowerInCity::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d1dc0
const char * AdjustModifiedFreePowerInCity::GetTypeName() { return "EFFECT_ADJUST_MODIFIED_FREE_POWER_IN_CITY"; }

// Linux XP2 RVA 0x23d1dd0
void AdjustModifiedFreePowerInCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d1de0
bool AdjustModifiedFreePowerInCity::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d1e60
bool AdjustModifiedFreePowerInCity::Apply(GameEffects::CityReference object) {
    object->EditPower().ChangeModifiedFreePower(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d1e80
bool AdjustModifiedFreePowerInCity::Remove(GameEffects::CityReference object) {
    object->EditPower().ChangeModifiedFreePower(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustModifiedFreePowerInCity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustModifiedFreePowerInCity>> autoregAdjustModifiedFreePowerInCity;
}
