#include "GameEffects/Effects/GrantFreeUnitOnPlot.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantFreeUnitOnPlot.cpp.h"

// Linux XP2 RVA 0x236b990
bool GameEffects::Effects::GrantFreeUnitOnPlot::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236b530
const char * GrantFreeUnitOnPlot::GetTypeName() { return "EFFECT_GRANT_FREE_UNIT_ON_PLOT"; }

// Linux XP2 RVA 0x236b540
void GrantFreeUnitOnPlot::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236b550
bool GrantFreeUnitOnPlot::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_UnitType = GameCore::UnitTypes(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), -1));
    m_AllowUniqueOverride = args.GetBooleanValue("AllowUniqueOverride", true);
    m_AllowAlternative = args.GetBooleanValue("AllowAlternativeLocation", false);
    m_Owner = parameters.Owner;
    return true;
}

// Linux XP2 RVA 0x236b670
bool GrantFreeUnitOnPlot::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto * playerInterface = m_Owner->QueryInterface<GameEffects::IPlayerInterface>();
    auto * plotInterface = object->QueryInterface<GameEffects::IPlotInterface>();
    bool result = false;
    if (playerInterface != nullptr && plotInterface != nullptr) {
        if (playerInterface->GetPlayer() != nullptr) {
            GameCore::UnitTypes unitType;
            if (m_AllowUniqueOverride) {
                unitType = playerInterface->GetPlayer()->GetUnits().GetBuildUnit(m_UnitType);
            } else {
                unitType = m_UnitType;
            }

            auto * unitDefinition = GameCore::Definitions::GetUnitDefinitions().Find(
                static_cast<uint32_t>(m_UnitType));
            const bool validLocation = plotInterface->GetPlotLocation().IsValid();
            result = true;
            if (unitDefinition != nullptr && validLocation) {
                auto * unit = GameCore::Unit::Manager::Edit().InitUnit(
                    playerInterface->EditPlayer(), unitType, plotInterface->GetPlotLocation());
                if (unit != nullptr) {
                    if (m_AllowAlternative) {
                        GameCore::PlotCoord alternateLocation;
                        const auto placement = GameCore::Unit::Placement::IsValidLocation(unit->GetFormation(),
                                plotInterface->GetPlotLocation(), 16, &alternateLocation,
                                0x7fffffff, {});
                        if (placement == 2) {
                            GameCore::Unit::Placement::Set(unit->EditFormation(), alternateLocation, 1, 0);
                        } else {
                            const GameCore::Map::ComponentIDFixedVector & units =
                                GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(
                                    unit->GetLocation(), unit->GetLocationLayer());
                            int ownerCount = 0;
                            for (auto it = units.begin(); it != units.end(); ++it) {
                                if (it->GetPlayer() == unit->GetOwner()) ++ownerCount;
                            }
                            if (ownerCount > 1) {
                                const auto * alternatePlot = GameCore::Unit::Placement::FindAlternateLocation(
                                    unit, plotInterface->GetPlotLocation(), 3, true, {});
                                if (alternatePlot != nullptr) {
                                    GameCore::Unit::Placement::Set(unit->EditFormation(),
                                        alternatePlot->GetLocation(), 1, 0);
                                }
                            }
                        }
                    }

                    if (!unit->GetLocation().IsValid()) {
                        GameCore::Unit::Manager::Edit().DestroyUnit(unit, false);
                    }
                }
            }
        }
    }
    return result;
}

// Linux XP2 RVA 0x236b980
bool GrantFreeUnitOnPlot::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantFreeUnitOnPlot.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitOnPlot>> autoregGrantFreeUnitOnPlot;
}
