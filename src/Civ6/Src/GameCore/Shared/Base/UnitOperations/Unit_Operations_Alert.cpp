#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Alert.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/Unit/Operations/Alert.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d95700
void Alert::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d957d0
bool Alert::CanStart(const Unit::Instance * pkUnit, const Operation &, const Map::Plot::Instance *, bool bIsExclusionTest, ResultsType *) const {
    if (!pkUnit->GetFormation()) {
        return false;
    }

    if (pkUnit->IsHuman() && pkUnit->GetFortifyTurns() == 0) {
        const auto & units = Context::Globals::GetMap()->GetUnits().GetUnits(pkUnit->GetLayeredLocation());
        const auto * formation = pkUnit->GetFormation();
        const auto unitCount = Placement::GetFriendlyUnitsOfTypeCount(formation, units, false);
        if (unitCount > Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) {
            return false;
        }
    }

    if (!pkUnit->IsCombat()) return false;
    if (pkUnit->IsEmbarked()) return false;
    if (pkUnit->GetActivityType() == UnitActivityTypes::ACTIVITY_INTERCEPT) return false;
    if (bIsExclusionTest) return true;
    return !IsEnemyVisible(pkUnit);
}

// Linux XP2 RVA 0x2d958d0
void Alert::Start(Unit::Instance * pkUnit, const Node &, StartData &) {
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID());
}

// Linux XP2 RVA 0x2d95920
bool Alert::Update(Unit::Instance * pkUnit, const Node &, ProcessingData & kCallerData) {
    const int fortifyTurnMax = Context::Globals::GetParameters()->FORTIFY_TURN_MAX();
    if (pkUnit->IsFortifyable()) {
        if (pkUnit->GetFortifyTurns() < fortifyTurnMax) {
            pkUnit->SetFortifyTurns(pkUnit->GetFortifyTurns() + 1);
        } else {
            Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_SENTRY);
        }
    }
    kCallerData.bDone = false;
    return false;
}

// Linux XP2 RVA 0x2d95990
bool Alert::CheckComplete(Unit::Instance * pkUnit, const Node &, ProcessingData & kCallerData) {
    if (pkUnit && IsEnemyVisible(pkUnit)) {
        kCallerData.bDone = true;
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
    } else {
        kCallerData.bDone = false;
        kCallerData.bSegmentDone = true;
    }
    return false;
}

// Linux XP2 RVA 0x2d959e0
bool Alert::TurnStartCheck(Unit::Instance * pkUnit) {
    if (pkUnit && IsEnemyVisible(pkUnit)) {
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d95a20
bool Alert::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    if (pkUnit->GetActivityType() == UnitActivityTypes::ACTIVITY_SENTRY) {
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
    }
    return BaseHandler::Deactivate(pkUnit, kNode);
}

// Linux XP2 RVA 0x2d95a70
bool Alert::IsEnemyVisible(const Unit::Instance * pkUnit) const {
    const auto * map = Context::Globals::GetMap();
    Unit::Sight::PlotArray plots;
    plots.reserve(0x40);
    plots = pkUnit->GetSightPlots();

    const auto * visibility = pkUnit->GetOwner() != PlayerTypes::NO_PLAYER
        ? &Context::Globals::GetPlayerVisibility(pkUnit->GetOwner())
        : nullptr;
    const auto & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (plots.size() != 0) {
        for (auto plotIt = plots.begin(); plotIt != plots.end(); ++plotIt) {
            if (!map->GetPlot(static_cast<int>(plotIt->m_uiIndex))) continue;

            const auto & units = map->GetUnits().GetUnits(map->GetPlot(static_cast<int>(plotIt->m_uiIndex))->GetLocation(), 0u);
            for (auto unitIt = units.begin(); unitIt != units.end(); ++unitIt) {
                const auto * other = Unit::CManager::GetUnit(*unitIt);
                if (!visibility || !other || !visibility->IsVisible(other) || other->IsDelayedDeath()) continue;
                if (other->GetOwner() != pkUnit->GetOwner() && player.IsAtWarWith(other->GetOwner())) return true;
            }
        }
        return false;
    }
    return false;
}

} // namespace GameCore::Unit::Operations
