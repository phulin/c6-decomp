#pragma once
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_KillWeakerUnit.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Reconstruction/src/Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline const HeroKillWeakerUnit::ClassParameters* HeroKillWeakerUnit::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}
}
namespace GameCore::Unit::Commands {
inline HeroKillWeakerUnit::HeroKillWeakerUnit() : m_iRange(1) {
    m_uiCommandTypeHash = Types::KILL_WEAKER_UNIT;
    m_bEndsTurn = false;
    m_bOneUsePerTurn = true;
    m_iMovesCost = 1;
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash);
    if (command) {
        m_iRange = static_cast<int>(command->GetProperty(0x9b2c6706u));
    }
    Initialize();
}
}
namespace GameCore::Unit::Commands {
inline GameCore::Unit::Commands::HeroKillWeakerUnit::ClassParameters * HeroKillWeakerUnit::EditParameters(GameCore::SharedParameters::InstanceRef parameters) {
    return static_cast<ClassParameters*>(parameters.get());
}
}
namespace GameCore::Unit::Commands {
inline HeroKillWeakerUnit* HeroKillWeakerUnit::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Hero_KillWeakerUnit.cpp"),
        37, 51, 0) HeroKillWeakerUnit();
}
}
namespace GameCore::Unit::Commands {
inline bool HeroKillWeakerUnit::CanStart(const GameCore::Unit::Instance* pkUnit,
                                  const Command& kRequest, bool bIsExclusionTest,
                                  ResultsType* pkResults) {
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
inline bool HeroKillWeakerUnit::PlotHasValidTarget(
    const GameCore::Unit::Instance* pkUnit, const GameCore::Map::Plot::Instance& kPlot) {
    if (!kPlot.GetUnitCount()) return false;

    const auto& player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto& visibility = player.GetVisibility();
    {
        const GameCore::PlotCoord location(kPlot.GetLocation());
        if (!visibility.IsVisible(location)) return false;
    }

    const auto combat = pkUnit->GetCombat(true);
    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return false;

    const auto& units = map->GetUnits();
    const auto layer = pkUnit->GetLocationLayer();
    const auto& occupants = units.GetUnits(kPlot.GetLocation(), layer);
    auto unit = occupants.begin();
    const auto end = occupants.end();
    for (; unit != end; ++unit) {
        const auto& diplomacy = player.GetDiplomacy();
        if (!diplomacy.IsAtWarWith(unit->GetOwner())) continue;

        const auto& targetPlayer = GameCore::Context::Globals::GetPlayer(unit->GetOwner());
        const auto* target = targetPlayer.GetUnits().Find(unit->GetID());
        if (!target) continue;
        if (!target->IsCombat()) continue;
        if (target->GetCombat(true) < combat) return true;
    }
    return false;
}
}
namespace GameCore::Unit::Commands {
inline void HeroKillWeakerUnit::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const auto owner = pkUnit->GetOwner();
    const auto combat = pkUnit->GetCombat(true);
    const auto location = GetParameters(kCommand.pkParameters)->AsLocation();
    if (!location.IsValid()) return;

    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return;

    const auto& occupants = map->GetUnits().GetUnits(location);
    GameCore::Player::ComponentID selected;
    auto unit = occupants.begin();
    const auto end = occupants.end();
    for (; unit != end; ++unit) {
        if (unit->GetOwner() == owner) continue;

        const auto* target = GameCore::Unit::CManager::GetUnit(*unit);
        if (!target) continue;
        if (!target->IsCombat()) continue;
        if (target->GetCombat(true) >= combat) continue;

        if (selected.IsInvalid()) selected = *unit;
        if (target->GetDomain() == pkUnit->GetDomain()) {
            selected = *unit;
            break;
        }
    }

    if (!selected.IsValid()) return;

    auto& player = GameCore::Context::Globals::GetPlayer(selected.GetOwner());
    auto* target = player.EditUnits().Find(selected.GetID());
    if (!target) return;

    GameCore::Reporting::Event::Send(
        0x58692e31u, target->GetLocation(),
        pkUnit->GetX(), pkUnit->GetY());
    player.EditUnits().DelayedDestroy(target);

    GameCore::Reporting::Event::Send(
        0x81748a58u, pkUnit->GetComponentID(),
        pkUnit->GetLocation(), pkUnit->GetX(), pkUnit->GetY());

    HeroBaseHandler::Start(pkUnit, kCommand);
}
}
