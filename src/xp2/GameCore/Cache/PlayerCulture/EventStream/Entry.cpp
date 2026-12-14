#include "xp2/GameCore/Cache/PlayerCulture/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::PlayerCulture::EventStream {

// XP2 pending 0x27ccd60
Entry::Entry() {
    /* XP2 assembly
    0x27ccd60: push   rbx
    0x27ccd61: mov    rbx,rdi
    0x27ccd64: lea    rdi,[rbx+0x8]
    0x27ccd68: call   1f36e40 <GameCore::Cache::Player::Culture::Values::Values()@plt>
    0x27ccd6d: xorps  xmm0,xmm0
    0x27ccd70: movups XMMWORD PTR [rbx+0x148],xmm0
    0x27ccd77: mov    QWORD PTR [rbx+0x158],0x0
    0x27ccd82: pop    rbx
    0x27ccd83: ret
    */
    xp2::unimplemented(0x27ccd60);
}

// XP2 pending 0x27cd740
Entry::~Entry() {
    /* XP2 assembly
    0x27cd740: push   rbx
    0x27cd741: mov    rbx,rdi
    0x27cd744: lea    rdi,[rbx+0x148]
    0x27cd74b: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x27cd750: add    rbx,0x8
    0x27cd754: mov    rdi,rbx
    0x27cd757: pop    rbx
    0x27cd758: jmp    1e6a9e0 <GameCore::Cache::Player::Culture::Values::~Values()@plt>
    */
    xp2::unimplemented(0x27cd740);
}

} // namespace xp2::GameCore::Cache::PlayerCulture::EventStream
