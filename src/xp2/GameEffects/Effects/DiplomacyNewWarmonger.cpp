#include "xp2/GameEffects/Effects/DiplomacyNewWarmonger.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23dc170
const char * DiplomacyNewWarmonger::GetTypeName() {
    /* XP2 assembly
    0x23dc170: lea    rax,[rip+0xac827b]        # 2ea43f2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xecc2>
    0x23dc177: ret
    */
    xp2::unimplemented(0x23dc170);
}

// XP2 pending 0x23dc180
void DiplomacyNewWarmonger::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dc180: ret
    */
    xp2::unimplemented(0x23dc180);
}

// XP2 pending 0x23dc300
void DiplomacyNewWarmonger::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23dc300: push   rbx
    0x23dc301: sub    rsp,0x10
    0x23dc305: mov    rax,QWORD PTR [rcx]
    0x23dc308: mov    QWORD PTR [rsp],rax
    0x23dc30c: mov    rax,QWORD PTR [rcx+0x8]
    0x23dc310: mov    QWORD PTR [rsp+0x8],rax
    0x23dc315: test   rax,rax
    0x23dc318: je     23dc323
    0x23dc31a: lock add QWORD PTR [rax+0x8],0x1
    0x23dc323: mov    rcx,rsp
    0x23dc326: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23dc32b: mov    rdi,rsp
    0x23dc32e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23dc333: add    rsp,0x10
    0x23dc337: pop    rbx
    0x23dc338: ret
    0x23dc339: mov    rbx,rax
    0x23dc33c: mov    rdi,rsp
    0x23dc33f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23dc344: mov    rdi,rbx
    0x23dc347: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23dc300);
}

// XP2 pending 0x2438a50
DiplomacyNewWarmonger::~DiplomacyNewWarmonger() {
    /* XP2 assembly
    0x2438a50: push   rbx
    0x2438a51: mov    rbx,rdi
    0x2438a54: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2438a59: mov    rdi,rbx
    0x2438a5c: pop    rbx
    0x2438a5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438a50);
}

// XP2 pending 0x2438a70
const char * DiplomacyNewWarmonger::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2438a70: lea    rax,[rip+0xa6d3df]        # 2ea5e56 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10726>
    0x2438a77: ret
    */
    xp2::unimplemented(0x2438a70);
}

} // namespace xp2::GameEffects::Effects
