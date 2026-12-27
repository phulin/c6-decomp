#include "FixedPointT.inl"
#include "GameCore/City/Growth.hpp"
#include "GameEffects/Effects/AdjustCityAppeal.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Definition/Feature.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityAppeal.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAppeal>> autoregAdjustCityAppeal;
}
