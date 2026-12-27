#pragma once

#include "Libraries.hpp"

namespace GameCore::GameSummary {

template<class BaseTypeT>
class Registry {
    using Types = std::vector<std::unique_ptr<BaseTypeT, std::default_delete<BaseTypeT> >, std::allocator<std::unique_ptr<BaseTypeT, std::default_delete<BaseTypeT> > > >;
public:
    // XP2 declaration 0x2645980
    static Registry::Types & GetTypes();
    // XP2 declaration 0x2645910
    // XP2 declaration 0x2dcba40
    // XP2 declaration 0x2dd1960
    template<class MethodT0>
    static void Register();
};

} // namespace GameCore::GameSummary
