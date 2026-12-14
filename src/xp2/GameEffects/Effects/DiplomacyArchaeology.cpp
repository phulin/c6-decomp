#include "xp2/GameEffects/Effects/DiplomacyArchaeology.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2365be0
const char * DiplomacyArchaeology::GetTypeName() {
    /* XP2 assembly
    0x2365be0: lea    rax,[rip+0xb34bb7]        # 2e9a79e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x506e>
    0x2365be7: ret
    */
    xp2::unimplemented(0x2365be0);
}

// XP2 pending 0x2365bf0
void DiplomacyArchaeology::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2365bf0: ret
    */
    xp2::unimplemented(0x2365bf0);
}

// XP2 pending 0x2365e40
void DiplomacyArchaeology::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2365e40: push   rbx
    0x2365e41: sub    rsp,0x10
    0x2365e45: mov    rax,QWORD PTR [rcx]
    0x2365e48: mov    QWORD PTR [rsp],rax
    0x2365e4c: mov    rax,QWORD PTR [rcx+0x8]
    0x2365e50: mov    QWORD PTR [rsp+0x8],rax
    0x2365e55: test   rax,rax
    0x2365e58: je     2365e63
    0x2365e5a: lock add QWORD PTR [rax+0x8],0x1
    0x2365e63: mov    rcx,rsp
    0x2365e66: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x2365e6b: mov    rdi,rsp
    0x2365e6e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2365e73: add    rsp,0x10
    0x2365e77: pop    rbx
    0x2365e78: ret
    0x2365e79: mov    rbx,rax
    0x2365e7c: mov    rdi,rsp
    0x2365e7f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2365e84: mov    rdi,rbx
    0x2365e87: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2365e40);
}

// XP2 pending 0x2434020
DiplomacyArchaeology::~DiplomacyArchaeology() {
    /* XP2 assembly
    0x2434020: push   rbx
    0x2434021: mov    rbx,rdi
    0x2434024: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2434029: mov    rdi,rbx
    0x243402c: pop    rbx
    0x243402d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434020);
}

// XP2 pending 0x2434040
const char * DiplomacyArchaeology::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2434040: lea    rax,[rip+0xa719ca]        # 2ea5a11 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x102e1>
    0x2434047: ret
    */
    xp2::unimplemented(0x2434040);
}

} // namespace xp2::GameEffects::Effects
