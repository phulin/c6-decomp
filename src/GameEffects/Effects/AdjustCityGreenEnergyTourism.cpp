#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustCityGreenEnergyTourism.hpp"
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
#include "au/GameEffects/Effects/AdjustCityGreenEnergyTourism.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cee40
const char * AdjustCityGreenEnergyTourism::GetTypeName() {
    return "EFFECT_ADJUST_CITY_GREEN_ENERGY_TOURISM";
}

// Linux XP2 RVA 0x23cee50
void AdjustCityGreenEnergyTourism::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cee60
bool AdjustCityGreenEnergyTourism::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23ceee0
bool AdjustCityGreenEnergyTourism::Apply(GameEffects::CityReference object) {
    object->EditCulture().ChangeTourismFromGreenEnergyModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cef00
bool AdjustCityGreenEnergyTourism::Remove(GameEffects::CityReference object) {
    object->EditCulture().ChangeTourismFromGreenEnergyModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityGreenEnergyTourism.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreenEnergyTourism>> autoregAdjustCityGreenEnergyTourism;
}
