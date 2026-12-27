#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustUnitDomainProduction.hpp"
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
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitDomainProduction.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2356aa0
const char * AdjustUnitDomainProduction::GetTypeName() { return "EFFECT_ADJUST_UNIT_DOMAIN_PRODUCTION"; }

// Linux XP2 RVA 0x2356ab0
void AdjustUnitDomainProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2356ac0
bool AdjustUnitDomainProduction::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Domain = args.GetStringValue("Domain", "");
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2356c00
bool AdjustUnitDomainProduction::Apply(GameEffects::CityReference object) {
    auto & buildQueue = object->EditBuildQueue();
    const auto & units = GameCore::Definitions::GetUnitDefinitions();
    auto it = units.begin();
    const auto end = units.end();
    while (it != end) {
        const auto unitType = GameCore::UnitTypes((*it)->GetCollectionIndex());
        const auto * domain = (*it)->GetDomain();
        if (domain && m_Domain == domain)
            buildQueue.ChangeProductionModifier(unitType, m_Amount);
        ++it;
    }
    return true;
}

// Linux XP2 RVA 0x2356d00
bool AdjustUnitDomainProduction::Remove(GameEffects::CityReference object) {
    auto & buildQueue = object->EditBuildQueue();
    const auto & units = GameCore::Definitions::GetUnitDefinitions();
    auto it = units.begin();
    const auto end = units.end();
    while (it != end) {
        const auto unitType = GameCore::UnitTypes((*it)->GetCollectionIndex());
        const auto * domain = (*it)->GetDomain();
        if (domain && m_Domain == domain)
            buildQueue.ChangeProductionModifier(
                unitType, static_cast<int>(-static_cast<unsigned int>(m_Amount)));
        ++it;
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitDomainProduction.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDomainProduction>> autoregAdjustUnitDomainProduction;
}
