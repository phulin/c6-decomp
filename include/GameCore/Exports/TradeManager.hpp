#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ITradeManager1.hpp"

namespace GameCore::Exports {

class TradeManager : public GameCore::Interfaces::ITradeManager1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    TradeManager(GameCore::Trade::Manager * pkTradeManager);
    ~TradeManager();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c92f20
    bool CanStartRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID) const override;
    // XP2 declaration 0x2c92fa0
    bool CanStartRouteWithResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::ResourceTypes resourceType) const override;
    // XP2 declaration 0x2c93020
    GameCore::FixedPoint CalculateOriginYieldFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const override;
    // XP2 declaration 0x2c930b0
    GameCore::FixedPoint CalculateDestinationYieldFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const override;
    // XP2 declaration 0x2c93140
    GameCore::FixedPoint CalculateOriginYieldFromAttachingResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const override;
    // XP2 declaration 0x2c931d0
    GameCore::FixedPoint CalculateDestinationYieldFromAttachingResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const override;
    // XP2 declaration 0x2c93260
    GameCore::FixedPoint CalculateOriginYieldFromPath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const override;
    // XP2 declaration 0x2c932f0
    GameCore::FixedPoint CalculateDestinationYieldFromPath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const override;
    // XP2 declaration 0x2c93380
    GameCore::FixedPoint CalculateOriginYieldFromModifiers(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const override;
    // XP2 declaration 0x2c93420
    GameCore::FixedPoint CalculateDestinationYieldFromModifiers(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const override;
    // XP2 declaration 0x2c934c0
    GameCore::FixedPoint CalculateYieldFromOutgoingRoutes(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::YieldTypes yieldType) const override;
    // XP2 declaration 0x2c93520
    GameCore::FixedPoint CalculateYieldFromIncomingRoutes(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::YieldTypes yieldType) const override;
    // XP2 declaration 0x2c93580
    bool HasActiveRoute(GameCore::PlotCoord plotLocation) const override;
    // XP2 declaration 0x2c935b0
    uint64_t GetPlotRouteConnectivity(GameCore::PlotCoord plotLocation) const override;
    // XP2 declaration 0x2c935e0
    // DWARF: virtual void FillCache(GameCore::TradeManager::Reflection::Constants1 * pkData) const;
    void FillCache(xp2::Type<"GameCore::TradeManager::Reflection::Constants1"> * pkData) const override;
    // XP2 declaration 0x2c935f0
    // DWARF: virtual void FillCache(GameCore::TradeManager::Reflection::Variants1 * pkData, bool bOnlyChanged) const;
    void FillCache(xp2::Type<"GameCore::TradeManager::Reflection::Variants1"> * pkData, bool bOnlyChanged) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Trade::Manager * m_pkTradeManager;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace GameCore::Exports
