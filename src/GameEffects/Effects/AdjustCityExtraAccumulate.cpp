#include "FixedPointT.inl"
#include "GameCore/City/Resources.hpp"
#include "GameEffects/Effects/AdjustCityExtraAccumulate.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityExtraAccumulate.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ce6f0
const char * AdjustCityExtraAccumulate::GetTypeName() { return "EFFECT_ADJUST_CITY_EXTRA_ACCUMULATION"; }

// Linux XP2 RVA 0x23ce700
void AdjustCityExtraAccumulate::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ce710
bool AdjustCityExtraAccumulate::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23ce790
bool AdjustCityExtraAccumulate::Apply(GameEffects::CityReference object) {
    object->EditResources().ChangeExtraAccumulationModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23ce7b0
bool AdjustCityExtraAccumulate::Remove(GameEffects::CityReference object) {
    object->EditResources().ChangeExtraAccumulationModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityExtraAccumulate.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulate>> autoregAdjustCityExtraAccumulate;
}
