#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustCityPreventMeleeAttackOuterDefenses.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCityPreventMeleeAttackOuterDefenses.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cf250
const char * AdjustCityPreventMeleeAttackOuterDefenses::GetTypeName() { return "EFFECT_ADJUST_CITY_PREVENT_MELEE_ATTACK_OUTER_DEFENSES"; }

// Linux XP2 RVA 0x23cf260
void AdjustCityPreventMeleeAttackOuterDefenses::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cf270
bool AdjustCityPreventMeleeAttackOuterDefenses::Initialize(const GameEffects::EffectParameters &) { return true; }

// Linux XP2 RVA 0x23cf280
bool AdjustCityPreventMeleeAttackOuterDefenses::Apply(GameEffects::CityReference object) {
    object->SetPreventMeleeAttackOuterDefenses();
    return true;
}

// Linux XP2 RVA 0x23cf290
bool AdjustCityPreventMeleeAttackOuterDefenses::Remove(GameEffects::CityReference object) {
    object->RemovePreventMeleeAttackOuterDefenses();
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>> autoregAdjustCityPreventMeleeAttackOuterDefenses;
}
