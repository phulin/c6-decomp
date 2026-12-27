#pragma once

#include "Libraries.hpp"
#include "MSVC2012.hpp"

namespace GameEffects {

using Arguments = std::MSVC2012::unordered_map<std::basic_string<char>, std::basic_string<char>, std::MSVC2012::hash<std::basic_string<char> >, std::equal_to<std::basic_string<char> >, std::allocator<std::pair<const std::basic_string<char>, std::basic_string<char> > > >;

} // namespace GameEffects
