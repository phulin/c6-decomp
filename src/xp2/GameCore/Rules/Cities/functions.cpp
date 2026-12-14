#include "xp2/GameCore/Rules/Cities/functions.hpp"

namespace xp2::GameCore::Rules::Cities {

// XP2 pending 0x2bd4050
GameCore::Rules::IInstance * Create() {
    /* XP2 assembly
    0x2bd4050: push   rbp
    0x2bd4051: push   r14
    0x2bd4053: push   rbx
    0x2bd4054: cmp    QWORD PTR [rip+0x10326ec],0x0        # 3c06748 <GameCore::Rules::Cities::ms_pkInstance>
    0x2bd405c: jne    2bd4098
    0x2bd405e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2bd4063: mov    ebp,eax
    0x2bd4065: lea    rdx,[rip+0x3978f0]        # 2f6b95c <typeinfo name for GameCore::Rules::Buildings::Shared::Instance+0x2c>
    0x2bd406c: mov    edi,0x30
    0x2bd4071: mov    ecx,0x3b
    0x2bd4076: mov    r8d,0x33
    0x2bd407c: xor    r9d,r9d
    0x2bd407f: mov    esi,ebp
    0x2bd4081: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2bd4086: mov    rbx,rax
    0x2bd4089: mov    rdi,rbx
    0x2bd408c: call   1e3f810 <GameCore::Rules::Cities::Instance::Instance()@plt>
    0x2bd4091: mov    QWORD PTR [rip+0x10326b0],rbx        # 3c06748 <GameCore::Rules::Cities::ms_pkInstance>
    0x2bd4098: mov    rax,QWORD PTR [rip+0x10326a9]        # 3c06748 <GameCore::Rules::Cities::ms_pkInstance>
    0x2bd409f: pop    rbx
    0x2bd40a0: pop    r14
    0x2bd40a2: pop    rbp
    0x2bd40a3: ret
    0x2bd40a4: mov    r14,rax
    0x2bd40a7: lea    rdx,[rip+0x3978ae]        # 2f6b95c <typeinfo name for GameCore::Rules::Buildings::Shared::Instance+0x2c>
    0x2bd40ae: mov    ecx,0x3b
    0x2bd40b3: mov    r8d,0x33
    0x2bd40b9: xor    r9d,r9d
    0x2bd40bc: mov    rdi,rbx
    0x2bd40bf: mov    esi,ebp
    0x2bd40c1: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2bd40c6: mov    rdi,r14
    0x2bd40c9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bd4050);
}

// XP2 pending 0x2bd4a70
void SendWonderCompletedByMetPlayerNotification(const GameCore::Player::Instance & kToPlayer, const GameCore::Player::Instance & kWonderPlayer, const GameCore::Definition::Building & kWonderDefinition, const GameCore::PlotCoord & kWonderLocation) {
    /* XP2 assembly
    0x2bd4a70: push   r15
    0x2bd4a72: push   r14
    0x2bd4a74: push   r13
    0x2bd4a76: push   r12
    0x2bd4a78: push   rbx
    0x2bd4a79: sub    rsp,0x1a0
    0x2bd4a80: mov    r14,rcx
    0x2bd4a83: mov    r15,rdx
    0x2bd4a86: mov    r13,rsi
    0x2bd4a89: mov    r12,rdi
    0x2bd4a8c: lea    rdi,[rsp+0x120]
    0x2bd4a94: call   1eeb740 <Localization::String::String()@plt>
    0x2bd4a99: lea    rdi,[rsp+0xa0]
    0x2bd4aa1: call   1eeb740 <Localization::String::String()@plt>
    0x2bd4aa6: lea    rsi,[rip+0x396ef7]        # 2f6b9a4 <typeinfo name for GameCore::Rules::Buildings::Shared::Instance+0x74>
    0x2bd4aad: lea    rdi,[rsp+0x20]
    0x2bd4ab2: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2bd4ab7: lea    rdi,[rsp+0x120]
    0x2bd4abf: lea    rsi,[rsp+0x20]
    0x2bd4ac4: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2bd4ac9: lea    rdi,[rsp+0x20]
    0x2bd4ace: call   1e2f960 <Localization::String::~String()@plt>
    0x2bd4ad3: lea    rsi,[rip+0x396ef4]        # 2f6b9ce <typeinfo name for GameCore::Rules::Buildings::Shared::Instance+0x9e>
    0x2bd4ada: lea    rdi,[rsp+0x20]
    0x2bd4adf: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2bd4ae4: lea    rdi,[rsp+0xa0]
    0x2bd4aec: lea    rsi,[rsp+0x20]
    0x2bd4af1: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2bd4af6: lea    rdi,[rsp+0x20]
    0x2bd4afb: call   1e2f960 <Localization::String::~String()@plt>
    0x2bd4b00: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2bd4b05: mov    rbx,rax
    0x2bd4b08: mov    rdi,r13
    0x2bd4b0b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2bd4b10: mov    rdi,rbx
    0x2bd4b13: mov    esi,eax
    0x2bd4b15: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2bd4b1a: mov    rdi,rax
    0x2bd4b1d: call   1fb9510 <GameCore::Configuration::Player::Instance::GetPlayerName() const@plt>
    0x2bd4b22: lea    rdi,[rsp+0xa0]
    0x2bd4b2a: mov    rsi,rax
    0x2bd4b2d: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2bd4b32: mov    rdi,r15
    0x2bd4b35: call   1eb5010 <GameCore::Definition::Building::GetName() const@plt>
    0x2bd4b3a: lea    rdi,[rsp+0xa0]
    0x2bd4b42: mov    rsi,rax
    0x2bd4b45: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2bd4b4a: mov    rdi,r12
    0x2bd4b4d: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x2bd4b52: mov    rdi,rax
    0x2bd4b55: mov    rsi,r14
    0x2bd4b58: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2bd4b5d: test   al,al
    0x2bd4b5f: je     2bd4ba0
    0x2bd4b61: mov    rdi,r12
    0x2bd4b64: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2bd4b69: mov    ebx,eax
    0x2bd4b6b: lea    rdi,[rsp+0x10]
    0x2bd4b70: mov    esi,0x7cacc6ff
    0x2bd4b75: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2bd4b7a: mov    rdx,QWORD PTR [rsp+0x10]
    0x2bd4b7f: lea    rdi,[rsp+0x20]
    0x2bd4b84: lea    r8,[rsp+0x120]
    0x2bd4b8c: lea    r9,[rsp+0xa0]
    0x2bd4b94: mov    esi,ebx
    0x2bd4b96: mov    rcx,r14
    0x2bd4b99: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x2bd4b9e: jmp    2bd4bf3
    0x2bd4ba0: lea    rdi,[rsp+0x20]
    0x2bd4ba5: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x2bd4baa: mov    rdi,r12
    0x2bd4bad: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2bd4bb2: mov    ebx,eax
    0x2bd4bb4: lea    rdi,[rsp+0x8]
    0x2bd4bb9: mov    esi,0x7cacc6ff
    0x2bd4bbe: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2bd4bc3: mov    rdx,QWORD PTR [rsp+0x8]
    0x2bd4bc8: lea    rdi,[rsp+0x18]
    0x2bd4bcd: lea    rcx,[rsp+0x120]
    0x2bd4bd5: lea    r8,[rsp+0xa0]
    0x2bd4bdd: lea    r9,[rsp+0x20]
    0x2bd4be2: mov    esi,ebx
    0x2bd4be4: call   1eea650 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Localization::String&, Localization::String&, Data::TypedVariantVectorMap const&)@plt>
    0x2bd4be9: lea    rdi,[rsp+0x20]
    0x2bd4bee: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2bd4bf3: lea    rdi,[rsp+0xa0]
    0x2bd4bfb: call   1e2f960 <Localization::String::~String()@plt>
    0x2bd4c00: lea    rdi,[rsp+0x120]
    0x2bd4c08: call   1e2f960 <Localization::String::~String()@plt>
    0x2bd4c0d: add    rsp,0x1a0
    0x2bd4c14: pop    rbx
    0x2bd4c15: pop    r12
    0x2bd4c17: pop    r13
    0x2bd4c19: pop    r14
    0x2bd4c1b: pop    r15
    0x2bd4c1d: ret
    0x2bd4c1e: jmp    2bd4c49
    0x2bd4c20: mov    rbx,rax
    0x2bd4c23: lea    rdi,[rsp+0x20]
    0x2bd4c28: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2bd4c2d: jmp    2bd4c4c
    0x2bd4c2f: jmp    2bd4c33
    0x2bd4c31: jmp    2bd4c49
    0x2bd4c33: mov    rbx,rax
    0x2bd4c36: lea    rdi,[rsp+0x20]
    0x2bd4c3b: call   1e2f960 <Localization::String::~String()@plt>
    0x2bd4c40: jmp    2bd4c4c
    0x2bd4c42: jmp    2bd4c49
    0x2bd4c44: mov    rbx,rax
    0x2bd4c47: jmp    2bd4c59
    0x2bd4c49: mov    rbx,rax
    0x2bd4c4c: lea    rdi,[rsp+0xa0]
    0x2bd4c54: call   1e2f960 <Localization::String::~String()@plt>
    0x2bd4c59: lea    rdi,[rsp+0x120]
    0x2bd4c61: call   1e2f960 <Localization::String::~String()@plt>
    0x2bd4c66: mov    rdi,rbx
    0x2bd4c69: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bd4a70);
}

// XP2 pending 0x2bd4c70
void SendWonderCompletedByUnmetPlayerNotification(const GameCore::Player::Instance & kToPlayer, const GameCore::Definition::Building & kWonderDefinition) {
    /* XP2 assembly
    0x2bd4c70: push   r14
    0x2bd4c72: push   rbx
    0x2bd4c73: sub    rsp,0x1d8
    0x2bd4c7a: mov    rbx,rsi
    0x2bd4c7d: mov    r14,rdi
    0x2bd4c80: lea    rdi,[rsp+0x90]
    0x2bd4c88: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x2bd4c8d: lea    rdi,[rsp+0x158]
    0x2bd4c95: call   1eeb740 <Localization::String::String()@plt>
    0x2bd4c9a: lea    rdi,[rsp+0xd8]
    0x2bd4ca2: call   1eeb740 <Localization::String::String()@plt>
    0x2bd4ca7: lea    rsi,[rip+0x396cf6]        # 2f6b9a4 <typeinfo name for GameCore::Rules::Buildings::Shared::Instance+0x74>
    0x2bd4cae: lea    rdi,[rsp+0x10]
    0x2bd4cb3: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2bd4cb8: lea    rdi,[rsp+0x158]
    0x2bd4cc0: lea    rsi,[rsp+0x10]
    0x2bd4cc5: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2bd4cca: lea    rdi,[rsp+0x10]
    0x2bd4ccf: call   1e2f960 <Localization::String::~String()@plt>
    0x2bd4cd4: lea    rsi,[rip+0x396d1d]        # 2f6b9f8 <typeinfo name for GameCore::Rules::Buildings::Shared::Instance+0xc8>
    0x2bd4cdb: lea    rdi,[rsp+0x10]
    0x2bd4ce0: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2bd4ce5: lea    rdi,[rsp+0xd8]
    0x2bd4ced: lea    rsi,[rsp+0x10]
    0x2bd4cf2: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2bd4cf7: lea    rdi,[rsp+0x10]
    0x2bd4cfc: call   1e2f960 <Localization::String::~String()@plt>
    0x2bd4d01: mov    rdi,rbx
    0x2bd4d04: call   1eb5010 <GameCore::Definition::Building::GetName() const@plt>
    0x2bd4d09: lea    rdi,[rsp+0xd8]
    0x2bd4d11: mov    rsi,rax
    0x2bd4d14: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2bd4d19: mov    rdi,r14
    0x2bd4d1c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2bd4d21: mov    ebx,eax
    0x2bd4d23: lea    rdi,[rsp+0x8]
    0x2bd4d28: mov    esi,0x7cacc6ff
    0x2bd4d2d: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2bd4d32: mov    rdx,QWORD PTR [rsp+0x8]
    0x2bd4d37: lea    rdi,[rsp+0x10]
    0x2bd4d3c: lea    rcx,[rsp+0x158]
    0x2bd4d44: lea    r8,[rsp+0xd8]
    0x2bd4d4c: lea    r9,[rsp+0x90]
    0x2bd4d54: mov    esi,ebx
    0x2bd4d56: call   1eea650 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Localization::String&, Localization::String&, Data::TypedVariantVectorMap const&)@plt>
    0x2bd4d5b: lea    rdi,[rsp+0xd8]
    0x2bd4d63: call   1e2f960 <Localization::String::~String()@plt>
    0x2bd4d68: lea    rdi,[rsp+0x158]
    0x2bd4d70: call   1e2f960 <Localization::String::~String()@plt>
    0x2bd4d75: lea    rdi,[rsp+0x90]
    0x2bd4d7d: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2bd4d82: add    rsp,0x1d8
    0x2bd4d89: pop    rbx
    0x2bd4d8a: pop    r14
    0x2bd4d8c: ret
    0x2bd4d8d: jmp    2bd4d91
    0x2bd4d8f: jmp    2bd4dac
    0x2bd4d91: mov    rbx,rax
    0x2bd4d94: lea    rdi,[rsp+0x10]
    0x2bd4d99: call   1e2f960 <Localization::String::~String()@plt>
    0x2bd4d9e: jmp    2bd4daf
    0x2bd4da0: jmp    2bd4dac
    0x2bd4da2: mov    rbx,rax
    0x2bd4da5: jmp    2bd4dbc
    0x2bd4da7: mov    rbx,rax
    0x2bd4daa: jmp    2bd4dc9
    0x2bd4dac: mov    rbx,rax
    0x2bd4daf: lea    rdi,[rsp+0xd8]
    0x2bd4db7: call   1e2f960 <Localization::String::~String()@plt>
    0x2bd4dbc: lea    rdi,[rsp+0x158]
    0x2bd4dc4: call   1e2f960 <Localization::String::~String()@plt>
    0x2bd4dc9: lea    rdi,[rsp+0x90]
    0x2bd4dd1: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2bd4dd6: mov    rdi,rbx
    0x2bd4dd9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bd4c70);
}

} // namespace xp2::GameCore::Rules::Cities
