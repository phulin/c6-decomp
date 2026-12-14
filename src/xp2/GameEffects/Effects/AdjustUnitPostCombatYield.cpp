#include "xp2/GameEffects/Effects/AdjustUnitPostCombatYield.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d83f0
void AdjustUnitPostCombatYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d83f0: ret
    */
    xp2::unimplemented(0x23d83f0);
}

// XP2 pending 0x23d8630
void AdjustUnitPostCombatYield::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23d8630: ret
    */
    xp2::unimplemented(0x23d8630);
}

// XP2 pending 0x23d8640
bool AdjustUnitPostCombatYield::GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x23d8640: xor    eax,eax
    0x23d8642: ret
    */
    xp2::unimplemented(0x23d8640);
}

// XP2 pending 0x23d8650
bool AdjustUnitPostCombatYield::GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, xp2::Type<"std::__1::string"> & value) const {
    /* XP2 assembly
    0x23d8650: xor    eax,eax
    0x23d8652: ret
    */
    xp2::unimplemented(0x23d8650);
}

// XP2 pending 0x2438660
// XP2 pending 0x2438680
AdjustUnitPostCombatYield::~AdjustUnitPostCombatYield() {
    /* XP2 assembly
    0x2438660: mov    rax,QWORD PTR [rip+0x16d9199]        # 3b11800 <vtable for GameEffects::Effects::AdjustUnitPostCombatYield+0xb3eb8>
    0x2438667: add    rax,0x10
    0x243866b: mov    QWORD PTR [rdi],rax
    0x243866e: add    rdi,0x8
    0x2438672: jmp    1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    */
    /* XP2 assembly
    0x2438680: push   rbx
    0x2438681: mov    rbx,rdi
    0x2438684: call   1e0a380 <GameEffects::Effects::AdjustUnitPostCombatYield::~AdjustUnitPostCombatYield()@plt>
    0x2438689: mov    rdi,rbx
    0x243868c: pop    rbx
    0x243868d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438660);
}

// XP2 pending 0x2614e40
AdjustUnitPostCombatYield::AdjustUnitPostCombatYield() {
    /* XP2 assembly
    0x2614e40: push   rbx
    0x2614e41: mov    rbx,rdi
    0x2614e44: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x2614e49: mov    rax,QWORD PTR [rip+0x14fc9b0]        # 3b11800 <vtable for GameEffects::Effects::AdjustUnitPostCombatYield+0xb3eb8>
    0x2614e50: add    rax,0x10
    0x2614e54: mov    QWORD PTR [rbx],rax
    0x2614e57: xorps  xmm0,xmm0
    0x2614e5a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2614e5e: pop    rbx
    0x2614e5f: ret
    */
    xp2::unimplemented(0x2614e40);
}

} // namespace xp2::GameEffects::Effects
