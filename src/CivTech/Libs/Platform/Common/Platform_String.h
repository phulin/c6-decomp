#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Platform {

enum ConvertStringResult { ConvertString_OK = 0, ConvertString_CalcLength = 1, ConvertString_Partial = 2, ConvertString_InvalidChar = 3, ConvertString_InvalidArg = 4, ConvertString_UnknownError = 5, };

} // namespace Platform
