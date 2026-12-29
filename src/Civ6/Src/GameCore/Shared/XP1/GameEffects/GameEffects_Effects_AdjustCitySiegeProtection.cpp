#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCitySiegeProtection.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCitySiegeProtection.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a3b40
const char * AdjustCitySiegeProtection::GetTypeName() { return "EFFECT_ADJUST_CITY_SIEGE_PROTECTION"; }

// Linux XP2 RVA 0x23a3b50
void AdjustCitySiegeProtection::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a3b60
bool AdjustCitySiegeProtection::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    b_Protected = args.GetBooleanValue("Protected", false);
    return true;
}

// Linux XP2 RVA 0x23a3bc0
bool AdjustCitySiegeProtection::Apply(GameEffects::CityReference object) {
    object->EditCombat().SetSiegeProtection(b_Protected);
    return true;
}

// Linux XP2 RVA 0x23a3be0
bool AdjustCitySiegeProtection::Remove(GameEffects::CityReference object) {
    object->EditCombat().SetSiegeProtection(!b_Protected);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySiegeProtection>> autoregAdjustCitySiegeProtection;
}
