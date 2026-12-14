#include "xp2/GameCore/WorldBuilder/Player/BaseCommand.hpp"

namespace xp2::GameCore::WorldBuilder::Player {

// XP2 pending 0x2d6c8c0
BaseCommand::BaseCommand(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6c8c0: push   rbp
    0x2d6c8c1: push   rbx
    0x2d6c8c2: push   rax
    0x2d6c8c3: mov    ebp,esi
    0x2d6c8c5: mov    rbx,rdi
    0x2d6c8c8: call   1f2b5e0 <GameCore::WorldBuilder::Command::Instance::Instance()@plt>
    0x2d6c8cd: mov    rax,QWORD PTR [rip+0xdb3564]        # 3b1fe38 <vtable for GameCore::WorldBuilder::Player::BaseCommand+0x27970>
    0x2d6c8d4: add    rax,0x10
    0x2d6c8d8: mov    QWORD PTR [rbx],rax
    0x2d6c8db: mov    DWORD PTR [rbx+0x8],ebp
    0x2d6c8de: add    rsp,0x8
    0x2d6c8e2: pop    rbx
    0x2d6c8e3: pop    rbp
    0x2d6c8e4: ret
    */
    xp2::unimplemented(0x2d6c8c0);
}

// XP2 pending 0x2d6c8f0
bool BaseCommand::IsValidPlayer() const {
    /* XP2 assembly
    0x2d6c8f0: push   rbx
    0x2d6c8f1: mov    rbx,rdi
    0x2d6c8f4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6c8f9: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6c8fc: mov    rdi,rax
    0x2d6c8ff: pop    rbx
    0x2d6c900: jmp    1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    */
    xp2::unimplemented(0x2d6c8f0);
}

// XP2 pending 0x2d6c910
bool BaseCommand::IsValidPlayerID() const {
    /* XP2 assembly
    0x2d6c910: push   rbx
    0x2d6c911: mov    rbx,rdi
    0x2d6c914: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6c919: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6c91c: mov    rdi,rax
    0x2d6c91f: pop    rbx
    0x2d6c920: jmp    1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    */
    xp2::unimplemented(0x2d6c910);
}

// XP2 pending 0x2d6c930
GameCore::Player::Instance * BaseCommand::GetPlayer() {
    /* XP2 assembly
    0x2d6c930: push   r14
    0x2d6c932: push   rbx
    0x2d6c933: push   rax
    0x2d6c934: mov    r14,rdi
    0x2d6c937: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6c93c: mov    rbx,rax
    0x2d6c93f: mov    esi,DWORD PTR [r14+0x8]
    0x2d6c943: mov    rdi,rbx
    0x2d6c946: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d6c94b: test   al,al
    0x2d6c94d: je     2d6c95d
    0x2d6c94f: mov    esi,DWORD PTR [r14+0x8]
    0x2d6c953: mov    rdi,rbx
    0x2d6c956: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d6c95b: jmp    2d6c95f
    0x2d6c95d: xor    eax,eax
    0x2d6c95f: add    rsp,0x8
    0x2d6c963: pop    rbx
    0x2d6c964: pop    r14
    0x2d6c966: ret
    */
    xp2::unimplemented(0x2d6c930);
}

// XP2 pending 0x2d6ea10
BaseCommand::~BaseCommand() {
    /* XP2 assembly
    0x2d6ea10: ud2
    */
    xp2::unimplemented(0x2d6ea10);
}

} // namespace xp2::GameCore::WorldBuilder::Player
