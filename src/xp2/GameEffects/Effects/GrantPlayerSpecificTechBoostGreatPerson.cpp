#include "xp2/GameEffects/Effects/GrantPlayerSpecificTechBoostGreatPerson.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236bf90
const char * GrantPlayerSpecificTechBoostGreatPerson::GetTypeName() {
    /* XP2 assembly
    0x236bf90: lea    rax,[rip+0xb2f0f3]        # 2e9b08a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x595a>
    0x236bf97: ret
    */
    xp2::unimplemented(0x236bf90);
}

// XP2 pending 0x236bfa0
void GrantPlayerSpecificTechBoostGreatPerson::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236bfa0: ret
    */
    xp2::unimplemented(0x236bfa0);
}

// XP2 pending 0x236c1c0
void GrantPlayerSpecificTechBoostGreatPerson::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x236c1c0: ret
    */
    xp2::unimplemented(0x236c1c0);
}

// XP2 pending 0x236c1d0
bool GrantPlayerSpecificTechBoostGreatPerson::GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x236c1d0: xor    eax,eax
    0x236c1d2: ret
    */
    xp2::unimplemented(0x236c1d0);
}

// XP2 pending 0x236c1e0
bool GrantPlayerSpecificTechBoostGreatPerson::GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, xp2::Type<"std::__1::string"> & value) const {
    /* XP2 assembly
    0x236c1e0: xor    eax,eax
    0x236c1e2: ret
    */
    xp2::unimplemented(0x236c1e0);
}

// XP2 pending 0x24eb1f0
GrantPlayerSpecificTechBoostGreatPerson::GrantPlayerSpecificTechBoostGreatPerson() {
    /* XP2 assembly
    0x24eb1f0: push   rbx
    0x24eb1f1: mov    rbx,rdi
    0x24eb1f4: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x24eb1f9: mov    rax,QWORD PTR [rip+0x1626208]        # 3b11408 <vtable for GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson+0xc87c0>
    0x24eb200: add    rax,0x10
    0x24eb204: mov    QWORD PTR [rbx],rax
    0x24eb207: xorps  xmm0,xmm0
    0x24eb20a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x24eb20e: pop    rbx
    0x24eb20f: ret
    */
    xp2::unimplemented(0x24eb1f0);
}

// XP2 pending 0x24eb240
GrantPlayerSpecificTechBoostGreatPerson::~GrantPlayerSpecificTechBoostGreatPerson() {
    /* XP2 assembly
    0x24eb240: mov    rax,QWORD PTR [rip+0x16261c1]        # 3b11408 <vtable for GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson+0xc87c0>
    0x24eb247: add    rax,0x10
    0x24eb24b: mov    QWORD PTR [rdi],rax
    0x24eb24e: add    rdi,0x8
    0x24eb252: jmp    1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    */
    xp2::unimplemented(0x24eb240);
}

} // namespace xp2::GameEffects::Effects
