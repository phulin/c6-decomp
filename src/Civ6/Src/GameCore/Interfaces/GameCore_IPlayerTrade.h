#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::PlayerTrade::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Interfaces {

class IPlayerTrade1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c90d60
    static ::Types::GUID GetInterfaceId();
    virtual int GetNumOutgoingRoutes() = 0;
    virtual int GetOutgoingRouteCapacity() = 0;
    virtual void FillCache(GameCore::PlayerTrade::Reflection::Variants1 *) = 0;
};

} // namespace GameCore::Interfaces
