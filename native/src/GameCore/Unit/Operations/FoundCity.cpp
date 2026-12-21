#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9e0d0
void FoundCity::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9e100
FoundCity * FoundCity::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundCity.cpp",
        38, 51, 0) FoundCity();
}

// Linux XP2 RVA 0x2d9e140
UnitOperationTypes FoundCity::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9e170
FoundCity::FoundCity() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9e6f0
bool FoundCity::MakeRequest(const Player::UnitID kWho, Request * pkRequest) {
    const auto *handler = static_cast<const FoundCity *>(Manager::Get().GetHandlerFromHash(Types::FOUND_CITY));
    if (!handler) return false;
    pkRequest->eOperation = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    return true;
}

} // namespace GameCore::Unit::Operations
