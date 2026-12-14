#include "xp2/GameCore/Cache/PlayerTechs/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::PlayerTechs::EventStream {

// XP2 pending 0x27edcc0
Entry::Entry() {
    /* XP2 assembly
    0x27edcc0: push   rbx
    0x27edcc1: mov    rbx,rdi
    0x27edcc4: lea    rdi,[rbx+0x8]
    0x27edcc8: call   1e60e10 <GameCore::Cache::Player::Techs::Values::Values()@plt>
    0x27edccd: xorps  xmm0,xmm0
    0x27edcd0: movups XMMWORD PTR [rbx+0x100],xmm0
    0x27edcd7: mov    QWORD PTR [rbx+0x110],0x0
    0x27edce2: pop    rbx
    0x27edce3: ret
    */
    xp2::unimplemented(0x27edcc0);
}

// XP2 pending 0x27ee6a0
Entry::~Entry() {
    /* XP2 assembly
    0x27ee6a0: push   rbx
    0x27ee6a1: mov    rbx,rdi
    0x27ee6a4: lea    rdi,[rbx+0x100]
    0x27ee6ab: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x27ee6b0: add    rbx,0x8
    0x27ee6b4: mov    rdi,rbx
    0x27ee6b7: pop    rbx
    0x27ee6b8: jmp    1f17be0 <GameCore::Cache::Player::Techs::Values::~Values()@plt>
    */
    xp2::unimplemented(0x27ee6a0);
}

} // namespace xp2::GameCore::Cache::PlayerTechs::EventStream
