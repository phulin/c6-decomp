#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCityAlwaysLoyal.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "au/GameEffects/Effects/CityModifiers.cpp.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCityAlwaysLoyal.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a28e0
const char * AdjustCityAlwaysLoyal::GetTypeName() { return "EFFECT_ADJUST_CITY_ALWAYS_LOYAL"; }

// Linux XP2 RVA 0x23a28f0
void AdjustCityAlwaysLoyal::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a2900
bool AdjustCityAlwaysLoyal::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    b_AlwaysLoyal = args.GetBooleanValue("AlwaysLoyal", false);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAlwaysLoyal>> autoregAdjustCityAlwaysLoyal;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a2960
bool AdjustCityAlwaysLoyal::Apply(GameEffects::CityReference object) {
    object->EditCulturalIdentity().ChangeCountAlwaysLoyalFlags(b_AlwaysLoyal);
    return true;
}

// Linux XP2 RVA 0x23a2980
bool AdjustCityAlwaysLoyal::Remove(GameEffects::CityReference object) {
    object->EditCulturalIdentity().ChangeCountAlwaysLoyalFlags(-b_AlwaysLoyal);
    return true;
}

} // namespace GameEffects::Effects
