#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/Fortify.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9ddf0
void Fortify::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9de20
Fortify * Fortify::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.cpp",
        21, 51, 0) Fortify();
}

// Linux XP2 RVA 0x2d9de60
UnitOperationTypes Fortify::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9de90
Fortify::Fortify() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9dec0
bool Fortify::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest, const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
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

    if (!pkUnit->IsFortifyable() || pkUnit->IsWaiting()) {
        return false;
    }
    return !pkUnit->IsEmbarked();
}

// Linux XP2 RVA 0x2d9df90
void Fortify::Start(Unit::Instance * pkUnit, const Node & kNode, StartData & kCallerData) {
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID());
}

// Linux XP2 RVA 0x2d9dfe0
bool Fortify::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    if (!pkUnit->HasMoved()) {
        pkUnit->SetFortifyTurns(pkUnit->GetFortifyTurns() + 1);
    }
    kCallerData.bDone = false;
    return false;
}

// Linux XP2 RVA 0x2d9e020
bool Fortify::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    const int fortifyTurnMax = Context::Globals::GetParameters()->FORTIFY_TURN_MAX();
    if (pkUnit->GetFortifyTurns() < fortifyTurnMax) {
        kCallerData.bDone = false;
        kCallerData.bSegmentDone = true;
        return true;
    }
    pkUnit->SetFortifyTurns(fortifyTurnMax);
    kCallerData.bDone = true;
    Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_SENTRY);
    return false;
}

// Linux XP2 RVA 0x2d9e080
Request Fortify::MakeRequest() {
    return Request(GetOperationType());
}

} // namespace GameCore::Unit::Operations
