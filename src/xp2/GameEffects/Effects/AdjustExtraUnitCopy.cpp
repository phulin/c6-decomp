#include "xp2/GameEffects/Effects/AdjustExtraUnitCopy.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234b890
const char * AdjustExtraUnitCopy::GetTypeName() {
    /* XP2 assembly
    0x234b890: lea    rax,[rip+0xac6d8a]        # 2e12621 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xb71>
    0x234b897: ret
    */
    xp2::unimplemented(0x234b890);
}

// XP2 pending 0x234b8a0
void AdjustExtraUnitCopy::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234b8a0: ret
    */
    xp2::unimplemented(0x234b8a0);
}

// XP2 pending 0x234baf0
void AdjustExtraUnitCopy::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x234baf0: ret
    */
    xp2::unimplemented(0x234baf0);
}

// XP2 pending 0x234bb00
bool AdjustExtraUnitCopy::GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x234bb00: xor    eax,eax
    0x234bb02: ret
    */
    xp2::unimplemented(0x234bb00);
}

// XP2 pending 0x234bb10
bool AdjustExtraUnitCopy::GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, xp2::Type<"std::__1::string"> & value) const {
    /* XP2 assembly
    0x234bb10: xor    eax,eax
    0x234bb12: ret
    */
    xp2::unimplemented(0x234bb10);
}

// XP2 pending 0x2431b50
// XP2 pending 0x2431b60
AdjustExtraUnitCopy::~AdjustExtraUnitCopy() {
    /* XP2 assembly
    0x2431b50: ret
    */
    /* XP2 assembly
    0x2431b60: push   rbx
    0x2431b61: mov    rbx,rdi
    0x2431b64: call   1fb6080 <GameEffects::Effects::AdjustExtraUnitCopy::~AdjustExtraUnitCopy()@plt>
    0x2431b69: mov    rdi,rbx
    0x2431b6c: pop    rbx
    0x2431b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431b50);
}

// XP2 pending 0x2488490
AdjustExtraUnitCopy::AdjustExtraUnitCopy() {
    /* XP2 assembly
    0x2488490: push   rbx
    0x2488491: mov    rbx,rdi
    0x2488494: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x2488499: mov    rax,QWORD PTR [rip+0x168ac68]        # 3b13108 <vtable for GameEffects::Effects::AdjustExtraUnitCopy+0xd5da0>
    0x24884a0: add    rax,0x10
    0x24884a4: mov    QWORD PTR [rbx],rax
    0x24884a7: pop    rbx
    0x24884a8: ret
    */
    xp2::unimplemented(0x2488490);
}

} // namespace xp2::GameEffects::Effects
