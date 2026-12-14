#include "xp2/GameCore/WorldBuilder/Player/CommandSetLeader.hpp"

namespace xp2::GameCore::WorldBuilder::Player {

// XP2 pending 0x2d6cfd0
CommandSetLeader::CommandSetLeader(GameCore::PlayerTypes ePlayer, GameCore::LeaderTypes eLeader, GameCore::CivilizationTypes eCiv, GameCore::CivilizationLevelTypes eCivLevel) {
    /* XP2 assembly
    0x2d6cfd0: push   rbp
    0x2d6cfd1: push   r15
    0x2d6cfd3: push   r14
    0x2d6cfd5: push   rbx
    0x2d6cfd6: push   rax
    0x2d6cfd7: mov    r14d,r8d
    0x2d6cfda: mov    r15d,ecx
    0x2d6cfdd: mov    ebx,edx
    0x2d6cfdf: mov    rbp,rdi
    0x2d6cfe2: call   1eda910 <GameCore::WorldBuilder::Player::BaseCommand::BaseCommand(GameCore::PlayerTypes)@plt>
    0x2d6cfe7: mov    rax,QWORD PTR [rip+0xda6e1a]        # 3b13e08 <vtable for GameCore::WorldBuilder::Player::CommandSetLeader+0x1b7c8>
    0x2d6cfee: add    rax,0x10
    0x2d6cff2: mov    QWORD PTR [rbp+0x0],rax
    0x2d6cff6: mov    DWORD PTR [rbp+0xc],ebx
    0x2d6cff9: mov    DWORD PTR [rbp+0x10],r15d
    0x2d6cffd: mov    DWORD PTR [rbp+0x14],r14d
    0x2d6d001: add    rsp,0x8
    0x2d6d005: pop    rbx
    0x2d6d006: pop    r14
    0x2d6d008: pop    r15
    0x2d6d00a: pop    rbp
    0x2d6d00b: ret
    */
    xp2::unimplemented(0x2d6cfd0);
}

// XP2 pending 0x2d6d010
const char * CommandSetLeader::GetName() const {
    /* XP2 assembly
    0x2d6d010: lea    rax,[rip+0x21f4c7]        # 2f8c4de <rapidjson::internal::Pow10(int)::e+0x9ce>
    0x2d6d017: ret
    */
    xp2::unimplemented(0x2d6d010);
}

// XP2 pending 0x2d6d020
bool CommandSetLeader::CanRedo() const {
    /* XP2 assembly
    0x2d6d020: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    xp2::unimplemented(0x2d6d020);
}

// XP2 pending 0x2d6d030
bool CommandSetLeader::Redo() {
    /* XP2 assembly
    0x2d6d030: push   rbp
    0x2d6d031: push   r15
    0x2d6d033: push   r14
    0x2d6d035: push   rbx
    0x2d6d036: push   rax
    0x2d6d037: mov    rbx,rdi
    0x2d6d03a: call   1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    0x2d6d03f: test   al,al
    0x2d6d041: je     2d6d138
    0x2d6d047: call   1e37370 <GameCore::Configuration::Game::EditInstance()@plt>
    0x2d6d04c: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6d04f: mov    rdi,rax
    0x2d6d052: call   1f4ed70 <GameCore::Configuration::Game::Instance::EditPlayerConfiguration(unsigned int)@plt>
    0x2d6d057: mov    rbp,rax
    0x2d6d05a: mov    rdi,rbp
    0x2d6d05d: call   1fb8a60 <GameCore::Configuration::Player::Instance::GetLeaderTypeID() const@plt>
    0x2d6d062: mov    r14d,eax
    0x2d6d065: mov    rdi,rbp
    0x2d6d068: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x2d6d06d: mov    r15d,eax
    0x2d6d070: mov    rdi,rbp
    0x2d6d073: call   1fb9160 <GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeID() const@plt>
    0x2d6d078: mov    edi,DWORD PTR [rbx+0xc]
    0x2d6d07b: call   1e6d850 <GameCore::WorldBuilder::Player::GetConfigLeaderTypeName(GameCore::LeaderTypes)@plt>
    0x2d6d080: mov    rdi,rbp
    0x2d6d083: mov    rsi,rax
    0x2d6d086: call   1ef6750 <GameCore::Configuration::Player::Instance::SetLeaderTypeName(char const*)@plt>
    0x2d6d08b: mov    edi,DWORD PTR [rbx+0x10]
    0x2d6d08e: call   1e66560 <GameCore::WorldBuilder::Player::GetConfigCivilizationTypeName(GameCore::CivilizationTypes)@plt>
    0x2d6d093: mov    rdi,rbp
    0x2d6d096: mov    rsi,rax
    0x2d6d099: call   1f831d0 <GameCore::Configuration::Player::Instance::SetCivilizationTypeName(char const*)@plt>
    0x2d6d09e: mov    rdi,rbx
    0x2d6d0a1: call   1e7ec80 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayer() const@plt>
    0x2d6d0a6: test   al,al
    0x2d6d0a8: jne    2d6d0c9
    0x2d6d0aa: mov    eax,DWORD PTR [rbx+0x10]
    0x2d6d0ad: lea    ecx,[rax+0x1]
    0x2d6d0b0: cmp    ecx,0x2
    0x2d6d0b3: jb     2d6d0c9
    0x2d6d0b5: cmp    eax,0x193ce2ac
    0x2d6d0ba: je     2d6d0c9
    0x2d6d0bc: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d6d0c1: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6d0c4: call   1ed0c70 <GameCore::WorldBuilder::Player::Manager::DoInitializePlayer(GameCore::PlayerTypes)@plt>
    0x2d6d0c9: mov    rdi,rbp
    0x2d6d0cc: call   1f2dbe0 <GameCore::Configuration::Player::Instance::SetLeaderDefaults()@plt>
    0x2d6d0d1: mov    rdi,rbp
    0x2d6d0d4: call   1ea2270 <GameCore::Configuration::Player::Instance::SetCivilizationDefaults()@plt>
    0x2d6d0d9: mov    edi,DWORD PTR [rbx+0x14]
    0x2d6d0dc: call   1f0aaa0 <GameCore::WorldBuilder::Player::GetConfigCivilizationLevelTypeName(GameCore::CivilizationLevelTypes)@plt>
    0x2d6d0e1: mov    rdi,rbp
    0x2d6d0e4: mov    rsi,rax
    0x2d6d0e7: call   1f53350 <GameCore::Configuration::Player::Instance::SetCivilizationLevelTypeName(char const*)@plt>
    0x2d6d0ec: mov    rdi,rsp
    0x2d6d0ef: mov    esi,0x2fa6252b
    0x2d6d0f4: mov    edx,0xff1f4649
    0x2d6d0f9: call   1f082f0 <GameCore::Reporting::ConfigurationEvent::Type::Type(unsigned int, unsigned int)@plt>
    0x2d6d0fe: mov    ebp,DWORD PTR [rbx+0x8]
    0x2d6d101: call   1dfedc0 <GameCore::Context::Globals::EditContext()@plt>
    0x2d6d106: mov    rdi,rax
    0x2d6d109: call   1f000b0 <GameCore::Context::Instance::EditConfiguration()@plt>
    0x2d6d10e: mov    rdi,rax
    0x2d6d111: call   1e64430 <GameCore::Configuration::Game::Instance::EditRootValues()@plt>
    0x2d6d116: mov    rdi,QWORD PTR [rsp]
    0x2d6d11a: mov    esi,ebp
    0x2d6d11c: mov    rdx,rax
    0x2d6d11f: call   1f336a0 <GameCore::Reporting::ConfigurationEvent::Send(GameCore::Reporting::ConfigurationEvent::Type, GameCore::PlayerTypes, Data::TypedVariantMap&)@plt>
    0x2d6d124: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6d127: call   1e8d050 <GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(GameCore::PlayerTypes)@plt>
    0x2d6d12c: mov    DWORD PTR [rbx+0xc],r14d
    0x2d6d130: mov    DWORD PTR [rbx+0x10],r15d
    0x2d6d134: mov    al,0x1
    0x2d6d136: jmp    2d6d13a
    0x2d6d138: xor    eax,eax
    0x2d6d13a: add    rsp,0x8
    0x2d6d13e: pop    rbx
    0x2d6d13f: pop    r14
    0x2d6d141: pop    r15
    0x2d6d143: pop    rbp
    0x2d6d144: ret
    */
    xp2::unimplemented(0x2d6d030);
}

// XP2 pending 0x2d6d1d0
bool CommandSetLeader::CanUndo() const {
    /* XP2 assembly
    0x2d6d1d0: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    xp2::unimplemented(0x2d6d1d0);
}

// XP2 pending 0x2d6d1e0
bool CommandSetLeader::Undo() {
    /* XP2 assembly
    0x2d6d1e0: mov    rax,QWORD PTR [rdi]
    0x2d6d1e3: jmp    QWORD PTR [rax+0x38]
    */
    xp2::unimplemented(0x2d6d1e0);
}

// XP2 pending 0x2d6e8c0
CommandSetLeader::~CommandSetLeader() {
    /* XP2 assembly
    0x2d6e8c0: push   rbx
    0x2d6e8c1: mov    rbx,rdi
    0x2d6e8c4: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6e8c9: mov    rdi,rbx
    0x2d6e8cc: pop    rbx
    0x2d6e8cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d6e8c0);
}

// XP2 pending 0x2d6e8e0
unsigned int CommandSetLeader::GetType() const {
    /* XP2 assembly
    0x2d6e8e0: mov    eax,0x1849697f
    0x2d6e8e5: ret
    */
    xp2::unimplemented(0x2d6e8e0);
}

} // namespace xp2::GameCore::WorldBuilder::Player
