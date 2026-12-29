#pragma once

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_FactoryRepository.h"
#include "Reconstruction/src/MSVC2012.inl"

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
    const auto found = m_Factories.find(typeId);
    return found == m_Factories.end() ? Ref{} : found->second;
}

// Linux XP2 RVA 0x241b900
template<class Key, class Ref>
bool FactoryRepository<Key, Ref>::Register(Key typeId, const Ref& factory) {
    if (!factory || m_Factories.end() != m_Factories.find(typeId)) return false;
    m_Factories.emplace(typeId, factory);
    return true;
}

} // namespace GameEffects
