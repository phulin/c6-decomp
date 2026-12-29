#pragma once
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_TransformUnit.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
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
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Hero_TransformUnit.cpp"),
        40, 51, 0) HeroTransformUnit();
}
}
namespace GameCore::Unit::Commands {
inline SharedParameters::InstanceRef HeroTransformUnit::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Hero_TransformUnit.cpp"),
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
