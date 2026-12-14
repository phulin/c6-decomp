#include "xp2/GameCore/Player/Operations/BribeClan.hpp"

namespace xp2::GameCore::Player::Operations {

// XP2 pending 0x26a4c00
xp2::Type<"Localization::String"> BribeClan::GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const {
    /* XP2 assembly
    0x26a4c00: push   rbp
    0x26a4c01: push   r15
    0x26a4c03: push   r14
    0x26a4c05: push   r13
    0x26a4c07: push   r12
    0x26a4c09: push   rbx
    0x26a4c0a: push   rax
    0x26a4c0b: mov    r12,rdx
    0x26a4c0e: mov    rbp,rsi
    0x26a4c11: mov    r14,rdi
    0x26a4c14: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x26a4c19: mov    rdi,rax
    0x26a4c1c: call   1e32b20 <GameCore::Barbarian::Manager::GetClansManager() const@plt>
    0x26a4c21: mov    rbx,rax
    0x26a4c24: mov    rdi,r12
    0x26a4c27: call   1e8b820 <GameCore::Barbarian::Instance::GetTribeIndex() const@plt>
    0x26a4c2c: mov    edx,DWORD PTR [rbp+0xc]
    0x26a4c2f: mov    rdi,rbx
    0x26a4c32: mov    esi,eax
    0x26a4c34: call   1edec20 <GameCore::Barbarian::ClansManager::GetBribeClanGoldCost(int, GameCore::PlayerTypes) const@plt>
    0x26a4c39: mov    r13d,eax
    0x26a4c3c: mov    edx,DWORD PTR [rbp+0x8]
    0x26a4c3f: mov    rdi,rbx
    0x26a4c42: mov    rsi,r12
    0x26a4c45: call   1ed5ef0 <GameCore::Barbarian::ClansManager::GetOperationInterval(GameCore::Barbarian::Instance const&, GameCore::Player::Operations::Types::TypeHash) const@plt>
    0x26a4c4a: mov    r15d,eax
    0x26a4c4d: mov    edx,DWORD PTR [rbp+0x8]
    0x26a4c50: mov    rdi,rbx
    0x26a4c53: mov    rsi,r12
    0x26a4c56: call   1ea2790 <GameCore::Barbarian::ClansManager::GetOperationConversionPointChange(GameCore::Barbarian::Instance const&, GameCore::Player::Operations::Types::TypeHash) const@plt>
    0x26a4c5b: mov    ebx,eax
    0x26a4c5d: neg    ebx
    0x26a4c5f: cmovl  ebx,eax
    0x26a4c62: lea    rsi,[rip+0x85e2ba]        # 2f02f23 <typeinfo name for GameCore::Message::Slot<GameCore::Player::Heroes, void, GameCore::City::Instance*, GameCore::BuildingTypes, int, bool>(GameCore::Player::Heroes*, void (GameCore::Player::Heroes::*)(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool))::{lambda(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)#1}+0xe3>
    0x26a4c69: mov    rdi,r14
    0x26a4c6c: call   1f58800 <Localization::String::String(char const*)@plt>
    0x26a4c71: mov    rdi,r14
    0x26a4c74: mov    esi,r13d
    0x26a4c77: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a4c7c: mov    rdi,r14
    0x26a4c7f: mov    esi,r15d
    0x26a4c82: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a4c87: mov    rdi,r14
    0x26a4c8a: mov    esi,ebx
    0x26a4c8c: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a4c91: mov    rax,r14
    0x26a4c94: add    rsp,0x8
    0x26a4c98: pop    rbx
    0x26a4c99: pop    r12
    0x26a4c9b: pop    r13
    0x26a4c9d: pop    r14
    0x26a4c9f: pop    r15
    0x26a4ca1: pop    rbp
    0x26a4ca2: ret
    0x26a4ca3: mov    rbx,rax
    0x26a4ca6: mov    rdi,r14
    0x26a4ca9: call   1e2f960 <Localization::String::~String()@plt>
    0x26a4cae: mov    rdi,rbx
    0x26a4cb1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26a4c00);
}

// XP2 pending 0x26a4cc0
bool BribeClan::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x26a4cc0: mov    al,0x1
    0x26a4cc2: ret
    */
    xp2::unimplemented(0x26a4cc0);
}

// XP2 pending 0x26a4cd0
bool BribeClan::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x26a4cd0: mov    al,0x1
    0x26a4cd2: ret
    */
    xp2::unimplemented(0x26a4cd0);
}

// XP2 pending 0x26a4ce0
GameCore::Player::Operations::BaseHandler * BribeClan::Create() {
    /* XP2 assembly
    0x26a4ce0: push   rbp
    0x26a4ce1: push   r14
    0x26a4ce3: push   rbx
    0x26a4ce4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x26a4ce9: mov    ebp,eax
    0x26a4ceb: lea    rdx,[rip+0x85e25c]        # 2f02f4e <typeinfo name for GameCore::Message::Slot<GameCore::Player::Heroes, void, GameCore::City::Instance*, GameCore::BuildingTypes, int, bool>(GameCore::Player::Heroes*, void (GameCore::Player::Heroes::*)(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool))::{lambda(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)#1}+0x10e>
    0x26a4cf2: mov    edi,0x58
    0x26a4cf7: mov    ecx,0xc9
    0x26a4cfc: mov    r8d,0x33
    0x26a4d02: xor    r9d,r9d
    0x26a4d05: mov    esi,ebp
    0x26a4d07: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x26a4d0c: mov    rbx,rax
    0x26a4d0f: mov    rdi,rbx
    0x26a4d12: call   1e49e90 <GameCore::Player::Operations::BribeClan::BribeClan()@plt>
    0x26a4d17: mov    rax,rbx
    0x26a4d1a: pop    rbx
    0x26a4d1b: pop    r14
    0x26a4d1d: pop    rbp
    0x26a4d1e: ret
    0x26a4d1f: mov    r14,rax
    0x26a4d22: lea    rdx,[rip+0x85e225]        # 2f02f4e <typeinfo name for GameCore::Message::Slot<GameCore::Player::Heroes, void, GameCore::City::Instance*, GameCore::BuildingTypes, int, bool>(GameCore::Player::Heroes*, void (GameCore::Player::Heroes::*)(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool))::{lambda(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)#1}+0x10e>
    0x26a4d29: mov    ecx,0xc9
    0x26a4d2e: mov    r8d,0x33
    0x26a4d34: xor    r9d,r9d
    0x26a4d37: mov    rdi,rbx
    0x26a4d3a: mov    esi,ebp
    0x26a4d3c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x26a4d41: mov    rdi,r14
    0x26a4d44: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26a4ce0);
}

// XP2 pending 0x26a4d90
BribeClan::~BribeClan() {
    /* XP2 assembly
    0x26a4d90: push   rbx
    0x26a4d91: mov    rbx,rdi
    0x26a4d94: call   1f18cf0 <GameCore::Player::Operations::BaseHandler::~BaseHandler()@plt>
    0x26a4d99: mov    rdi,rbx
    0x26a4d9c: pop    rbx
    0x26a4d9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x26a4d90);
}

} // namespace xp2::GameCore::Player::Operations
