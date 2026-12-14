#include "xp2/GameCore/Player/Eras.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2aee600
Eras::~Eras() {
    /* XP2 assembly
    0x2aee600: push   r14
    0x2aee602: push   rbx
    0x2aee603: push   rax
    0x2aee604: mov    rbx,rdi
    0x2aee607: call   1e4c530 <GameCore::Player::Eras::Uninitialize()@plt>
    0x2aee60c: lea    rdi,[rbx+0xb8]
    0x2aee613: call   1fb6810 <FAutoVariable<GameCore::EraTypes, GameCore::Player::Eras>::~FAutoVariable()@plt>
    0x2aee618: lea    rdi,[rbx+0xa0]
    0x2aee61f: call   1fb6810 <FAutoVariable<GameCore::EraTypes, GameCore::Player::Eras>::~FAutoVariable()@plt>
    0x2aee624: lea    rdi,[rbx+0x98]
    0x2aee62b: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2aee630: mov    rdi,rbx
    0x2aee633: add    rsp,0x8
    0x2aee637: pop    rbx
    0x2aee638: pop    r14
    0x2aee63a: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2aee63f: mov    r14,rax
    0x2aee642: lea    rdi,[rbx+0xb8]
    0x2aee649: call   1fb6810 <FAutoVariable<GameCore::EraTypes, GameCore::Player::Eras>::~FAutoVariable()@plt>
    0x2aee64e: lea    rdi,[rbx+0xa0]
    0x2aee655: call   1fb6810 <FAutoVariable<GameCore::EraTypes, GameCore::Player::Eras>::~FAutoVariable()@plt>
    0x2aee65a: lea    rdi,[rbx+0x98]
    0x2aee661: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2aee666: mov    rdi,rbx
    0x2aee669: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2aee66e: mov    rdi,r14
    0x2aee671: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2aee600);
}

} // namespace xp2::GameCore::Player
