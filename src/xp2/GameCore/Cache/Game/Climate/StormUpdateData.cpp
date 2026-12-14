#include "xp2/GameCore/Cache/Game/Climate/StormUpdateData.hpp"

namespace xp2::GameCore::Cache::Game::Climate {

// XP2 pending 0x273ec80
StormUpdateData::StormUpdateData() {
    /* XP2 assembly
    0x273ec80: mov    DWORD PTR [rdi],0xffffffff
    0x273ec86: add    rdi,0x8
    0x273ec8a: jmp    1ea2a30 <GameCore::Game::Climate::Storm::Storm()@plt>
    */
    xp2::unimplemented(0x273ec80);
}

// XP2 pending 0x273ec90
StormUpdateData::~StormUpdateData() {
    /* XP2 assembly
    0x273ec90: add    rdi,0x8
    0x273ec94: jmp    1e03080 <GameCore::Game::Climate::Storm::~Storm()@plt>
    */
    xp2::unimplemented(0x273ec90);
}

// XP2 pending 0x2742b70
StormUpdateData::StormUpdateData(GameCore::Cache::Game::Climate::StormUpdateData &&) {
    /* XP2 assembly
    0x2742b70: mov    eax,DWORD PTR [rsi]
    0x2742b72: mov    DWORD PTR [rdi],eax
    0x2742b74: add    rdi,0x8
    0x2742b78: add    rsi,0x8
    0x2742b7c: jmp    1f30c20 <GameCore::Game::Climate::Storm::Storm(GameCore::Game::Climate::Storm&&)@plt>
    */
    xp2::unimplemented(0x2742b70);
}

// XP2 pending 0x2742f80
StormUpdateData::StormUpdateData(const GameCore::Cache::Game::Climate::StormUpdateData &) {
    /* XP2 assembly
    0x2742f80: mov    eax,DWORD PTR [rsi]
    0x2742f82: mov    DWORD PTR [rdi],eax
    0x2742f84: add    rdi,0x8
    0x2742f88: add    rsi,0x8
    0x2742f8c: jmp    1f34c30 <GameCore::Game::Climate::Storm::Storm(GameCore::Game::Climate::Storm const&)@plt>
    */
    xp2::unimplemented(0x2742f80);
}

} // namespace xp2::GameCore::Cache::Game::Climate
