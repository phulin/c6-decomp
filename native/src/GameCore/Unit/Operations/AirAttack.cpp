#include "GameCore/Unit/Operations/AirAttack.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d94cc0
void AirAttack::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d94cf0
AirAttack * AirAttack::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_AirAttack.cpp",
        27, 51, 0) AirAttack();
}

// Linux XP2 RVA 0x2d94d30
UnitOperationTypes AirAttack::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d94d60
AirAttack::AirAttack() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d951b0
SharedParameters::InstanceRef AirAttack::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_AirAttack.cpp",
        170, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d95240
bool AirAttack::MakeRequest(const PlotCoord & kWhere, Request * pkRequest) {
    const auto *handler = static_cast<const AirAttack *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (!handler) return false;
    pkRequest->eOperation = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation(kWhere);
    return true;
}

// Linux XP2 RVA 0x2d955f0
Types::TypeHash AirAttack::GetOperationHash() {
    return Types::TypeHash::AIR_ATTACK;
}

// Linux XP2 RVA 0x2d956e0
AirAttack::ClassParameters * AirAttack::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2d956f0
const AirAttack::ClassParameters * AirAttack::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
