#include "xp2/GameCore/Cache/Game/Climate/EventStream/StormEntry.hpp"

namespace xp2::GameCore::Cache::Game::Climate::EventStream {

// XP2 pending 0x273e040
StormEntry::StormEntry() {
    /* XP2 assembly
    0x273e040: add    rdi,0x8
    0x273e044: jmp    1e9ce70 <GameCore::Cache::Game::Climate::StormUpdateData::StormUpdateData()@plt>
    */
    xp2::unimplemented(0x273e040);
}

// XP2 pending 0x273e0c0
StormEntry::~StormEntry() {
    /* XP2 assembly
    0x273e0c0: add    rdi,0x8
    0x273e0c4: jmp    1f2d780 <GameCore::Cache::Game::Climate::StormUpdateData::~StormUpdateData()@plt>
    */
    xp2::unimplemented(0x273e0c0);
}

// XP2 pending 0x2742b50
StormEntry::StormEntry(GameCore::Cache::Game::Climate::EventStream::StormEntry &&) {
    /* XP2 assembly
    0x2742b50: mov    eax,DWORD PTR [rsi]
    0x2742b52: mov    DWORD PTR [rdi],eax
    0x2742b54: add    rdi,0x8
    0x2742b58: add    rsi,0x8
    0x2742b5c: jmp    1e86eb0 <GameCore::Cache::Game::Climate::StormUpdateData::StormUpdateData(GameCore::Cache::Game::Climate::StormUpdateData&&)@plt>
    */
    xp2::unimplemented(0x2742b50);
}

// XP2 pending 0x2742f60
StormEntry::StormEntry(const GameCore::Cache::Game::Climate::EventStream::StormEntry &) {
    /* XP2 assembly
    0x2742f60: mov    eax,DWORD PTR [rsi]
    0x2742f62: mov    DWORD PTR [rdi],eax
    0x2742f64: add    rdi,0x8
    0x2742f68: add    rsi,0x8
    0x2742f6c: jmp    1e95310 <GameCore::Cache::Game::Climate::StormUpdateData::StormUpdateData(GameCore::Cache::Game::Climate::StormUpdateData const&)@plt>
    */
    xp2::unimplemented(0x2742f60);
}

} // namespace xp2::GameCore::Cache::Game::Climate::EventStream
