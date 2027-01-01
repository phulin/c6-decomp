#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_StealPopOnPlotToCreateUnit.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2371170
const char * StealPopOnPlotToCreateUnit::GetTypeName() { return "EFFECT_STEAL_POP_ON_PLOT_TO_CREATE_UNIT"; }

// Linux XP2 RVA 0x2371180
void StealPopOnPlotToCreateUnit::GetTypeInfo(GameEffects::TypeInfo &) {}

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
    if (playerInterface != nullptr && plotInterface != nullptr && playerInterface->GetPlayer() != nullptr) {
        GameCore::UnitTypes unitType = m_UnitType;
        if (m_AllowUniqueOverride) {
            unitType = playerInterface->GetPlayer()->GetUnits().GetBuildUnit(m_UnitType);
        }

        const GameCore::Definition::Unit * unitDefinition =
            GameCore::Definitions::GetUnitDefinitions().Find(static_cast<uint32_t>(m_UnitType));
        if (plotInterface->GetPlotLocation().IsValid() && unitDefinition != nullptr) {
            bool bStolen = false;
            if (plotInterface->GetPlot() != nullptr) {
                GameCore::City::Instance * city = GameCore::City::CManager::EditCity(
                    plotInterface->GetPlot()->GetCityAttributes().GetOwningCity());
                if (city != nullptr && city->GetPopulation() - m_Amount > 0) {
                    city->ChangePopulation(-m_Amount);
                    bStolen = true;
                }
            }
            if (!bStolen) return false;

            GameCore::Unit::Instance * unit = GameCore::Unit::Manager::Edit().InitUnit(
                playerInterface->EditPlayer(), unitType, plotInterface->GetPlotLocation());
            if (unit != nullptr) {
                if (m_AllowAlternative) {
                    GameCore::PlotCoord alternateLocation;
                    const auto placement = GameCore::Unit::Placement::IsValidLocation(
                        unit->GetFormation(), plotInterface->GetPlotLocation(), 16,
                        &alternateLocation, 0x7fffffff, {});
                    if (placement == 2) {
                        GameCore::Unit::Placement::Set(unit->EditFormation(), alternateLocation, 1, 0);
                    } else {
                        uint uMyUnitsHere = 0;
                        const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
                        const GameCore::Map::ComponentIDFixedVector & units = map->GetUnits().GetUnits(
                            unit->GetLocation(), unit->GetLocationLayer());
                        for (auto iterator = units.begin(); iterator != units.end(); ++iterator) {
                            uMyUnitsHere += iterator->GetPlayer() == unit->GetOwner();
                        }
                        if (uMyUnitsHere > 1) {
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
            }
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2371670
bool StealPopOnPlotToCreateUnit::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) { return false; }

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x2371680
bool GameEffects::Effects::StealPopOnPlotToCreateUnit::SupportsRemove() const {
    return false;
}

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::StealPopOnPlotToCreateUnit>> autoregStealPopOnPlotToCreateUnit;

} // namespace
