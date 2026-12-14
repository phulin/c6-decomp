#pragma once

#include "Data/typed_variant.hpp"

namespace c6::initialization {

struct ConfigurationUtility {
    static Data::TypedVariant* SetDefaultValue(Data::TypedVariantMap*, Data::VariantKey, int, bool force);
    static Data::TypedVariant* SetDefaultValue(Data::TypedVariantMap*, Data::VariantKey, unsigned, bool force);
    static Data::TypedVariant* SetDefaultValue(Data::TypedVariantMap*, Data::VariantKey, float, bool force);
};

} // namespace c6::initialization
