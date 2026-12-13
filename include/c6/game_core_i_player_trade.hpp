#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IPlayerTrade1
namespace GameCore::Interfaces {
class IPlayerTrade1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c90d40
    IPlayerTrade1();
    // XP2 declaration 0x2c90d60
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual int GetNumOutgoingRoutes() = 0;  // virtual slot 2
    // No separate body
    virtual int GetOutgoingRouteCapacity() = 0;  // virtual slot 3
    // No separate body
    virtual void FillCache(GameCore::PlayerTrade::Reflection::Variants1 *) = 0;  // virtual slot 4
};
}
#endif // XP2 scaffold
