#include "FixedPointT.inl"
#include "GameCore/City/Growth.hpp"
#include "GameEffects/Effects/AdjustCityAmenitiesFromGreatPeople.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityAmenitiesFromGreatPeople.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2346100
const char * AdjustCityAmenitiesFromGreatPeople::GetTypeName() { return "EFFECT_ADJUST_CITY_AMENITIES_FROM_GREAT_PEOPLE"; }

// Linux XP2 RVA 0x2346110
void AdjustCityAmenitiesFromGreatPeople::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2346120
bool AdjustCityAmenitiesFromGreatPeople::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23461a0
bool AdjustCityAmenitiesFromGreatPeople::Apply(GameEffects::CityReference object) {
    object->EditGrowth().ChangeAmenitiesFromGreatPeople(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23461c0
bool AdjustCityAmenitiesFromGreatPeople::Remove(GameEffects::CityReference object) {
    object->EditGrowth().ChangeAmenitiesFromGreatPeople(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityAmenitiesFromGreatPeople.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople>> autoregAdjustCityAmenitiesFromGreatPeople;
}
