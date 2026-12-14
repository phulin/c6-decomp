#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ITradeManager1.hpp"

namespace xp2::GameCore::Exports {

class TradeManager : public GameCore::Interfaces::ITradeManager1 {
public:
    // XP2 declaration 0x2c92e50
    static void operator delete(void * p);
    // XP2 declaration 0x2c92e60
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c92e70
    TradeManager(GameCore::Trade::Manager * pkTradeManager);
    // XP2 declaration 0x2c92ea0
    ~TradeManager();
    // XP2 declaration 0x2c92eb0
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c92f10
    virtual void Destroy();
public:
    // XP2 declaration 0x2c92f20
    virtual bool CanStartRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID) const;
    // XP2 declaration 0x2c92fa0
    virtual bool CanStartRouteWithResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::ResourceTypes resourceType) const;
    // XP2 declaration 0x2c93020
    virtual GameCore::FixedPoint CalculateOriginYieldFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const;
    // XP2 declaration 0x2c930b0
    virtual GameCore::FixedPoint CalculateDestinationYieldFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const;
    // XP2 declaration 0x2c93140
    virtual GameCore::FixedPoint CalculateOriginYieldFromAttachingResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const;
    // XP2 declaration 0x2c931d0
    virtual GameCore::FixedPoint CalculateDestinationYieldFromAttachingResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const;
    // XP2 declaration 0x2c93260
    virtual GameCore::FixedPoint CalculateOriginYieldFromPath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const;
    // XP2 declaration 0x2c932f0
    virtual GameCore::FixedPoint CalculateDestinationYieldFromPath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const;
    // XP2 declaration 0x2c93380
    virtual GameCore::FixedPoint CalculateOriginYieldFromModifiers(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const;
    // XP2 declaration 0x2c93420
    virtual GameCore::FixedPoint CalculateDestinationYieldFromModifiers(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const;
    // XP2 declaration 0x2c934c0
    virtual GameCore::FixedPoint CalculateYieldFromOutgoingRoutes(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::YieldTypes yieldType) const;
    // XP2 declaration 0x2c93520
    virtual GameCore::FixedPoint CalculateYieldFromIncomingRoutes(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::YieldTypes yieldType) const;
    // XP2 declaration 0x2c93580
    virtual bool HasActiveRoute(GameCore::PlotCoord plotLocation) const;
    // XP2 declaration 0x2c935b0
    virtual uint64_t GetPlotRouteConnectivity(GameCore::PlotCoord plotLocation) const;
    // XP2 declaration 0x2c935e0
    // DWARF: virtual void FillCache(GameCore::TradeManager::Reflection::Constants1 * pkData) const;
    virtual void FillCache(xp2::Type<"GameCore::TradeManager::Reflection::Constants1"> * pkData) const;
    // XP2 declaration 0x2c935f0
    // DWARF: virtual void FillCache(GameCore::TradeManager::Reflection::Variants1 * pkData, bool bOnlyChanged) const;
    virtual void FillCache(xp2::Type<"GameCore::TradeManager::Reflection::Variants1"> * pkData, bool bOnlyChanged) const;
protected:
    // XP2 declaration 0x2c93640
    unsigned int IncrementReference();
    // XP2 declaration 0x2c93650
    unsigned int DecrementReference();
private:
    GameCore::Trade::Manager * m_pkTradeManager;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace xp2::GameCore::Exports
