#pragma once

#include "Data/TypedVariant.hpp"

namespace GameCore::Configuration {

struct Utility {
    static Data::TypedVariant* SetDefaultValue(Data::TypedVariantMap*, Data::VariantKey, int, bool force);
    static Data::TypedVariant* SetDefaultValue(Data::TypedVariantMap*, Data::VariantKey, unsigned, bool force);
    static Data::TypedVariant* SetDefaultValue(Data::TypedVariantMap*, Data::VariantKey, float, bool force);
};

} // namespace GameCore::Configuration
