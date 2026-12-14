#include "GameCore/Unit/MovementObstacles.hpp"

namespace GameCore::Unit {

// XP2 pending 0x2ce59c0
MovementObstacles::MovementObstacles() {
    /* XP2 assembly
    0x2ce59c0: jmp    1e39f70 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2ce59c0);
}

// XP2 pending 0x2ce5a00
MovementObstacles::~MovementObstacles() {
    /* XP2 assembly
    0x2ce5a00: jmp    1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2ce5a00);
}

} // namespace GameCore::Unit
