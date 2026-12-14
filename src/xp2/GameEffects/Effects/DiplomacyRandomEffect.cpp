#include "xp2/GameEffects/Effects/DiplomacyRandomEffect.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23acd10
const char * DiplomacyRandomEffect::GetTypeName() {
    /* XP2 assembly
    0x23acd10: lea    rax,[rip+0xaf269d]        # 2e9f3b4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9c84>
    0x23acd17: ret
    */
    xp2::unimplemented(0x23acd10);
}

// XP2 pending 0x23acd20
void DiplomacyRandomEffect::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23acd20: ret
    */
    xp2::unimplemented(0x23acd20);
}

// XP2 pending 0x23acf50
void DiplomacyRandomEffect::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23acf50: push   rbx
    0x23acf51: sub    rsp,0x10
    0x23acf55: mov    rax,QWORD PTR [rcx]
    0x23acf58: mov    QWORD PTR [rsp],rax
    0x23acf5c: mov    rax,QWORD PTR [rcx+0x8]
    0x23acf60: mov    QWORD PTR [rsp+0x8],rax
    0x23acf65: test   rax,rax
    0x23acf68: je     23acf73
    0x23acf6a: lock add QWORD PTR [rax+0x8],0x1
    0x23acf73: mov    rcx,rsp
    0x23acf76: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23acf7b: mov    rdi,rsp
    0x23acf7e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23acf83: add    rsp,0x10
    0x23acf87: pop    rbx
    0x23acf88: ret
    0x23acf89: mov    rbx,rax
    0x23acf8c: mov    rdi,rsp
    0x23acf8f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23acf94: mov    rdi,rbx
    0x23acf97: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23acf50);
}

// XP2 pending 0x2436b80
DiplomacyRandomEffect::~DiplomacyRandomEffect() {
    /* XP2 assembly
    0x2436b80: push   rbx
    0x2436b81: mov    rbx,rdi
    0x2436b84: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2436b89: mov    rdi,rbx
    0x2436b8c: pop    rbx
    0x2436b8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436b80);
}

// XP2 pending 0x2436ba0
const char * DiplomacyRandomEffect::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2436ba0: lea    rax,[rip+0xa6f0b5]        # 2ea5c5c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1052c>
    0x2436ba7: ret
    */
    xp2::unimplemented(0x2436ba0);
}

} // namespace xp2::GameEffects::Effects
