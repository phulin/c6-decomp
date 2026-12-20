#include "GameCore/Unit/Operations/ExtractArtifact.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9d810
ExtractArtifact * ExtractArtifact::Create() {
    return new ExtractArtifact();
}

// Linux XP2 RVA 0x2d9d850
UnitOperationTypes ExtractArtifact::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9d880
ExtractArtifact::ExtractArtifact() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9dc80
Types::TypeHash ExtractArtifact::GetOperationHash() {
    return Types::TypeHash::EXCAVATE;
}

} // namespace GameCore::Unit::Operations
