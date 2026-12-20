#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9ddf0
void Fortify::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9de20
Fortify * Fortify::Create() {
    return new Fortify();
}

// Linux XP2 RVA 0x2d9de60
UnitOperationTypes Fortify::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9de90
Fortify::Fortify() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9e080
Request Fortify::MakeRequest() {
    return Request(GetOperationType());
}

// Linux XP2 RVA 0x2d9e0a0
Types::TypeHash Fortify::GetOperationHash() {
    return Types::TypeHash::FORTIFY;
}

} // namespace GameCore::Unit::Operations
