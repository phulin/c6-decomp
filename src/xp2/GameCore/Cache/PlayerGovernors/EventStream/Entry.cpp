#include "xp2/GameCore/Cache/PlayerGovernors/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::PlayerGovernors::EventStream {

// XP2 pending 0x27d93f0
Entry::Entry() {
    /* XP2 assembly
    0x27d93f0: add    rdi,0x8
    0x27d93f4: jmp    1e0bf50 <GameCore::Cache::Player::Governors::Values::Values()@plt>
    */
    xp2::unimplemented(0x27d93f0);
}

// XP2 pending 0x27d9470
Entry::~Entry() {
    /* XP2 assembly
    0x27d9470: add    rdi,0x8
    0x27d9474: jmp    1f341a0 <GameCore::Cache::Player::Governors::Values::~Values()@plt>
    */
    xp2::unimplemented(0x27d9470);
}

// XP2 pending 0x27d9980
Entry::Entry(GameCore::Cache::PlayerGovernors::EventStream::Entry &&) {
    /* XP2 assembly
    0x27d9980: mov    eax,DWORD PTR [rsi]
    0x27d9982: mov    DWORD PTR [rdi],eax
    0x27d9984: add    rdi,0x8
    0x27d9988: add    rsi,0x8
    0x27d998c: jmp    1f64d90 <GameCore::Cache::Player::Governors::Values::Values(GameCore::Cache::Player::Governors::Values&&)@plt>
    */
    xp2::unimplemented(0x27d9980);
}

// XP2 pending 0x27da210
Entry::Entry(const GameCore::Cache::PlayerGovernors::EventStream::Entry &) {
    /* XP2 assembly
    0x27da210: mov    eax,DWORD PTR [rsi]
    0x27da212: mov    DWORD PTR [rdi],eax
    0x27da214: add    rdi,0x8
    0x27da218: add    rsi,0x8
    0x27da21c: jmp    1f36c80 <GameCore::Cache::Player::Governors::Values::Values(GameCore::Cache::Player::Governors::Values const&)@plt>
    */
    xp2::unimplemented(0x27da210);
}

} // namespace xp2::GameCore::Cache::PlayerGovernors::EventStream
