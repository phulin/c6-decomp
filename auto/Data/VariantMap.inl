#pragma once
#include "Data/VariantMap.hpp"
namespace Data {
inline VariantMap& VariantMap::operator=(const VariantMap& source) {
    Copy(source, nullptr);
    return *this;
}
}
