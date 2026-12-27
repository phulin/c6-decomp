#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustCityImprovementTourism.hpp"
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
#include "au/GameEffects/Effects/AdjustCityImprovementTourism.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cef20
const char * AdjustCityImprovementTourism::GetTypeName() { return "EFFECT_ADJUST_CITY_IMPROVEMENT_TOURISM"; }

// Linux XP2 RVA 0x23cef30
void AdjustCityImprovementTourism::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cef40
bool AdjustCityImprovementTourism::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23cefc0
bool AdjustCityImprovementTourism::Apply(GameEffects::CityReference object) {
    object->EditCulture().ChangeImprovementTourismModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cefe0
bool AdjustCityImprovementTourism::Remove(GameEffects::CityReference object) {
    object->EditCulture().ChangeImprovementTourismModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityImprovementTourism.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityImprovementTourism>> autoregAdjustCityImprovementTourism;
}
