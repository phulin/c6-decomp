#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::ICityCulture1
namespace GameCore::Interfaces {
class ICityCulture1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7b700
    ICityCulture1();
    // XP2 declaration 0x2c7b720
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual void FillCache(GameCore::CityCulture::Reflection::Constants1 *) = 0;  // virtual slot 2
    // No separate body
    virtual void FillCache(GameCore::CityCulture::Reflection::Variants1 *, bool) = 0;  // virtual slot 3
};
}
#endif // XP2 scaffold
