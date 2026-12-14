#include "xp2/GameCore/Cache/PlayerInfluence/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::PlayerInfluence::EventStream {

// XP2 pending 0x27e09c0
Entry::Entry() {
    /* XP2 assembly
    0x27e09c0: add    rdi,0x4
    0x27e09c4: jmp    1f53de0 <GameCore::PlayerInfluence::Reflection::Variants1::Variants1()@plt>
    */
    xp2::unimplemented(0x27e09c0);
}

// XP2 pending 0x27e0f40
Entry::Entry(GameCore::Cache::PlayerInfluence::EventStream::Entry &&) {
    /* XP2 assembly
    0x27e0f40: mov    eax,DWORD PTR [rsi]
    0x27e0f42: mov    DWORD PTR [rdi],eax
    0x27e0f44: add    rdi,0x4
    0x27e0f48: add    rsi,0x4
    0x27e0f4c: jmp    1e023b0 <GameCore::PlayerInfluence::Reflection::Variants1::Variants1(GameCore::PlayerInfluence::Reflection::Variants1&&)@plt>
    */
    xp2::unimplemented(0x27e0f40);
}

// XP2 pending 0x27e1570
Entry::Entry(const GameCore::Cache::PlayerInfluence::EventStream::Entry &) {
    /* XP2 assembly
    0x27e1570: mov    eax,DWORD PTR [rsi]
    0x27e1572: mov    DWORD PTR [rdi],eax
    0x27e1574: add    rdi,0x4
    0x27e1578: add    rsi,0x4
    0x27e157c: jmp    1e467f0 <GameCore::PlayerInfluence::Reflection::Variants1::Variants1(GameCore::PlayerInfluence::Reflection::Variants1 const&)@plt>
    */
    xp2::unimplemented(0x27e1570);
}

} // namespace xp2::GameCore::Cache::PlayerInfluence::EventStream
