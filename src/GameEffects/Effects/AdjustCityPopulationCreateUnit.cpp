#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustCityPopulationCreateUnit.hpp"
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
#include "au/GameEffects/Effects/AdjustCityPopulationCreateUnit.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cf0e0
const char * AdjustCityPopulationCreateUnit::GetTypeName() { return "EFFECT_ADJUST_CITY_POPULATION_UNIT_CREATED"; }

// Linux XP2 RVA 0x23cf0f0
void AdjustCityPopulationCreateUnit::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cf100
bool AdjustCityPopulationCreateUnit::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_UnitType = GameCore::UnitTypes(args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23cf1c0
bool AdjustCityPopulationCreateUnit::Apply(GameEffects::CityReference object) {
    object->ChangePopulationUnitCreated(m_Amount, m_UnitType);
    return true;
}

// Linux XP2 RVA 0x23cf1e0
bool AdjustCityPopulationCreateUnit::Remove(GameEffects::CityReference object) {
    object->ChangePopulationUnitCreated(static_cast<int>(0u - m_Amount), m_UnitType);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityPopulationCreateUnit.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulationCreateUnit>> autoregAdjustCityPopulationCreateUnit;
}
