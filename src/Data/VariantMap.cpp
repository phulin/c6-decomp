#include "Data/VariantMap.hpp"
#include "au/Data/VariantMap.cpp.h"

namespace Data {

// Linux XP2 RVA 0x26932d0
VariantMap& VariantMap::operator=(const VariantMap& source) {
    Copy(source, nullptr);
    return *this;
}

} // namespace Data
