#include "GameCore/Unit/Operations/LaunchInquisition.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/LaunchInquisition.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9ffa0
void LaunchInquisition::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9ffd0
LaunchInquisition * LaunchInquisition::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_LaunchInquisition.cpp",
        32, 51, 0) LaunchInquisition();
}

// Linux XP2 RVA 0x2da0010
UnitOperationTypes LaunchInquisition::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da0040
LaunchInquisition::LaunchInquisition() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2da0070
bool LaunchInquisition::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &, const GameCore::Map::Plot::Instance *,
    bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    const auto * pkUnitDefinition = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<unsigned>(pkUnit->GetType()));
    if (!pkUnitDefinition || !pkUnitDefinition->IsLaunchInquisition()) return false;
    if (!pkUnit->CanMove()) return false;

    auto & player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (!player.GetReligion().HasCreatedReligion()) return false;
    if (player.GetReligion().HasLaunchedInquisition()) return false;
    if (!bIsExclusionTest) {
        const int requiredSpreadCharges = pkUnitDefinition->GetSpreadCharges();
        if (player.GetReligion().GetStartInquisitionCharges() == -1 &&
            pkUnit->GetReligion().GetSpreadCharges() < requiredSpreadCharges) {
            if (pkResults) {
                GameCore::Reporting::AddString(*pkResults, 0x87150719u,
                    Localization::String("LOC_UNITOPERATION_APOSTLE_REQUIRED_CHARGES"));
            }
            return false;
        }

        if (pkUnit->GetPlot()->GetOwner() == pkUnit->GetOwner()) return true;
        if (pkResults) {
            GameCore::Reporting::AddString(*pkResults, 0x87150719u,
                Localization::String("LOC_UNITOPERATION_UPGRADE_MUST_BE_IN_TERRITORY"));
        }
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x2da0200
void LaunchInquisition::Start(GameCore::Unit::Instance * pkUnit,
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
            GameCore::Reporting::Event::Type(0x981a9186u, 0x63136d46u), pkUnit->GetComponentID());
    }

    player.EditReligion().SetLaunchedInquisition(true);
    auto & signals = GameCore::Context::Globals::GetGame()->GetSignals();
    signals.OnInquisitionLaunched.Dispatch(
        player.GetID(), player.GetReligion().GetReligionTypeCreated());

    const int startInquisitionCharges = player.GetReligion().GetStartInquisitionCharges();
    if (startInquisitionCharges != -1 &&
        startInquisitionCharges < pkUnit->GetReligion().GetSpreadCharges()) {
        pkUnit->EditReligion().ChangeSpreadCharges(-startInquisitionCharges);
        pkUnit->FinishMoves();
    } else {
        GameCore::Reporting::Event::Send(
            0xc1300ee7u, pkUnit->GetComponentID(), 0);
        player.EditUnits().DelayedDestroy(pkUnit);
    }
    kCallerData.bDelete = true;
}

} // namespace GameCore::Unit::Operations
