#pragma once

#include "Data/TypedVariantManager.hpp"

namespace GameCore::Map::Improvement {

class Manager {
public:
    static void Initialize();
    static Data::TypedVariantManager* GetPropertyValueManager();
};

} // namespace GameCore::Map::Improvement
