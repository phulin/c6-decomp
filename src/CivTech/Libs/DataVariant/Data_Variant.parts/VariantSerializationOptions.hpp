#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace Data {

enum class VariantSerializationOptions : uint { NoOptions = 0, SaveKeyNamesIndividually = 1, SaveKeyNamesDictionary = 2, SaveKeyNames = 1, };

} // namespace Data
