#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::ICvUnknown
namespace GameCore::Interfaces {
class ICvUnknown {
public:
    // XP2 declaration 0x293b360
    ICvUnknown();
    // XP2 declaration 0x293b2f0
    static Types::GUID GetInterfaceId();
    // XP2 declaration 0x290bba0
    static void operator delete(void * p);
    // No separate body
    virtual void * QueryInterface(Types::GUID) = 0;  // virtual slot 0
protected:
    // No separate body
    virtual void Destroy() = 0;  // virtual slot 1
};
}
#endif // XP2 scaffold
