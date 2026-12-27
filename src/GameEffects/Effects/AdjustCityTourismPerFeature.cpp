#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustCityTourismPerFeature.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityTourismPerFeature.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cf4f0
const char * AdjustCityTourismPerFeature::GetTypeName() { return "EFFECT_ADJUST_CITY_TOURISM_PER_FEATURE"; }

// Linux XP2 RVA 0x23cf500
void AdjustCityTourismPerFeature::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cf510
bool AdjustCityTourismPerFeature::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23cf590
bool AdjustCityTourismPerFeature::Apply(GameEffects::CityReference object) {
    object->EditCulture().ChangeTourismPerFeature(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cf5b0
bool AdjustCityTourismPerFeature::Remove(GameEffects::CityReference object) {
    object->EditCulture().ChangeTourismPerFeature(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityTourismPerFeature.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismPerFeature>> autoregAdjustCityTourismPerFeature;
}
