#pragma once

#include "Libraries.hpp"

namespace GameCore {

template<class BaseTypeT>
class StaticRegistry {
    using Types = std::vector<std::unique_ptr<BaseTypeT, std::default_delete<BaseTypeT> >, std::allocator<std::unique_ptr<BaseTypeT, std::default_delete<BaseTypeT> > > >;
public:
    // XP2 declaration 0x29dbaa0
    static StaticRegistry::Types & GetTypes();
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

} // namespace GameCore
