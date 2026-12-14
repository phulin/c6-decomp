#include "xp2/GameEffects/Effects/AlliancePlayerFaithIncomeFromAllyReligion.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23aaa80
const char * AlliancePlayerFaithIncomeFromAllyReligion::GetTypeName() {
    /* XP2 assembly
    0x23aaa80: lea    rax,[rip+0xa68c05]        # 2e1368c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1bdc>
    0x23aaa87: ret
    */
    xp2::unimplemented(0x23aaa80);
}

// XP2 pending 0x23aaa90
void AlliancePlayerFaithIncomeFromAllyReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aaa90: ret
    */
    xp2::unimplemented(0x23aaa90);
}

// XP2 pending 0x24368e0
// XP2 pending 0x2436910
AlliancePlayerFaithIncomeFromAllyReligion::~AlliancePlayerFaithIncomeFromAllyReligion() {
    /* XP2 assembly
    0x24368e0: push   rbx
    0x24368e1: mov    rbx,rdi
    0x24368e4: mov    rax,QWORD PTR [rip+0x16d8955]        # 3b0f240 <vtable for GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion+0xbaca8>
    0x24368eb: add    rax,0x10
    0x24368ef: mov    QWORD PTR [rbx],rax
    0x24368f2: lea    rdi,[rbx+0x8]
    0x24368f6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x24368fb: mov    rdi,rbx
    0x24368fe: pop    rbx
    0x24368ff: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2436910: push   rbx
    0x2436911: mov    rbx,rdi
    0x2436914: call   1eff4e0 <GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion::~AlliancePlayerFaithIncomeFromAllyReligion()@plt>
    0x2436919: mov    rdi,rbx
    0x243691c: pop    rbx
    0x243691d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24368e0);
}

// XP2 pending 0x2599ed0
AlliancePlayerFaithIncomeFromAllyReligion::AlliancePlayerFaithIncomeFromAllyReligion() {
    /* XP2 assembly
    0x2599ed0: push   rbx
    0x2599ed1: mov    rbx,rdi
    0x2599ed4: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x2599ed9: mov    rax,QWORD PTR [rip+0x1575360]        # 3b0f240 <vtable for GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion+0xbaca8>
    0x2599ee0: add    rax,0x10
    0x2599ee4: mov    QWORD PTR [rbx],rax
    0x2599ee7: xorps  xmm0,xmm0
    0x2599eea: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2599eee: pop    rbx
    0x2599eef: ret
    */
    xp2::unimplemented(0x2599ed0);
}

} // namespace xp2::GameEffects::Effects
