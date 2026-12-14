#pragma once

#include <cstdint>
#include <memory>
#include <unordered_map>

namespace GameEffects {
template<class Key, class Pointer>
// Linux XP2 template FactoryRepository.FactoryRepository
// Linux XP2 template FactoryRepository.~FactoryRepository
struct FactoryRepository {
    std::unordered_map<Key, Pointer> entries;

    bool Register(Key type, const Pointer& factory) {
        return Register(entries, type, factory);
    }
    // Linux XP2 template FactoryRepository.Find
    [[nodiscard]] Pointer Find(Key type) const {
        const auto it = entries.find(type);
        return it == entries.end() ? Pointer{} : it->second;
    }

    static bool Register(auto& factories, Key type, const Pointer& factory) {
        return factory && factories.try_emplace(type, factory).second;
    }
};
} // namespace GameEffects
