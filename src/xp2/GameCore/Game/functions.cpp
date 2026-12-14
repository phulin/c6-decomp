#include "xp2/GameCore/Game/functions.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x2660650
GameCore::Game::Instance & GetInstance() {
    /* XP2 assembly
    0x2660650: push   rax
    0x2660651: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2660656: pop    rcx
    0x2660657: ret
    */
    xp2::unimplemented(0x2660650);
}

// XP2 pending 0x29f8e50
const char * GetSlotTypeName(GameCore::SlotStatus eStatus) {
    /* XP2 assembly
    0x29f8e50: cmp    edi,0x4
    0x29f8e53: ja     29f8e64
    0x29f8e55: movsxd rax,edi
    0x29f8e58: lea    rcx,[rip+0x10da271]        # 3ad30d0 <typeinfo for CoreComponentContainer<GameCore::Game::Component::IInstance>+0x18>
    0x29f8e5f: mov    rax,QWORD PTR [rcx+rax*8]
    0x29f8e63: ret
    0x29f8e64: lea    rax,[rip+0x405106]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x29f8e6b: ret
    */
    xp2::unimplemented(0x29f8e50);
}

} // namespace xp2::GameCore::Game
