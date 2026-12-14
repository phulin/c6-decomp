#include "xp2/GameCore/WorldBuilder/Unit/BaseCommand.hpp"

namespace xp2::GameCore::WorldBuilder::Unit {

// XP2 pending 0x2d73b00
BaseCommand::BaseCommand(GameCore::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2d73b00: push   r15
    0x2d73b02: push   r14
    0x2d73b04: push   rbx
    0x2d73b05: sub    rsp,0x10
    0x2d73b09: mov    r14,rsi
    0x2d73b0c: mov    r15,rdi
    0x2d73b0f: call   1f2b5e0 <GameCore::WorldBuilder::Command::Instance::Instance()@plt>
    0x2d73b14: mov    rax,QWORD PTR [rip+0xd932b5]        # 3b06dd0 <vtable for GameCore::WorldBuilder::Unit::BaseCommand+0xdfc8>
    0x2d73b1b: add    rax,0x10
    0x2d73b1f: mov    QWORD PTR [r15],rax
    0x2d73b22: lea    rbx,[r15+0x8]
    0x2d73b26: mov    rdi,rbx
    0x2d73b29: call   1f3c1d0 <GameCore::Player::UnitID::UnitID()@plt>
    0x2d73b2e: test   r14,r14
    0x2d73b31: je     2d73b57
    0x2d73b33: lea    rdi,[rsp+0x8]
    0x2d73b38: mov    rsi,r14
    0x2d73b3b: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d73b40: lea    rsi,[rsp+0x8]
    0x2d73b45: mov    rdi,rbx
    0x2d73b48: call   1f1e760 <GameCore::Player::UnitID::operator=(GameCore::Player::UnitID&&)@plt>
    0x2d73b4d: mov    rdi,r14
    0x2d73b50: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2d73b55: jmp    2d73b5c
    0x2d73b57: mov    eax,0xffffffff
    0x2d73b5c: mov    DWORD PTR [r15+0x10],eax
    0x2d73b60: add    rsp,0x10
    0x2d73b64: pop    rbx
    0x2d73b65: pop    r14
    0x2d73b67: pop    r15
    0x2d73b69: ret
    0x2d73b6a: jmp    2d73b6c
    0x2d73b6c: mov    rbx,rax
    0x2d73b6f: mov    rdi,r15
    0x2d73b72: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d73b77: mov    rdi,rbx
    0x2d73b7a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d73b00);
}

// XP2 pending 0x2d73b80
bool BaseCommand::IsValidID() const {
    /* XP2 assembly
    0x2d73b80: push   r14
    0x2d73b82: push   rbx
    0x2d73b83: push   rax
    0x2d73b84: mov    rbx,rdi
    0x2d73b87: add    rbx,0x8
    0x2d73b8b: mov    rdi,rbx
    0x2d73b8e: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d73b93: test   al,al
    0x2d73b95: je     2d73bc7
    0x2d73b97: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d73b9c: mov    r14,rax
    0x2d73b9f: mov    rdi,rbx
    0x2d73ba2: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d73ba7: mov    rdi,r14
    0x2d73baa: mov    esi,eax
    0x2d73bac: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d73bb1: test   al,al
    0x2d73bb3: je     2d73bc7
    0x2d73bb5: mov    rdi,rbx
    0x2d73bb8: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x2d73bbd: mov    rcx,rax
    0x2d73bc0: mov    al,0x1
    0x2d73bc2: test   rcx,rcx
    0x2d73bc5: jne    2d73bc9
    0x2d73bc7: xor    eax,eax
    0x2d73bc9: add    rsp,0x8
    0x2d73bcd: pop    rbx
    0x2d73bce: pop    r14
    0x2d73bd0: ret
    */
    xp2::unimplemented(0x2d73b80);
}

// XP2 pending 0x2d73be0
bool BaseCommand::IsValidPlayer() const {
    /* XP2 assembly
    0x2d73be0: push   r14
    0x2d73be2: push   rbx
    0x2d73be3: push   rax
    0x2d73be4: mov    rbx,rdi
    0x2d73be7: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d73bec: mov    r14,rax
    0x2d73bef: add    rbx,0x8
    0x2d73bf3: mov    rdi,rbx
    0x2d73bf6: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d73bfb: mov    rdi,r14
    0x2d73bfe: mov    esi,eax
    0x2d73c00: add    rsp,0x8
    0x2d73c04: pop    rbx
    0x2d73c05: pop    r14
    0x2d73c07: jmp    1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    */
    xp2::unimplemented(0x2d73be0);
}

// XP2 pending 0x2d73c10
GameCore::Player::Instance * BaseCommand::GetPlayer() {
    /* XP2 assembly
    0x2d73c10: push   r14
    0x2d73c12: push   rbx
    0x2d73c13: push   rax
    0x2d73c14: mov    rbx,rdi
    0x2d73c17: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d73c1c: mov    r14,rax
    0x2d73c1f: add    rbx,0x8
    0x2d73c23: mov    rdi,rbx
    0x2d73c26: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d73c2b: mov    rdi,r14
    0x2d73c2e: mov    esi,eax
    0x2d73c30: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d73c35: test   al,al
    0x2d73c37: je     2d73c4d
    0x2d73c39: mov    rdi,rbx
    0x2d73c3c: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d73c41: mov    rdi,r14
    0x2d73c44: mov    esi,eax
    0x2d73c46: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d73c4b: jmp    2d73c4f
    0x2d73c4d: xor    eax,eax
    0x2d73c4f: add    rsp,0x8
    0x2d73c53: pop    rbx
    0x2d73c54: pop    r14
    0x2d73c56: ret
    */
    xp2::unimplemented(0x2d73c10);
}

// XP2 pending 0x2d73c60
GameCore::Player::Units * BaseCommand::GetPlayerUnits() {
    /* XP2 assembly
    0x2d73c60: push   rax
    0x2d73c61: call   1ea0cb0 <GameCore::WorldBuilder::Unit::BaseCommand::GetPlayer()@plt>
    0x2d73c66: test   rax,rax
    0x2d73c69: je     2d73c75
    0x2d73c6b: mov    rdi,rax
    0x2d73c6e: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2d73c73: pop    rcx
    0x2d73c74: ret
    0x2d73c75: xor    eax,eax
    0x2d73c77: pop    rcx
    0x2d73c78: ret
    */
    xp2::unimplemented(0x2d73c60);
}

// XP2 pending 0x2d73c80
GameCore::Unit::Instance * BaseCommand::GetUnit() {
    /* XP2 assembly
    0x2d73c80: push   r14
    0x2d73c82: push   rbx
    0x2d73c83: push   rax
    0x2d73c84: mov    rbx,rdi
    0x2d73c87: call   1eed5f0 <GameCore::WorldBuilder::Unit::BaseCommand::GetPlayerUnits()@plt>
    0x2d73c8c: mov    r14,rax
    0x2d73c8f: test   r14,r14
    0x2d73c92: je     2d73cb1
    0x2d73c94: add    rbx,0x8
    0x2d73c98: mov    rdi,rbx
    0x2d73c9b: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d73ca0: mov    rdi,r14
    0x2d73ca3: mov    esi,eax
    0x2d73ca5: add    rsp,0x8
    0x2d73ca9: pop    rbx
    0x2d73caa: pop    r14
    0x2d73cac: jmp    1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2d73cb1: xor    eax,eax
    0x2d73cb3: add    rsp,0x8
    0x2d73cb7: pop    rbx
    0x2d73cb8: pop    r14
    0x2d73cba: ret
    */
    xp2::unimplemented(0x2d73c80);
}

// XP2 pending 0x2d74420
BaseCommand::~BaseCommand() {
    /* XP2 assembly
    0x2d74420: ud2
    */
    xp2::unimplemented(0x2d74420);
}

} // namespace xp2::GameCore::WorldBuilder::Unit
