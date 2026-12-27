#include "Data/TypedVariantVector.hpp"

namespace Data {

// Linux XP2 RVA 0x28e5df0
unsigned int TypedVariantVector::GetSize() const {
    return entries.size();
}

} // namespace Data
