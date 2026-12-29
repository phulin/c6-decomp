#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_EvangelizeBelief.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/EvangelizeBelief.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9ccd0
void EvangelizeBelief::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9cd40
UnitOperationTypes EvangelizeBelief::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9cda0
bool EvangelizeBelief::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &, const GameCore::Map::Plot::Instance *,
    bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    const auto * pkUnitDefinition = GameCore::Definitions::GetUnitDefinitions().At(static_cast<unsigned>(pkUnit->GetType()));
    if (!pkUnitDefinition || !pkUnitDefinition->IsEvangelizeBelief()) return false;

    auto & player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (!player.GetReligion().HasCreatedReligion()) return false;
    if (GameCore::Game::Religion::Get().HasBeliefEachType(
            player.GetReligion().GetReligionTypeCreated(), player.GetID())) return false;

    const bool bCanStart = pkUnit->CanMove();
    if (!bCanStart) return bCanStart;
    if (bIsExclusionTest) return bCanStart;

    const int requiredSpreadCharges = pkUnitDefinition->GetSpreadCharges();
    if (pkUnit->GetReligion().GetSpreadCharges() < requiredSpreadCharges) {
        if (pkResults) {
            GameCore::Reporting::AddString(*pkResults, 0x87150719u,
                Localization::String("LOC_UNITOPERATION_APOSTLE_REQUIRED_CHARGES"));
        }
        return false;
    }

    if (pkUnit->GetPlot()->GetOwner() != pkUnit->GetOwner()) {
        if (pkResults) {
            GameCore::Reporting::AddString(*pkResults, 0x87150719u,
                Localization::String("LOC_UNITOPERATION_UPGRADE_MUST_BE_IN_TERRITORY"));
        }
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x2d9cf40
void EvangelizeBelief::Start(GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Node &, GameCore::Unit::Operations::StartData & kCallerData) {
    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(
            0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }

    auto & player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
    if (GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit)) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x981a9186u, 0x16f63841u), pkUnit->GetComponentID());
    }
    player.EditReligion().ChangeNumBeliefsEarned(1);
    GameCore::Reporting::Event::Send(
        0xc1300ee7u, pkUnit->GetComponentID(), 0);
    player.EditUnits().DelayedDestroy(pkUnit);
    kCallerData.bDelete = true;
}

} // namespace GameCore::Unit::Operations
