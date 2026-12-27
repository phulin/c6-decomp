#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/GrantCityYieldUnitCreated.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantCityYieldUnitCreated.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2369f70
const char * GrantCityYieldUnitCreated::GetTypeName() { return "EFFECT_GRANT_CITY_YIELD_PERCENT_UNIT_CREATED_COST"; }

// Linux XP2 RVA 0x2369f80
void GrantCityYieldUnitCreated::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2369f90
bool GrantCityYieldUnitCreated::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), 0));
    m_UnitProductionPercent = args.GetNumericValue("UnitProductionPercent", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x236a050
bool GrantCityYieldUnitCreated::Apply(GameEffects::CityReference object) {
    object->ChangeYieldPerUnitComplete(m_Yield, m_UnitProductionPercent);
    return true;
}

// Linux XP2 RVA 0x236a070
bool GrantCityYieldUnitCreated::Remove(GameEffects::CityReference object) {
    object->ChangeYieldPerUnitComplete(m_Yield, static_cast<int>(0u - m_UnitProductionPercent));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantCityYieldUnitCreated.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldUnitCreated>> autoregGrantCityYieldUnitCreated;
}
