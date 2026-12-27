#pragma once

#include "Libraries.hpp"

namespace Types {

template<class KEY_T, class VALUE_T>
struct _HashMapValueType {
    KEY_T kKey;
    VALUE_T kValue;
};

} // namespace Types
