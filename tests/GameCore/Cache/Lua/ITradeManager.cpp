#include "GameCore/Cache/Lua/ITradeManager.hpp"

// XP2 test 0x27ab7f0 ITradeManager::lCanStartRoute
// XP2 test 0x27ab8a0 ITradeManager::lIsRouteAllowed
// XP2 test 0x27ab950 ITradeManager::lCalculateOriginYieldsFromPotentialRoute
// XP2 test 0x27aba50 ITradeManager::lCalculateDestinationYieldsFromPotentialRoute
// XP2 test 0x27abb50 ITradeManager::lCalculateOriginYieldsFromAttachingResource
// XP2 test 0x27abc90 ITradeManager::lCalculateDestinationYieldsFromAttachingResource
// XP2 test 0x27abdd0 ITradeManager::lCalculateOriginYieldsFromPath
// XP2 test 0x27abed0 ITradeManager::lCalculateDestinationYieldsFromPath
// XP2 test 0x27abfd0 ITradeManager::lCalculateOriginYieldsFromModifiers
// XP2 test 0x27ac110 ITradeManager::lCalculateDestinationYieldsFromModifiers
// XP2 test 0x27ac250 ITradeManager::lGetTradeRoutePath
// XP2 test 0x27ac5c0 ITradeManager::lCanStartRouteWithResource
// XP2 test 0x27ac5d0 ITradeManager::lCalculateOriginYieldFromPotentialRoute
// XP2 test 0x27ac5e0 ITradeManager::lCalculateDestinationYieldFromPotentialRoute
// XP2 test 0x27ac5f0 ITradeManager::lCalculateOriginYieldFromAttachingResource
// XP2 test 0x27ac600 ITradeManager::lCalculateDestinationYieldFromAttachingResource
// XP2 test 0x27ac610 ITradeManager::lCalculateOriginYieldFromPath
// XP2 test 0x27ac620 ITradeManager::lCalculateDestinationYieldFromPath
// XP2 test 0x27ac630 ITradeManager::lCalculateOriginYieldFromModifiers
// XP2 test 0x27ac640 ITradeManager::lCalculateDestinationYieldFromModifiers
// XP2 test 0x27ac650 ITradeManager::lCalculateOriginReligiousPressureFromPotentialRoute
// XP2 test 0x27ac660 ITradeManager::lCalculateDestinationReligiousPressureFromPotentialRoute
// XP2 test 0x27ac670 ITradeManager::lCalculateYieldFromOutgoingRoutes
// XP2 test 0x27ac680 ITradeManager::lCalculateYieldFromIncomingRoutes
