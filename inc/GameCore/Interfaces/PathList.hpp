#pragma once

#include "Libraries.hpp"

#include "String/BufferIOPath.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Interfaces {

using PathList = ::Types::Vector<::String::BufferIOPath<260>, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Interfaces
