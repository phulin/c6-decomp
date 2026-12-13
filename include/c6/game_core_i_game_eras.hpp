#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IGameEras1
namespace GameCore::Interfaces {
class IGameEras1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c882b0
    IGameEras1();
    // XP2 declaration 0x2c86ac0
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual int GetPlayerCurrentScore(GameCore::PlayerTypes) const = 0;  // virtual slot 2
    // No separate body
    virtual bool HasGoldenAge(GameCore::PlayerTypes) const = 0;  // virtual slot 3
    // No separate body
    virtual bool HasDarkAge(GameCore::PlayerTypes) const = 0;  // virtual slot 4
};
}
#endif // XP2 scaffold
