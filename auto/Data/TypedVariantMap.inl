#pragma once
#include "Data/TypedVariantMap.hpp"
#include "Data/TypedVariantMap.inl"
namespace Data {
inline TypedVariantMap::const_iterator TypedVariantMap::Begin() const { return variants.begin(); }
}
namespace Data {
inline TypedVariantMap::const_iterator TypedVariantMap::End() const { return variants.end(); }
}
namespace Data {
inline TypedVariantMap::const_iterator TypedVariantMap::begin() const { return variants.begin(); }
}
namespace Data {
inline TypedVariantMap::const_iterator TypedVariantMap::end() const { return variants.end(); }
}
