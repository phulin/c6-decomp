#pragma once

#include "GameCore/AutoRegister.hpp"
#include "GameCore/StaticRegistry.inl"

namespace GameCore {

// Linux XP2 template GameCore.AutoRegister.AutoRegister
template<class Base, class Derived>
AutoRegister<Base, Derived>::AutoRegister() {
    StaticRegistry<Base>::template Register<Derived>();
}

} // namespace GameCore
