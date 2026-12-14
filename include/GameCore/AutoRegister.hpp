#pragma once

#include "GameCore/StaticRegistry.hpp"

namespace GameCore {

template<class Base, class Derived>
class AutoRegister {
public:
    // Linux XP2 template GameCore.AutoRegister.AutoRegister
    AutoRegister() {
        StaticRegistry<Base>::template Register<Derived>();
    }
};

} // namespace GameCore
