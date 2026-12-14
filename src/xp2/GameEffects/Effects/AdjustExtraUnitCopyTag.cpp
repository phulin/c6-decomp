#include "xp2/GameEffects/Effects/AdjustExtraUnitCopyTag.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234bb20
const char * AdjustExtraUnitCopyTag::GetTypeName() {
    /* XP2 assembly
    0x234bb20: lea    rax,[rip+0xb4bffc]        # 2e97b23 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x23f3>
    0x234bb27: ret
    */
    xp2::unimplemented(0x234bb20);
}

// XP2 pending 0x234bb30
void AdjustExtraUnitCopyTag::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234bb30: ret
    */
    xp2::unimplemented(0x234bb30);
}

// XP2 pending 0x234bf40
void AdjustExtraUnitCopyTag::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x234bf40: ret
    */
    xp2::unimplemented(0x234bf40);
}

// XP2 pending 0x234bf50
bool AdjustExtraUnitCopyTag::GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x234bf50: xor    eax,eax
    0x234bf52: ret
    */
    xp2::unimplemented(0x234bf50);
}

// XP2 pending 0x234bf60
bool AdjustExtraUnitCopyTag::GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, xp2::Type<"std::__1::string"> & value) const {
    /* XP2 assembly
    0x234bf60: xor    eax,eax
    0x234bf62: ret
    */
    xp2::unimplemented(0x234bf60);
}

// XP2 pending 0x2431bb0
// XP2 pending 0x2431bd0
AdjustExtraUnitCopyTag::~AdjustExtraUnitCopyTag() {
    /* XP2 assembly
    0x2431bb0: mov    rax,QWORD PTR [rip+0x16e9a89]        # 3b1b640 <vtable for GameEffects::Effects::AdjustExtraUnitCopyTag+0xde248>
    0x2431bb7: add    rax,0x10
    0x2431bbb: mov    QWORD PTR [rdi],rax
    0x2431bbe: add    rdi,0x8
    0x2431bc2: jmp    1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    */
    /* XP2 assembly
    0x2431bd0: push   rbx
    0x2431bd1: mov    rbx,rdi
    0x2431bd4: call   1e08660 <GameEffects::Effects::AdjustExtraUnitCopyTag::~AdjustExtraUnitCopyTag()@plt>
    0x2431bd9: mov    rdi,rbx
    0x2431bdc: pop    rbx
    0x2431bdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431bb0);
}

// XP2 pending 0x2488a10
AdjustExtraUnitCopyTag::AdjustExtraUnitCopyTag() {
    /* XP2 assembly
    0x2488a10: push   rbx
    0x2488a11: mov    rbx,rdi
    0x2488a14: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x2488a19: mov    rax,QWORD PTR [rip+0x1692c20]        # 3b1b640 <vtable for GameEffects::Effects::AdjustExtraUnitCopyTag+0xde248>
    0x2488a20: add    rax,0x10
    0x2488a24: mov    QWORD PTR [rbx],rax
    0x2488a27: xorps  xmm0,xmm0
    0x2488a2a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2488a2e: mov    QWORD PTR [rbx+0x18],0x0
    0x2488a36: pop    rbx
    0x2488a37: ret
    */
    xp2::unimplemented(0x2488a10);
}

} // namespace xp2::GameEffects::Effects
