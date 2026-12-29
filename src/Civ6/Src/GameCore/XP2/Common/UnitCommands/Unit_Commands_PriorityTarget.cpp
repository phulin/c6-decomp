#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_PriorityTarget.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/PriorityTarget.cpp.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8ea10
void PriorityTarget::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d8eaf0
bool PriorityTarget::CanStart(const GameCore::Unit::Instance* pkUnit,
                              const Command& kRequest, bool bIsExclusionTest,
                              ResultsType* pkResults) {
    if (!pkUnit->GetFormation()) return false;
    if (pkUnit->GetMovesRemaining() <= GameCore::FixedPoint(0)) return false;
    if (!pkUnit->GetCanAttackAfterMoving() && pkUnit->HasMoved()) {
        return false;
    }
    if (pkUnit->GetDomain() == static_cast<GameCore::DomainTypes>(2) && pkUnit->IsEmbarked() &&
        !pkUnit->GetCombatModifiers().CanFightWhileEmbarked()) {
        return false;
    }
    if (!pkUnit->GetCombatModifiers().CanBypassCombatUnits()) {
        return false;
    }
    if (pkUnit->GetRangedCombat() <= 0 && pkUnit->GetBombardCombat() <= 0) {
        return false;
    }
    if (bIsExclusionTest) {
        return true;
    }

    const auto& units = Context::Globals::GetMap()->GetUnits().GetUnits(
        pkUnit->GetLayeredLocation());
    const auto* formation = pkUnit->GetFormation();
    if (Unit::Placement::GetFriendlyUnitsOfTypeCount(formation, units, false) >
        Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) {
        return false;
    }

    const auto* map = Context::Globals::GetMap();
    const PlotCoord origin(pkUnit->GetLocation());
    const auto owner = pkUnit->GetOwner();
    const int range = pkUnit->GetRange();
    Context::Globals::GetPlayer(owner);
    const auto& visibility = Context::Globals::GetPlayerVisibility(owner);
    PlotCoord target;
    if (kRequest.pkParameters) {
        target = GetParameters(kRequest.pkParameters)->AsLocation();
    }

    if (target.IsValid()) {
        if (map->GetPlotDistance(origin, target) <= range &&
            visibility.GetRevealedState(target) == GameCore::RevealedState::VISIBLE &&
            (range > 2 || Unit::Sight::Manager::CanSeePlot(pkUnit, owner, range, origin, target))) {
            if (Combat::Manager::TestPriorityTargetAttackInto(pkUnit, target)) return true;
        }
        return false;
    }
    if (!pkResults) return true;

    ::Types::Vector<unsigned int,
        ::Types::LinearAlloc::DefaultInline<unsigned int, 64, 51, 0>> plotIndices;
    ::Types::Vector<unsigned int,
        ::Types::LinearAlloc::DefaultInline<unsigned int, 64, 51, 0>> attackTypes;
    bool any = false;
    const bool rangeGreaterThanTwo = range > 2;
    // Linux XP2 RVA 0x2d8f2a0
    const auto visit = [pkUnit, &plotIndices, &attackTypes, map, range, rangeGreaterThanTwo,
                        &origin, &visibility, &any](const Map::Plot::Instance* plot) {
        if (!visibility.IsVisible(plot->GetLocation())) {
            return;
        }
        if (!rangeGreaterThanTwo &&
            !Unit::Sight::Manager::CanSeePlot(pkUnit, pkUnit->GetOwner(), range,
                                              origin, plot->GetLocation())) {
            return;
        }
        if (map->GetPlotDistance(origin, plot->GetLocation()) > range) {
            return;
        }

        plotIndices.push_back(static_cast<unsigned int>(plot->GetIndex()));
        if (Combat::Manager::TestPriorityTargetAttackInto(pkUnit, plot->GetLocation())) {
            attackTypes.push_back(0x34fec04du);
            any |= attackTypes.back() != 0;
        } else {
            attackTypes.push_back(0u);
        }
    };
    map->IterateNeighbors(origin, range, visit);

    if (plotIndices.size() != 0) {
        pkResults->SetVariant(0x7341ab55u, &plotIndices.front(), plotIndices.size());
        pkResults->SetVariant(0x257d8b5fu, &attackTypes.front(), attackTypes.size());
    }
    return any;
}

// Linux XP2 RVA 0x2d8efd0
void PriorityTarget::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (Combat::Manager::TestPriorityTargetAttackInto(
            pkUnit, GetParameters(kCommand.pkParameters)->AsLocation())) {
        Combat::Manager::PriorityTargetAttackInto(
            pkUnit, GetParameters(kCommand.pkParameters)->AsLocation());
    }
    pkUnit->FinishMoves();
    BaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d8f120
SharedParameters::InstanceRef PriorityTarget::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON_UNIT_COMMANDS("Unit_Commands_PriorityTarget.cpp"),
        185, 51, 0) ClassParameters());
}

} // namespace GameCore::Unit::Commands
