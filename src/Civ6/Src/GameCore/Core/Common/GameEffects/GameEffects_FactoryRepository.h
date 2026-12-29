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
