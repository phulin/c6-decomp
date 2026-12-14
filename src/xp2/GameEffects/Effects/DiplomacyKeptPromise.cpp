#include "xp2/GameEffects/Effects/DiplomacyKeptPromise.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2367350
const char * DiplomacyKeptPromise::GetTypeName() {
    /* XP2 assembly
    0x2367350: lea    rax,[rip+0xb335f1]        # 2e9a948 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5218>
    0x2367357: ret
    */
    xp2::unimplemented(0x2367350);
}

// XP2 pending 0x2367360
void DiplomacyKeptPromise::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2367360: ret
    */
    xp2::unimplemented(0x2367360);
}

// XP2 pending 0x23674e0
void DiplomacyKeptPromise::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23674e0: push   rbx
    0x23674e1: sub    rsp,0x10
    0x23674e5: mov    rax,QWORD PTR [rcx]
    0x23674e8: mov    QWORD PTR [rsp],rax
    0x23674ec: mov    rax,QWORD PTR [rcx+0x8]
    0x23674f0: mov    QWORD PTR [rsp+0x8],rax
    0x23674f5: test   rax,rax
    0x23674f8: je     2367503
    0x23674fa: lock add QWORD PTR [rax+0x8],0x1
    0x2367503: mov    rcx,rsp
    0x2367506: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236750b: mov    rdi,rsp
    0x236750e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2367513: add    rsp,0x10
    0x2367517: pop    rbx
    0x2367518: ret
    0x2367519: mov    rbx,rax
    0x236751c: mov    rdi,rsp
    0x236751f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2367524: mov    rdi,rbx
    0x2367527: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23674e0);
}

// XP2 pending 0x2434160
DiplomacyKeptPromise::~DiplomacyKeptPromise() {
    /* XP2 assembly
    0x2434160: push   rbx
    0x2434161: mov    rbx,rdi
    0x2434164: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2434169: mov    rdi,rbx
    0x243416c: pop    rbx
    0x243416d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434160);
}

// XP2 pending 0x2434180
const char * DiplomacyKeptPromise::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2434180: lea    rax,[rip+0xa71957]        # 2ea5ade <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x103ae>
    0x2434187: ret
    */
    xp2::unimplemented(0x2434180);
}

} // namespace xp2::GameEffects::Effects
