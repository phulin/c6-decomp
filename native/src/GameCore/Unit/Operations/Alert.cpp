#include "GameCore/Unit/Operations/Alert.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d95700
void Alert::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d95730
Alert * Alert::Create() {
    return new Alert();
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

// Linux XP2 RVA 0x2d95c90
Types::TypeHash Alert::GetOperationHash() {
    return Types::TypeHash::ALERT;
}

} // namespace GameCore::Unit::Operations
