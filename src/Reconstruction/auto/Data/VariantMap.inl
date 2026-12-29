#pragma once
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantMap.hpp"
namespace Data {
inline VariantMap& VariantMap::operator=(const VariantMap& source) {
    Copy(source, nullptr);
    return *this;
}
}
