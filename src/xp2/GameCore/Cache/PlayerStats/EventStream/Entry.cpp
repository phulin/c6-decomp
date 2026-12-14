#include "xp2/GameCore/Cache/PlayerStats/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::PlayerStats::EventStream {

// XP2 pending 0x27eae90
Entry::Entry() {
    /* XP2 assembly
    0x27eae90: add    rdi,0x8
    0x27eae94: jmp    1f41e30 <GameCore::PlayerStats::Reflection::Variants1::Variants1()@plt>
    */
    xp2::unimplemented(0x27eae90);
}

// XP2 pending 0x27eaf10
Entry::~Entry() {
    /* XP2 assembly
    0x27eaf10: add    rdi,0x8
    0x27eaf14: jmp    1fab990 <GameCore::PlayerStats::Reflection::Variants1::~Variants1()@plt>
    */
    xp2::unimplemented(0x27eaf10);
}

// XP2 pending 0x27eb430
Entry::Entry(GameCore::Cache::PlayerStats::EventStream::Entry &&) {
    /* XP2 assembly
    0x27eb430: mov    eax,DWORD PTR [rsi]
    0x27eb432: mov    DWORD PTR [rdi],eax
    0x27eb434: add    rdi,0x8
    0x27eb438: add    rsi,0x8
    0x27eb43c: jmp    1f12d70 <GameCore::PlayerStats::Reflection::Variants1::Variants1(GameCore::PlayerStats::Reflection::Variants1&&)@plt>
    */
    xp2::unimplemented(0x27eb430);
}

// XP2 pending 0x27ebaa0
Entry::Entry(const GameCore::Cache::PlayerStats::EventStream::Entry &) {
    /* XP2 assembly
    0x27ebaa0: mov    eax,DWORD PTR [rsi]
    0x27ebaa2: mov    DWORD PTR [rdi],eax
    0x27ebaa4: add    rdi,0x8
    0x27ebaa8: add    rsi,0x8
    0x27ebaac: jmp    1ec3230 <GameCore::PlayerStats::Reflection::Variants1::Variants1(GameCore::PlayerStats::Reflection::Variants1 const&)@plt>
    */
    xp2::unimplemented(0x27ebaa0);
}

} // namespace xp2::GameCore::Cache::PlayerStats::EventStream
