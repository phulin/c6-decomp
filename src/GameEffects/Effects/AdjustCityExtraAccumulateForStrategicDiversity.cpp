#include "FixedPointT.inl"
#include "GameCore/City/Resources.hpp"
#include "GameEffects/Effects/AdjustCityExtraAccumulateForStrategicDiversity.hpp"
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
#include "au/GameEffects/Effects/AdjustCityExtraAccumulateForStrategicDiversity.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ce7d0
const char * AdjustCityExtraAccumulateForStrategicDiversity::GetTypeName() { return "EFFECT_ADJUST_CITY_EXTRA_ACCUMULATION_FOR_STRATEGIC_DIVERSITY"; }

// Linux XP2 RVA 0x23ce7e0
void AdjustCityExtraAccumulateForStrategicDiversity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ce7f0
bool AdjustCityExtraAccumulateForStrategicDiversity::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23ce870
bool AdjustCityExtraAccumulateForStrategicDiversity::Apply(GameEffects::CityReference object) {
    object->EditResources().ChangeExtraAccumulationForStrategicDiversityModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23ce890
bool AdjustCityExtraAccumulateForStrategicDiversity::Remove(GameEffects::CityReference object) {
    object->EditResources().ChangeExtraAccumulationForStrategicDiversityModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityExtraAccumulateForStrategicDiversity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity>> autoregAdjustCityExtraAccumulateForStrategicDiversity;
}
