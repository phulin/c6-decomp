#include "GameCore/Unit/Operations/RemoveHeresy.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da9750
void RemoveHeresy::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da9780
RemoveHeresy * RemoveHeresy::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveHeresy.cpp",
        34, 51, 0) RemoveHeresy();
}

// Linux XP2 RVA 0x2da97f0
UnitOperationTypes RemoveHeresy::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da9820
RemoveHeresy::RemoveHeresy() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2da9cb0
Request RemoveHeresy::MakeRequest() {
    return Request(GetOperationType());
}

} // namespace GameCore::Unit::Operations
