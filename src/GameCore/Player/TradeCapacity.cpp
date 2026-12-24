#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Trade.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b98660
int Trade::GetTradeRouteCapacityIncreaseOnMeeting() const {
    return m_iTradeRouteCapacityIncreaseOnMeeting.get();
}

// Linux XP2 RVA 0x2422440
void Trade::ChangeTradeRouteCapacityIncreaseOnMeeting(int iChange) {
    m_iTradeRouteCapacityIncreaseOnMeeting.edit() += iChange;
}

} // namespace GameCore::Player
