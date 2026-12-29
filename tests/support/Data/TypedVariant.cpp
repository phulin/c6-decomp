#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"

#include <cstdlib>

namespace Data {

// Civ6 supplies this import at 0x395dcf0. Its DestroySelf at 0x395dd10
// releases resources only for owning variants. Native tests use non-owning
// values, including IProperties' empty default. Fail if a test requires
// the host allocator or a managed child container.
TypedVariant::~TypedVariant() {
    if (m_value.HasFlag(ArrayVariant::ElementFlags::OwnsMemory))
        std::abort();
}

} // namespace Data
