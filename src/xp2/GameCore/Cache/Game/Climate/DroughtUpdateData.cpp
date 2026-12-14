#include "xp2/GameCore/Cache/Game/Climate/DroughtUpdateData.hpp"

namespace xp2::GameCore::Cache::Game::Climate {

// XP2 pending 0x273eca0
DroughtUpdateData::DroughtUpdateData() {
    /* XP2 assembly
    0x273eca0: mov    DWORD PTR [rdi],0xffffffff
    0x273eca6: add    rdi,0x8
    0x273ecaa: jmp    1f2eba0 <GameCore::Game::Climate::Drought::Drought()@plt>
    */
    xp2::unimplemented(0x273eca0);
}

// XP2 pending 0x273ecb0
DroughtUpdateData::~DroughtUpdateData() {
    /* XP2 assembly
    0x273ecb0: add    rdi,0x8
    0x273ecb4: jmp    1e74e00 <GameCore::Game::Climate::Drought::~Drought()@plt>
    */
    xp2::unimplemented(0x273ecb0);
}

// XP2 pending 0x27431b0
DroughtUpdateData::DroughtUpdateData(GameCore::Cache::Game::Climate::DroughtUpdateData &&) {
    /* XP2 assembly
    0x27431b0: mov    eax,DWORD PTR [rsi]
    0x27431b2: mov    DWORD PTR [rdi],eax
    0x27431b4: add    rdi,0x8
    0x27431b8: add    rsi,0x8
    0x27431bc: jmp    1f4bdb0 <GameCore::Game::Climate::Drought::Drought(GameCore::Game::Climate::Drought&&)@plt>
    */
    xp2::unimplemented(0x27431b0);
}

// XP2 pending 0x27435c0
DroughtUpdateData::DroughtUpdateData(const GameCore::Cache::Game::Climate::DroughtUpdateData &) {
    /* XP2 assembly
    0x27435c0: mov    eax,DWORD PTR [rsi]
    0x27435c2: mov    DWORD PTR [rdi],eax
    0x27435c4: add    rdi,0x8
    0x27435c8: add    rsi,0x8
    0x27435cc: jmp    1f39280 <GameCore::Game::Climate::Drought::Drought(GameCore::Game::Climate::Drought const&)@plt>
    */
    xp2::unimplemented(0x27435c0);
}

} // namespace xp2::GameCore::Cache::Game::Climate
