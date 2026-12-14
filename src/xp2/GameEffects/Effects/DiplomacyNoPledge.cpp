#include "xp2/GameEffects/Effects/DiplomacyNoPledge.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23acb30
const char * DiplomacyNoPledge::GetTypeName() {
    /* XP2 assembly
    0x23acb30: lea    rax,[rip+0xaf2851]        # 2e9f388 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9c58>
    0x23acb37: ret
    */
    xp2::unimplemented(0x23acb30);
}

// XP2 pending 0x23acb40
void DiplomacyNoPledge::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23acb40: ret
    */
    xp2::unimplemented(0x23acb40);
}

// XP2 pending 0x23accc0
void DiplomacyNoPledge::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23accc0: push   rbx
    0x23accc1: sub    rsp,0x10
    0x23accc5: mov    rax,QWORD PTR [rcx]
    0x23accc8: mov    QWORD PTR [rsp],rax
    0x23acccc: mov    rax,QWORD PTR [rcx+0x8]
    0x23accd0: mov    QWORD PTR [rsp+0x8],rax
    0x23accd5: test   rax,rax
    0x23accd8: je     23acce3
    0x23accda: lock add QWORD PTR [rax+0x8],0x1
    0x23acce3: mov    rcx,rsp
    0x23acce6: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23acceb: mov    rdi,rsp
    0x23accee: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23accf3: add    rsp,0x10
    0x23accf7: pop    rbx
    0x23accf8: ret
    0x23accf9: mov    rbx,rax
    0x23accfc: mov    rdi,rsp
    0x23accff: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23acd04: mov    rdi,rbx
    0x23acd07: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23accc0);
}

// XP2 pending 0x2436b50
DiplomacyNoPledge::~DiplomacyNoPledge() {
    /* XP2 assembly
    0x2436b50: push   rbx
    0x2436b51: mov    rbx,rdi
    0x2436b54: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2436b59: mov    rdi,rbx
    0x2436b5c: pop    rbx
    0x2436b5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436b50);
}

// XP2 pending 0x2436b70
const char * DiplomacyNoPledge::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2436b70: lea    rax,[rip+0xa6f0be]        # 2ea5c35 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10505>
    0x2436b77: ret
    */
    xp2::unimplemented(0x2436b70);
}

} // namespace xp2::GameEffects::Effects
