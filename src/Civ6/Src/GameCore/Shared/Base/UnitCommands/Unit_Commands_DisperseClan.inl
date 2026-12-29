#pragma once

#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_DisperseClan.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline DisperseClan::DisperseClan() {
    m_uiCommandTypeHash = Types::TREAT_WITH_CLAN_DISPERSE;
    m_eBarbCampImprovement = Context::Globals::GetMap()->GetImprovementBuilder().GetBarbarianCampImprovement();
    if (const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash))
        m_uiXPReward = command->GetProperty(0x8d7ed1abu);
}
}
namespace GameCore::Unit::Commands {
inline int DisperseClan::GetDispersalXPReward() {
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(Types::TREAT_WITH_CLAN_DISPERSE);
    return command ? static_cast<int>(command->GetProperty(0x8d7ed1abu)) : 0;
}
}
namespace GameCore::Unit::Commands {
inline DisperseClan* DisperseClan::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_DisperseClan.cpp"),
        29, 51, 0) DisperseClan();
}
}
namespace GameCore::Unit::Commands {
inline bool DisperseClan::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest,
                            bool bIsExclusionTest, ResultsType* pkResults) {
    if (!Barbarian::Manager::Get().GetClansManager().IsActive()) return false;
    if (!pkUnit->CanMove()) return false;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return false;

    const auto* map = Context::Globals::GetMap();
    if (!map) return false;

    const auto* plot = map->GetPlot(location);
    if (!plot || !pkUnit->IsCombat()) return false;

    const auto improvement = plot->GetImprovementType();
    if (improvement == static_cast<GameCore::ImprovementTypes>(-1) || improvement != m_eBarbCampImprovement) {
        if (pkResults) {
            Localization::String text("LOC_UNITCOMMAND_FAILURE_CLANS_NOT_ON_CAMP");
            Reporting::AddString(*pkResults, 0x87150719u, text);
        }
        return false;
    }

    if (pkResults) {
        const Localization::String text = GetCommandHelpText(pkUnit->GetOwner(), pkUnit);
        Reporting::AddString(*pkResults, 0xa3540d8du, text);
    }
    return true;
}
}
namespace GameCore::Unit::Commands {
inline void DisperseClan::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return;

    const auto* plot = Context::Globals::GetMap()->GetPlot(location);
    if (!plot) return;

    plot->GetImprovementType();
    pkUnit->FinishMoves();
    Barbarian::Manager::Edit().EditClansManager().ClearCamp(location, pkUnit->GetOwner(), pkUnit);
    BaseHandler::Start(pkUnit, kCommand);
}
}
