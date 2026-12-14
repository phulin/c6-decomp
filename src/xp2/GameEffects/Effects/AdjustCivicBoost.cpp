#include "xp2/GameEffects/Effects/AdjustCivicBoost.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23499d0
const char * AdjustCivicBoost::GetTypeName() {
    /* XP2 assembly
    0x23499d0: lea    rax,[rip+0xac8928]        # 2e122ff <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x84f>
    0x23499d7: ret
    */
    xp2::unimplemented(0x23499d0);
}

// XP2 pending 0x23499e0
void AdjustCivicBoost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23499e0: ret
    */
    xp2::unimplemented(0x23499e0);
}

// XP2 pending 0x2349b80
void AdjustCivicBoost::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2349b80: ret
    */
    xp2::unimplemented(0x2349b80);
}

// XP2 pending 0x2349b90
bool AdjustCivicBoost::GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x2349b90: xor    eax,eax
    0x2349b92: ret
    */
    xp2::unimplemented(0x2349b90);
}

// XP2 pending 0x2349ba0
bool AdjustCivicBoost::GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, xp2::Type<"std::__1::string"> & value) const {
    /* XP2 assembly
    0x2349ba0: xor    eax,eax
    0x2349ba2: ret
    */
    xp2::unimplemented(0x2349ba0);
}

// XP2 pending 0x2431790
// XP2 pending 0x24317b0
AdjustCivicBoost::~AdjustCivicBoost() {
    /* XP2 assembly
    0x2431790: mov    rax,QWORD PTR [rip+0x16d6001]        # 3b07798 <vtable for GameEffects::Effects::AdjustCivicBoost+0xcb480>
    0x2431797: add    rax,0x10
    0x243179b: mov    QWORD PTR [rdi],rax
    0x243179e: add    rdi,0x8
    0x24317a2: jmp    1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    */
    /* XP2 assembly
    0x24317b0: push   rbx
    0x24317b1: mov    rbx,rdi
    0x24317b4: call   1fb64e0 <GameEffects::Effects::AdjustCivicBoost::~AdjustCivicBoost()@plt>
    0x24317b9: mov    rdi,rbx
    0x24317bc: pop    rbx
    0x24317bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431790);
}

// XP2 pending 0x247f840
AdjustCivicBoost::AdjustCivicBoost() {
    /* XP2 assembly
    0x247f840: push   rbx
    0x247f841: mov    rbx,rdi
    0x247f844: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x247f849: mov    rax,QWORD PTR [rip+0x1687f48]        # 3b07798 <vtable for GameEffects::Effects::AdjustCivicBoost+0xcb480>
    0x247f850: add    rax,0x10
    0x247f854: mov    QWORD PTR [rbx],rax
    0x247f857: xorps  xmm0,xmm0
    0x247f85a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x247f85e: pop    rbx
    0x247f85f: ret
    */
    xp2::unimplemented(0x247f840);
}

} // namespace xp2::GameEffects::Effects
