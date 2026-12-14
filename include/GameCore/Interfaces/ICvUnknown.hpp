#pragma once

#include "xp2/types.hpp"

namespace GameCore::Interfaces {

class ICvUnknown {
public:
    static void operator delete(void * p);
    static ::Types::GUID GetInterfaceId();
    ICvUnknown();

    virtual void * QueryInterface(::Types::GUID) = 0;
protected:
    virtual void Destroy() = 0;
};

} // namespace GameCore::Interfaces
