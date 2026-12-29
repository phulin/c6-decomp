#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_ForceLevyMilitary.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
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
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::Unit::Commands {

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

// Linux XP2 RVA 0x2d85e90
void HeroForceLevyMilitary::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d85f10
HeroForceLevyMilitary* HeroForceLevyMilitary::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Hero_ForceLevyMilitary.cpp"),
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

} // namespace GameCore::Unit::Commands
