#include "xp2/GameEffects/Requirements/PlayerHasCivic.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237fc90
const char * PlayerHasCivic::GetTypeName() {
    /* XP2 assembly
    0x237fc90: lea    rax,[rip+0xb1c93f]        # 2e9c5d6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6ea6>
    0x237fc97: ret
    */
    xp2::unimplemented(0x237fc90);
}

// XP2 pending 0x237fca0
void PlayerHasCivic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237fca0: ret
    */
    xp2::unimplemented(0x237fca0);
}

// XP2 pending 0x237ff70
void PlayerHasCivic::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x237ff70: push   r15
    0x237ff72: push   r14
    0x237ff74: push   r12
    0x237ff76: push   rbx
    0x237ff77: sub    rsp,0xd8
    0x237ff7e: mov    r14,rsi
    0x237ff81: mov    rbx,rdi
    0x237ff84: cmp    DWORD PTR [rbx+0x98],0xffffffff
    0x237ff8b: je     23800c8
    0x237ff91: cmp    DWORD PTR [rbx+0x9c],0xffffffff
    0x237ff98: je     23800c8
    0x237ff9e: mov    DWORD PTR [rsp+0x34],0x0
    0x237ffa6: mov    DWORD PTR [rsp+0x30],0x0
    0x237ffae: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x237ffb3: mov    esi,DWORD PTR [rbx+0x98]
    0x237ffb9: mov    rdi,rax
    0x237ffbc: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x237ffc1: mov    rdi,rax
    0x237ffc4: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x237ffc9: mov    r15,rax
    0x237ffcc: lea    r12,[rsp+0x90]
    0x237ffd4: mov    rdi,r12
    0x237ffd7: call   1e8e640 <std::MSVC2012::unordered_set<GameCore::CivicTypes, CivicTypesHash, std::__1::equal_to<GameCore::CivicTypes>, std::__1::allocator<GameCore::CivicTypes> >::unordered_set()@plt>
    0x237ffdc: mov    QWORD PTR [rsp+0x38],r12
    0x237ffe1: lea    rax,[rsp+0x34]
    0x237ffe6: mov    QWORD PTR [rsp+0x40],rax
    0x237ffeb: mov    QWORD PTR [rsp+0x48],r15
    0x237fff0: lea    rax,[rsp+0x30]
    0x237fff5: mov    QWORD PTR [rsp+0x50],rax
    0x237fffa: lea    rdi,[rsp+0x60]
    0x237ffff: mov    QWORD PTR [rsp+0x58],rdi
    0x2380004: mov    rax,QWORD PTR [rsp+0x58]
    0x2380009: mov    QWORD PTR [rsp+0x20],rax
    0x238000e: movups xmm0,XMMWORD PTR [rsp+0x38]
    0x2380013: movups xmm1,XMMWORD PTR [rsp+0x48]
    0x2380018: movups XMMWORD PTR [rsp+0x10],xmm1
    0x238001d: movups XMMWORD PTR [rsp],xmm0
    0x2380021: call   2380100 <std::__1::function<void (GameCore::CivicTypes)>::function<GameEffects::Requirements::PlayerHasCivic::PushTextArguments(Localization::String&) const::$_152, void>(GameEffects::Requirements::PlayerHasCivic::PushTextArguments(Localization::String&) const::$_152)>
    0x2380026: mov    esi,DWORD PTR [rbx+0x9c]
    0x238002c: lea    rdi,[rsp+0x60]
    0x2380031: call   1e0afd0 <std::__1::function<void (GameCore::CivicTypes)>::operator()(GameCore::CivicTypes) const@plt>
    0x2380036: mov    esi,DWORD PTR [rbx+0x9c]
    0x238003c: mov    rdi,r15
    0x238003f: call   1f46e40 <GameCore::Player::Culture::EstimateTurnsTo(GameCore::CivicTypes) const@plt>
    0x2380044: mov    rdi,r14
    0x2380047: mov    esi,eax
    0x2380049: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x238004e: mov    rdi,r14
    0x2380051: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2380056: lea    rdx,[rip+0xb1c596]        # 2e9c5f3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6ec3>
    0x238005d: mov    rdi,r14
    0x2380060: mov    esi,eax
    0x2380062: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2380067: mov    esi,DWORD PTR [rsp+0x30]
    0x238006b: mov    rdi,r14
    0x238006e: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2380073: mov    rdi,r14
    0x2380076: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x238007b: lea    rdx,[rip+0xb1c580]        # 2e9c602 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6ed2>
    0x2380082: mov    rdi,r14
    0x2380085: mov    esi,eax
    0x2380087: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x238008c: mov    esi,DWORD PTR [rsp+0x34]
    0x2380090: mov    rdi,r14
    0x2380093: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2380098: mov    rdi,r14
    0x238009b: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23800a0: lea    rdx,[rip+0xb1c568]        # 2e9c60f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6edf>
    0x23800a7: mov    rdi,r14
    0x23800aa: mov    esi,eax
    0x23800ac: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23800b1: lea    rdi,[rsp+0x60]
    0x23800b6: call   1eb9290 <std::__1::function<void (GameCore::CivicTypes)>::~function()@plt>
    0x23800bb: lea    rdi,[rsp+0x90]
    0x23800c3: call   1e5d220 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Uset_traits<GameCore::CivicTypes, std::MSVC2012::Detail::_Uhash_compare<GameCore::CivicTypes, CivicTypesHash, std::__1::equal_to<GameCore::CivicTypes> >, std::__1::allocator<GameCore::CivicTypes>, false> >::~_Hash()@plt>
    0x23800c8: add    rsp,0xd8
    0x23800cf: pop    rbx
    0x23800d0: pop    r12
    0x23800d2: pop    r14
    0x23800d4: pop    r15
    0x23800d6: ret
    0x23800d7: mov    rbx,rax
    0x23800da: jmp    23800e9
    0x23800dc: mov    rbx,rax
    0x23800df: lea    rdi,[rsp+0x60]
    0x23800e4: call   1eb9290 <std::__1::function<void (GameCore::CivicTypes)>::~function()@plt>
    0x23800e9: lea    rdi,[rsp+0x90]
    0x23800f1: call   1e5d220 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Uset_traits<GameCore::CivicTypes, std::MSVC2012::Detail::_Uhash_compare<GameCore::CivicTypes, CivicTypesHash, std::__1::equal_to<GameCore::CivicTypes> >, std::__1::allocator<GameCore::CivicTypes>, false> >::~_Hash()@plt>
    0x23800f6: mov    rdi,rbx
    0x23800f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x237ff70);
}

// XP2 pending 0x2380150
// XP2 pending 0x23801b0
PlayerHasCivic::~PlayerHasCivic() {
    /* XP2 assembly
    0x2380150: push   r15
    0x2380152: push   r14
    0x2380154: push   rbx
    0x2380155: mov    rbx,rdi
    0x2380158: mov    rax,QWORD PTR [rip+0x178dcf9]        # 3b0de58 <vtable for GameEffects::Requirements::PlayerHasCivic+0xe18b8>
    0x238015f: add    rax,0x10
    0x2380163: mov    QWORD PTR [rbx],rax
    0x2380166: lea    r14,[rbx+0x88]
    0x238016d: mov    rdi,r14
    0x2380170: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2380175: mov    rdi,r14
    0x2380178: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238017d: mov    rdi,rbx
    0x2380180: pop    rbx
    0x2380181: pop    r14
    0x2380183: pop    r15
    0x2380185: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238018a: mov    r15,rax
    0x238018d: mov    rdi,r14
    0x2380190: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2380195: mov    rdi,rbx
    0x2380198: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238019d: mov    rdi,r15
    0x23801a0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23801b0: push   rbx
    0x23801b1: mov    rbx,rdi
    0x23801b4: call   1f6f440 <GameEffects::Requirements::PlayerHasCivic::~PlayerHasCivic()@plt>
    0x23801b9: mov    rdi,rbx
    0x23801bc: pop    rbx
    0x23801bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2380150);
}

} // namespace xp2::GameEffects::Requirements
