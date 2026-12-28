#pragma once
#include "GameCore/Unit/Commands/HeroTransformUnit.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/UnitCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Rules/Units/Shared/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "Localization/String.hpp"
#include "Types/Vector.inl"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline void HeroTransformUnit::Register() {
    Manager{}.Edit().Register(Create());
}
}
namespace GameCore::Unit::Commands {
inline const HeroTransformUnit::ClassParameters* HeroTransformUnit::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}
}
namespace GameCore::Unit::Commands {
inline HeroTransformUnit::HeroTransformUnit() : m_iTargetUnitLifespan(10) {
    m_uiCommandTypeHash = Types::TRANSFORM_UNIT;
    m_bEndsTurn = false;
    m_bOneUsePerTurn = true;
    m_iMovesCost = 1;
    m_uiTargetUnitTypeHash = Utilities::MakeHash("UNIT_QUESTING_KNIGHT");
    if (const GameCore::Definition::Unit* const pkTargetUnitInfo =
            Definitions::GetUnitDefinitions().Find(m_uiTargetUnitTypeHash)) {
        const GameCore::UnitTypes eTargetUnitType =
            static_cast<GameCore::UnitTypes>(pkTargetUnitInfo->GetCollectionIndex());
        m_iTargetUnitLifespan = Rules::Units::Shared::Instance::GetUnitBaseLifespan(eTargetUnitType);
    }
    Initialize();
}
}
namespace GameCore::Unit::Commands {
inline GameCore::Unit::Commands::HeroTransformUnit::ClassParameters * HeroTransformUnit::EditParameters(GameCore::SharedParameters::InstanceRef parameters) {
    return static_cast<ClassParameters*>(parameters.get());
}
}
namespace GameCore::Unit::Commands {
inline HeroTransformUnit* HeroTransformUnit::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_TransformUnit.cpp",
        40, 51, 0) HeroTransformUnit();
}
}
namespace GameCore::Unit::Commands {
inline SharedParameters::InstanceRef HeroTransformUnit::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_TransformUnit.cpp",
        203, 51, 0) ClassParameters());
}
}
namespace GameCore::Unit::Commands {
inline bool HeroTransformUnit::CanStart(const GameCore::Unit::Instance* pkUnit,
                                 const GameCore::Unit::Commands::Command& kRequest,
                                 bool bIsExclusionTest,
                                 GameCore::Unit::Commands::ResultsType* pkResults) {
    if (!HeroBaseHandler::CanStart(pkUnit, kRequest, bIsExclusionTest, pkResults)) return false;

    if (!Definitions::GetUnitDefinitions().Find(m_uiTargetUnitTypeHash)) return false;

    bool bValidTarget = false;
    GameCore::PlotCoord kSourceLocation(pkUnit->GetLocation());
    const auto* pkMap = Context::Globals::GetMap();
    if (!pkMap) return false;
    pkMap->GetUnits();
    const int iRange = 1;

    GameCore::PlotCoord kTargetLocation;
    if (kRequest.pkParameters) {
        kTargetLocation = GetParameters(kRequest.pkParameters)->AsLocation();
    }

    if (!kTargetLocation.IsValid()) {
        eastl::vector<unsigned int> aTargetPlots;
        aTargetPlots.reserve(32);

        auto iterateLocalPlotsFcn = [this, pkUnit, &aTargetPlots](const GameCore::Map::Plot::Instance* plot) {
            if (plot && PlotHasValidTarget(pkUnit, *plot)) {
                aTargetPlots.push_back(plot->GetIndex());
            }
        };
        pkMap->IterateNeighbors(kSourceLocation, iRange, iterateLocalPlotsFcn);

        if (aTargetPlots.size() > 0) {
            if (pkResults) {
                pkResults->SetVariant(0x7341ab55u, &aTargetPlots.front(), aTargetPlots.size());
            }
            return true;
        }
    } else {
        bValidTarget = true;
        const auto* pTargetPlot = pkMap->GetPlot(kTargetLocation);
        if (!pTargetPlot || !PlotHasValidTarget(pkUnit, *pTargetPlot)) {
            bValidTarget = false;
        }
        if (pkMap->GetPlotDistance(pkUnit->GetLocation(), kTargetLocation) > iRange) {
            bValidTarget = false;
        }
    }

    if (!bValidTarget && pkResults) {
        Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_NO_TARGETS");
        Reporting::AddString(*pkResults, 0x87150719u, error);
    }
    return bValidTarget || bIsExclusionTest;
}
}
namespace GameCore::Unit::Commands {
inline bool HeroTransformUnit::PlotHasValidTarget(
    const GameCore::Unit::Instance* pkUnit,
    const GameCore::Map::Plot::Instance& kPlot) {
    if (!kPlot.GetUnitCount()) return false;

    const auto& visibility = Context::Globals::GetPlayer(pkUnit->GetOwner()).GetVisibility();
    {
        const GameCore::PlotCoord location(kPlot.GetLocation());
        if (!visibility.IsVisible(location)) return false;
    }

    const auto* map = Context::Globals::GetMap();
    if (!map) return false;

    const auto& unitContainer = map->GetUnits();
    const auto layer = pkUnit->GetLocationLayer();
    const auto& units = unitContainer.GetUnits(kPlot.GetLocation(), layer);
    for (const auto& unit : units) {
        if (unit.GetOwner() != pkUnit->GetOwner()) continue;
        if (unit.GetID() == pkUnit->GetID()) continue;

        const auto* target = GameCore::Unit::CManager::GetUnit(unit);
        if (!target) continue;
        if (target->GetDefinition()->GetTypeHash() == m_uiTargetUnitTypeHash) continue;
        if (!target->IsCombat()) continue;
        if (target->GetDomain() != static_cast<GameCore::DomainTypes>(2)) continue;
        const auto* formation = target->GetFormation();
        if (!formation) continue;
        if (formation->GetUnitCount() > 1) continue;
        if (target->IsHero()) return false;

        const auto* definition = target->GetDefinition();
        if (definition) {
            const auto* promotionClass = definition->GetPromotionClassReference();
            if (promotionClass && promotionClass->GetTypeHash() == 0x0d3ca786u) return false;
        }
        return true;
    }
    return false;
}
}
namespace GameCore::Unit::Commands {
inline void HeroTransformUnit::Start(GameCore::Unit::Instance* pkUnit,
                              const GameCore::Unit::Commands::Command& kCommand) {
    if (!pkUnit) return;

    if (!Definitions::GetUnitDefinitions().Find(m_uiTargetUnitTypeHash)) return;

    const GameCore::PlotCoord location = GetParameters(kCommand.pkParameters)->AsLocation();
    if (!location.IsValid()) return;

    const auto* map = Context::Globals::GetMap();
    if (!map) return;

    auto& player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    auto& playerUnits = player.EditUnits();
    auto& unitManager = GameCore::Unit::Manager::Edit();
    const auto& unitContainer = map->GetUnits();
    const auto& units = unitContainer.GetUnits(location, pkUnit->GetLocationLayer());
    auto unitID = units.begin();
    const auto end = units.end();
    for (; unitID != end; ++unitID) {
        auto* target = GameCore::Unit::CManager::EditUnit(*unitID);
        if (!target) continue;

        const GameCore::PlotCoord targetLocation(target->GetLocation());
        if (!targetLocation.IsValid()) continue;

        const int damage = target->GetDamage();
        unitManager.DestroyUnit(target, false);

        GameCore::Unit::InitializationParameters parameters;
        parameters.m_eUnitTypeHash = m_uiTargetUnitTypeHash;
        auto* transformed = playerUnits.Create(parameters, targetLocation.x, targetLocation.y, nullptr);
        transformed->SetDamage(damage);
        unitManager.RestoreAttacksRemaining(transformed);
        unitManager.RestoreMovement(transformed->EditFormation());
        break;
    }

    Reporting::Event::Send(0x81748a58u, pkUnit->GetComponentID(),
                           pkUnit->GetLocation(), pkUnit->GetX(), pkUnit->GetY());
    HeroBaseHandler::Start(pkUnit, kCommand);
}
}
namespace GameCore::Unit::Commands {
inline Localization::String HeroTransformUnit::GetCommandHelpText(
    GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    Localization::String text = BaseHandler::GetCommandHelpText(ePlayer, pkUnit);
    text << m_iTargetUnitLifespan;
    return text;
}
}
