#include "xp2/GameCore/Cache/Game/Climate/EventStream/DroughtEntry.hpp"

namespace xp2::GameCore::Cache::Game::Climate::EventStream {

// XP2 pending 0x273e0d0
DroughtEntry::DroughtEntry() {
    /* XP2 assembly
    0x273e0d0: add    rdi,0x8
    0x273e0d4: jmp    1e80db0 <GameCore::Cache::Game::Climate::DroughtUpdateData::DroughtUpdateData()@plt>
    */
    xp2::unimplemented(0x273e0d0);
}

// XP2 pending 0x273e150
DroughtEntry::~DroughtEntry() {
    /* XP2 assembly
    0x273e150: add    rdi,0x8
    0x273e154: jmp    1e7c8d0 <GameCore::Cache::Game::Climate::DroughtUpdateData::~DroughtUpdateData()@plt>
    */
    xp2::unimplemented(0x273e150);
}

// XP2 pending 0x2743190
DroughtEntry::DroughtEntry(GameCore::Cache::Game::Climate::EventStream::DroughtEntry &&) {
    /* XP2 assembly
    0x2743190: mov    eax,DWORD PTR [rsi]
    0x2743192: mov    DWORD PTR [rdi],eax
    0x2743194: add    rdi,0x8
    0x2743198: add    rsi,0x8
    0x274319c: jmp    1e17ec0 <GameCore::Cache::Game::Climate::DroughtUpdateData::DroughtUpdateData(GameCore::Cache::Game::Climate::DroughtUpdateData&&)@plt>
    */
    xp2::unimplemented(0x2743190);
}

// XP2 pending 0x27435a0
DroughtEntry::DroughtEntry(const GameCore::Cache::Game::Climate::EventStream::DroughtEntry &) {
    /* XP2 assembly
    0x27435a0: mov    eax,DWORD PTR [rsi]
    0x27435a2: mov    DWORD PTR [rdi],eax
    0x27435a4: add    rdi,0x8
    0x27435a8: add    rsi,0x8
    0x27435ac: jmp    1f48780 <GameCore::Cache::Game::Climate::DroughtUpdateData::DroughtUpdateData(GameCore::Cache::Game::Climate::DroughtUpdateData const&)@plt>
    */
    xp2::unimplemented(0x27435a0);
}

} // namespace xp2::GameCore::Cache::Game::Climate::EventStream
