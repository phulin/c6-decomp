#include "auto/GameCore/Player/CityID.inl"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/TradeManager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/TradeManager/Reflection/Constants1.hpp"
#include "GameCore/TradeManager/Reflection/Variants1.hpp"
#include "au/GameCore/Exports/TradeManager.cpp.h"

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
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c92e50
void TradeManager::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c92e60
void * TradeManager::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c92eb0
void * TradeManager::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ITradeManager1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ITradeManager1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
TradeManager::~TradeManager() = default;
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c935b0
uint64 TradeManager::GetPlotRouteConnectivity(GameCore::PlotCoord plotLocation) const {
    return m_pkTradeManager->GetPlotRouteConnectivity(plotLocation);
}

// Linux XP2 RVA 0x2c93580
bool TradeManager::HasActiveRoute(GameCore::PlotCoord plotLocation) const {
    return m_pkTradeManager->HasActiveRoute(plotLocation);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c92f20
bool TradeManager::CanStartRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID) const {
    GameCore::Player::CityID cityID(originCityPlayer, originCityID);
    GameCore::Player::CityID cityID2(destinationCityPlayer, destinationCityID);
    return m_pkTradeManager->CanStartRoute(cityID, cityID2, false);
}

// Linux XP2 RVA 0x2c92fa0
bool TradeManager::CanStartRouteWithResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::ResourceTypes resourceType) const {
    GameCore::Player::CityID cityID(originCityPlayer, originCityID);
    GameCore::Player::CityID cityID2(destinationCityPlayer, destinationCityID);
    return m_pkTradeManager->CanStartRouteWithResource(cityID, cityID2, resourceType);
}

} // namespace GameCore::Exports
