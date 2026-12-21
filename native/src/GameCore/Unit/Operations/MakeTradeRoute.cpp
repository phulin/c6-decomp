#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2da0920
bool GameCore::Unit::Operations::MakeTradeRoute::CanBeInterrupted() const {
    return false;
}
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da0420
void MakeTradeRoute::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da0450
MakeTradeRoute * MakeTradeRoute::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.cpp",
        32, 51, 0) MakeTradeRoute();
}

// Linux XP2 RVA 0x2da0490
UnitOperationTypes MakeTradeRoute::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da0670
MakeTradeRoute::MakeTradeRoute() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2da0ec0
bool MakeTradeRoute::MakeRequest(const PlotCoord & kStartLocation, const PlotCoord & kGoalLocation, ResourceTypes eResource, Request * pkRequest) {
    const auto *handler = static_cast<const MakeTradeRoute *>(Manager::Get().GetHandlerFromHash(Types::MAKE_TRADE_ROUTE));
    if (!handler) return false;
    pkRequest->eOperation = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation0(kGoalLocation);
    handler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation1(kStartLocation);
    handler->EditParameters(pkRequest->pkParameters.get())->SetResource(eResource);
    return true;
}

// Linux XP2 RVA 0x2da0fc0
SharedParameters::InstanceRef MakeTradeRoute::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.cpp",
        308, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2da1090
ResourceTypes MakeTradeRoute::ClassParameters::GetResource() const {
    return eResource;
}

// Linux XP2 RVA 0x2da10c0
void MakeTradeRoute::ClassParameters::SetResource(ResourceTypes eRes) {
    eResource = eRes;
}

// Linux XP2 RVA 0x2da10d0
MakeTradeRoute::ClassParameters::ClassParameters() : eResource(ResourceTypes::NO_RESOURCE) {}

// Linux XP2 RVA 0x2da11c0
MakeTradeRoute::ClassParameters * MakeTradeRoute::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2da11d0
const MakeTradeRoute::ClassParameters * MakeTradeRoute::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
