#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Pathfinder {

// Native base: public Types::LinearAlloc::Default<1, 0>
template<> class NodeVector<xp2::Type<"GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0>">> {
public:
    // XP2 declaration 0x2a52580
    unsigned int size() const;
    // XP2 declaration 0x2a52590
    GameCore::Pathfinder::PackedCoord & operator[](size_t i);
    // XP2 declaration 0x2a527a0
    NodeVector();
protected:
    // XP2 declaration 0x2a52810
    void Destroy(GameCore::Pathfinder::PackedCoord * pElements, unsigned int nElements);
public:
    // XP2 declaration 0x2a52930
    void clear();
    // XP2 declaration 0x2a52ac0
    unsigned int push_back(GameCore::Pathfinder::PackedCoord && kVal);
protected:
    // XP2 declaration 0x2a52b50
    void RequestLinearBlock(unsigned int nRequested, bool bExactAmount);
public:
    // XP2 declaration 0x2a54610
    ~NodeVector();
private:
    xp2::Type<"GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >::INLINE_LINEAR_BLOCK"> m_kBlock;  // 0x0
};

} // namespace xp2::GameCore::Pathfinder
