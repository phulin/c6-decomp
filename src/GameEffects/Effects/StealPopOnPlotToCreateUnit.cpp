#include "GameEffects/Effects/StealPopOnPlotToCreateUnit.hpp"
#include "FixedPointT.hpp"
#include "FixedPointT.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/StealPopOnPlotToCreateUnit.cpp.h"

// Linux XP2 RVA 0x2371680
bool GameEffects::Effects::StealPopOnPlotToCreateUnit::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2371170
const char * StealPopOnPlotToCreateUnit::GetTypeName() { return "EFFECT_STEAL_POP_ON_PLOT_TO_CREATE_UNIT"; }

// Linux XP2 RVA 0x2371180
void StealPopOnPlotToCreateUnit::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2371670
bool StealPopOnPlotToCreateUnit::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) { return false; }

// Linux XP2 RVA 0x2371190
bool StealPopOnPlotToCreateUnit::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_UnitType = static_cast<GameCore::UnitTypes>(arguments.GetDefinitionIndex(
        "UnitType", GameCore::Definitions::GetUnitDefinitions(), 0xffffffff));
    m_AllowUniqueOverride = arguments.GetBooleanValue("AllowUniqueOverride", true);
    m_AllowAlternative = arguments.GetBooleanValue("AllowAlternativeLocation", false);
    m_Amount = arguments.GetNumericValue("Amount", 0).AsInt();
    m_Owner = parameters.Owner;
    return true;
}

// Linux XP2 RVA 0x23712f0
bool StealPopOnPlotToCreateUnit::Apply(const GameEffects::ModifierObjectReference & object, int modifierId) {
    GameEffects::IPlayerInterface * playerInterface =
        m_Owner->QueryInterface<GameEffects::IPlayerInterface>();
    GameEffects::IPlotInterface * plotInterface =
        object->QueryInterface<GameEffects::IPlotInterface>();
    if (playerInterface == nullptr || plotInterface == nullptr) return false;

    if (playerInterface->GetPlayer() == nullptr) return false;

    GameCore::UnitTypes unitType;
    if (m_AllowUniqueOverride) {
        unitType = playerInterface->GetPlayer()->GetUnits().GetBuildUnit(m_UnitType);
    } else {
        unitType = m_UnitType;
    }

    const GameCore::Definition::Unit * unitDefinition =
        GameCore::Definitions::GetUnitDefinitions().Find(static_cast<uint32_t>(m_UnitType));
    const bool validLocation = plotInterface->GetPlotLocation().IsValid();
    if (unitDefinition == nullptr || !validLocation) return true;

    if (plotInterface->GetPlot() == nullptr) return false;

    GameCore::City::Instance * city = GameCore::City::CManager::EditCity(
        plotInterface->GetPlot()->GetCityAttributes().GetOwningCity());
    if (city == nullptr || city->GetPopulation() <= m_Amount) return false;

    city->ChangePopulation(-m_Amount);
    GameCore::Unit::Instance * unit = GameCore::Unit::Manager::Edit().InitUnit(
        playerInterface->EditPlayer(), unitType, plotInterface->GetPlotLocation());
    if (unit == nullptr) return true;

    if (m_AllowAlternative) {
        GameCore::PlotCoord alternateLocation;
        const auto placement = GameCore::Unit::Placement::IsValidLocation(
            unit->GetFormation(), plotInterface->GetPlotLocation(), 16,
            &alternateLocation, 0x7fffffff, {});
        if (placement == 2) {
            GameCore::Unit::Placement::Set(unit->EditFormation(), alternateLocation, 1, 0);
        } else {
            const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
            const GameCore::Map::ComponentIDFixedVector & units = map->GetUnits().GetUnits(
                unit->GetLocation(), unit->GetLocationLayer());
            int sameOwnerCount = 0;
            for (auto iterator = units.begin(); iterator != units.end(); ++iterator) {
                sameOwnerCount += iterator->GetPlayer() == unit->GetOwner();
            }
            if (sameOwnerCount > 1) {
                const GameCore::Map::Plot::Instance * alternatePlot =
                    GameCore::Unit::Placement::FindAlternateLocation(
                        unit, plotInterface->GetPlotLocation(), 3, true, {});
                if (alternatePlot != nullptr) {
                    GameCore::Unit::Placement::Set(
                        unit->EditFormation(), alternatePlot->GetLocation(), 1, 0);
                }
            }
        }
    }

    if (!unit->GetLocation().IsValid()) {
        GameCore::Unit::Manager::Edit().DestroyUnit(unit, false);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/StealPopOnPlotToCreateUnit.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::StealPopOnPlotToCreateUnit>> autoregStealPopOnPlotToCreateUnit;
}
