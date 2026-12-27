#include "FixedPointT.inl"
#include "GameCore/City/Gold.hpp"
#include "GameEffects/Effects/AdjustCityGoldFromCitizens.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityGoldFromCitizens.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a2d50
const char * AdjustCityGoldFromCitizens::GetTypeName() { return "EFFECT_ADJUST_CITY_GOLD_FROM_CITIZENS"; }

// Linux XP2 RVA 0x23a2d60
void AdjustCityGoldFromCitizens::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a2d70
bool AdjustCityGoldFromCitizens::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a2df0
bool AdjustCityGoldFromCitizens::Apply(GameEffects::CityReference object) {
    object->EditGold().ChangeGoldFromCitizens(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a2e10
bool AdjustCityGoldFromCitizens::Remove(GameEffects::CityReference object) {
    object->EditGold().ChangeGoldFromCitizens(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityGoldFromCitizens.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGoldFromCitizens>> autoregAdjustCityGoldFromCitizens;
}
