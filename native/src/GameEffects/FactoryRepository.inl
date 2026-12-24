#pragma once

#include "GameEffects/FactoryRepository.hpp"
#include "MSVC2012.inl"

namespace GameEffects {

// Linux XP2 template FactoryRepository.FactoryRepository
template<class Key, class Ref>
FactoryRepository<Key, Ref>::FactoryRepository() = default;

// Linux XP2 template FactoryRepository.~FactoryRepository
template<class Key, class Ref>
FactoryRepository<Key, Ref>::~FactoryRepository() = default;

// Linux XP2 template FactoryRepository.Find
template<class Key, class Ref>
Ref FactoryRepository<Key, Ref>::Find(Key typeId) const {
    const auto& factories = static_cast<const typename decltype(m_Factories)::_Mybase&>(m_Factories);
    const auto found = factories.find(typeId);
    return found == factories.end() ? Ref{} : found->second;
}

// Linux XP2 RVA 0x241b900
template<class Key, class Ref>
bool FactoryRepository<Key, Ref>::Register(Key typeId, const Ref& factory) {
    auto& factories = static_cast<typename decltype(m_Factories)::_Mybase&>(m_Factories);
    if (!factory || factories.find(typeId) != factories.end()) return false;
    factories.emplace(typeId, factory);
    return true;
}

} // namespace GameEffects
