#include "GameCore/Context/Globals.hpp"
#include "GameCore/Lua/Args/Handle.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "GameCore/Unit/Operations/BaseHandler.hpp"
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

// Linux XP2 RVA 0x2d95660
bool GameCore::Unit::Operations::BaseHandler::CanBeInterrupted() const {
    return true;
}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d95600
BaseHandler::BaseHandler() noexcept = default;

// Linux XP2 RVA 0x2d95610
UnitOperationTypes BaseHandler::GetType() const {
    return m_eOperationType;
}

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

} // namespace GameCore::Unit::Operations

// Linux XP2 RVA 0x2d95680
bool GameCore::Unit::Operations::BaseHandler::TurnStartCheck(GameCore::Unit::Instance *) { return false; }
