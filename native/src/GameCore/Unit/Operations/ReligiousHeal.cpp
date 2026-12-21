#include "GameCore/Unit/Operations/ReligiousHeal.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da82a0
void ReligiousHeal::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da82d0
ReligiousHeal * ReligiousHeal::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ReligiousHeal.cpp",
        33, 51, 0) ReligiousHeal();
}

// Linux XP2 RVA 0x2da8310
UnitOperationTypes ReligiousHeal::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da8340
ReligiousHeal::ReligiousHeal() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2da8790
Request ReligiousHeal::MakeRequest() {
    return Request(GetOperationType());
}

} // namespace GameCore::Unit::Operations
