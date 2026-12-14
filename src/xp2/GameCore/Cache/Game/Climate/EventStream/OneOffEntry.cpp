#include "xp2/GameCore/Cache/Game/Climate/EventStream/OneOffEntry.hpp"

namespace xp2::GameCore::Cache::Game::Climate::EventStream {

// XP2 pending 0x273e1c0
OneOffEntry::OneOffEntry() {
    /* XP2 assembly
    0x273e1c0: add    rdi,0x8
    0x273e1c4: jmp    1e95660 <GameCore::Game::Climate::OneOff::OneOff()@plt>
    */
    xp2::unimplemented(0x273e1c0);
}

// XP2 pending 0x273e240
OneOffEntry::~OneOffEntry() {
    /* XP2 assembly
    0x273e240: add    rdi,0x8
    0x273e244: jmp    1ed65b0 <GameCore::Game::Climate::OneOff::~OneOff()@plt>
    */
    xp2::unimplemented(0x273e240);
}

// XP2 pending 0x2743d50
OneOffEntry::OneOffEntry(GameCore::Cache::Game::Climate::EventStream::OneOffEntry &&) {
    /* XP2 assembly
    0x2743d50: mov    eax,DWORD PTR [rsi]
    0x2743d52: mov    DWORD PTR [rdi],eax
    0x2743d54: add    rdi,0x8
    0x2743d58: add    rsi,0x8
    0x2743d5c: jmp    1f5a600 <GameCore::Game::Climate::OneOff::OneOff(GameCore::Game::Climate::OneOff&&)@plt>
    */
    xp2::unimplemented(0x2743d50);
}

// XP2 pending 0x2744140
OneOffEntry::OneOffEntry(const GameCore::Cache::Game::Climate::EventStream::OneOffEntry &) {
    /* XP2 assembly
    0x2744140: mov    eax,DWORD PTR [rsi]
    0x2744142: mov    DWORD PTR [rdi],eax
    0x2744144: add    rdi,0x8
    0x2744148: add    rsi,0x8
    0x274414c: jmp    1f3b5e0 <GameCore::Game::Climate::OneOff::OneOff(GameCore::Game::Climate::OneOff const&)@plt>
    */
    xp2::unimplemented(0x2744140);
}

} // namespace xp2::GameCore::Cache::Game::Climate::EventStream
