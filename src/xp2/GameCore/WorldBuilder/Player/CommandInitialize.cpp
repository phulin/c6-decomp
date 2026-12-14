#include "xp2/GameCore/WorldBuilder/Player/CommandInitialize.hpp"

namespace xp2::GameCore::WorldBuilder::Player {

// XP2 pending 0x2d6cb60
CommandInitialize::CommandInitialize(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6cb60: push   rbx
    0x2d6cb61: mov    rbx,rdi
    0x2d6cb64: call   1e05fa0 <GameCore::WorldBuilder::Player::CommandInitializeBase::CommandInitializeBase(GameCore::PlayerTypes)@plt>
    0x2d6cb69: mov    rax,QWORD PTR [rip+0xdb2fb0]        # 3b1fb20 <vtable for GameCore::WorldBuilder::Player::CommandInitialize+0x275a0>
    0x2d6cb70: add    rax,0x10
    0x2d6cb74: mov    QWORD PTR [rbx],rax
    0x2d6cb77: pop    rbx
    0x2d6cb78: ret
    */
    xp2::unimplemented(0x2d6cb60);
}

// XP2 pending 0x2d6cb80
const char * CommandInitialize::GetName() const {
    /* XP2 assembly
    0x2d6cb80: lea    rax,[rip+0x21f931]        # 2f8c4b8 <rapidjson::internal::Pow10(int)::e+0x9a8>
    0x2d6cb87: ret
    */
    xp2::unimplemented(0x2d6cb80);
}

// XP2 pending 0x2d6cb90
bool CommandInitialize::CanRedo() const {
    /* XP2 assembly
    0x2d6cb90: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    xp2::unimplemented(0x2d6cb90);
}

// XP2 pending 0x2d6cba0
bool CommandInitialize::Redo() {
    /* XP2 assembly
    0x2d6cba0: push   rbx
    0x2d6cba1: mov    rbx,rdi
    0x2d6cba4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6cba9: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6cbac: mov    rdi,rax
    0x2d6cbaf: call   1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    0x2d6cbb4: test   al,al
    0x2d6cbb6: je     2d6cbdf
    0x2d6cbb8: mov    esi,0x1
    0x2d6cbbd: mov    rdi,rbx
    0x2d6cbc0: call   1f51e30 <GameCore::WorldBuilder::Player::CommandInitializeBase::ApplyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States)@plt>
    0x2d6cbc5: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d6cbca: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6cbcd: call   1ed0c70 <GameCore::WorldBuilder::Player::Manager::DoInitializePlayer(GameCore::PlayerTypes)@plt>
    0x2d6cbd2: test   al,al
    0x2d6cbd4: je     2d6cbdf
    0x2d6cbd6: call   1f6cf40 <GameCore::WorldBuilder::Player::Manager::OnPlayerAdded()@plt>
    0x2d6cbdb: mov    al,0x1
    0x2d6cbdd: jmp    2d6cbe1
    0x2d6cbdf: xor    eax,eax
    0x2d6cbe1: pop    rbx
    0x2d6cbe2: ret
    */
    xp2::unimplemented(0x2d6cba0);
}

// XP2 pending 0x2d6cd90
bool CommandInitialize::CanUndo() const {
    /* XP2 assembly
    0x2d6cd90: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    xp2::unimplemented(0x2d6cd90);
}

// XP2 pending 0x2d6cda0
bool CommandInitialize::Undo() {
    /* XP2 assembly
    0x2d6cda0: push   rbp
    0x2d6cda1: push   rbx
    0x2d6cda2: push   rax
    0x2d6cda3: mov    rbx,rdi
    0x2d6cda6: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6cdab: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6cdae: mov    rdi,rax
    0x2d6cdb1: call   1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    0x2d6cdb6: test   al,al
    0x2d6cdb8: je     2d6ce18
    0x2d6cdba: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6cdbf: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6cdc2: mov    rdi,rax
    0x2d6cdc5: call   1fa7ea0 <GameCore::Player::Manager::UninitializePlayer(GameCore::PlayerTypes)@plt>
    0x2d6cdca: xor    esi,esi
    0x2d6cdcc: mov    rdi,rbx
    0x2d6cdcf: call   1f51e30 <GameCore::WorldBuilder::Player::CommandInitializeBase::ApplyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States)@plt>
    0x2d6cdd4: mov    rdi,rsp
    0x2d6cdd7: mov    esi,0x2fa6252b
    0x2d6cddc: mov    edx,0x45cc4a59
    0x2d6cde1: call   1f082f0 <GameCore::Reporting::ConfigurationEvent::Type::Type(unsigned int, unsigned int)@plt>
    0x2d6cde6: mov    ebp,DWORD PTR [rbx+0x8]
    0x2d6cde9: call   1dfedc0 <GameCore::Context::Globals::EditContext()@plt>
    0x2d6cdee: mov    rdi,rax
    0x2d6cdf1: call   1f000b0 <GameCore::Context::Instance::EditConfiguration()@plt>
    0x2d6cdf6: mov    rdi,rax
    0x2d6cdf9: call   1e64430 <GameCore::Configuration::Game::Instance::EditRootValues()@plt>
    0x2d6cdfe: mov    rdi,QWORD PTR [rsp]
    0x2d6ce02: mov    esi,ebp
    0x2d6ce04: mov    rdx,rax
    0x2d6ce07: call   1f336a0 <GameCore::Reporting::ConfigurationEvent::Send(GameCore::Reporting::ConfigurationEvent::Type, GameCore::PlayerTypes, Data::TypedVariantMap&)@plt>
    0x2d6ce0c: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6ce0f: call   1f44e90 <GameCore::WorldBuilder::Player::Manager::OnPlayerRemoved(GameCore::PlayerTypes)@plt>
    0x2d6ce14: mov    al,0x1
    0x2d6ce16: jmp    2d6ce1a
    0x2d6ce18: xor    eax,eax
    0x2d6ce1a: add    rsp,0x8
    0x2d6ce1e: pop    rbx
    0x2d6ce1f: pop    rbp
    0x2d6ce20: ret
    */
    xp2::unimplemented(0x2d6cda0);
}

// XP2 pending 0x2d6e810
CommandInitialize::~CommandInitialize() {
    /* XP2 assembly
    0x2d6e810: push   rbx
    0x2d6e811: mov    rbx,rdi
    0x2d6e814: call   1faa9a0 <GameCore::WorldBuilder::Player::CommandInitializeBase::~CommandInitializeBase()@plt>
    0x2d6e819: mov    rdi,rbx
    0x2d6e81c: pop    rbx
    0x2d6e81d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d6e810);
}

// XP2 pending 0x2d6e830
unsigned int CommandInitialize::GetType() const {
    /* XP2 assembly
    0x2d6e830: mov    eax,0xc65235f6
    0x2d6e835: ret
    */
    xp2::unimplemented(0x2d6e830);
}

} // namespace xp2::GameCore::WorldBuilder::Player
