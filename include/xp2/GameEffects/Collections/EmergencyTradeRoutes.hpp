#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class EmergencyTradeRoutes : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x239cf90
    // XP2 declaration 0x239d080
    virtual ~EmergencyTradeRoutes();
    // XP2 declaration 0x239d0b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2569e60
    EmergencyTradeRoutes();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnTradeRouteAddedEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnTradeRouteRemovedEventHandle;  // 0x68
    xp2::Type<"GameCore::Message::Handle"> m_OnFakeTradeRouteAddedEventHandle;  // 0x78
    xp2::Type<"GameCore::Message::Handle"> m_OnFakeTradeRouteRemovedEventHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnFakeTradeRoutesClearedEventHandle;  // 0x98
};

} // namespace xp2::GameEffects::Collections
