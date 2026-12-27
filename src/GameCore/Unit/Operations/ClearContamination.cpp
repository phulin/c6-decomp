#include "GameCore/Unit/Operations/ClearContamination.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Data/TypedVariant.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/ClearContamination.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d99bc0
void ClearContamination::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d99bf0
ClearContamination * ClearContamination::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ClearContamination.cpp",
        33, 51, 0) ClearContamination();
}

// Linux XP2 RVA 0x2d99c30
UnitOperationTypes ClearContamination::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d99c60
ClearContamination::ClearContamination() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d99c90
bool ClearContamination::CanStart(const Unit::Instance * pkUnit, const Operation &, const Map::Plot::Instance * pkPlot, bool, ResultsType *) const {
    if (pkUnit->GetBuildCharges() <= 0 || pkUnit->IsGreatPerson() || !pkUnit->CanMove()) return false;
    if (!Game::Fallout::Manager::GetInstance().HasFallout(pkPlot->GetIndex())) return false;

    const Player::PropertyValue * property = Player::Manager::GetInstance().FindProperty(
        pkUnit->GetOwner(), 0x457dea47u);
    return property == nullptr || static_cast<bool>(*property);
}

// Linux XP2 RVA 0x2d99d20
void ClearContamination::Start(Unit::Instance * pkUnit, const Node &, StartData & kCallerData) {
    if (Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        Reporting::Event::Send(0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }

    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
    Player::Instance & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    const Map::Plot::Instance * plot = pkUnit->GetPlot();
    if (Game::Fallout::Manager::GetInstance().GetFalloutTurnsRemaining(plot->GetIndex()) > 0) {
        Game::Fallout::Manager::GetInstance().RemoveFallout(plot->GetIndex());
        if (Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
            Reporting::Event::Send(Reporting::Event::Type(0x981a9186u, 0x4250ab4fu), pkUnit->GetComponentID());
            Context::Globals::GetGame()->GetSignals().OnContaminationCleared.Dispatch(pkUnit, plot, player);
        }

        pkUnit->ChangeBuildCharges(-1);
        if (pkUnit->GetBuildCharges() > 0) pkUnit->FinishMoves();
        else if (!pkUnit->IsCombat()) {
            Reporting::Event::Send(0xc1300ee7u, pkUnit->GetComponentID(), 0);
            player.EditUnits().DelayedDestroy(pkUnit);
        }
        kCallerData.bAction = true;
    }
}

// Linux XP2 RVA 0x2d99f00
Request ClearContamination::MakeRequest() {
    return Request(GetOperationType());
}

} // namespace GameCore::Unit::Operations
