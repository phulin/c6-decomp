#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerTrade1 : public GameCore::Interfaces::ICvUnknown {
public:
    IPlayerTrade1();
    static ::Types::GUID GetInterfaceId();

    virtual int GetNumOutgoingRoutes() = 0;
    virtual int GetOutgoingRouteCapacity() = 0;
    virtual void FillCache(GameCore::PlayerTrade::Reflection::Variants1 * pkBuffer) = 0;
};

} // namespace GameCore::Interfaces
