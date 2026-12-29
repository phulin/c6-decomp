#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore {

template<class BaseTypeT>
class StaticRegistry {
    using Types = std::vector<std::unique_ptr<BaseTypeT, std::default_delete<BaseTypeT> >, std::allocator<std::unique_ptr<BaseTypeT, std::default_delete<BaseTypeT> > > >;
public:
    // XP2 declaration 0x29dbaa0
    static Types & GetTypes();
    // XP2 declaration 0x29ee3c0
    // XP2 declaration 0x29ee8a0
    // XP2 declaration 0x29eeb10
    // XP2 declaration 0x29eee70
    // XP2 declaration 0x29ef3c0
    // XP2 declaration 0x29ef630
    // XP2 declaration 0x29ef7b0
    // XP2 declaration 0x29efc30
    // XP2 declaration 0x29f0180
    // XP2 declaration 0x29f03f0
    // XP2 declaration 0x29f0750
    // XP2 declaration 0x29f09c0
    // XP2 declaration 0x29f0c30
    // XP2 declaration 0x29f0ff0
    // XP2 declaration 0x29f1140
    // XP2 declaration 0x29f14b0
    // XP2 declaration 0x29f1720
    // XP2 declaration 0x29f1870
    // XP2 declaration 0x29f1ae0
    // XP2 declaration 0x29f1d50
    // XP2 declaration 0x29f1ea0
    // XP2 declaration 0x29f2110
    // XP2 declaration 0x29f2380
    // XP2 declaration 0x29f24e0
    // XP2 declaration 0x29f2750
    // XP2 declaration 0x29f2a20
    // XP2 declaration 0x29f2b90
    // XP2 declaration 0x29f2ef0
    // XP2 declaration 0x29f3160
    // XP2 declaration 0x29f34c0
    // XP2 declaration 0x29f3720
    // XP2 declaration 0x29f3990
    // XP2 declaration 0x29f3c10
    // XP2 declaration 0x29f3d60
    // XP2 declaration 0x29f3fd0
    // XP2 declaration 0x29f4240
    // XP2 declaration 0x29f4780
    // XP2 declaration 0x29f4cd0
    // XP2 declaration 0x29f4f40
    template<class MethodT0>
    static void Register();
};

template<class BaseTypeT, class T>
class AutoRegister {
public:
    // XP2 declaration 0x29eb740
    // XP2 declaration 0x29eb830
    // XP2 declaration 0x29eb880
    // XP2 declaration 0x29eb970
    // XP2 declaration 0x29ebab0
    // XP2 declaration 0x29ebba0
    // XP2 declaration 0x29ebbd0
    // XP2 declaration 0x29ebcf0
    // XP2 declaration 0x29ebe30
    // XP2 declaration 0x29ebf20
    // XP2 declaration 0x29ec010
    // XP2 declaration 0x29ec100
    // XP2 declaration 0x29ec1f0
    // XP2 declaration 0x29ec2e0
    // XP2 declaration 0x29ec2f0
    // XP2 declaration 0x29ec3e0
    // XP2 declaration 0x29ec4d0
    // XP2 declaration 0x29ec4e0
    // XP2 declaration 0x29ec5d0
    // XP2 declaration 0x29ec6c0
    // XP2 declaration 0x29ec6d0
    // XP2 declaration 0x29ec7c0
    // XP2 declaration 0x29ec8b0
    // XP2 declaration 0x29ec8e0
    // XP2 declaration 0x29ec9d0
    // XP2 declaration 0x29ecac0
    // XP2 declaration 0x29ecaf0
    // XP2 declaration 0x29ecbe0
    // XP2 declaration 0x29ecc40
    // XP2 declaration 0x29ecd30
    // XP2 declaration 0x29ecd40
    // XP2 declaration 0x29ece30
    // XP2 declaration 0x29ecf20
    // XP2 declaration 0x29ecf30
    // XP2 declaration 0x29ed020
    // XP2 declaration 0x29ed070
    // XP2 declaration 0x29ed1b0
    // XP2 declaration 0x29ed2f0
    // XP2 declaration 0x29ed3e0
    AutoRegister();
};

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

// Linux XP2 template GameCore.AutoRegister.AutoRegister
template<class Base, class Derived>
AutoRegister<Base, Derived>::AutoRegister() {
    StaticRegistry<Base>::template Register<Derived>();
}

} // namespace GameCore
