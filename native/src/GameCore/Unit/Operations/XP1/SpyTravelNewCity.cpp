#include "GameCore/Unit/Operations/XP1/SpyTravelNewCity.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc15e0
void SpyTravelNewCity::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc1610
SpyTravelNewCity * SpyTravelNewCity::Create() {
    return new SpyTravelNewCity();
}

// Linux XP2 RVA 0x2dc1680
UnitOperationTypes SpyTravelNewCity::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc16b0
SpyTravelNewCity::SpyTravelNewCity() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc1be0
Types::TypeHash SpyTravelNewCity::GetOperationHash() {
    return Types::TypeHash::SPY_TRAVEL_NEW_CITY;
}

} // namespace GameCore::Unit::Operations::XP1
