#include "GameCore/Unit/Operations/RemoveFeature.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da8ad0
void RemoveFeature::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da8b00
RemoveFeature * RemoveFeature::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveFeature.cpp",
        44, 51, 0) RemoveFeature();
}

// Linux XP2 RVA 0x2da8b40
UnitOperationTypes RemoveFeature::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da8b70
RemoveFeature::RemoveFeature() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2da9030
Request RemoveFeature::MakeRequest() {
    return Request(GetOperationType());
}

} // namespace GameCore::Unit::Operations
