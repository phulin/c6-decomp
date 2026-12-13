#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IPlayerDiplomacy1
namespace GameCore::Interfaces {
class IPlayerDiplomacy1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8f130
    IPlayerDiplomacy1();
    // XP2 declaration 0x2c8f170
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual bool IsAtWarWith(GameCore::PlayerTypes) const = 0;  // virtual slot 2
    // No separate body
    virtual bool IsEnforcingBorders(GameCore::PlayerTypes) const = 0;  // virtual slot 3
    // No separate body
    virtual void FillCache(GameCore::PlayerDiplomacy::Reflection::Variants1 *) = 0;  // virtual slot 4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Interfaces::IPlayerDiplomacy2
namespace GameCore::Interfaces {
class IPlayerDiplomacy2 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8f150
    IPlayerDiplomacy2();
    // XP2 declaration 0x2c8f1a0
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual int GetMinAllianceLevel() const = 0;  // virtual slot 2
    // No separate body
    virtual int GetMaxAllianceLevel() const = 0;  // virtual slot 3
    // No separate body
    virtual float GetAverageAllianceLevel() const = 0;  // virtual slot 4
};
}
#endif // XP2 scaffold
