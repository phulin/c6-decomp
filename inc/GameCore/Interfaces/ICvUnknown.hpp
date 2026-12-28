#pragma once

#include "Libraries.hpp"

#include "Types/GUID.hpp"

namespace GameCore::Interfaces {

class ICvUnknown {
public:
    // XP2 declaration 0x293b2f0
    static ::Types::GUID GetInterfaceId();
    // XP2 declaration 0x290bba0
    static void operator delete(void * p);
    virtual void * QueryInterface(::Types::GUID) = 0;
protected:
    virtual void Destroy() = 0;
};

// Linux XP2 RVA 0x290bba0
inline void ICvUnknown::operator delete(void * p) {
    if (p) static_cast<ICvUnknown*>(p)->Destroy();
}

} // namespace GameCore::Interfaces
