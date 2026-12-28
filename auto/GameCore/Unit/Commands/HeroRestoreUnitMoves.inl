#pragma once
#include "GameCore/Unit/Commands/HeroRestoreUnitMoves.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline void HeroRestoreUnitMoves::Register() {
    Manager{}.Edit().Register(Create());
}
}
namespace GameCore::Unit::Commands {
inline const HeroRestoreUnitMoves::ClassParameters* HeroRestoreUnitMoves::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}
}
namespace GameCore::Unit::Commands {
inline HeroRestoreUnitMoves::HeroRestoreUnitMoves() : m_iRange(1) {
    m_uiCommandTypeHash = Types::RESTORE_UNIT_MOVES;
    m_iChargesRequired = 0;
    m_bEndsTurn = false;
    m_bOneUsePerTurn = true;
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash);
    if (command) {
        m_iRange = static_cast<int>(command->GetProperty(0x9b2c6706u));
    }
    Initialize();
}
}
namespace GameCore::Unit::Commands {
inline bool HeroRestoreUnitMoves::PlotHasValidTarget(const GameCore::Unit::Instance* pkUnit,
                                              const GameCore::Map::Plot::Instance& kPlot) {
    if (!kPlot.GetUnitCount()) return false;

    const auto* map = Context::Globals::GetMap();
    if (!map) return false;

    const auto& unitContainer = map->GetUnits();
    const auto layer = pkUnit->GetLocationLayer();
    const auto location = kPlot.GetLocation();
    const auto& units = unitContainer.GetUnits(location, layer);
    auto unit = units.begin();
    const auto end = units.end();
    for (; unit != end; ++unit) {
        if (unit->GetOwner() != pkUnit->GetOwner()) continue;
        if (unit->GetID() == pkUnit->GetID()) continue;

        const auto* target = GameCore::Unit::CManager::GetUnit(*unit);
        if (target && target->HasMoved()) return true;
    }
    return false;
}
}
namespace GameCore::Unit::Commands {
inline GameCore::Unit::Commands::HeroRestoreUnitMoves::ClassParameters * HeroRestoreUnitMoves::EditParameters(GameCore::SharedParameters::InstanceRef parameters) {
    return static_cast<ClassParameters*>(parameters.get());
}
}
namespace GameCore::Unit::Commands {
inline HeroRestoreUnitMoves* HeroRestoreUnitMoves::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_RestoreUnitMoves.cpp",
        35, 51, 0) HeroRestoreUnitMoves();
}
}
namespace GameCore::Unit::Commands {
inline SharedParameters::InstanceRef HeroRestoreUnitMoves::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_RestoreUnitMoves.cpp",
        166, 51, 0) ClassParameters());
}
}
namespace GameCore::Unit::Commands {
inline bool HeroRestoreUnitMoves::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest,
                                    bool bIsExclusionTest, ResultsType* pkResults) {
    if (!HeroBaseHandler::CanStart(pkUnit, kRequest, bIsExclusionTest, pkResults)) return false;

    bool bValidTarget = false;
    GameCore::PlotCoord kSourceLocation(pkUnit->GetLocation());
    if (!kSourceLocation.IsValid()) return false;
    const auto* pkMap = Context::Globals::GetMap();
    if (!pkMap) return false;
    pkMap->GetUnits();

    GameCore::PlotCoord kTargetLocation;
    if (kRequest.pkParameters) {
        kTargetLocation = GetParameters(kRequest.pkParameters)->AsLocation();
    }

    if (!kTargetLocation.IsValid()) {
        eastl::vector<unsigned int> aTargetPlots;
        aTargetPlots.reserve(32);

        auto iterateLocalPlotsFcn = [pkUnit, &aTargetPlots](const GameCore::Map::Plot::Instance* plot) {
            if (plot && PlotHasValidTarget(pkUnit, *plot)) {
                aTargetPlots.push_back(plot->GetIndex());
            }
        };
        pkMap->IterateNeighbors(kSourceLocation, m_iRange, iterateLocalPlotsFcn);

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
        if (pkMap->GetPlotDistance(pkUnit->GetLocation(), kTargetLocation) > m_iRange) {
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
inline void HeroRestoreUnitMoves::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const auto owner = pkUnit->GetOwner();
    const auto location = GetParameters(kCommand.pkParameters)->AsLocation();
    if (!location.IsValid()) return;

    const auto* map = Context::Globals::GetMap();
    if (!map) return;

    const auto& units = map->GetUnits().GetUnits(location);
    for (const auto& unitID : units) {
        if (unitID.GetOwner() != owner) continue;

        auto* unit = GameCore::Unit::CManager::EditUnit(unitID);
        if (!unit) continue;

        GameCore::Unit::Manager::Edit().RestoreAttacksRemaining(unit);
        GameCore::Unit::Manager::Edit().RestoreMovement(unit->EditFormation());
        Reporting::Event::Send(0x1a542b65u, unit->GetLocation(),
                               unit->GetX(), unit->GetY());
    }

    Reporting::Event::Send(0x81748a58u, pkUnit->GetComponentID(),
                           pkUnit->GetLocation(), pkUnit->GetX(), pkUnit->GetY());
    HeroBaseHandler::Start(pkUnit, kCommand);
}
}
