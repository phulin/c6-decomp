#include "xp2/GameCore/Cache/Game/Gossip/OccurrenceStringList.hpp"

namespace xp2::GameCore::Cache::Game::Gossip {

// XP2 pending 0x2755fc0
OccurrenceStringList::OccurrenceStringList() {
    /* XP2 assembly
    0x2755fc0: push   rbx
    0x2755fc1: mov    rbx,rdi
    0x2755fc4: call   1f37e20 <eastl::list<GameCore::Cache::Game::Gossip::OccurenceString, eastl::allocator>::list()@plt>
    0x2755fc9: mov    QWORD PTR [rbx+0x14],0xffffffffffffffff
    0x2755fd1: pop    rbx
    0x2755fd2: ret
    */
    xp2::unimplemented(0x2755fc0);
}

// XP2 pending 0x2755fe0
void OccurrenceStringList::SetViewingPlayer(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2755fe0: cmp    DWORD PTR [rdi+0x14],esi
    0x2755fe3: jne    2755fe6
    0x2755fe5: ret
    0x2755fe6: mov    DWORD PTR [rdi+0x14],esi
    0x2755fe9: jmp    1f56600 <eastl::list<GameCore::Cache::Game::Gossip::OccurenceString, eastl::allocator>::clear()@plt>
    */
    xp2::unimplemented(0x2755fe0);
}

// XP2 pending 0x2755ff0
void OccurrenceStringList::SetViewedPlayer(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2755ff0: cmp    DWORD PTR [rdi+0x18],esi
    0x2755ff3: jne    2755ff6
    0x2755ff5: ret
    0x2755ff6: mov    DWORD PTR [rdi+0x18],esi
    0x2755ff9: jmp    1f56600 <eastl::list<GameCore::Cache::Game::Gossip::OccurenceString, eastl::allocator>::clear()@plt>
    */
    xp2::unimplemented(0x2755ff0);
}

// XP2 pending 0x2756ff0
GameCore::PlayerTypes OccurrenceStringList::GetViewingPlayer() const {
    /* XP2 assembly
    0x2756ff0: mov    eax,DWORD PTR [rdi+0x14]
    0x2756ff3: ret
    */
    xp2::unimplemented(0x2756ff0);
}

// XP2 pending 0x2757010
GameCore::PlayerTypes OccurrenceStringList::GetViewedPlayer() const {
    /* XP2 assembly
    0x2757010: mov    eax,DWORD PTR [rdi+0x18]
    0x2757013: ret
    */
    xp2::unimplemented(0x2757010);
}

} // namespace xp2::GameCore::Cache::Game::Gossip
