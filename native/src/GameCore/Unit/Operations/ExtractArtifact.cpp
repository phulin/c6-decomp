#include "GameCore/Unit/Operations/ExtractArtifact.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9d810
ExtractArtifact * ExtractArtifact::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ExtractArtifact.cpp",
        41, 51, 0) ExtractArtifact();
}

// Linux XP2 RVA 0x2d9d850
UnitOperationTypes ExtractArtifact::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9d880
ExtractArtifact::ExtractArtifact() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations
