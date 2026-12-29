#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustCityFriendlyCombatBonus.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCityFriendlyCombatBonus.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ced60
const char * AdjustCityFriendlyCombatBonus::GetTypeName() { return "EFFECT_ADJUST_CITY_FRIENDLY_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23ced70
void AdjustCityFriendlyCombatBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ced80
bool AdjustCityFriendlyCombatBonus::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23cee00
bool AdjustCityFriendlyCombatBonus::Apply(GameEffects::CityReference object) {
    object->EditCombat().ChangeCityFriendlyCombatBonus(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cee20
bool AdjustCityFriendlyCombatBonus::Remove(GameEffects::CityReference object) {
    object->EditCombat().ChangeCityFriendlyCombatBonus(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFriendlyCombatBonus>> autoregAdjustCityFriendlyCombatBonus;
}
