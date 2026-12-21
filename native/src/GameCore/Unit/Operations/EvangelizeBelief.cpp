#include "GameCore/Unit/Operations/EvangelizeBelief.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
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

} // namespace GameCore::Unit::Operations
