#include "Localization/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Lua/Args/Handle.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "GameCore/Unit/Operations/BaseHandler.inl"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/SharedParameters/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Localization/String.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace Serialization {
OStream & operator<<(OStream &, const GameCore::UnitOperationDirective &);
OStream & operator<<(OStream &, const GameCore::UnitActivityTypes &);
OStream & operator<<(OStream &, const GameCore::UnitAutomateTypes &);
IStream & operator>>(IStream &, GameCore::UnitOperationDirective &);
IStream & operator>>(IStream &, GameCore::UnitActivityTypes &);
IStream & operator>>(IStream &, GameCore::UnitAutomateTypes &);
} // namespace Serialization

// Linux XP2 RVA 0x2d95660
bool GameCore::Unit::Operations::BaseHandler::CanBeInterrupted() const {
    return true;
}

namespace GameCore::Unit::Operations {

static const int CurrentVersion = 2;
static const int EmptyParameterVersion = 0;

// Linux XP2 RVA 0x2d96520
static bool IsReadyToSelect(Unit::Instance * pkUnit) {
    if (pkUnit->GetOwner() == Context::Globals::GetGame()->GetLocalPlayer() &&
        !pkUnit->IsAutomated() && pkUnit->CanMove() && pkUnit->GetOperationQueue().GetSize() <= 1 &&
        (pkUnit->GetActivityType() == UnitActivityTypes::ACTIVITY_OPERATION ||
         pkUnit->GetActivityType() == UnitActivityTypes::ACTIVITY_AWAKE))
        return true;
    return false;
}

// Linux XP2 RVA 0x2d95600
BaseHandler::BaseHandler() noexcept = default;

// Linux XP2 RVA 0x2d95620
// Linux XP2 RVA 0x2d96880
BaseHandler::~BaseHandler() = default;

// Linux XP2 RVA 0x2d95650
uint BaseHandler::GetHash() const {
    return m_uiOperationTypeHash;
}

// Linux XP2 RVA 0x2d95670
bool BaseHandler::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    kCallerData.bDone = true;
    return false;
}

// Linux XP2 RVA 0x2d95690
void BaseHandler::Start(Unit::Instance * pkUnit, const Node & kNode, StartData & kCallerData) {}

// Linux XP2 RVA 0x2d956a0
bool BaseHandler::TimerComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    return false;
}

// Linux XP2 RVA 0x2d956b0
int BaseHandler::CalculateTimer(Unit::Instance * pkUnit, const Node & kNode, int iBaseTime, int iSteps) {
    return iBaseTime;
}

// Linux XP2 RVA 0x2d956c0
bool BaseHandler::CheckInsert(Unit::Instance * pkUnit, Request & kRequest) {
    return true;
}

// Linux XP2 RVA 0x2d956d0
const Map::Plot::Instance * BaseHandler::GetTargetPlot(Unit::Instance * pkUnit, const Node & kNode) const {
    return nullptr;
}

// Linux XP2 RVA 0x2d95d10
SharedParameters::Instance * BaseHandler::EditParameters(SharedParameters::Instance * pkParameters) const {
    return pkParameters;
}

// Linux XP2 RVA 0x2d95d20
const SharedParameters::Instance * BaseHandler::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return pkParameters;
}

// Linux XP2 RVA 0x2d964c0
bool BaseHandler::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    const Reporting::Event::Type event(0xa60328c5u);
    const auto componentID = pkUnit->GetComponentID();
    const int operationType = static_cast<int>(GetHash());
    const int readyToSelect = IsReadyToSelect(pkUnit);
    Reporting::Event::Send(event, componentID, operationType, readyToSelect);
    return false;
}

// Linux XP2 RVA 0x2d965a0
bool BaseHandler::Write(Serialization::OStream & saveTo, const Node & kOperation) const {
    saveTo << CurrentVersion;
    Serialization::operator<<(saveTo, kOperation.eDirective);
    saveTo << kOperation.iFlags;
    saveTo << kOperation.iPushTurn;
    Serialization::operator<<(saveTo, kOperation.kPreOperationState.eActivity);
    Serialization::operator<<(saveTo, kOperation.kPreOperationState.eAutomation);
    if (kOperation.pkParameters)
        kOperation.pkParameters->Write(saveTo);
    else
        saveTo << EmptyParameterVersion;
    return true;
}

// Linux XP2 RVA 0x2d96630
bool BaseHandler::Read(Serialization::IStream & loadFrom, Node & kOperation) {
    int version;
    loadFrom >> version;
    Serialization::operator>>(loadFrom, kOperation.eDirective);
    loadFrom >> kOperation.iFlags;
    loadFrom >> kOperation.iPushTurn;
    if (version >= 2) {
        Serialization::operator>>(loadFrom, kOperation.kPreOperationState.eActivity);
        Serialization::operator>>(loadFrom, kOperation.kPreOperationState.eAutomation);
    } else {
        kOperation.kPreOperationState.eActivity = UnitActivityTypes::NO_ACTIVITY;
        kOperation.kPreOperationState.eAutomation = UnitAutomateTypes::NO_AUTOMATE;
    }
    kOperation.pkParameters = MakeParameters();
    if (kOperation.pkParameters)
        kOperation.pkParameters->Read(loadFrom);
    else {
        int emptyParameterVersion;
        loadFrom >> emptyParameterVersion;
    }
    return true;
}

// Linux XP2 RVA 0x2d96720
bool BaseHandler::MakeRequest(const ::Data::TypedVariantMap & kParameters, Request * pkRequest) const {
    pkRequest->pkParameters = MakeParameters();
    if (const auto * flags = kParameters.FindVariant(0xc65a8ea6u))
        pkRequest->iFlags = static_cast<int>(flags->GetValue());
    if (const auto * directive = kParameters.FindVariant(0x7d835547u))
        pkRequest->eDirective = static_cast<UnitOperationDirective>(static_cast<int>(directive->GetValue()));
    if (pkRequest->pkParameters) {
        if (const auto * modifiers = kParameters.FindVariant(0x97b20a17u))
            pkRequest->pkParameters->uiModifiers = static_cast<uint>(modifiers->GetValue());
        pkRequest->pkParameters->Read(kParameters);
    }
    return true;
}

// Linux XP2 RVA 0x2d96490
void BaseHandler::Register(UnitOperationTypes eRegistration) {
    m_eOperationType = eRegistration;
}

// Linux XP2 RVA 0x2d964a0
bool BaseHandler::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest, const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    return false;
}

// Linux XP2 RVA 0x2d964b0
bool BaseHandler::CheckAutoStart(Unit::Instance * pkUnit, const Node & kNode, StartData & kCallerData) {
    return true;
}

// Linux XP2 RVA 0x2d96820
SharedParameters::InstanceRef BaseHandler::MakeParameters() const {
    return {};
}

// Linux XP2 RVA 0x2d96830
int BaseHandler::GetTimeToComplete(Unit::Instance * pkUnit) const {
    return 0;
}

// Linux XP2 RVA 0x2d96890
bool BaseHandler::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    return false;
}

// Linux XP2 RVA 0x2d96840
Localization::String BaseHandler::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    return Localization::String("");
}

// Linux XP2 RVA 0x2d96860
Localization::String BaseHandler::GetOperationDetailText(
    GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    return Localization::String("");
}

} // namespace GameCore::Unit::Operations

// Linux XP2 RVA 0x2d95680
bool GameCore::Unit::Operations::BaseHandler::TurnStartCheck(GameCore::Unit::Instance *) { return false; }
