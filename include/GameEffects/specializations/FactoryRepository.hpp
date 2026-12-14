#pragma once

#include "xp2/types.hpp"
#include "GameEffects/factory_repository.hpp"

namespace GameEffects {

template<> class FactoryRepository<xp2::Type<"unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory>">> {
public:
    // XP2 declaration 0x241b8a0
    FactoryRepository();
    // XP2 declaration 0x241b8b0
    ~FactoryRepository();
    // XP2 declaration 0x24399c0
    // DWARF: std::__1::shared_ptr<GameEffects::IModifierFactory> Find(unsigned int typeId) const;
    xp2::Type<"std::__1::shared_ptr<GameEffects::IModifierFactory>"> Find(unsigned int typeId) const;
private:
    xp2::Type<"std::MSVC2012::unordered_map<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory>, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<const unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> > > >"> m_Factories;  // 0x0
};

} // namespace GameEffects
