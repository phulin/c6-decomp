#pragma once

#include "Platform/ConvertStringResult.hpp"

#include <cstddef>

namespace Platform {

template<class To, class From>
ConvertStringResult ConvertString(To* target, std::size_t size, const From* source, std::size_t length, std::size_t* converted);

} // namespace Platform
