#pragma once

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.h"

namespace GameCore {

// Linux XP2 template GameCore.AutoRegister.AutoRegister
template<class Base, class Derived>
AutoRegister<Base, Derived>::AutoRegister() {
    StaticRegistry<Base>::template Register<Derived>();
}

} // namespace GameCore
