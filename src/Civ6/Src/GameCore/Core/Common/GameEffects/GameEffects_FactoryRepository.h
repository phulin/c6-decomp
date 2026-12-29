#pragma once

#include "Reconstruction/inc/Libraries.hpp"
#include "Reconstruction/inc/MSVC2012.hpp"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects {

template<class TypeId, class FactoryReference>
class FactoryRepository {
    std::MSVC2012::unordered_map<TypeId, FactoryReference, std::MSVC2012::hash<TypeId>, std::equal_to<TypeId>, std::allocator<std::pair<const TypeId, FactoryReference > > > m_Factories;
public:
    // XP2 declaration 0x241b8a0
    FactoryRepository();
    FactoryRepository(const FactoryRepository &);
    FactoryRepository(FactoryRepository &&);
    FactoryRepository & operator=(const FactoryRepository &);
    FactoryRepository & operator=(FactoryRepository &&);
    // XP2 declaration 0x241b8b0
    ~FactoryRepository();
    void Clear(TypeId);
    void ClearAll();
    bool Contains(TypeId) const;
    // XP2 declaration 0x24399c0
    FactoryReference Find(TypeId typeId) const;
    // XP2 declaration 0x241b900
    bool Register(TypeId typeId, const FactoryReference & factory);
};

} // namespace GameEffects

#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"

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
