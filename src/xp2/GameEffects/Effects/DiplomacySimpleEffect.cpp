#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235f870
void DiplomacySimpleEffect::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x235f870: push   r14
    0x235f872: push   rbx
    0x235f873: sub    rsp,0x18
    0x235f877: mov    r14,rsi
    0x235f87a: mov    rbx,rdi
    0x235f87d: mov    rax,QWORD PTR [rcx]
    0x235f880: mov    QWORD PTR [rsp+0x8],rax
    0x235f885: mov    rax,QWORD PTR [rcx+0x8]
    0x235f889: mov    QWORD PTR [rsp+0x10],rax
    0x235f88e: test   rax,rax
    0x235f891: je     235f89c
    0x235f893: lock add QWORD PTR [rax+0x8],0x1
    0x235f89c: lea    rcx,[rsp+0x8]
    0x235f8a1: mov    rdi,rbx
    0x235f8a4: mov    rsi,r14
    0x235f8a7: call   1ed3c70 <GameEffects::Effects::DiplomacyBaseEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x235f8ac: lea    rdi,[rsp+0x8]
    0x235f8b1: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x235f8b6: add    rbx,0x50
    0x235f8ba: mov    rdi,rbx
    0x235f8bd: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x235f8c2: mov    rdi,r14
    0x235f8c5: mov    rsi,rax
    0x235f8c8: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x235f8cd: mov    rdi,r14
    0x235f8d0: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x235f8d5: lea    rdx,[rip+0xb3b1cc]        # 2e9aaa8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5378>
    0x235f8dc: mov    rdi,r14
    0x235f8df: mov    esi,eax
    0x235f8e1: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x235f8e6: add    rsp,0x18
    0x235f8ea: pop    rbx
    0x235f8eb: pop    r14
    0x235f8ed: ret
    0x235f8ee: mov    rbx,rax
    0x235f8f1: lea    rdi,[rsp+0x8]
    0x235f8f6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x235f8fb: mov    rdi,rbx
    0x235f8fe: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x235f870);
}

// XP2 pending 0x2367d70
const char * DiplomacySimpleEffect::GetTypeName() {
    /* XP2 assembly
    0x2367d70: lea    rax,[rip+0xb32cb0]        # 2e9aa27 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x52f7>
    0x2367d77: ret
    */
    xp2::unimplemented(0x2367d70);
}

// XP2 pending 0x2367d80
void DiplomacySimpleEffect::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2367d80: ret
    */
    xp2::unimplemented(0x2367d80);
}

// XP2 pending 0x2433e90
// XP2 pending 0x2434220
DiplomacySimpleEffect::~DiplomacySimpleEffect() {
    /* XP2 assembly
    0x2433e90: push   rbx
    0x2433e91: mov    rbx,rdi
    0x2433e94: mov    rax,QWORD PTR [rip+0x16e2fdd]        # 3b16e78 <vtable for GameEffects::Effects::DiplomacySimpleEffect+0xed3a8>
    0x2433e9b: add    rax,0x10
    0x2433e9f: mov    QWORD PTR [rbx],rax
    0x2433ea2: lea    rdi,[rbx+0x70]
    0x2433ea6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2433eab: lea    rdi,[rbx+0x68]
    0x2433eaf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2433eb4: lea    rdi,[rbx+0x50]
    0x2433eb8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2433ebd: mov    rdi,rbx
    0x2433ec0: pop    rbx
    0x2433ec1: jmp    1f0e960 <GameEffects::Effects::DiplomacyBaseEffect::~DiplomacyBaseEffect()@plt>
    */
    /* XP2 assembly
    0x2434220: push   rbx
    0x2434221: mov    rbx,rdi
    0x2434224: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2434229: mov    rdi,rbx
    0x243422c: pop    rbx
    0x243422d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433e90);
}

// XP2 pending 0x2434150
const char * DiplomacySimpleEffect::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2434150: add    rdi,0x70
    0x2434154: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x2434150);
}

} // namespace xp2::GameEffects::Effects
