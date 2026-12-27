#pragma once
#include "Data/TypedVariantVector.hpp"
namespace Data {
inline unsigned int TypedVariantVector::GetSize() const {
    return entries.size();
}
}
