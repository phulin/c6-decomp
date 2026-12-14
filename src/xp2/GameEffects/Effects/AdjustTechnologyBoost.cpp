#include "xp2/GameEffects/Effects/AdjustTechnologyBoost.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23545e0
const char * AdjustTechnologyBoost::GetTypeName() {
    /* XP2 assembly
    0x23545e0: lea    rax,[rip+0xabdd32]        # 2e12319 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x869>
    0x23545e7: ret
    */
    xp2::unimplemented(0x23545e0);
}

// XP2 pending 0x23545f0
void AdjustTechnologyBoost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23545f0: ret
    */
    xp2::unimplemented(0x23545f0);
}

// XP2 pending 0x23547a0
void AdjustTechnologyBoost::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23547a0: ret
    */
    xp2::unimplemented(0x23547a0);
}

// XP2 pending 0x23547b0
bool AdjustTechnologyBoost::GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x23547b0: xor    eax,eax
    0x23547b2: ret
    */
    xp2::unimplemented(0x23547b0);
}

// XP2 pending 0x23547c0
bool AdjustTechnologyBoost::GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, xp2::Type<"std::__1::string"> & value) const {
    /* XP2 assembly
    0x23547c0: xor    eax,eax
    0x23547c2: ret
    */
    xp2::unimplemented(0x23547c0);
}

// XP2 pending 0x2432a30
// XP2 pending 0x2432a50
AdjustTechnologyBoost::~AdjustTechnologyBoost() {
    /* XP2 assembly
    0x2432a30: mov    rax,QWORD PTR [rip+0x16e04b9]        # 3b12ef0 <vtable for GameEffects::Effects::AdjustTechnologyBoost+0xd18e8>
    0x2432a37: add    rax,0x10
    0x2432a3b: mov    QWORD PTR [rdi],rax
    0x2432a3e: add    rdi,0x8
    0x2432a42: jmp    1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    */
    /* XP2 assembly
    0x2432a50: push   rbx
    0x2432a51: mov    rbx,rdi
    0x2432a54: call   1e48420 <GameEffects::Effects::AdjustTechnologyBoost::~AdjustTechnologyBoost()@plt>
    0x2432a59: mov    rdi,rbx
    0x2432a5c: pop    rbx
    0x2432a5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432a30);
}

// XP2 pending 0x24acf60
AdjustTechnologyBoost::AdjustTechnologyBoost() {
    /* XP2 assembly
    0x24acf60: push   rbx
    0x24acf61: mov    rbx,rdi
    0x24acf64: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x24acf69: mov    rax,QWORD PTR [rip+0x1665f80]        # 3b12ef0 <vtable for GameEffects::Effects::AdjustTechnologyBoost+0xd18e8>
    0x24acf70: add    rax,0x10
    0x24acf74: mov    QWORD PTR [rbx],rax
    0x24acf77: xorps  xmm0,xmm0
    0x24acf7a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x24acf7e: pop    rbx
    0x24acf7f: ret
    */
    xp2::unimplemented(0x24acf60);
}

} // namespace xp2::GameEffects::Effects
