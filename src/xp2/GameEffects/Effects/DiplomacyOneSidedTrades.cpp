#include "xp2/GameEffects/Effects/DiplomacyOneSidedTrades.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2367710
const char * DiplomacyOneSidedTrades::GetTypeName() {
    /* XP2 assembly
    0x2367710: lea    rax,[rip+0xb33282]        # 2e9a999 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5269>
    0x2367717: ret
    */
    xp2::unimplemented(0x2367710);
}

// XP2 pending 0x2367720
void DiplomacyOneSidedTrades::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2367720: ret
    */
    xp2::unimplemented(0x2367720);
}

// XP2 pending 0x23678d0
void DiplomacyOneSidedTrades::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23678d0: push   rbx
    0x23678d1: sub    rsp,0x10
    0x23678d5: mov    rax,QWORD PTR [rcx]
    0x23678d8: mov    QWORD PTR [rsp],rax
    0x23678dc: mov    rax,QWORD PTR [rcx+0x8]
    0x23678e0: mov    QWORD PTR [rsp+0x8],rax
    0x23678e5: test   rax,rax
    0x23678e8: je     23678f3
    0x23678ea: lock add QWORD PTR [rax+0x8],0x1
    0x23678f3: mov    rcx,rsp
    0x23678f6: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23678fb: mov    rdi,rsp
    0x23678fe: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2367903: add    rsp,0x10
    0x2367907: pop    rbx
    0x2367908: ret
    0x2367909: mov    rbx,rax
    0x236790c: mov    rdi,rsp
    0x236790f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2367914: mov    rdi,rbx
    0x2367917: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23678d0);
}

// XP2 pending 0x24341c0
DiplomacyOneSidedTrades::~DiplomacyOneSidedTrades() {
    /* XP2 assembly
    0x24341c0: push   rbx
    0x24341c1: mov    rbx,rdi
    0x24341c4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x24341c9: mov    rdi,rbx
    0x24341cc: pop    rbx
    0x24341cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24341c0);
}

// XP2 pending 0x24341e0
const char * DiplomacyOneSidedTrades::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x24341e0: lea    rax,[rip+0xa71949]        # 2ea5b30 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10400>
    0x24341e7: ret
    */
    xp2::unimplemented(0x24341e0);
}

} // namespace xp2::GameEffects::Effects
