#include "FixedPointT.inl"
#include "GameCore/City/Growth.hpp"
#include "GameEffects/Effects/AdjustCityAmenitiesFromReligion.hpp"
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
#include "au/GameEffects/Effects/AdjustCityAmenitiesFromReligion.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23461e0
const char * AdjustCityAmenitiesFromReligion::GetTypeName() { return "EFFECT_ADJUST_CITY_AMENITIES_FROM_RELIGION"; }

// Linux XP2 RVA 0x23461f0
void AdjustCityAmenitiesFromReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2346200
bool AdjustCityAmenitiesFromReligion::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2346280
bool AdjustCityAmenitiesFromReligion::Apply(GameEffects::CityReference object) {
    object->EditGrowth().ChangeAmenitiesFromReligion(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23462a0
bool AdjustCityAmenitiesFromReligion::Remove(GameEffects::CityReference object) {
    object->EditGrowth().ChangeAmenitiesFromReligion(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityAmenitiesFromReligion.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromReligion>> autoregAdjustCityAmenitiesFromReligion;
}
