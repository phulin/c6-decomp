#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantManager; }

namespace GameCore::Map::Improvement {

class Manager {
public:
    // XP2 declaration 0x2a3e8e0
    static void Initialize();
    // XP2 declaration 0x2a3e900
    static ::Data::TypedVariantManager * GetPropertyValueManager();
};

} // namespace GameCore::Map::Improvement
