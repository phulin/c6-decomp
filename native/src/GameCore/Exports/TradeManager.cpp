#include "GameCore/Exports/TradeManager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/TradeManager/Reflection/Constants1.hpp"
#include "GameCore/TradeManager/Reflection/Variants1.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c92e70
TradeManager::TradeManager(GameCore::Trade::Manager * pkTradeManager)
    : m_pkTradeManager(pkTradeManager), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c92f10
void TradeManager::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c93640
unsigned int TradeManager::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c93650
unsigned int TradeManager::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
