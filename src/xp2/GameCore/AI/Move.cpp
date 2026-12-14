#include "xp2/GameCore/AI/Move.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x213c9f0
GameCore::AI::MoveType Move::GetType() const {
    /* XP2 assembly
    0x213c9f0: mov    eax,DWORD PTR [rdi]
    0x213c9f2: ret
    */
    xp2::unimplemented(0x213c9f0);
}

// XP2 pending 0x215af10
Move::Move() {
    /* XP2 assembly
    0x215af10: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x215af17: ret
    */
    xp2::unimplemented(0x215af10);
}

// XP2 pending 0x215b5f0
bool Move::operator<(const GameCore::AI::Move & other) const {
    /* XP2 assembly
    0x215b5f0: cmp    DWORD PTR [rdi],0xffffffff
    0x215b5f3: je     215b604
    0x215b5f5: cmp    DWORD PTR [rsi],0xffffffff
    0x215b5f8: je     215b607
    0x215b5fa: mov    eax,DWORD PTR [rdi+0x4]
    0x215b5fd: cmp    eax,DWORD PTR [rsi+0x4]
    0x215b600: setl   al
    0x215b603: ret
    0x215b604: xor    eax,eax
    0x215b606: ret
    0x215b607: mov    al,0x1
    0x215b609: ret
    */
    xp2::unimplemented(0x215b5f0);
}

} // namespace xp2::GameCore::AI
