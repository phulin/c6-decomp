#include "GameCore/Unit/Operations/Alert.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d95700
void Alert::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d95730
Alert * Alert::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Alert.cpp",
        24, 51, 0) Alert();
}

// Linux XP2 RVA 0x2d95770
UnitOperationTypes Alert::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d957a0
Alert::Alert() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d95c70
Request Alert::MakeRequest() {
    return Request(GetOperationType());
}

} // namespace GameCore::Unit::Operations
