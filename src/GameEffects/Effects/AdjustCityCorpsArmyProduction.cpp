#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustCityCorpsArmyProduction.hpp"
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
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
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
#include "au/GameEffects/Effects/AdjustCityCorpsArmyProduction.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23463a0
const char * AdjustCityCorpsArmyProduction::GetTypeName() { return "EFFECT_ADJUST_CITY_CORPS_ARMY_PRODUCTION"; }

// Linux XP2 RVA 0x23463b0
void AdjustCityCorpsArmyProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23463c0
bool AdjustCityCorpsArmyProduction::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_amount = args.GetNumericValue("Amount", 0).AsInt();
    m_UnitDomain = args.GetStringValue("UnitDomain", "");
    return true;
}

// Linux XP2 RVA 0x2346500
bool AdjustCityCorpsArmyProduction::Apply(GameEffects::CityReference object) {
    auto & buildQueue = object->EditBuildQueue();
    const auto & unitDefinitions = GameCore::Definitions::GetUnitDefinitions();
    auto unit = unitDefinitions.begin();
    const auto unitEnd = unitDefinitions.end();
    for (; unit != unitEnd; ++unit) {
        const auto unitType = static_cast<GameCore::UnitTypes>((*unit)->GetCollectionIndex());
        const char * domain = (*unit)->GetDomain();
        if (domain && m_UnitDomain == domain)
            buildQueue.ChangeCorpsArmiesProductionDiscount(unitType, m_amount);
    }
    return true;
}

// Linux XP2 RVA 0x2346600
bool AdjustCityCorpsArmyProduction::Remove(GameEffects::CityReference object) {
    auto & buildQueue = object->EditBuildQueue();
    const auto & unitDefinitions = GameCore::Definitions::GetUnitDefinitions();
    auto unit = unitDefinitions.begin();
    const auto unitEnd = unitDefinitions.end();
    for (; unit != unitEnd; ++unit) {
        const auto unitType = static_cast<GameCore::UnitTypes>((*unit)->GetCollectionIndex());
        const char * domain = (*unit)->GetDomain();
        if (domain && m_UnitDomain == domain)
            buildQueue.ChangeCorpsArmiesProductionDiscount(unitType, -m_amount);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityCorpsArmyProduction.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCorpsArmyProduction>> autoregAdjustCityCorpsArmyProduction;
}
