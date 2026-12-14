#pragma once

#include "GameCore/Types/Functions.hpp"

namespace GameCore::Exports {

// Linux XP2 template Exports.GetTypeHashT
template<class Collection, class T>
[[nodiscard]] unsigned int GetTypeHashT(const Collection& definitions, T type) {
    return GameCore::Types::GetTypeHashT(definitions, type);
}

// Linux XP2 template Exports.GetTypeIndexT
template<class Collection, class T>
[[nodiscard]] unsigned int GetTypeIndexT(const Collection& definitions, T type) {
    const auto key = static_cast<unsigned int>(type);
    if (key < definitions.GetCount()) return key;
    const HashID id(key);
    if (Simulation::IsHash(id.ID)) {
        // This export returns the first position in the primary sequence.
        for (unsigned int i = 0; i < definitions.size(); ++i) {
            const auto* row = definitions.At(i);
            if (row && row->GetTypeHash() == id.ID) return i;
        }
    }
    return UINT32_MAX;
}

// Linux XP2 template Exports.GetTypeNameT
template<class Collection, class T>
[[nodiscard]] const char* GetTypeNameT(const Collection& definitions, T type) {
    return GameCore::Types::GetTypeNameT(definitions, type);
}

// Linux XP2 template Exports.GetTypeDisplayNameT
template<class Collection, class T>
[[nodiscard]] const char* GetTypeDisplayNameT(const Collection& definitions, T type) {
    return GameCore::Types::GetTypeDisplayNameT(definitions, type);
}

// Linux XP2 template Exports.GetTypeDisplayDescriptionT
template<class Collection, class T>
[[nodiscard]] const char* GetTypeDisplayDescriptionT(const Collection& definitions, T type) {
    return GameCore::Types::GetTypeDisplayDescriptionT(definitions, type);
}

} // namespace GameCore::Exports
