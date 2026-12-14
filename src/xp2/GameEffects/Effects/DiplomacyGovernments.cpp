#include "xp2/GameEffects/Effects/DiplomacyGovernments.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23670a0
const char * DiplomacyGovernments::GetTypeName() {
    /* XP2 assembly
    0x23670a0: lea    rax,[rip+0xb33884]        # 2e9a92b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x51fb>
    0x23670a7: ret
    */
    xp2::unimplemented(0x23670a0);
}

// XP2 pending 0x23670b0
void DiplomacyGovernments::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23670b0: ret
    */
    xp2::unimplemented(0x23670b0);
}

// XP2 pending 0x2367300
void DiplomacyGovernments::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2367300: push   rbx
    0x2367301: sub    rsp,0x10
    0x2367305: mov    rax,QWORD PTR [rcx]
    0x2367308: mov    QWORD PTR [rsp],rax
    0x236730c: mov    rax,QWORD PTR [rcx+0x8]
    0x2367310: mov    QWORD PTR [rsp+0x8],rax
    0x2367315: test   rax,rax
    0x2367318: je     2367323
    0x236731a: lock add QWORD PTR [rax+0x8],0x1
    0x2367323: mov    rcx,rsp
    0x2367326: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236732b: mov    rdi,rsp
    0x236732e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2367333: add    rsp,0x10
    0x2367337: pop    rbx
    0x2367338: ret
    0x2367339: mov    rbx,rax
    0x236733c: mov    rdi,rsp
    0x236733f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2367344: mov    rdi,rbx
    0x2367347: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2367300);
}

// XP2 pending 0x2434130
DiplomacyGovernments::~DiplomacyGovernments() {
    /* XP2 assembly
    0x2434130: push   rbx
    0x2434131: mov    rbx,rdi
    0x2434134: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2434139: mov    rdi,rbx
    0x243413c: pop    rbx
    0x243413d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434130);
}

} // namespace xp2::GameEffects::Effects
