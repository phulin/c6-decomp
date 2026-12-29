#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCityReligiousHeal.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a38c0
const char * AdjustCityReligiousHeal::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGIOUS_HEAL"; }

// Linux XP2 RVA 0x23a38d0
void AdjustCityReligiousHeal::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a38e0
bool AdjustCityReligiousHeal::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a3960
bool AdjustCityReligiousHeal::Apply(GameEffects::CityReference object) {
    object->EditReligion().ChangeExtraReligiousHeal(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a3980
bool AdjustCityReligiousHeal::Remove(GameEffects::CityReference object) {
    object->EditReligion().ChangeExtraReligiousHeal(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousHeal>> autoregAdjustCityReligiousHeal;
}
