#include "xp2/GameEffects/Effects/DiplomacySettledCities.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2367920
const char * DiplomacySettledCities::GetTypeName() {
    /* XP2 assembly
    0x2367920: lea    rax,[rip+0xb330af]        # 2e9a9d6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x52a6>
    0x2367927: ret
    */
    xp2::unimplemented(0x2367920);
}

// XP2 pending 0x2367930
void DiplomacySettledCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2367930: ret
    */
    xp2::unimplemented(0x2367930);
}

// XP2 pending 0x2367c20
void DiplomacySettledCities::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2367c20: push   r14
    0x2367c22: push   rbx
    0x2367c23: sub    rsp,0x18
    0x2367c27: mov    rbx,rsi
    0x2367c2a: mov    r14,rdi
    0x2367c2d: mov    rax,QWORD PTR [rcx]
    0x2367c30: mov    QWORD PTR [rsp+0x8],rax
    0x2367c35: mov    rax,QWORD PTR [rcx+0x8]
    0x2367c39: mov    QWORD PTR [rsp+0x10],rax
    0x2367c3e: test   rax,rax
    0x2367c41: je     2367c4c
    0x2367c43: lock add QWORD PTR [rax+0x8],0x1
    0x2367c4c: lea    rcx,[rsp+0x8]
    0x2367c51: mov    rdi,r14
    0x2367c54: mov    rsi,rbx
    0x2367c57: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x2367c5c: lea    rdi,[rsp+0x8]
    0x2367c61: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2367c66: movzx  esi,BYTE PTR [r14+0x78]
    0x2367c6b: mov    rdi,rbx
    0x2367c6e: call   1f2b080 <Localization::String& operator<< <bool>(Localization::String&, bool)@plt>
    0x2367c73: mov    esi,DWORD PTR [r14+0x7c]
    0x2367c77: mov    rdi,rax
    0x2367c7a: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2367c7f: mov    rdi,rbx
    0x2367c82: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2367c87: lea    esi,[rax-0x1]
    0x2367c8a: lea    rdx,[rip+0xb32d74]        # 2e9aa05 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x52d5>
    0x2367c91: mov    rdi,rbx
    0x2367c94: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2367c99: mov    rdi,rbx
    0x2367c9c: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2367ca1: lea    rdx,[rip+0xb32a05]        # 2e9a6ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4f7d>
    0x2367ca8: mov    rdi,rbx
    0x2367cab: mov    esi,eax
    0x2367cad: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2367cb2: add    rsp,0x18
    0x2367cb6: pop    rbx
    0x2367cb7: pop    r14
    0x2367cb9: ret
    0x2367cba: mov    rbx,rax
    0x2367cbd: lea    rdi,[rsp+0x8]
    0x2367cc2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2367cc7: mov    rdi,rbx
    0x2367cca: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2367c20);
}

// XP2 pending 0x24341f0
DiplomacySettledCities::~DiplomacySettledCities() {
    /* XP2 assembly
    0x24341f0: push   rbx
    0x24341f1: mov    rbx,rdi
    0x24341f4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x24341f9: mov    rdi,rbx
    0x24341fc: pop    rbx
    0x24341fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24341f0);
}

// XP2 pending 0x2434210
const char * DiplomacySettledCities::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2434210: lea    rax,[rip+0xa71947]        # 2ea5b5e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1042e>
    0x2434217: ret
    */
    xp2::unimplemented(0x2434210);
}

} // namespace xp2::GameEffects::Effects
