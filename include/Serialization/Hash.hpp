#pragma once

#include "Serialization/MessageStream.hpp"

#include <cstdint>

namespace Serialization {

// Linux XP2 template Serialization.HashToIndex
template<class Collection>
[[nodiscard]] std::int32_t HashToIndex(std::uint32_t hash, const Collection& definitions) {
    const auto* row = definitions.Find(hash);
    return row ? static_cast<std::int32_t>(row->GetCollectionIndex()) : -1;
}

// Linux XP2 template Serialization.IndexToHash
template<class Collection>
[[nodiscard]] std::uint32_t IndexToHash(std::uint32_t index, const Collection& definitions) {
    if (index < definitions.GetCount()) return definitions.At(index)->GetTypeHash();
    // Some callers already hold a hash. Preserve it only if the catalog resolves it.
    return definitions.Find(index) ? index : UINT32_MAX;
}

// Linux XP2 template Serialization.WriteIndexToHash
template<class Collection>
void WriteIndexToHash(std::ostream& out, std::uint32_t index, const Collection& definitions) {
    Simulation::MessageStream::Write(out, IndexToHash(index, definitions));
}

// Linux XP2 template Serialization.ReadHashToIndex
template<class Collection>
[[nodiscard]] std::int32_t ReadHashToIndex(std::istream& in, const Collection& definitions) {
    std::uint32_t hash;
    Simulation::MessageStream::Read(in, hash);
    return HashToIndex(hash, definitions);
}

// Linux XP2 template Serialization.ReadHashToIndexVersioned
template<class Collection>
[[nodiscard]] std::int32_t ReadHashToIndexVersioned(std::istream& in, const Collection& definitions,
                                                    std::int32_t version, std::int32_t&& required,
                                                    std::int32_t&& fallback) {
    if (version < required) return fallback;
    std::uint32_t hash;
    Simulation::MessageStream::Read(in, hash);
    return HashToIndex(hash, definitions);
}

} // namespace Serialization
