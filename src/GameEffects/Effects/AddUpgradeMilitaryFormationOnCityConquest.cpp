#include "GameCore/Player/Units.hpp"
#include "GameEffects/Effects/AddUpgradeMilitaryFormationOnCityConquest.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AddUpgradeMilitaryFormationOnCityConquest.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a14a0
const char * AddUpgradeMilitaryFormationOnCityConquest::GetTypeName() { return "EFFECT_ADD_PLAYER_UPGRADE_MILITARY_FORMATION_ON_CITY_CONQUEST"; }

// Linux XP2 RVA 0x23a14b0
void AddUpgradeMilitaryFormationOnCityConquest::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a14c0
bool AddUpgradeMilitaryFormationOnCityConquest::Initialize(const GameEffects::EffectParameters & parameters) {
    return true;
}

// Linux XP2 RVA 0x23a14d0
bool AddUpgradeMilitaryFormationOnCityConquest::Apply(GameEffects::PlayerReference object) {
    object->EditUnits().ChangeUpgradeMilitaryFormationOnCityConquestCount(1);
    return true;
}

// Linux XP2 RVA 0x23a14f0
bool AddUpgradeMilitaryFormationOnCityConquest::Remove(GameEffects::PlayerReference object) {
    object->EditUnits().ChangeUpgradeMilitaryFormationOnCityConquestCount(-1);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AddUpgradeMilitaryFormationOnCityConquest.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest>> autoregAddUpgradeMilitaryFormationOnCityConquest;
}
