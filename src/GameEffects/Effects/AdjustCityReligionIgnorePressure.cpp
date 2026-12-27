#include "GameCore/City/Religion.hpp"
#include "GameEffects/Effects/AdjustCityReligionIgnorePressure.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityReligionIgnorePressure.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a3630
const char * AdjustCityReligionIgnorePressure::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGION_IGNORE_PRESSURE"; }

// Linux XP2 RVA 0x23a3640
void AdjustCityReligionIgnorePressure::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a3650
bool AdjustCityReligionIgnorePressure::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bEnable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x23a36b0
bool AdjustCityReligionIgnorePressure::Apply(GameEffects::CityReference object) {
    object->EditReligion().SetReligionIgnorePressure(m_bEnable);
    return true;
}

// Linux XP2 RVA 0x23a36d0
bool AdjustCityReligionIgnorePressure::Remove(GameEffects::CityReference object) {
    object->EditReligion().SetReligionIgnorePressure(!m_bEnable);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityReligionIgnorePressure.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnorePressure>> autoregAdjustCityReligionIgnorePressure;
}
