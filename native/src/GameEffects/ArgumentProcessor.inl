#pragma once

#include "GameEffects/ArgumentProcessor.hpp"

namespace GameEffects {

// Linux XP2 template ArgumentProcessor.GetDefinitionIndex
template<class Definitions>
std::uint32_t ArgumentProcessor::GetDefinitionIndex(
    ArgumentName name, const Definitions& definitions, std::uint32_t fallback) const {
    std::string type;
    if (TryGetValue(name, type)) {
        for (const auto& row : definitions)
            if (type == row->GetTypeName()) return row->GetCollectionIndex();
    }
    return fallback;
}

// Linux XP2 template ArgumentProcessor.GetDefinitionHash
template<class Definitions>
std::uint64_t ArgumentProcessor::GetDefinitionHash(
    ArgumentName name, const Definitions& definitions, std::uint64_t fallback) const {
    std::string type;
    if (TryGetValue(name, type)) {
        for (const auto& row : definitions)
            if (type == row->GetTypeName()) return row->GetTypeHash();
    }
    return fallback;
}

// Linux XP2 template ArgumentProcessor.GetDefinitionIndices
template<class Definitions>
auto ArgumentProcessor::GetDefinitionIndices(
    ArgumentName name, const Definitions& definitions, ArgumentIndexList& values) const
    -> ArgumentIndexList::iterator {
    std::array<std::string, 32> types;
    const auto end = GetStringValues(name, types);
    auto out = values.begin();
    for (auto type = types.begin(); type != end; ++type) {
        for (const auto& row : definitions) {
            if (*type != row->GetTypeName()) continue;
            // A malformed catalog with duplicate names can exceed the native buffer.
            if (out == values.end()) return out;
            *out++ = row->GetCollectionIndex();
        }
    }
    return out;
}

} // namespace GameEffects
