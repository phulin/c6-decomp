#include "xp2/GameEffects/Effects/AdjustPlayerExtraFavorPerTurn.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d3710
const char * AdjustPlayerExtraFavorPerTurn::GetTypeName() {
    /* XP2 assembly
    0x23d3710: lea    rax,[rip+0xa3f236]        # 2e1294d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xe9d>
    0x23d3717: ret
    */
    xp2::unimplemented(0x23d3710);
}

// XP2 pending 0x23d3720
void AdjustPlayerExtraFavorPerTurn::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d3720: ret
    */
    xp2::unimplemented(0x23d3720);
}

// XP2 pending 0x2437e00
AdjustPlayerExtraFavorPerTurn::~AdjustPlayerExtraFavorPerTurn() {
    /* XP2 assembly
    0x2437e00: push   rbx
    0x2437e01: mov    rbx,rdi
    0x2437e04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437e09: mov    rdi,rbx
    0x2437e0c: pop    rbx
    0x2437e0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437e00);
}

// XP2 pending 0x25ff010
AdjustPlayerExtraFavorPerTurn::AdjustPlayerExtraFavorPerTurn() {
    /* XP2 assembly
    0x25ff010: push   rbx
    0x25ff011: mov    rbx,rdi
    0x25ff014: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25ff019: mov    rax,QWORD PTR [rip+0x150ace0]        # 3b09d00 <vtable for GameEffects::Effects::AdjustPlayerExtraFavorPerTurn+0xaec58>
    0x25ff020: add    rax,0x10
    0x25ff024: mov    QWORD PTR [rbx],rax
    0x25ff027: pop    rbx
    0x25ff028: ret
    */
    xp2::unimplemented(0x25ff010);
}

} // namespace xp2::GameEffects::Effects
