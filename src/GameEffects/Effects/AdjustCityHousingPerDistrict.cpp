#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustCityHousingPerDistrict.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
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
#include "au/GameEffects/Effects/AdjustCityHousingPerDistrict.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a2f10
const char * AdjustCityHousingPerDistrict::GetTypeName() { return "EFFECT_ADJUST_CITY_HOUSING_PER_DISTRICT"; }

// Linux XP2 RVA 0x23a2f20
void AdjustCityHousingPerDistrict::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a2f30
bool AdjustCityHousingPerDistrict::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a2fb0
bool AdjustCityHousingPerDistrict::Apply(GameEffects::CityReference object) {
    object->ChangeHousingPerDistrict(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a2fd0
bool AdjustCityHousingPerDistrict::Remove(GameEffects::CityReference object) {
    object->ChangeHousingPerDistrict(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityHousingPerDistrict.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingPerDistrict>> autoregAdjustCityHousingPerDistrict;
}
