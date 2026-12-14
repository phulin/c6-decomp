#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Improvement {

class Manager {
public:
    // XP2 declaration 0x2a3e8e0
    static void Initialize();
    // XP2 declaration 0x2a3e900
    // DWARF: static Data::TypedVariantManager * GetPropertyValueManager();
    static xp2::Type<"Data::TypedVariantManager"> * GetPropertyValueManager();
};

} // namespace xp2::GameCore::Map::Improvement
