#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/Data/TypedVariantVectorMap.cpp.h"

namespace Data {

// Linux XP2 RVA 0x291b290
unsigned int TypedVariantVectorMap::GetSize() const { return entries.size(); }

// Linux XP2 RVA 0x2911080
TypedVariantVectorMap& TypedVariantVectorMap::operator=(const TypedVariantVectorMap& source) {
    Copy(source, nullptr, false);
    return *this;
}

// Linux XP2 RVA 0x2d2e740
TypedVariantVectorMap& TypedVariantVectorMap::operator=(const TypedVariantKeyedContainer& source) {
    Copy(source, nullptr, false);
    return *this;
}

// Linux XP2 RVA 0x291a370
template<class T>
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned key, const T& value,
                                               VariantValueType type, unsigned flags) {
    return SetVariant(key, type, &value, sizeof(T), 1, flags);
}

template TypedVariant* TypedVariantVectorMap::SetVariant(
    unsigned, const GameCore::PlotCoord&, VariantValueType, unsigned);

} // namespace Data
