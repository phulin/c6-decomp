#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IGameCapabilities1
namespace GameCore::Interfaces {
class IGameCapabilities1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x293b2d0
    IGameCapabilities1();
    // XP2 declaration 0x293b310
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual bool HasCapability(const char *) const = 0;  // virtual slot 2
    // No separate body
    virtual bool HasCapability(GameCore::Game::CapabilityTypes::Types) const = 0;  // virtual slot 3
};
}
#endif // XP2 scaffold
