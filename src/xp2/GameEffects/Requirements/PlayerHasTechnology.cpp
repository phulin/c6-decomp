#include "xp2/GameEffects/Requirements/PlayerHasTechnology.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2385370
const char * PlayerHasTechnology::GetTypeName() {
    /* XP2 assembly
    0x2385370: lea    rax,[rip+0xb17648]        # 2e9c9bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x728f>
    0x2385377: ret
    */
    xp2::unimplemented(0x2385370);
}

// XP2 pending 0x2385380
void PlayerHasTechnology::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2385380: ret
    */
    xp2::unimplemented(0x2385380);
}

// XP2 pending 0x2385670
void PlayerHasTechnology::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x2385670: push   r15
    0x2385672: push   r14
    0x2385674: push   r12
    0x2385676: push   rbx
    0x2385677: sub    rsp,0xd8
    0x238567e: mov    r14,rsi
    0x2385681: mov    rbx,rdi
    0x2385684: cmp    DWORD PTR [rbx+0x98],0xffffffff
    0x238568b: je     23857c8
    0x2385691: cmp    DWORD PTR [rbx+0x9c],0xffffffff
    0x2385698: je     23857c8
    0x238569e: mov    DWORD PTR [rsp+0x34],0x0
    0x23856a6: mov    DWORD PTR [rsp+0x30],0x0
    0x23856ae: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x23856b3: mov    esi,DWORD PTR [rbx+0x98]
    0x23856b9: mov    rdi,rax
    0x23856bc: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x23856c1: mov    rdi,rax
    0x23856c4: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x23856c9: mov    r15,rax
    0x23856cc: lea    r12,[rsp+0x90]
    0x23856d4: mov    rdi,r12
    0x23856d7: call   1e6cc70 <std::MSVC2012::unordered_set<GameCore::TechTypes, TechTypesHash, std::__1::equal_to<GameCore::TechTypes>, std::__1::allocator<GameCore::TechTypes> >::unordered_set()@plt>
    0x23856dc: mov    QWORD PTR [rsp+0x38],r12
    0x23856e1: lea    rax,[rsp+0x34]
    0x23856e6: mov    QWORD PTR [rsp+0x40],rax
    0x23856eb: mov    QWORD PTR [rsp+0x48],r15
    0x23856f0: lea    rax,[rsp+0x30]
    0x23856f5: mov    QWORD PTR [rsp+0x50],rax
    0x23856fa: lea    rdi,[rsp+0x60]
    0x23856ff: mov    QWORD PTR [rsp+0x58],rdi
    0x2385704: mov    rax,QWORD PTR [rsp+0x58]
    0x2385709: mov    QWORD PTR [rsp+0x20],rax
    0x238570e: movups xmm0,XMMWORD PTR [rsp+0x38]
    0x2385713: movups xmm1,XMMWORD PTR [rsp+0x48]
    0x2385718: movups XMMWORD PTR [rsp+0x10],xmm1
    0x238571d: movups XMMWORD PTR [rsp],xmm0
    0x2385721: call   2385800 <std::__1::function<void (GameCore::TechTypes)>::function<GameEffects::Requirements::PlayerHasTechnology::PushTextArguments(Localization::String&) const::$_207, void>(GameEffects::Requirements::PlayerHasTechnology::PushTextArguments(Localization::String&) const::$_207)>
    0x2385726: mov    esi,DWORD PTR [rbx+0x9c]
    0x238572c: lea    rdi,[rsp+0x60]
    0x2385731: call   1f285f0 <std::__1::function<void (GameCore::TechTypes)>::operator()(GameCore::TechTypes) const@plt>
    0x2385736: mov    esi,DWORD PTR [rbx+0x9c]
    0x238573c: mov    rdi,r15
    0x238573f: call   1ed2a70 <GameCore::Player::Techs::EstimateTurnsTo(GameCore::TechTypes) const@plt>
    0x2385744: mov    rdi,r14
    0x2385747: mov    esi,eax
    0x2385749: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x238574e: mov    rdi,r14
    0x2385751: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2385756: lea    rdx,[rip+0xb16e96]        # 2e9c5f3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6ec3>
    0x238575d: mov    rdi,r14
    0x2385760: mov    esi,eax
    0x2385762: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2385767: mov    esi,DWORD PTR [rsp+0x30]
    0x238576b: mov    rdi,r14
    0x238576e: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2385773: mov    rdi,r14
    0x2385776: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x238577b: lea    rdx,[rip+0xb16e80]        # 2e9c602 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6ed2>
    0x2385782: mov    rdi,r14
    0x2385785: mov    esi,eax
    0x2385787: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x238578c: mov    esi,DWORD PTR [rsp+0x34]
    0x2385790: mov    rdi,r14
    0x2385793: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2385798: mov    rdi,r14
    0x238579b: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23857a0: lea    rdx,[rip+0xb16e68]        # 2e9c60f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6edf>
    0x23857a7: mov    rdi,r14
    0x23857aa: mov    esi,eax
    0x23857ac: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23857b1: lea    rdi,[rsp+0x60]
    0x23857b6: call   1f26680 <std::__1::function<void (GameCore::TechTypes)>::~function()@plt>
    0x23857bb: lea    rdi,[rsp+0x90]
    0x23857c3: call   1e4f870 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Uset_traits<GameCore::TechTypes, std::MSVC2012::Detail::_Uhash_compare<GameCore::TechTypes, TechTypesHash, std::__1::equal_to<GameCore::TechTypes> >, std::__1::allocator<GameCore::TechTypes>, false> >::~_Hash()@plt>
    0x23857c8: add    rsp,0xd8
    0x23857cf: pop    rbx
    0x23857d0: pop    r12
    0x23857d2: pop    r14
    0x23857d4: pop    r15
    0x23857d6: ret
    0x23857d7: mov    rbx,rax
    0x23857da: jmp    23857e9
    0x23857dc: mov    rbx,rax
    0x23857df: lea    rdi,[rsp+0x60]
    0x23857e4: call   1f26680 <std::__1::function<void (GameCore::TechTypes)>::~function()@plt>
    0x23857e9: lea    rdi,[rsp+0x90]
    0x23857f1: call   1e4f870 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Uset_traits<GameCore::TechTypes, std::MSVC2012::Detail::_Uhash_compare<GameCore::TechTypes, TechTypesHash, std::__1::equal_to<GameCore::TechTypes> >, std::__1::allocator<GameCore::TechTypes>, false> >::~_Hash()@plt>
    0x23857f6: mov    rdi,rbx
    0x23857f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2385670);
}

// XP2 pending 0x2385850
// XP2 pending 0x23858b0
PlayerHasTechnology::~PlayerHasTechnology() {
    /* XP2 assembly
    0x2385850: push   r15
    0x2385852: push   r14
    0x2385854: push   rbx
    0x2385855: mov    rbx,rdi
    0x2385858: mov    rax,QWORD PTR [rip+0x178e2e9]        # 3b13b48 <vtable for GameEffects::Requirements::PlayerHasTechnology+0xe6978>
    0x238585f: add    rax,0x10
    0x2385863: mov    QWORD PTR [rbx],rax
    0x2385866: lea    r14,[rbx+0x88]
    0x238586d: mov    rdi,r14
    0x2385870: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2385875: mov    rdi,r14
    0x2385878: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238587d: mov    rdi,rbx
    0x2385880: pop    rbx
    0x2385881: pop    r14
    0x2385883: pop    r15
    0x2385885: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238588a: mov    r15,rax
    0x238588d: mov    rdi,r14
    0x2385890: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2385895: mov    rdi,rbx
    0x2385898: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238589d: mov    rdi,r15
    0x23858a0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23858b0: push   rbx
    0x23858b1: mov    rbx,rdi
    0x23858b4: call   1f24590 <GameEffects::Requirements::PlayerHasTechnology::~PlayerHasTechnology()@plt>
    0x23858b9: mov    rdi,rbx
    0x23858bc: pop    rbx
    0x23858bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2385850);
}

} // namespace xp2::GameEffects::Requirements
