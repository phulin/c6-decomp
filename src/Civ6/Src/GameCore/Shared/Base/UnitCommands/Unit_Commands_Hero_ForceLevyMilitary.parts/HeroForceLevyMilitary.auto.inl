#pragma once
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_ForceLevyMilitary.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
namespace GameCore::Unit::Commands {
inline void HeroForceLevyMilitary::Register() {
    Manager{}.Edit().Register(Create());
}
}
namespace GameCore::Unit::Commands {
inline HeroForceLevyMilitary* HeroForceLevyMilitary::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Hero_ForceLevyMilitary.cpp"),
        35, 51, 0) HeroForceLevyMilitary();
}
}
namespace GameCore::Unit::Commands {
inline HeroForceLevyMilitary::HeroForceLevyMilitary() {
    m_uiCommandTypeHash = Types::FORCE_LEVY_MILITARY;
    Initialize();
}
}
namespace GameCore::Unit::Commands {
inline bool HeroForceLevyMilitary::CanStart(const GameCore::Unit::Instance* pkUnit,
                                     const Command& kRequest, bool bIsExclusionTest,
                                     ResultsType* pkResults) {
    if (!HeroBaseHandler::CanStart(pkUnit, kRequest, bIsExclusionTest, pkResults)) return false;

    eastl::vector<Localization::String> errors;
    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return false;

    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return false;

    const auto* plot = map->GetPlot(location);
    if (!plot) return false;

    bool bValidTarget = false;
    if (plot->GetOwner() == static_cast<GameCore::PlayerTypes>(-1)) {
        Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_NOT_IN_SUZERAIN_TERRITORY");
        errors.push_back(error);
    } else {
        const auto& minorPlayer = GameCore::Context::Globals::GetPlayer(plot->GetOwner());
        if (!minorPlayer.IsMinor()) {
            Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_NOT_IN_SUZERAIN_TERRITORY");
            errors.push_back(error);
        } else {
            bValidTarget = CanLevyPlayerMilitary(pkUnit->GetOwner(), minorPlayer.GetID(), pkResults);
        }
    }

    if (!bValidTarget && pkResults) {
        if (errors.size() > 0) {
            for (Localization::String text : errors) {
                GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
            }
        }
    }

    return bValidTarget || bIsExclusionTest;
}
}
namespace GameCore::Unit::Commands {
inline bool HeroForceLevyMilitary::CanLevyPlayerMilitary(GameCore::PlayerTypes eMyPlayer,
                                                  GameCore::PlayerTypes eSubjectPlayer,
                                                  ResultsType* pkResults) const {
    if (eMyPlayer == static_cast<GameCore::PlayerTypes>(-1) || eSubjectPlayer == static_cast<GameCore::PlayerTypes>(-1))
        return false;

    GameCore::Context::Globals::GetPlayer(eMyPlayer);
    const auto& subjectPlayer = GameCore::Context::Globals::GetPlayer(eSubjectPlayer);
    if (subjectPlayer.GetInfluence().GetSuzerain() != eMyPlayer) {
        if (!pkResults) return false;
        const auto* capital = subjectPlayer.GetCities().GetCapitalCity();
        Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_NOT_SUZERAIN_OF_CITY");
        error << capital->GetName();
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, error);
        return false;
    }

    if (subjectPlayer.GetInfluence().HasLevyActive()) {
        if (pkResults) {
            Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_LEVY_ACTIVE");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, error);
        }
        return false;
    }

    const auto& units = subjectPlayer.GetUnits().GetList();
    bool bHasUnitsToLevy = false;
    for (const auto& kUnit : units) {
        if (kUnit.CanBeLevied(eSubjectPlayer)) {
            bHasUnitsToLevy = true;
            break;
        }
    }
    if (bHasUnitsToLevy) return bHasUnitsToLevy;

    if (pkResults) {
        Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_NO_LEVY_AVAILABLE");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, error);
    }
    return bHasUnitsToLevy;
}
}
