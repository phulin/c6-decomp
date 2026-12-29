#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_NavalGoldRaid.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Improvements/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/Unit/Commands/HeroNavalGoldRaid.cpp.h"

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d88070
bool HeroNavalGoldRaid::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest,
                                 bool bIsExclusionTest, ResultsType* pkResults) {
    if (!HeroBaseHandler::CanStart(pkUnit, kRequest, bIsExclusionTest, pkResults)) return false;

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

        auto iterateLocalPlotsFcn = [pkUnit, &aTargetPlots](const GameCore::Map::Plot::Instance* plot) {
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

// Linux XP2 RVA 0x2d88480
void HeroNavalGoldRaid::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const auto location = GetParameters(kCommand.pkParameters)->AsLocation();
    if (!location.IsValid()) return;
    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return;

    auto& player = GameCore::Context::Globals::EditPlayer(pkUnit->GetOwner());
    const auto& unitContainer = map->GetUnits();
    const auto layer = pkUnit->GetLocationLayer();
    const auto& occupants = unitContainer.GetUnits(location, layer);
    bool hasLandUnit = false;
    if (occupants.size()) {
        auto unit = occupants.begin();
        const auto end = occupants.end();
        for (; unit != end; ++unit) {
            const auto* target = GameCore::Unit::CManager::GetUnit(*unit);
            if (!target) continue;
            if (target->GetDomain() != static_cast<GameCore::DomainTypes>(0)) continue;

            auto* editTarget = GameCore::Unit::CManager::EditUnit(*unit);
            GameCore::Reporting::Event::Send(
                0x202a89ddu, pkUnit->GetComponentID(),
                editTarget->GetLocation(), editTarget->GetX(), editTarget->GetY());
            GameCore::Unit::Manager::Edit().ChangeDamage(editTarget, 50, player.GetID());
            hasLandUnit = true;
            break;
        }
    }

    if (!hasLandUnit) {
        auto& clans = GameCore::Barbarian::Manager::Edit().EditClansManager();
        if (clans.IsActive()) {
            clans.ClearCamp(location, pkUnit->GetOwner(), pkUnit);
        } else {
            auto* plot = GameCore::Context::Globals::EditMap()->EditPlot(location);
            GameCore::Rules::Improvements::Get().UnitActivateImprovement(pkUnit, plot);
        }
        GameCore::Reporting::Event::Send(
            0x202a89ddu, pkUnit->GetComponentID(), location,
            location.x, location.y);
    }
    const int gold = GetCurrentScaledValue(player.GetID(), m_iBaseRaidGold, true);
    player.GrantYield(GameCore::YIELD_GOLD, FixedPointT<8>(gold));
    Localization::String message = Localization::Lookup("LOC_WORLD_GOLD_INCREASE_FLOATER");
    message << gold;
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x45b517d6u, 0), pkUnit->GetComponentID(),
        pkUnit->GetLocation(), message);

    HeroBaseHandler::Start(pkUnit, kCommand);
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

void HeroNavalGoldRaid::Register() {
    Manager{}.Edit().Register(Create());
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

SharedParameters::InstanceRef HeroNavalGoldRaid::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Hero_NavalGoldRaid.cpp"),
        210, 51, 0) ClassParameters());
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

Localization::String HeroNavalGoldRaid::GetCommandHelpText(
    GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    const int iGold = GetCurrentScaledValue(ePlayer, m_iBaseRaidGold, true);
    Localization::String text = BaseHandler::GetCommandHelpText(ePlayer, pkUnit);
    text << iGold;
    return text;
}

} // namespace GameCore::Unit::Commands
