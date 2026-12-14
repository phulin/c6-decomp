#include "xp2/GameCore/Cache/PlayerImprovements/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::PlayerImprovements::EventStream {

// XP2 pending 0x27dcf40
Entry::Entry() {
    /* XP2 assembly
    0x27dcf40: add    rdi,0x8
    0x27dcf44: jmp    1f78220 <GameCore::Cache::Player::Improvements::Values::Values()@plt>
    */
    xp2::unimplemented(0x27dcf40);
}

// XP2 pending 0x27dcfc0
Entry::~Entry() {
    /* XP2 assembly
    0x27dcfc0: add    rdi,0x8
    0x27dcfc4: jmp    1f33920 <GameCore::Cache::Player::Improvements::Values::~Values()@plt>
    */
    xp2::unimplemented(0x27dcfc0);
}

// XP2 pending 0x27dd4d0
Entry::Entry(GameCore::Cache::PlayerImprovements::EventStream::Entry &&) {
    /* XP2 assembly
    0x27dd4d0: mov    eax,DWORD PTR [rsi]
    0x27dd4d2: mov    DWORD PTR [rdi],eax
    0x27dd4d4: add    rdi,0x8
    0x27dd4d8: add    rsi,0x8
    0x27dd4dc: jmp    1e880c0 <GameCore::Cache::Player::Improvements::Values::Values(GameCore::Cache::Player::Improvements::Values&&)@plt>
    */
    xp2::unimplemented(0x27dd4d0);
}

// XP2 pending 0x27ddac0
Entry::Entry(const GameCore::Cache::PlayerImprovements::EventStream::Entry &) {
    /* XP2 assembly
    0x27ddac0: mov    eax,DWORD PTR [rsi]
    0x27ddac2: mov    DWORD PTR [rdi],eax
    0x27ddac4: add    rdi,0x8
    0x27ddac8: add    rsi,0x8
    0x27ddacc: jmp    1e30000 <GameCore::Cache::Player::Improvements::Values::Values(GameCore::Cache::Player::Improvements::Values const&)@plt>
    */
    xp2::unimplemented(0x27ddac0);
}

} // namespace xp2::GameCore::Cache::PlayerImprovements::EventStream
