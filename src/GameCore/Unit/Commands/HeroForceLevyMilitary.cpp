#include "GameCore/Unit/Commands/HeroForceLevyMilitary.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "FixedPointT.hpp"
#include "FixedPointT.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/Unit/Commands/HeroForceLevyMilitary.cpp.h"

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d85e90
void HeroForceLevyMilitary::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d85f10
HeroForceLevyMilitary* HeroForceLevyMilitary::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_ForceLevyMilitary.cpp",
        35, 51, 0) HeroForceLevyMilitary();
}

// Linux XP2 RVA 0x2d85f80
HeroForceLevyMilitary::HeroForceLevyMilitary() {
    m_uiCommandTypeHash = Types::FORCE_LEVY_MILITARY;
    Initialize();
}

// Linux XP2 RVA 0x2d85fd0
bool HeroForceLevyMilitary::CanStart(const GameCore::Unit::Instance* pkUnit,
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

// Linux XP2 RVA 0x2d861b0
bool HeroForceLevyMilitary::CanLevyPlayerMilitary(GameCore::PlayerTypes eMyPlayer,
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

// Linux XP2 RVA 0x2d86390
void HeroForceLevyMilitary::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return;

    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return;

    const auto* plot = map->GetPlot(location);
    if (!plot) return;

    auto& ownerPlayer = GameCore::Context::Globals::EditPlayer(pkUnit->GetOwner());
    const auto cost = ownerPlayer.GetInfluence().GetLevyMilitaryCost(plot->GetOwner());
    const GameCore::FixedPoint amount(cost);
    ownerPlayer.GrantYield(GameCore::YIELD_GOLD, amount);
    ownerPlayer.EditInfluence().LevyMilitary(plot->GetOwner());

    GameCore::Reporting::Event::Send(
        0xfe5ae7d7u, pkUnit->GetComponentID(),
        pkUnit->GetLocation(), pkUnit->GetX(), pkUnit->GetY());
    HeroBaseHandler::Start(pkUnit, kCommand);
}

} // namespace GameCore::Unit::Commands
