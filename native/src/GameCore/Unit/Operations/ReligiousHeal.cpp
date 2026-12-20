#include "GameCore/Unit/Operations/ReligiousHeal.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da82a0
void ReligiousHeal::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da82d0
ReligiousHeal * ReligiousHeal::Create() {
    return new ReligiousHeal();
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

// Linux XP2 RVA 0x2da8a80
Types::TypeHash ReligiousHeal::GetOperationHash() {
    return Types::TypeHash::RELIGIOUS_HEAL;
}

} // namespace GameCore::Unit::Operations
