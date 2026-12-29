#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustCityAppeal.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCityAppeal.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23462c0
const char * AdjustCityAppeal::GetTypeName() { return "EFFECT_ADJUST_CITY_APPEAL"; }

// Linux XP2 RVA 0x23462d0
void AdjustCityAppeal::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23462e0
bool AdjustCityAppeal::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2346360
bool AdjustCityAppeal::Apply(GameEffects::CityReference object) {
    object->EditGrowth().ChangeExtraAppeal(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2346380
bool AdjustCityAppeal::Remove(GameEffects::CityReference object) {
    object->EditGrowth().ChangeExtraAppeal(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAppeal>> autoregAdjustCityAppeal;
}
