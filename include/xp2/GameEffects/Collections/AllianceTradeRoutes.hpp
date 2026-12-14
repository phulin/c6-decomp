#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class AllianceTradeRoutes : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x239a210
    // XP2 declaration 0x239a300
    virtual ~AllianceTradeRoutes();
    // XP2 declaration 0x239a330
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25642e0
    AllianceTradeRoutes();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnTradeRouteAddedEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnTradeRouteRemovedEventHandle;  // 0x68
    xp2::Type<"GameCore::Message::Handle"> m_OnFakeTradeRouteAddedEventHandle;  // 0x78
    xp2::Type<"GameCore::Message::Handle"> m_OnFakeTradeRouteRemovedEventHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnFakeTradeRoutesClearedEventHandle;  // 0x98
};

} // namespace xp2::GameEffects::Collections
