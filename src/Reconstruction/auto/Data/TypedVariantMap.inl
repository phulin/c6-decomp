#pragma once
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantContainerTypes.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
namespace Data {
inline VariantContainerTypes TypedVariantMap::GetType() const {
    return VariantContainerTypes::TYPED_VARIANT_MAP;
}
}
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
namespace Data {
inline TypedVariantMap& TypedVariantMap::operator=(const TypedVariantMap& source) {
    Copy(source, nullptr, false);
    return *this;
}
}
namespace Data {
inline TypedVariantMap& TypedVariantMap::operator=(TypedVariantMap&& source) {
    MoveFrom(source, nullptr, false);
    return *this;
}
}
namespace Data {
inline TypedVariantMap& TypedVariantMap::operator=(const TypedVariantVectorMap& source) {
    Copy(source, nullptr, false);
    return *this;
}
}
