#include "GameCore/Unit/Operations/TeleportToCity.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db8630
void TeleportToCity::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2db8660
TeleportToCity * TeleportToCity::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportToCity.cpp",
        35, 51, 0) TeleportToCity();
}

// Linux XP2 RVA 0x2db86a0
UnitOperationTypes TeleportToCity::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db86d0
TeleportToCity::TeleportToCity() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2db8ae0
SharedParameters::InstanceRef TeleportToCity::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportToCity.cpp",
        142, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2db8d90
TeleportToCity::ClassParameters * TeleportToCity::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2db8da0
const TeleportToCity::ClassParameters * TeleportToCity::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
