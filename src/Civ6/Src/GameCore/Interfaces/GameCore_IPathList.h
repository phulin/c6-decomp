#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/String/Common/String_Buffer.h"

namespace GameCore::Interfaces {

using Path = ::String::BufferIOPath<260>;

} // namespace GameCore::Interfaces

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Interfaces {

using PathList = ::Types::Vector<::String::BufferIOPath<260>, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Interfaces
