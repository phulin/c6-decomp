#include "xp2/GameCore/Diplomacy/Statement/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

// XP2 pending 0x2918110
// XP2 pending 0x2918120
Instance::~Instance() {
    /* XP2 assembly
    0x2918110: ret
    */
    /* XP2 assembly
    0x2918120: ud2
    */
    xp2::unimplemented(0x2918110);
}

// XP2 pending 0x29187a0
bool Instance::GetDefaultNotificationText(const char * szKey, xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const {
    /* XP2 assembly
    0x29187a0: push   rbp
    0x29187a1: push   r15
    0x29187a3: push   r14
    0x29187a5: push   r13
    0x29187a7: push   r12
    0x29187a9: push   rbx
    0x29187aa: sub    rsp,0x198
    0x29187b1: mov    r14,rcx
    0x29187b4: mov    r12,rdx
    0x29187b7: mov    r15,rsi
    0x29187ba: mov    rbx,rdi
    0x29187bd: call   1ef7b20 <GameCore::Diplomacy::Statement::Instance::GetResponseType() const@plt>
    0x29187c2: cmp    eax,0x7e9d1c4a
    0x29187c7: jne    29187d2
    0x29187c9: lea    r13,[rip+0x617bc6]        # 2f30396 <typeinfo name for GameCore::Diplomacy::Statement::Embassy+0x56>
    0x29187d0: jmp    2918804
    0x29187d2: mov    rdi,rbx
    0x29187d5: call   1ef7b20 <GameCore::Diplomacy::Statement::Instance::GetResponseType() const@plt>
    0x29187da: cmp    eax,0x7332f7d6
    0x29187df: jne    29187ea
    0x29187e1: lea    r13,[rip+0x581df6]        # 2e9a5de <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4eae>
    0x29187e8: jmp    2918804
    0x29187ea: mov    rdi,rbx
    0x29187ed: call   1ef7b20 <GameCore::Diplomacy::Statement::Instance::GetResponseType() const@plt>
    0x29187f2: cmp    eax,0x164480cd
    0x29187f7: jne    2918924
    0x29187fd: lea    r13,[rip+0x581e0f]        # 2e9a613 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4ee3>
    0x2918804: lea    rbp,[rsp+0x88]
    0x291880c: mov    rdi,rbp
    0x291880f: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x2918814: lea    rsi,[rip+0x6176dc]        # 2f2fef7 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x5d7>
    0x291881b: xor    eax,eax
    0x291881d: mov    rdi,rbp
    0x2918820: mov    rdx,r15
    0x2918823: mov    rcx,r13
    0x2918826: call   1ed0cc0 <String::Buffer<256u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x291882b: lea    rdi,[rsp+0x88]
    0x2918833: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2918838: lea    rdi,[rsp+0x8]
    0x291883d: mov    rsi,rax
    0x2918840: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2918845: lea    rsi,[rsp+0x8]
    0x291884a: mov    rdi,r12
    0x291884d: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2918852: lea    rdi,[rsp+0x8]
    0x2918857: call   1e2f960 <Localization::String::~String()@plt>
    0x291885c: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2918861: mov    rbp,rax
    0x2918864: mov    rdi,rbx
    0x2918867: call   1f70bb0 <GameCore::Diplomacy::Statement::Instance::GetFromPlayer() const@plt>
    0x291886c: mov    rdi,rbp
    0x291886f: mov    esi,eax
    0x2918871: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2918876: mov    rdi,rax
    0x2918879: call   1fb9510 <GameCore::Configuration::Player::Instance::GetPlayerName() const@plt>
    0x291887e: mov    rdi,r12
    0x2918881: mov    rsi,rax
    0x2918884: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2918889: lea    rsi,[rip+0x617690]        # 2f2ff20 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x600>
    0x2918890: lea    rdi,[rsp+0x88]
    0x2918898: xor    eax,eax
    0x291889a: mov    rdx,r15
    0x291889d: mov    rcx,r13
    0x29188a0: call   1ed0cc0 <String::Buffer<256u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x29188a5: lea    rdi,[rsp+0x88]
    0x29188ad: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29188b2: lea    rdi,[rsp+0x8]
    0x29188b7: mov    rsi,rax
    0x29188ba: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29188bf: lea    rsi,[rsp+0x8]
    0x29188c4: mov    rdi,r14
    0x29188c7: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29188cc: lea    rdi,[rsp+0x8]
    0x29188d1: call   1e2f960 <Localization::String::~String()@plt>
    0x29188d6: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x29188db: mov    rbp,rax
    0x29188de: mov    rdi,rbx
    0x29188e1: call   1f70bb0 <GameCore::Diplomacy::Statement::Instance::GetFromPlayer() const@plt>
    0x29188e6: mov    rdi,rbp
    0x29188e9: mov    esi,eax
    0x29188eb: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x29188f0: mov    rdi,rax
    0x29188f3: call   1fb9510 <GameCore::Configuration::Player::Instance::GetPlayerName() const@plt>
    0x29188f8: mov    rdi,r14
    0x29188fb: mov    rsi,rax
    0x29188fe: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2918903: lea    rdi,[rsp+0x88]
    0x291890b: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2918910: mov    al,0x1
    0x2918912: add    rsp,0x198
    0x2918919: pop    rbx
    0x291891a: pop    r12
    0x291891c: pop    r13
    0x291891e: pop    r14
    0x2918920: pop    r15
    0x2918922: pop    rbp
    0x2918923: ret
    0x2918924: xor    eax,eax
    0x2918926: jmp    2918912
    0x2918928: jmp    291892a
    0x291892a: mov    rbx,rax
    0x291892d: lea    rdi,[rsp+0x8]
    0x2918932: call   1e2f960 <Localization::String::~String()@plt>
    0x2918937: jmp    2918940
    0x2918939: jmp    291893d
    0x291893b: jmp    291893d
    0x291893d: mov    rbx,rax
    0x2918940: lea    rdi,[rsp+0x88]
    0x2918948: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x291894d: mov    rdi,rbx
    0x2918950: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29187a0);
}

// XP2 pending 0x2918960
bool Instance::GetDefaultNotificationText(const char * szKey, const char * szSuffix, xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const {
    /* XP2 assembly
    0x2918960: push   rbp
    0x2918961: push   r15
    0x2918963: push   r14
    0x2918965: push   r13
    0x2918967: push   r12
    0x2918969: push   rbx
    0x291896a: sub    rsp,0x198
    0x2918971: mov    r14,r8
    0x2918974: mov    r13,rcx
    0x2918977: mov    rbx,rdx
    0x291897a: mov    r12,rsi
    0x291897d: mov    r15,rdi
    0x2918980: test   rbx,rbx
    0x2918983: je     2918a99
    0x2918989: lea    rbp,[rsp+0x88]
    0x2918991: mov    rdi,rbp
    0x2918994: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x2918999: lea    rsi,[rip+0x617557]        # 2f2fef7 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x5d7>
    0x29189a0: xor    eax,eax
    0x29189a2: mov    rdi,rbp
    0x29189a5: mov    rdx,r12
    0x29189a8: mov    rcx,rbx
    0x29189ab: call   1ed0cc0 <String::Buffer<256u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x29189b0: lea    rdi,[rsp+0x88]
    0x29189b8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29189bd: lea    rdi,[rsp+0x8]
    0x29189c2: mov    rsi,rax
    0x29189c5: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29189ca: lea    rsi,[rsp+0x8]
    0x29189cf: mov    rdi,r13
    0x29189d2: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29189d7: lea    rdi,[rsp+0x8]
    0x29189dc: call   1e2f960 <Localization::String::~String()@plt>
    0x29189e1: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x29189e6: mov    rbp,rax
    0x29189e9: mov    rdi,r15
    0x29189ec: call   1f70bb0 <GameCore::Diplomacy::Statement::Instance::GetFromPlayer() const@plt>
    0x29189f1: mov    rdi,rbp
    0x29189f4: mov    esi,eax
    0x29189f6: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x29189fb: mov    rdi,rax
    0x29189fe: call   1fb9510 <GameCore::Configuration::Player::Instance::GetPlayerName() const@plt>
    0x2918a03: mov    rdi,r13
    0x2918a06: mov    rsi,rax
    0x2918a09: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2918a0e: lea    rsi,[rip+0x61750b]        # 2f2ff20 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x600>
    0x2918a15: lea    rdi,[rsp+0x88]
    0x2918a1d: xor    eax,eax
    0x2918a1f: mov    rdx,r12
    0x2918a22: mov    rcx,rbx
    0x2918a25: call   1ed0cc0 <String::Buffer<256u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2918a2a: lea    rdi,[rsp+0x88]
    0x2918a32: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2918a37: lea    rdi,[rsp+0x8]
    0x2918a3c: mov    rsi,rax
    0x2918a3f: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2918a44: lea    rsi,[rsp+0x8]
    0x2918a49: mov    rdi,r14
    0x2918a4c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2918a51: lea    rdi,[rsp+0x8]
    0x2918a56: call   1e2f960 <Localization::String::~String()@plt>
    0x2918a5b: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2918a60: mov    rbx,rax
    0x2918a63: mov    rdi,r15
    0x2918a66: call   1f70bb0 <GameCore::Diplomacy::Statement::Instance::GetFromPlayer() const@plt>
    0x2918a6b: mov    rdi,rbx
    0x2918a6e: mov    esi,eax
    0x2918a70: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2918a75: mov    rdi,rax
    0x2918a78: call   1fb9510 <GameCore::Configuration::Player::Instance::GetPlayerName() const@plt>
    0x2918a7d: mov    rdi,r14
    0x2918a80: mov    rsi,rax
    0x2918a83: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2918a88: lea    rdi,[rsp+0x88]
    0x2918a90: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2918a95: mov    al,0x1
    0x2918a97: jmp    2918a9b
    0x2918a99: xor    eax,eax
    0x2918a9b: add    rsp,0x198
    0x2918aa2: pop    rbx
    0x2918aa3: pop    r12
    0x2918aa5: pop    r13
    0x2918aa7: pop    r14
    0x2918aa9: pop    r15
    0x2918aab: pop    rbp
    0x2918aac: ret
    0x2918aad: jmp    2918aaf
    0x2918aaf: mov    rbx,rax
    0x2918ab2: lea    rdi,[rsp+0x8]
    0x2918ab7: call   1e2f960 <Localization::String::~String()@plt>
    0x2918abc: jmp    2918ac5
    0x2918abe: jmp    2918ac2
    0x2918ac0: jmp    2918ac2
    0x2918ac2: mov    rbx,rax
    0x2918ac5: lea    rdi,[rsp+0x88]
    0x2918acd: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2918ad2: mov    rdi,rbx
    0x2918ad5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2918960);
}

} // namespace xp2::GameCore::Diplomacy::Statement
