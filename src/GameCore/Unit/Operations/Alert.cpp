#include "GameCore/Unit/IInstanceComponentID.inl"
#include "GameCore/Unit/Operations/Alert.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/BaseHandler.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Sight/PlotArray.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "Platform/Memory.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/Unit/Operations/Alert.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d95700
void Alert::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d95730
Alert * Alert::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Alert.cpp",
        24, 51, 0) Alert();
}

// Linux XP2 RVA 0x2d95770
UnitOperationTypes Alert::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d957a0
Alert::Alert() {
    m_uiOperationTypeHash = GetOperationHash();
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

// Linux XP2 RVA 0x2d95c70
Request Alert::MakeRequest() {
    return Request(GetOperationType());
}

} // namespace GameCore::Unit::Operations
