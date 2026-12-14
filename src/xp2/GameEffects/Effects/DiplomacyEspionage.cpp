#include "xp2/GameEffects/Effects/DiplomacyEspionage.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2366bf0
const char * DiplomacyEspionage::GetTypeName() {
    /* XP2 assembly
    0x2366bf0: lea    rax,[rip+0xb33cf8]        # 2e9a8ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x51bf>
    0x2366bf7: ret
    */
    xp2::unimplemented(0x2366bf0);
}

// XP2 pending 0x2366c00
void DiplomacyEspionage::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2366c00: ret
    */
    xp2::unimplemented(0x2366c00);
}

// XP2 pending 0x2366e60
void DiplomacyEspionage::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2366e60: push   rbx
    0x2366e61: sub    rsp,0x10
    0x2366e65: mov    rax,QWORD PTR [rcx]
    0x2366e68: mov    QWORD PTR [rsp],rax
    0x2366e6c: mov    rax,QWORD PTR [rcx+0x8]
    0x2366e70: mov    QWORD PTR [rsp+0x8],rax
    0x2366e75: test   rax,rax
    0x2366e78: je     2366e83
    0x2366e7a: lock add QWORD PTR [rax+0x8],0x1
    0x2366e83: mov    rcx,rsp
    0x2366e86: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x2366e8b: mov    rdi,rsp
    0x2366e8e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2366e93: add    rsp,0x10
    0x2366e97: pop    rbx
    0x2366e98: ret
    0x2366e99: mov    rbx,rax
    0x2366e9c: mov    rdi,rsp
    0x2366e9f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2366ea4: mov    rdi,rbx
    0x2366ea7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2366e60);
}

// XP2 pending 0x24340d0
DiplomacyEspionage::~DiplomacyEspionage() {
    /* XP2 assembly
    0x24340d0: push   rbx
    0x24340d1: mov    rbx,rdi
    0x24340d4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x24340d9: mov    rdi,rbx
    0x24340dc: pop    rbx
    0x24340dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24340d0);
}

// XP2 pending 0x24340f0
const char * DiplomacyEspionage::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x24340f0: lea    rax,[rip+0xa71999]        # 2ea5a90 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10360>
    0x24340f7: ret
    */
    xp2::unimplemented(0x24340f0);
}

} // namespace xp2::GameEffects::Effects
