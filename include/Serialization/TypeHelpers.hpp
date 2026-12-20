#pragma once

#include <algorithm>
#include <cstdint>

namespace Serialization {

template<class Container>
// Linux XP2 RVA 0x2a17670 0x2a176c0 0x2a17710
void RemoveNullTypes(Container& values) {
    const auto end = std::remove(values.begin(), values.end(), static_cast<typename Container::value_type>(-1));
    values.erase(end, values.end());
}

template<class Collection>
// Linux XP2 RVA 0x2d514d0
unsigned ValidateHash(unsigned hash, const Collection& definitions) {
    const auto* row = definitions.Find(hash);
    return row ? row->GetTypeHash() : UINT32_MAX;
}

} // namespace Serialization
