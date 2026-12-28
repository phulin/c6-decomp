#include "GameCore/FixedPoint.hpp"
#include "GameCore/YieldTypes.hpp"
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

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c93420
GameCore::FixedPoint TradeManager::CalculateDestinationYieldFromModifiers(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const {
    GameCore::Player::CityID cityID(originCityPlayer, originCityID);
    GameCore::Player::CityID cityID2(destinationCityPlayer, destinationCityID);
    return m_pkTradeManager->CalculateDestinationYieldFromModifiers(cityID, cityID2, yieldType, resourceType, true);
}

// Linux XP2 RVA 0x2c932f0
GameCore::FixedPoint TradeManager::CalculateDestinationYieldFromPath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const {
    GameCore::Player::CityID cityID(originCityPlayer, originCityID);
    GameCore::Player::CityID cityID2(destinationCityPlayer, destinationCityID);
    return m_pkTradeManager->CalculateDestinationYieldFromPath(cityID, cityID2, yieldType);
}

// Linux XP2 RVA 0x2c930b0
GameCore::FixedPoint TradeManager::CalculateDestinationYieldFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const {
    GameCore::Player::CityID cityID(originCityPlayer, originCityID);
    GameCore::Player::CityID cityID2(destinationCityPlayer, destinationCityID);
    return m_pkTradeManager->CalculateDestinationYieldFromPotentialRoute(cityID, cityID2, yieldType);
}

// Linux XP2 RVA 0x2c93140
GameCore::FixedPoint TradeManager::CalculateOriginYieldFromAttachingResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const {
    GameCore::Player::CityID cityID(originCityPlayer, originCityID);
    GameCore::Player::CityID cityID2(destinationCityPlayer, destinationCityID);
    return m_pkTradeManager->CalculateOriginYieldFromAttachingResource(cityID, cityID2, yieldType, resourceType);
}

// Linux XP2 RVA 0x2c931d0
GameCore::FixedPoint TradeManager::CalculateDestinationYieldFromAttachingResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const {
    GameCore::Player::CityID cityID(originCityPlayer, originCityID);
    GameCore::Player::CityID cityID2(destinationCityPlayer, destinationCityID);
    return m_pkTradeManager->CalculateDestinationYieldFromAttachingResource(cityID, cityID2, yieldType, resourceType);
}

// Linux XP2 RVA 0x2c93380
GameCore::FixedPoint TradeManager::CalculateOriginYieldFromModifiers(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const {
    GameCore::Player::CityID cityID(originCityPlayer, originCityID);
    GameCore::Player::CityID cityID2(destinationCityPlayer, destinationCityID);
    return m_pkTradeManager->CalculateOriginYieldFromModifiers(cityID, cityID2, yieldType, resourceType, true);
}

// Linux XP2 RVA 0x2c93260
GameCore::FixedPoint TradeManager::CalculateOriginYieldFromPath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const {
    GameCore::Player::CityID cityID(originCityPlayer, originCityID);
    GameCore::Player::CityID cityID2(destinationCityPlayer, destinationCityID);
    return m_pkTradeManager->CalculateOriginYieldFromPath(cityID, cityID2, yieldType);
}

// Linux XP2 RVA 0x2c93020
GameCore::FixedPoint TradeManager::CalculateOriginYieldFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const {
    GameCore::Player::CityID cityID(originCityPlayer, originCityID);
    GameCore::Player::CityID cityID2(destinationCityPlayer, destinationCityID);
    return m_pkTradeManager->CalculateOriginYieldFromPotentialRoute(cityID, cityID2, yieldType);
}

// Linux XP2 RVA 0x2c93520
GameCore::FixedPoint TradeManager::CalculateYieldFromIncomingRoutes(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::YieldTypes yieldType) const {
    return m_pkTradeManager->CalculateYieldFromIncomingRoutes(GameCore::Player::CityID(originCityPlayer, originCityID), yieldType);
}

// Linux XP2 RVA 0x2c934c0
GameCore::FixedPoint TradeManager::CalculateYieldFromOutgoingRoutes(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::YieldTypes yieldType) const {
    return m_pkTradeManager->CalculateYieldFromOutgoingRoutes(GameCore::Player::CityID(originCityPlayer, originCityID), yieldType);
}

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

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c935e0
void TradeManager::FillCache(GameCore::TradeManager::Reflection::Constants1 * pkData) const {

}

// Linux XP2 RVA 0x2c935f0
void TradeManager::FillCache(GameCore::TradeManager::Reflection::Variants1 * pkData, bool bOnlyChanged) const {

}

} // namespace GameCore::Exports
