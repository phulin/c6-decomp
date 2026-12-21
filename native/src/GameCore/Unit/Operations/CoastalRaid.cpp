#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9a070
void CoastalRaid::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9a0a0
CoastalRaid * CoastalRaid::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.cpp",
        41, 51, 0) CoastalRaid();
}

// Linux XP2 RVA 0x2d9a0e0
UnitOperationTypes CoastalRaid::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9a110
CoastalRaid::CoastalRaid() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9ade0
SharedParameters::InstanceRef CoastalRaid::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.cpp",
        446, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d9ae70
bool CoastalRaid::MakeRequest(PlotCoord location, Request * pkRequest) {
    const auto *handler = static_cast<const CoastalRaid *>(Manager::Get().GetHandlerFromHash(Types::COASTAL_RAID));
    if (!handler) return false;
    pkRequest->eOperation = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation(location);
    return true;
}

// Linux XP2 RVA 0x2d9b060
CoastalRaid::ClassParameters * CoastalRaid::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2d9b070
const CoastalRaid::ClassParameters * CoastalRaid::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
