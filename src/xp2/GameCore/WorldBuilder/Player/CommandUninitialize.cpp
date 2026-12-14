#include "xp2/GameCore/WorldBuilder/Player/CommandUninitialize.hpp"

namespace xp2::GameCore::WorldBuilder::Player {

// XP2 pending 0x2d6ceb0
CommandUninitialize::CommandUninitialize(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6ceb0: push   rbx
    0x2d6ceb1: mov    rbx,rdi
    0x2d6ceb4: call   1e05fa0 <GameCore::WorldBuilder::Player::CommandInitializeBase::CommandInitializeBase(GameCore::PlayerTypes)@plt>
    0x2d6ceb9: mov    rax,QWORD PTR [rip+0xdab348]        # 3b18208 <vtable for GameCore::WorldBuilder::Player::CommandUninitialize+0x1fc28>
    0x2d6cec0: add    rax,0x10
    0x2d6cec4: mov    QWORD PTR [rbx],rax
    0x2d6cec7: pop    rbx
    0x2d6cec8: ret
    */
    xp2::unimplemented(0x2d6ceb0);
}

// XP2 pending 0x2d6ced0
const char * CommandUninitialize::GetName() const {
    /* XP2 assembly
    0x2d6ced0: lea    rax,[rip+0x21f5f3]        # 2f8c4ca <rapidjson::internal::Pow10(int)::e+0x9ba>
    0x2d6ced7: ret
    */
    xp2::unimplemented(0x2d6ced0);
}

// XP2 pending 0x2d6cee0
bool CommandUninitialize::CanRedo() const {
    /* XP2 assembly
    0x2d6cee0: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    xp2::unimplemented(0x2d6cee0);
}

// XP2 pending 0x2d6cef0
bool CommandUninitialize::Redo() {
    /* XP2 assembly
    0x2d6cef0: push   rbp
    0x2d6cef1: push   rbx
    0x2d6cef2: push   rax
    0x2d6cef3: mov    rbx,rdi
    0x2d6cef6: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6cefb: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6cefe: mov    rdi,rax
    0x2d6cf01: call   1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    0x2d6cf06: test   al,al
    0x2d6cf08: je     2d6cf6b
    0x2d6cf0a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6cf0f: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6cf12: mov    rdi,rax
    0x2d6cf15: call   1fa7ea0 <GameCore::Player::Manager::UninitializePlayer(GameCore::PlayerTypes)@plt>
    0x2d6cf1a: mov    esi,0x1
    0x2d6cf1f: mov    rdi,rbx
    0x2d6cf22: call   1f51e30 <GameCore::WorldBuilder::Player::CommandInitializeBase::ApplyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States)@plt>
    0x2d6cf27: mov    rdi,rsp
    0x2d6cf2a: mov    esi,0x2fa6252b
    0x2d6cf2f: mov    edx,0x45cc4a59
    0x2d6cf34: call   1f082f0 <GameCore::Reporting::ConfigurationEvent::Type::Type(unsigned int, unsigned int)@plt>
    0x2d6cf39: mov    ebp,DWORD PTR [rbx+0x8]
    0x2d6cf3c: call   1dfedc0 <GameCore::Context::Globals::EditContext()@plt>
    0x2d6cf41: mov    rdi,rax
    0x2d6cf44: call   1f000b0 <GameCore::Context::Instance::EditConfiguration()@plt>
    0x2d6cf49: mov    rdi,rax
    0x2d6cf4c: call   1e64430 <GameCore::Configuration::Game::Instance::EditRootValues()@plt>
    0x2d6cf51: mov    rdi,QWORD PTR [rsp]
    0x2d6cf55: mov    esi,ebp
    0x2d6cf57: mov    rdx,rax
    0x2d6cf5a: call   1f336a0 <GameCore::Reporting::ConfigurationEvent::Send(GameCore::Reporting::ConfigurationEvent::Type, GameCore::PlayerTypes, Data::TypedVariantMap&)@plt>
    0x2d6cf5f: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6cf62: call   1f44e90 <GameCore::WorldBuilder::Player::Manager::OnPlayerRemoved(GameCore::PlayerTypes)@plt>
    0x2d6cf67: mov    al,0x1
    0x2d6cf69: jmp    2d6cf6d
    0x2d6cf6b: xor    eax,eax
    0x2d6cf6d: add    rsp,0x8
    0x2d6cf71: pop    rbx
    0x2d6cf72: pop    rbp
    0x2d6cf73: ret
    */
    xp2::unimplemented(0x2d6cef0);
}

// XP2 pending 0x2d6cf80
bool CommandUninitialize::CanUndo() const {
    /* XP2 assembly
    0x2d6cf80: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    xp2::unimplemented(0x2d6cf80);
}

// XP2 pending 0x2d6cf90
bool CommandUninitialize::Undo() {
    /* XP2 assembly
    0x2d6cf90: push   rbx
    0x2d6cf91: mov    rbx,rdi
    0x2d6cf94: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6cf99: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6cf9c: mov    rdi,rax
    0x2d6cf9f: call   1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    0x2d6cfa4: test   al,al
    0x2d6cfa6: je     2d6cfc8
    0x2d6cfa8: xor    esi,esi
    0x2d6cfaa: mov    rdi,rbx
    0x2d6cfad: call   1f51e30 <GameCore::WorldBuilder::Player::CommandInitializeBase::ApplyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States)@plt>
    0x2d6cfb2: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d6cfb7: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6cfba: call   1ed0c70 <GameCore::WorldBuilder::Player::Manager::DoInitializePlayer(GameCore::PlayerTypes)@plt>
    0x2d6cfbf: test   al,al
    0x2d6cfc1: je     2d6cfc8
    0x2d6cfc3: call   1f6cf40 <GameCore::WorldBuilder::Player::Manager::OnPlayerAdded()@plt>
    0x2d6cfc8: xor    eax,eax
    0x2d6cfca: pop    rbx
    0x2d6cfcb: ret
    */
    xp2::unimplemented(0x2d6cf90);
}

// XP2 pending 0x2d6e890
CommandUninitialize::~CommandUninitialize() {
    /* XP2 assembly
    0x2d6e890: push   rbx
    0x2d6e891: mov    rbx,rdi
    0x2d6e894: call   1faa9a0 <GameCore::WorldBuilder::Player::CommandInitializeBase::~CommandInitializeBase()@plt>
    0x2d6e899: mov    rdi,rbx
    0x2d6e89c: pop    rbx
    0x2d6e89d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d6e890);
}

// XP2 pending 0x2d6e8b0
unsigned int CommandUninitialize::GetType() const {
    /* XP2 assembly
    0x2d6e8b0: mov    eax,0xe592b04f
    0x2d6e8b5: ret
    */
    xp2::unimplemented(0x2d6e8b0);
}

} // namespace xp2::GameCore::WorldBuilder::Player
