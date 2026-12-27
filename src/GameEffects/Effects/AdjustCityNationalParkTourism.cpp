#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustCityNationalParkTourism.hpp"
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
#include "au/GameEffects/Effects/AdjustCityNationalParkTourism.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cf000
const char * AdjustCityNationalParkTourism::GetTypeName() { return "EFFECT_ADJUST_CITY_NATIONAL_PARK_TOURISM"; }

// Linux XP2 RVA 0x23cf010
void AdjustCityNationalParkTourism::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cf020
bool AdjustCityNationalParkTourism::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23cf0a0
bool AdjustCityNationalParkTourism::Apply(GameEffects::CityReference object) {
    object->EditCulture().ChangeNationalParkTourismModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cf0c0
bool AdjustCityNationalParkTourism::Remove(GameEffects::CityReference object) {
    object->EditCulture().ChangeNationalParkTourismModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityNationalParkTourism.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityNationalParkTourism>> autoregAdjustCityNationalParkTourism;
}
