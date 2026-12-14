#include "xp2/GameEffects/Effects/DiplomacyBrokenPromise.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2366800
const char * DiplomacyBrokenPromise::GetTypeName() {
    /* XP2 assembly
    0x2366800: lea    rax,[rip+0xb34098]        # 2e9a89f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x516f>
    0x2366807: ret
    */
    xp2::unimplemented(0x2366800);
}

// XP2 pending 0x2366810
void DiplomacyBrokenPromise::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2366810: ret
    */
    xp2::unimplemented(0x2366810);
}

// XP2 pending 0x2366990
void DiplomacyBrokenPromise::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2366990: push   rbx
    0x2366991: sub    rsp,0x10
    0x2366995: mov    rax,QWORD PTR [rcx]
    0x2366998: mov    QWORD PTR [rsp],rax
    0x236699c: mov    rax,QWORD PTR [rcx+0x8]
    0x23669a0: mov    QWORD PTR [rsp+0x8],rax
    0x23669a5: test   rax,rax
    0x23669a8: je     23669b3
    0x23669aa: lock add QWORD PTR [rax+0x8],0x1
    0x23669b3: mov    rcx,rsp
    0x23669b6: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23669bb: mov    rdi,rsp
    0x23669be: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23669c3: add    rsp,0x10
    0x23669c7: pop    rbx
    0x23669c8: ret
    0x23669c9: mov    rbx,rax
    0x23669cc: mov    rdi,rsp
    0x23669cf: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23669d4: mov    rdi,rbx
    0x23669d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2366990);
}

// XP2 pending 0x2434070
DiplomacyBrokenPromise::~DiplomacyBrokenPromise() {
    /* XP2 assembly
    0x2434070: push   rbx
    0x2434071: mov    rbx,rdi
    0x2434074: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2434079: mov    rdi,rbx
    0x243407c: pop    rbx
    0x243407d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434070);
}

// XP2 pending 0x2434090
const char * DiplomacyBrokenPromise::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2434090: lea    rax,[rip+0xa719a3]        # 2ea5a3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1030a>
    0x2434097: ret
    */
    xp2::unimplemented(0x2434090);
}

} // namespace xp2::GameEffects::Effects
