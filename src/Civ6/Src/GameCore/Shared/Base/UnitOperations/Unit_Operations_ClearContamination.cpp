#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ClearContamination.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/ClearContamination.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d99bc0
void ClearContamination::Register() {
    Manager::Edit().Register(Create());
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

} // namespace GameCore::Unit::Operations
