#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2327d40
void BaseEffect::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2327d40: ret
    */
    xp2::unimplemented(0x2327d40);
}

// XP2 pending 0x2327d50
bool BaseEffect::GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x2327d50: xor    eax,eax
    0x2327d52: ret
    */
    xp2::unimplemented(0x2327d50);
}

// XP2 pending 0x2327d60
bool BaseEffect::GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, xp2::Type<"std::__1::string"> & value) const {
    /* XP2 assembly
    0x2327d60: xor    eax,eax
    0x2327d62: ret
    */
    xp2::unimplemented(0x2327d60);
}

// XP2 pending 0x2430a30
// XP2 pending 0x2431c70
BaseEffect::~BaseEffect() {
    /* XP2 assembly
    0x2430a30: ud2
    */
    /* XP2 assembly
    0x2431c70: ret
    */
    xp2::unimplemented(0x2430a30);
}

// XP2 pending 0x243bc60
BaseEffect::BaseEffect() {
    /* XP2 assembly
    0x243bc60: push   rbx
    0x243bc61: mov    rbx,rdi
    0x243bc64: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x243bc69: mov    rax,QWORD PTR [rip+0x16d0fe8]        # 3b0cc58 <vtable for GameEffects::Effects::BaseEffect+0xd45d0>
    0x243bc70: add    rax,0x10
    0x243bc74: mov    QWORD PTR [rbx],rax
    0x243bc77: pop    rbx
    0x243bc78: ret
    */
    xp2::unimplemented(0x243bc60);
}

} // namespace xp2::GameEffects::Effects
