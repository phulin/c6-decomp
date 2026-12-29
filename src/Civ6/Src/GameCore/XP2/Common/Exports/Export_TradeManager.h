#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace GameCore::Trade { class Manager; }
namespace GameCore::TradeManager::Reflection { struct Constants1; }
namespace GameCore::TradeManager::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ITradeManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Exports {

class TradeManager : public GameCore::Interfaces::ITradeManager1 {
protected:
    GameCore::Trade::Manager * m_pkTradeManager;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c92e70
    TradeManager(GameCore::Trade::Manager * pkTradeManager);
    // XP2 declaration 0x2c92ea0
    ~TradeManager();
    // XP2 declaration 0x2c92eb0
    virtual void * QueryInterface(::Types::GUID guidInterface);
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
    virtual uint64 GetPlotRouteConnectivity(GameCore::PlotCoord plotLocation) const;
    // XP2 declaration 0x2c935e0
    virtual void FillCache(GameCore::TradeManager::Reflection::Constants1 * pkData) const;
    // XP2 declaration 0x2c935f0
    virtual void FillCache(GameCore::TradeManager::Reflection::Variants1 * pkData, bool bOnlyChanged) const;
protected:
    // XP2 declaration 0x2c92f10
    virtual void Destroy();
    // XP2 declaration 0x2c93640
    unsigned int IncrementReference();
    // XP2 declaration 0x2c93650
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c92e50
    static void operator delete(void * p);
    // XP2 declaration 0x2c92e60
    static void * operator new(size_t bytes);
};

inline unsigned int TradeManager::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int TradeManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline TradeManager::~TradeManager() = default;
}
