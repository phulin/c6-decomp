#include "GameCore/Unit/Operations/XP2/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc6900
void MakeTradeRoute::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc6930
MakeTradeRoute * MakeTradeRoute::Create() {
    return new MakeTradeRoute();
}

// Linux XP2 RVA 0x2dc69a0
UnitOperationTypes MakeTradeRoute::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc69d0
MakeTradeRoute::MakeTradeRoute() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc6c70
Types::TypeHash MakeTradeRoute::GetOperationHash() {
    return Types::TypeHash::MAKE_TRADE_ROUTE;
}

} // namespace GameCore::Unit::Operations::XP2
