#include "xp2/GameCore/Map/Improvement/Instance.hpp"

namespace xp2::GameCore::Map::Improvement {

// XP2 pending 0x2a3e760
GameCore::PlayerTypes Instance::GetOwner() const {
    /* XP2 assembly
    0x2a3e760: mov    rdi,QWORD PTR [rdi]
    0x2a3e763: jmp    1fb9340 <GameCore::Map::Plot::Instance::GetImprovementOwner() const@plt>
    */
    xp2::unimplemented(0x2a3e760);
}

// XP2 pending 0x2a3e770
GameCore::Map::Improvement::IDType Instance::GetID() const {
    /* XP2 assembly
    0x2a3e770: push   rbx
    0x2a3e771: mov    rbx,rdi
    0x2a3e774: mov    rsi,QWORD PTR [rsi]
    0x2a3e777: call   1e62dd0 <GameCore::Map::Plot::Instance::GetImprovementID() const@plt>
    0x2a3e77c: mov    rax,rbx
    0x2a3e77f: pop    rbx
    0x2a3e780: ret
    */
    xp2::unimplemented(0x2a3e770);
}

} // namespace xp2::GameCore::Map::Improvement
