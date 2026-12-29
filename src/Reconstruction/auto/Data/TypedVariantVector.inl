#pragma once
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVector.hpp"
namespace Data {
inline unsigned int TypedVariantVector::GetSize() const {
    return entries.size();
}
}
