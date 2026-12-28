#pragma once
#include "Data/TypedVariantVectorMap.hpp"
namespace Data {
inline unsigned int TypedVariantVectorMap::GetSize() const { return entries.size(); }
}
namespace Data {
inline TypedVariantVectorMap& TypedVariantVectorMap::operator=(const TypedVariantVectorMap& source) {
    Copy(source, nullptr, false);
    return *this;
}
}
namespace Data {
inline TypedVariantVectorMap& TypedVariantVectorMap::operator=(const TypedVariantKeyedContainer& source) {
    Copy(source, nullptr, false);
    return *this;
}
}
