#include "xp2/GameEffects/Effects/DiplomacyNoPromise.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2367530
const char * DiplomacyNoPromise::GetTypeName() {
    /* XP2 assembly
    0x2367530: lea    rax,[rip+0xb33446]        # 2e9a97d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x524d>
    0x2367537: ret
    */
    xp2::unimplemented(0x2367530);
}

// XP2 pending 0x2367540
void DiplomacyNoPromise::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2367540: ret
    */
    xp2::unimplemented(0x2367540);
}

// XP2 pending 0x23676c0
void DiplomacyNoPromise::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23676c0: push   rbx
    0x23676c1: sub    rsp,0x10
    0x23676c5: mov    rax,QWORD PTR [rcx]
    0x23676c8: mov    QWORD PTR [rsp],rax
    0x23676cc: mov    rax,QWORD PTR [rcx+0x8]
    0x23676d0: mov    QWORD PTR [rsp+0x8],rax
    0x23676d5: test   rax,rax
    0x23676d8: je     23676e3
    0x23676da: lock add QWORD PTR [rax+0x8],0x1
    0x23676e3: mov    rcx,rsp
    0x23676e6: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23676eb: mov    rdi,rsp
    0x23676ee: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23676f3: add    rsp,0x10
    0x23676f7: pop    rbx
    0x23676f8: ret
    0x23676f9: mov    rbx,rax
    0x23676fc: mov    rdi,rsp
    0x23676ff: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2367704: mov    rdi,rbx
    0x2367707: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23676c0);
}

// XP2 pending 0x2434190
DiplomacyNoPromise::~DiplomacyNoPromise() {
    /* XP2 assembly
    0x2434190: push   rbx
    0x2434191: mov    rbx,rdi
    0x2434194: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2434199: mov    rdi,rbx
    0x243419c: pop    rbx
    0x243419d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434190);
}

// XP2 pending 0x24341b0
const char * DiplomacyNoPromise::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x24341b0: lea    rax,[rip+0xa71951]        # 2ea5b08 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x103d8>
    0x24341b7: ret
    */
    xp2::unimplemented(0x24341b0);
}

} // namespace xp2::GameEffects::Effects
