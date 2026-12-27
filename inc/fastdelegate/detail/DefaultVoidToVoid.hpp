#pragma once

#include "Libraries.hpp"

namespace fastdelegate::detail {

template<class T>
struct DefaultVoidToVoid {
    using type = T;
};

} // namespace fastdelegate::detail
