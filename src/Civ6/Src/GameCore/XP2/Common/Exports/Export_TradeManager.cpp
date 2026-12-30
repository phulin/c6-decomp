#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_TradeManager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_TradeManager_Reflection.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ITradeManager.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c92e70
TradeManager::TradeManager(GameCore::Trade::Manager * pkTradeManager)
    : m_pkTradeManager(pkTradeManager), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c92f10
void TradeManager::Destroy() {
    DecrementReference();
}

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

// Linux XP2 RVA 0x2c935b0
uint64 TradeManager::GetPlotRouteConnectivity(GameCore::PlotCoord plotLocation) const {
    return m_pkTradeManager->GetPlotRouteConnectivity(plotLocation);
}

// Linux XP2 RVA 0x2c93580
bool TradeManager::HasActiveRoute(GameCore::PlotCoord plotLocation) const {
    return m_pkTradeManager->HasActiveRoute(plotLocation);
}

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
    GameCore::Player::CityID cityID(originCityPlayer, originCityID);
    return m_pkTradeManager->CalculateYieldFromIncomingRoutes(cityID, yieldType);
}

// Linux XP2 RVA 0x2c934c0
GameCore::FixedPoint TradeManager::CalculateYieldFromOutgoingRoutes(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::YieldTypes yieldType) const {
    GameCore::Player::CityID cityID(originCityPlayer, originCityID);
    return m_pkTradeManager->CalculateYieldFromOutgoingRoutes(cityID, yieldType);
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

// Linux XP2 RVA 0x2c935e0
void TradeManager::FillCache(GameCore::TradeManager::Reflection::Constants1 * pkData) const {

}

// Linux XP2 RVA 0x2c935f0
void TradeManager::FillCache(GameCore::TradeManager::Reflection::Variants1 * pkData, bool bOnlyChanged) const {

}

} // namespace GameCore::Exports

namespace GameCore::Exports {

TradeManager::~TradeManager() = default;

} // namespace GameCore::Exports
