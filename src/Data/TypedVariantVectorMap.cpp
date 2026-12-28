#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/Data/TypedVariantVectorMap.cpp.h"

namespace Data {







// Linux XP2 RVA 0x291a370
template<class T>
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned key, const T& value,
                                               VariantValueType type, unsigned flags) {
    return SetVariant(key, type, &value, sizeof(T), 1, flags);
}

template TypedVariant* TypedVariantVectorMap::SetVariant(
    unsigned, const GameCore::PlotCoord&, VariantValueType, unsigned);

} // namespace Data
