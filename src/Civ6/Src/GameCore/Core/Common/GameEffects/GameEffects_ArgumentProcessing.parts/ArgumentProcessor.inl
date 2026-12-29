#pragma once

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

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

// XP2 requires at most 32 string tokens and at most 32 matching rows in total.
// Repeated tokens and duplicate names each contribute to the match count.
// Linux XP2 template ArgumentProcessor.GetDefinitionIndices
template<class Definitions>
auto ArgumentProcessor::GetDefinitionIndices(
    ArgumentName name, const Definitions& definitions, ArgumentIndexList& values) const
    -> ArgumentIndexList::iterator {
    std::uint32_t counter = 0;
    ArgumentStringList tokens;
    auto endIt = GetStringValues(name, tokens);
    for (auto it = tokens.begin(); it != endIt; ++it) {
        for (const auto& definition : definitions) {
            if (*it == definition->GetTypeName()) {
                values[counter] = definition->GetCollectionIndex();
                counter++;
            }
        }
    }
    return std::next(std::begin(values), counter);
}

} // namespace GameEffects
