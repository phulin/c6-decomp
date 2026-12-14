#include "xp2/GameEffects/Effects/DiplomacyForceIncursion.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2366eb0
const char * DiplomacyForceIncursion::GetTypeName() {
    /* XP2 assembly
    0x2366eb0: lea    rax,[rip+0xb33a53]        # 2e9a90a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x51da>
    0x2366eb7: ret
    */
    xp2::unimplemented(0x2366eb0);
}

// XP2 pending 0x2366ec0
void DiplomacyForceIncursion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2366ec0: ret
    */
    xp2::unimplemented(0x2366ec0);
}

// XP2 pending 0x2367050
void DiplomacyForceIncursion::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2367050: push   rbx
    0x2367051: sub    rsp,0x10
    0x2367055: mov    rax,QWORD PTR [rcx]
    0x2367058: mov    QWORD PTR [rsp],rax
    0x236705c: mov    rax,QWORD PTR [rcx+0x8]
    0x2367060: mov    QWORD PTR [rsp+0x8],rax
    0x2367065: test   rax,rax
    0x2367068: je     2367073
    0x236706a: lock add QWORD PTR [rax+0x8],0x1
    0x2367073: mov    rcx,rsp
    0x2367076: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236707b: mov    rdi,rsp
    0x236707e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2367083: add    rsp,0x10
    0x2367087: pop    rbx
    0x2367088: ret
    0x2367089: mov    rbx,rax
    0x236708c: mov    rdi,rsp
    0x236708f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2367094: mov    rdi,rbx
    0x2367097: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2367050);
}

// XP2 pending 0x2434100
DiplomacyForceIncursion::~DiplomacyForceIncursion() {
    /* XP2 assembly
    0x2434100: push   rbx
    0x2434101: mov    rbx,rdi
    0x2434104: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2434109: mov    rdi,rbx
    0x243410c: pop    rbx
    0x243410d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434100);
}

// XP2 pending 0x2434120
const char * DiplomacyForceIncursion::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2434120: lea    rax,[rip+0xa71990]        # 2ea5ab7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10387>
    0x2434127: ret
    */
    xp2::unimplemented(0x2434120);
}

} // namespace xp2::GameEffects::Effects
