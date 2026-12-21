#include "GameCore/Unit/Operations/XP1/SpyListeningPost.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbe600
void SpyListeningPost::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dbe630
SpyListeningPost * SpyListeningPost::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyListeningPost.cpp",
        32, 51, 0) SpyListeningPost();
}

// Linux XP2 RVA 0x2dbe6a0
UnitOperationTypes SpyListeningPost::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbe6d0
SpyListeningPost::SpyListeningPost() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations::XP1
