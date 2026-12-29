#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Reconstruction/inc/String/Base.hpp"

namespace String {

using BaseA = ::String::Base<::String::ASCII>;

} // namespace String

#include "Reconstruction/inc/String/TempT.hpp"

namespace String {

using Temp = ::String::TempT<::String::ASCII>;

} // namespace String
