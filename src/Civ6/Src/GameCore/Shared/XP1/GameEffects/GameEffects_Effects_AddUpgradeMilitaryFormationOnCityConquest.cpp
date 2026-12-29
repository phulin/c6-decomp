#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AddUpgradeMilitaryFormationOnCityConquest.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest>> autoregAddUpgradeMilitaryFormationOnCityConquest;
}
