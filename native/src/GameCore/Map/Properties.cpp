#include "Data/TypedVariantMap.hpp"

namespace GameCore::Map {

// The shared fallback for plots without a property map (XP2 0x3c066e0).
Data::TypedVariantMap ms_kEmptyMap;

} // namespace GameCore::Map
