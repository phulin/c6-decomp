#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustCityPreventBypassOuterDefenses.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCityPreventBypassOuterDefenses.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cf200
const char * AdjustCityPreventBypassOuterDefenses::GetTypeName() { return "EFFECT_ADJUST_CITY_PREVENT_BYPASS_OUTER_DEFENSES"; }

// Linux XP2 RVA 0x23cf210
void AdjustCityPreventBypassOuterDefenses::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cf220
bool AdjustCityPreventBypassOuterDefenses::Initialize(const GameEffects::EffectParameters &) { return true; }

// Linux XP2 RVA 0x23cf230
bool AdjustCityPreventBypassOuterDefenses::Apply(GameEffects::CityReference object) {
    object->SetPreventBypassOuterDefenses();
    return true;
}

// Linux XP2 RVA 0x23cf240
bool AdjustCityPreventBypassOuterDefenses::Remove(GameEffects::CityReference object) {
    object->RemovePreventBypassOuterDefenses();
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>> autoregAdjustCityPreventBypassOuterDefenses;
}
