#include "xp2/GameEffects/Effects/DiplomacyKeptPledge.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ac950
const char * DiplomacyKeptPledge::GetTypeName() {
    /* XP2 assembly
    0x23ac950: lea    rax,[rip+0xaf29fe]        # 2e9f355 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9c25>
    0x23ac957: ret
    */
    xp2::unimplemented(0x23ac950);
}

// XP2 pending 0x23ac960
void DiplomacyKeptPledge::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ac960: ret
    */
    xp2::unimplemented(0x23ac960);
}

// XP2 pending 0x23acae0
void DiplomacyKeptPledge::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23acae0: push   rbx
    0x23acae1: sub    rsp,0x10
    0x23acae5: mov    rax,QWORD PTR [rcx]
    0x23acae8: mov    QWORD PTR [rsp],rax
    0x23acaec: mov    rax,QWORD PTR [rcx+0x8]
    0x23acaf0: mov    QWORD PTR [rsp+0x8],rax
    0x23acaf5: test   rax,rax
    0x23acaf8: je     23acb03
    0x23acafa: lock add QWORD PTR [rax+0x8],0x1
    0x23acb03: mov    rcx,rsp
    0x23acb06: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23acb0b: mov    rdi,rsp
    0x23acb0e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23acb13: add    rsp,0x10
    0x23acb17: pop    rbx
    0x23acb18: ret
    0x23acb19: mov    rbx,rax
    0x23acb1c: mov    rdi,rsp
    0x23acb1f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23acb24: mov    rdi,rbx
    0x23acb27: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23acae0);
}

// XP2 pending 0x2436b20
DiplomacyKeptPledge::~DiplomacyKeptPledge() {
    /* XP2 assembly
    0x2436b20: push   rbx
    0x2436b21: mov    rbx,rdi
    0x2436b24: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2436b29: mov    rdi,rbx
    0x2436b2c: pop    rbx
    0x2436b2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436b20);
}

// XP2 pending 0x2436b40
const char * DiplomacyKeptPledge::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2436b40: lea    rax,[rip+0xa6f0c5]        # 2ea5c0c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x104dc>
    0x2436b47: ret
    */
    xp2::unimplemented(0x2436b40);
}

} // namespace xp2::GameEffects::Effects
