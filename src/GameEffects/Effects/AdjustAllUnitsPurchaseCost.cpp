#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustAllUnitsPurchaseCost.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustAllUnitsPurchaseCost.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cd490
const char * AdjustAllUnitsPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_ALL_UNITS_PURCHASE_COST"; }

// Linux XP2 RVA 0x23cd4a0
void AdjustAllUnitsPurchaseCost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cd4b0
bool AdjustAllUnitsPurchaseCost::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_UnitDomain = args.GetStringValue("UnitDomain", "");
    m_bCivilian = args.GetBooleanValue("IncludeCivilian", false);
    return true;
}

// Linux XP2 RVA 0x23cd620
bool AdjustAllUnitsPurchaseCost::Apply(GameEffects::CityReference object) {
    const auto & units = GameCore::Definitions::GetUnitDefinitions();
    auto it = units.begin();
    const auto end = units.end();
    while (it != end) {
        const auto unitIndex = (*it)->GetCollectionIndex();
        if (unitIndex != UINT32_MAX) {
            const auto * domain = (*it)->GetDomain();
            if (domain && (m_UnitDomain == domain || m_UnitDomain == ""
                           || m_UnitDomain == "DOMAIN_ALL")) {
                if (GameCore::Definition::Utility::NameToFormationClassType(
                        (*it)->GetFormationClassHash())
                        != GameCore::FormationClassTypes::FORMATION_CLASS_CIVILIAN
                    || m_bCivilian) {
                    object->EditGold().ChangeUnitCostModifier(
                        GameCore::UnitTypes(unitIndex), m_iAmount);
                }
            }
        }
        ++it;
    }
    return true;
}

// Linux XP2 RVA 0x23cd7e0
bool AdjustAllUnitsPurchaseCost::Remove(GameEffects::CityReference object) {
    const auto & units = GameCore::Definitions::GetUnitDefinitions();
    auto it = units.begin();
    const auto end = units.end();
    while (it != end) {
        const auto unitIndex = (*it)->GetCollectionIndex();
        if (unitIndex != UINT32_MAX) {
            const auto * domain = (*it)->GetDomain();
            if (domain && (m_UnitDomain == domain || m_UnitDomain == ""
                           || m_UnitDomain == "DOMAIN_ALL")) {
                if (GameCore::Definition::Utility::NameToFormationClassType(
                        (*it)->GetFormationClassHash())
                        != GameCore::FormationClassTypes::FORMATION_CLASS_CIVILIAN
                    || m_bCivilian) {
                    object->EditGold().ChangeUnitCostModifier(
                        GameCore::UnitTypes(unitIndex),
                        static_cast<int>(0u - static_cast<unsigned int>(m_iAmount)));
                }
            }
        }
        ++it;
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustAllUnitsPurchaseCost.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitsPurchaseCost>> autoregAdjustAllUnitsPurchaseCost;
}
