#pragma once

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.h"

namespace GameCore {

// Linux XP2 template StaticRegistry.GetTypes
template<class Base>
auto StaticRegistry<Base>::GetTypes() -> Types& {
    static Types ms_types;
    return ms_types;
}

// Linux XP2 template StaticRegistry.Register
template<class Base>
template<class Derived>
void StaticRegistry<Base>::Register() {
    GetTypes().emplace_back(new Derived());
}

} // namespace GameCore
