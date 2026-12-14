#include "xp2/GameCore/Cache/PlayerWMDs/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::PlayerWMDs::EventStream {

// XP2 pending 0x27f6780
Entry::Entry() {
    /* XP2 assembly
    0x27f6780: add    rdi,0x8
    0x27f6784: jmp    1ea3b50 <GameCore::Cache::Player::WMDs::Values::Values()@plt>
    */
    xp2::unimplemented(0x27f6780);
}

// XP2 pending 0x27f6800
Entry::~Entry() {
    /* XP2 assembly
    0x27f6800: add    rdi,0x8
    0x27f6804: jmp    1e49780 <GameCore::Cache::Player::WMDs::Values::~Values()@plt>
    */
    xp2::unimplemented(0x27f6800);
}

// XP2 pending 0x27f6d10
Entry::Entry(GameCore::Cache::PlayerWMDs::EventStream::Entry &&) {
    /* XP2 assembly
    0x27f6d10: mov    eax,DWORD PTR [rsi]
    0x27f6d12: mov    DWORD PTR [rdi],eax
    0x27f6d14: add    rdi,0x8
    0x27f6d18: add    rsi,0x8
    0x27f6d1c: jmp    1f1a380 <GameCore::Cache::Player::WMDs::Values::Values(GameCore::Cache::Player::WMDs::Values&&)@plt>
    */
    xp2::unimplemented(0x27f6d10);
}

// XP2 pending 0x27f7300
Entry::Entry(const GameCore::Cache::PlayerWMDs::EventStream::Entry &) {
    /* XP2 assembly
    0x27f7300: mov    eax,DWORD PTR [rsi]
    0x27f7302: mov    DWORD PTR [rdi],eax
    0x27f7304: add    rdi,0x8
    0x27f7308: add    rsi,0x8
    0x27f730c: jmp    1e5fb40 <GameCore::Cache::Player::WMDs::Values::Values(GameCore::Cache::Player::WMDs::Values const&)@plt>
    */
    xp2::unimplemented(0x27f7300);
}

} // namespace xp2::GameCore::Cache::PlayerWMDs::EventStream
