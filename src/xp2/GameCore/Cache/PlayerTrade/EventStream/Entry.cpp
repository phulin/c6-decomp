#include "xp2/GameCore/Cache/PlayerTrade/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::PlayerTrade::EventStream {

// XP2 pending 0x27ef460
Entry::Entry() {
    /* XP2 assembly
    0x27ef460: add    rdi,0x8
    0x27ef464: jmp    1f58f70 <GameCore::PlayerTrade::Reflection::Variants1::Variants1()@plt>
    */
    xp2::unimplemented(0x27ef460);
}

// XP2 pending 0x27ef4e0
Entry::~Entry() {
    /* XP2 assembly
    0x27ef4e0: add    rdi,0x8
    0x27ef4e4: jmp    1f7c8a0 <GameCore::PlayerTrade::Reflection::Variants1::~Variants1()@plt>
    */
    xp2::unimplemented(0x27ef4e0);
}

// XP2 pending 0x27ef9f0
Entry::Entry(GameCore::Cache::PlayerTrade::EventStream::Entry &&) {
    /* XP2 assembly
    0x27ef9f0: mov    eax,DWORD PTR [rsi]
    0x27ef9f2: mov    DWORD PTR [rdi],eax
    0x27ef9f4: add    rdi,0x8
    0x27ef9f8: add    rsi,0x8
    0x27ef9fc: jmp    1e49d50 <GameCore::PlayerTrade::Reflection::Variants1::Variants1(GameCore::PlayerTrade::Reflection::Variants1&&)@plt>
    */
    xp2::unimplemented(0x27ef9f0);
}

// XP2 pending 0x27efff0
Entry::Entry(const GameCore::Cache::PlayerTrade::EventStream::Entry &) {
    /* XP2 assembly
    0x27efff0: mov    eax,DWORD PTR [rsi]
    0x27efff2: mov    DWORD PTR [rdi],eax
    0x27efff4: add    rdi,0x8
    0x27efff8: add    rsi,0x8
    0x27efffc: jmp    1f396f0 <GameCore::PlayerTrade::Reflection::Variants1::Variants1(GameCore::PlayerTrade::Reflection::Variants1 const&)@plt>
    */
    xp2::unimplemented(0x27efff0);
}

} // namespace xp2::GameCore::Cache::PlayerTrade::EventStream
