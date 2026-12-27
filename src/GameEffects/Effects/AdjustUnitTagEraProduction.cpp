#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustUnitTagEraProduction.hpp"
#include "GameCore/City/BuildQueue.hpp"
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
#include "au/GameEffects/Effects/AdjustUnitTagEraProduction.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235b940
const char * AdjustUnitTagEraProduction::GetTypeName() { return "EFFECT_ADJUST_UNIT_TAG_ERA_PRODUCTION"; }

// Linux XP2 RVA 0x235b950
void AdjustUnitTagEraProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235b960
bool AdjustUnitTagEraProduction::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_ClassTag = args.GetStringValue("UnitPromotionClass", "");
    m_EraType = GameCore::EraTypes(
        args.GetDefinitionIndex("EraType", GameCore::Definitions::GetEraDefinitions(), UINT32_MAX));
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x235bad0
bool AdjustUnitTagEraProduction::Apply(GameEffects::CityReference object) {
    auto & buildQueue = object->EditBuildQueue();
    const auto & classTag = m_ClassTag;
    const auto & units = GameCore::Definitions::GetUnitDefinitions();
    auto it = units.begin();
    const auto end = units.end();
    for (; it != end; ++it) {
        const auto unitType = (*it)->GetCollectionIndex();
        const auto * unitClassTag = (*it)->GetPromotionClass();
        if (!unitClassTag || classTag != unitClassTag)
            continue;
        const auto eraType = m_EraType;
        const auto era = GameCore::Unit::Manager::Get().GetEra(*it);
        if (eraType == era || m_EraType == GameCore::EraTypes::NO_ERA)
            buildQueue.ChangeProductionModifier(GameCore::UnitTypes(unitType), m_Amount);
    }
    return true;
}

// Linux XP2 RVA 0x235bbf0
bool AdjustUnitTagEraProduction::Remove(GameEffects::CityReference object) {
    auto & buildQueue = object->EditBuildQueue();
    const auto & classTag = m_ClassTag;
    const auto & units = GameCore::Definitions::GetUnitDefinitions();
    auto it = units.begin();
    const auto end = units.end();
    for (; it != end; ++it) {
        const auto unitType = (*it)->GetCollectionIndex();
        const auto * unitClassTag = (*it)->GetPromotionClass();
        if (!unitClassTag || classTag != unitClassTag)
            continue;
        const auto eraType = m_EraType;
        const auto era = GameCore::Unit::Manager::Get().GetEra(*it);
        if (eraType == era || m_EraType == GameCore::EraTypes::NO_ERA)
            buildQueue.ChangeProductionModifier(
                GameCore::UnitTypes(unitType), static_cast<int>(0u - static_cast<unsigned int>(m_Amount)));
    }
    return true;
}
} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitTagEraProduction.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTagEraProduction>> autoregAdjustUnitTagEraProduction;
}
