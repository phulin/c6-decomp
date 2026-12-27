#pragma once

#include "Libraries.hpp"

namespace fastdelegate::detail {

template<class OutputClass, class InputClass>
union horrible_union {
    OutputClass  out;
    InputClass in;
};

} // namespace fastdelegate::detail
