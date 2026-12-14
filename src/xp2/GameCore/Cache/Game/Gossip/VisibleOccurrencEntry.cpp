#include "xp2/GameCore/Cache/Game/Gossip/VisibleOccurrencEntry.hpp"

namespace xp2::GameCore::Cache::Game::Gossip {

// XP2 pending 0x2756e50
VisibleOccurrencEntry::VisibleOccurrencEntry(GameCore::Cache::Game::Gossip::OccurrenceRef pkOccurrence, GameCore::Cache::Game::Gossip::TurnVisibilityRef pkVisibility) {
    /* XP2 assembly
    0x2756e50: mov    rax,QWORD PTR [rsi]
    0x2756e53: mov    QWORD PTR [rdi],rax
    0x2756e56: mov    rax,QWORD PTR [rsi+0x8]
    0x2756e5a: mov    QWORD PTR [rdi+0x8],rax
    0x2756e5e: test   rax,rax
    0x2756e61: je     2756e6c
    0x2756e63: lock add QWORD PTR [rax+0x8],0x1
    0x2756e6c: mov    rax,QWORD PTR [rdx]
    0x2756e6f: mov    QWORD PTR [rdi+0x10],rax
    0x2756e73: mov    rax,QWORD PTR [rdx+0x8]
    0x2756e77: mov    QWORD PTR [rdi+0x18],rax
    0x2756e7b: test   rax,rax
    0x2756e7e: je     2756e89
    0x2756e80: lock add QWORD PTR [rax+0x8],0x1
    0x2756e89: ret
    */
    xp2::unimplemented(0x2756e50);
}

// XP2 pending 0x2756e90
VisibleOccurrencEntry::~VisibleOccurrencEntry() {
    /* XP2 assembly
    0x2756e90: push   rbx
    0x2756e91: mov    rbx,rdi
    0x2756e94: lea    rdi,[rbx+0x10]
    0x2756e98: call   1e6f120 <std::__1::shared_ptr<GameCore::Game::Gossip::TurnVisibility>::~shared_ptr()@plt>
    0x2756e9d: mov    rdi,rbx
    0x2756ea0: pop    rbx
    0x2756ea1: jmp    1e1da60 <std::__1::shared_ptr<GameCore::Game::Gossip::Occurrence>::~shared_ptr()@plt>
    */
    xp2::unimplemented(0x2756e90);
}

// XP2 pending 0x2757910
VisibleOccurrencEntry::VisibleOccurrencEntry(const GameCore::Cache::Game::Gossip::VisibleOccurrencEntry &) {
    /* XP2 assembly
    0x2757910: mov    rax,QWORD PTR [rsi]
    0x2757913: mov    QWORD PTR [rdi],rax
    0x2757916: mov    rax,QWORD PTR [rsi+0x8]
    0x275791a: mov    QWORD PTR [rdi+0x8],rax
    0x275791e: test   rax,rax
    0x2757921: je     275792c
    0x2757923: lock add QWORD PTR [rax+0x8],0x1
    0x275792c: mov    rax,QWORD PTR [rsi+0x10]
    0x2757930: mov    QWORD PTR [rdi+0x10],rax
    0x2757934: mov    rax,QWORD PTR [rsi+0x18]
    0x2757938: mov    QWORD PTR [rdi+0x18],rax
    0x275793c: test   rax,rax
    0x275793f: je     275794a
    0x2757941: lock add QWORD PTR [rax+0x8],0x1
    0x275794a: ret
    */
    xp2::unimplemented(0x2757910);
}

} // namespace xp2::GameCore::Cache::Game::Gossip
