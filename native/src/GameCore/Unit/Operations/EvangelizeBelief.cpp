#include "GameCore/Unit/Operations/EvangelizeBelief.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9ccd0
void EvangelizeBelief::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9cd00
EvangelizeBelief * EvangelizeBelief::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_EvangelizeBelief.cpp",
        32, 51, 0) EvangelizeBelief();
}

// Linux XP2 RVA 0x2d9cd40
UnitOperationTypes EvangelizeBelief::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9cd70
EvangelizeBelief::EvangelizeBelief() {
    m_uiOperationTypeHash = GetOperationHash();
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

    bool bCanStartInTarget = true;
    if (pkUnit->GetPlot()->GetOwner() != pkUnit->GetOwner()) {
        if (pkResults) {
            GameCore::Reporting::AddString(*pkResults, 0x87150719u,
                Localization::String("LOC_UNITOPERATION_UPGRADE_MUST_BE_IN_TERRITORY"));
        }
        bCanStartInTarget = false;
    }
    return bCanStartInTarget;
}

// Linux XP2 RVA 0x2d9cf40
void EvangelizeBelief::Start(GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Node &, GameCore::Unit::Operations::StartData & kCallerData) {
    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xb6b48d9cu), pkUnit->GetX(), pkUnit->GetY());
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
        GameCore::Reporting::Event::Type(0xc1300ee7u), pkUnit->GetComponentID(), 0);
    player.EditUnits().DelayedDestroy(pkUnit);
    kCallerData.bDelete = true;
}

} // namespace GameCore::Unit::Operations
