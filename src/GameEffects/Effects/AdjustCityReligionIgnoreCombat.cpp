#include "GameCore/City/Religion.hpp"
#include "GameEffects/Effects/AdjustCityReligionIgnoreCombat.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityReligionIgnoreCombat.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a3560
const char * AdjustCityReligionIgnoreCombat::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGION_IGNORE_COMBAT"; }

// Linux XP2 RVA 0x23a3570
void AdjustCityReligionIgnoreCombat::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a3580
bool AdjustCityReligionIgnoreCombat::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bEnable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x23a35e0
bool AdjustCityReligionIgnoreCombat::Apply(GameEffects::CityReference object) {
    object->EditReligion().SetReligionIgnoreCombat(m_bEnable);
    return true;
}

// Linux XP2 RVA 0x23a3600
bool AdjustCityReligionIgnoreCombat::Remove(GameEffects::CityReference object) {
    object->EditReligion().SetReligionIgnoreCombat(!m_bEnable);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityReligionIgnoreCombat.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnoreCombat>> autoregAdjustCityReligionIgnoreCombat;
}
