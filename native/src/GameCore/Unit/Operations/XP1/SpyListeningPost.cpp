#include "GameCore/Unit/Operations/XP1/SpyListeningPost.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbe600
void SpyListeningPost::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dbe630
SpyListeningPost * SpyListeningPost::Create() {
    return new SpyListeningPost();
}

// Linux XP2 RVA 0x2dbe6a0
UnitOperationTypes SpyListeningPost::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbe6d0
SpyListeningPost::SpyListeningPost() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dbe8a0
Types::TypeHash SpyListeningPost::GetOperationHash() {
    return Types::TypeHash::SPY_LISTENING_POST;
}

} // namespace GameCore::Unit::Operations::XP1
