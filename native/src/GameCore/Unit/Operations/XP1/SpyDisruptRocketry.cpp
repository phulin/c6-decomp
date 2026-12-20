#include "GameCore/Unit/Operations/XP1/SpyDisruptRocketry.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbaa50
void SpyDisruptRocketry::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dbaa80
SpyDisruptRocketry * SpyDisruptRocketry::Create() {
    return new SpyDisruptRocketry();
}

// Linux XP2 RVA 0x2dbaaf0
UnitOperationTypes SpyDisruptRocketry::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbab20
SpyDisruptRocketry::SpyDisruptRocketry() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dbae40
Types::TypeHash SpyDisruptRocketry::GetOperationHash() {
    return Types::TypeHash::SPY_DISRUPT_ROCKETRY;
}

} // namespace GameCore::Unit::Operations::XP1
