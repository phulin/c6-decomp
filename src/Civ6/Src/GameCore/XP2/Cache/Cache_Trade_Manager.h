#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Trade {

struct MovementNode {
    int m_iPlotIndex;
    short m_iPortalSource;
    short m_iPortalDestination;
};

} // namespace GameCore::Cache::Trade

namespace GameCore::Cache::Trade { struct MovementNode; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::Trade {

using MovementNodeArray = ::Types::Vector<GameCore::Cache::Trade::MovementNode, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Cache::Trade

namespace GameCore::Trade { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Shared/Utilities_FixedPointBufferVector.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_TradeManager_Reflection.h"

namespace GameCore::Cache::Trade {

class Manager {
protected:
    GameCore::TradeManager::Reflection::Constants1 m_kConstants;
    GameCore::TradeManager::Reflection::Variants1 m_kVariants;
public:
    // XP2 declaration 0x27f9320
    Manager();
    // XP2 declaration 0x27f9330
    ~Manager();
    // XP2 declaration 0x27f9340
    void Initialize(const GameCore::Trade::Manager * pkTradeManager, bool bInitailizeChildObjects);
    // XP2 declaration 0x27f9370
    void Uninitialize();
    // XP2 declaration 0x27f9380
    void Update(const GameCore::Trade::Manager * pkTradeManager, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27f9390
    bool CanStartRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, bool ignoreCapacity) const;
    // XP2 declaration 0x27f9410
    bool CanStartRouteWithResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::ResourceTypes resourceType) const;
    // XP2 declaration 0x27f9490
    bool IsRouteAllowed(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, bool ignoreCapacity) const;
    // XP2 declaration 0x27f9510
    GameCore::FixedPoint CalculateOriginYieldFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const;
    // XP2 declaration 0x27f95b0
    void CalculateOriginYieldsFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector * paYields) const;
    // XP2 declaration 0x27f9620
    GameCore::FixedPoint CalculateDestinationYieldFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const;
    // XP2 declaration 0x27f96c0
    void CalculateDestinationYieldsFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector * paYields) const;
    // XP2 declaration 0x27f9750
    GameCore::FixedPoint CalculateOriginYieldFromAttachingResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const;
    // XP2 declaration 0x27f9800
    void CalculateOriginYieldsFromAttachingResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector * paYields, GameCore::ResourceTypes resourceType) const;
    // XP2 declaration 0x27f9870
    GameCore::FixedPoint CalculateDestinationYieldFromAttachingResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const;
    // XP2 declaration 0x27f9920
    void CalculateDestinationYieldsFromAttachingResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector * paYields, GameCore::ResourceTypes resourceType) const;
    // XP2 declaration 0x27f9990
    GameCore::FixedPoint CalculateOriginYieldFromPath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const;
    // XP2 declaration 0x27f9a30
    void CalculateOriginYieldsFromPath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector * paYields) const;
    // XP2 declaration 0x27f9aa0
    GameCore::FixedPoint CalculateDestinationYieldFromPath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const;
    // XP2 declaration 0x27f9b40
    void CalculateDestinationYieldsFromPath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector * paYields) const;
    // XP2 declaration 0x27f9bb0
    GameCore::FixedPoint CalculateOriginYieldFromModifiers(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const;
    // XP2 declaration 0x27f9c60
    void CalculateOriginYieldsFromModifiers(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector * paYields, GameCore::ResourceTypes resourceType, bool includeTempRoute, GameCore::YieldTypes onlyYield);
    // XP2 declaration 0x27f9cf0
    GameCore::FixedPoint CalculateDestinationYieldFromModifiers(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const;
    // XP2 declaration 0x27f9da0
    void CalculateDestinationYieldsFromModifiers(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector * paYields, GameCore::ResourceTypes resourceType, bool includeTempRoute, GameCore::YieldTypes onlyYield);
    // XP2 declaration 0x27f9e30
    GameCore::FixedPoint CalculateOriginReligiousPressureFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::ReligionTypes religion) const;
    // XP2 declaration 0x27f9ed0
    GameCore::FixedPoint CalculateDestinationReligiousPressureFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::ReligionTypes religion) const;
    // XP2 declaration 0x27f9f70
    GameCore::FixedPoint CalculateYieldFromOutgoingRoutes(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::YieldTypes yieldType) const;
    // XP2 declaration 0x27fa000
    GameCore::FixedPoint CalculateYieldFromIncomingRoutes(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::YieldTypes yieldType) const;
    // XP2 declaration 0x27fa090
    bool GetTradeRoutePath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::Cache::Trade::MovementNodeArray & pathPlots);
    // XP2 declaration 0x27f9350
    static void Fill(const GameCore::Trade::Manager * pkTradeManager, GameCore::TradeManager::Reflection::Constants1 * pkData);
    // XP2 declaration 0x27f9360
    static void Fill(const GameCore::Trade::Manager * pkTradeManager, GameCore::TradeManager::Reflection::Variants1 * pkData, bool bOnlyChanged);
};

} // namespace GameCore::Cache::Trade

#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"

namespace GameCore::Cache::Trade {
inline void Manager::Fill(const GameCore::Trade::Manager*, TradeManager::Reflection::Constants1*) {}
}
namespace GameCore::Cache::Trade {
inline void Manager::Fill(const GameCore::Trade::Manager*, TradeManager::Reflection::Variants1*, bool) {}
}

namespace GameCore::Cache::Trade {
inline Manager::Manager() = default;
}
namespace GameCore::Cache::Trade {
inline Manager::~Manager() = default;
}
