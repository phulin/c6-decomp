#include "xp2/GameCore/City/GreatWorkBuilding.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x28634f0
GreatWorkBuilding::GreatWorkBuilding() {
    /* XP2 assembly
    0x28634f0: push   rbx
    0x28634f1: mov    rbx,rdi
    0x28634f4: lea    rdi,[rbx+0x8]
    0x28634f8: call   1f44e10 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x28634fd: mov    DWORD PTR [rbx],0xffffffff
    0x2863503: pop    rbx
    0x2863504: ret
    */
    xp2::unimplemented(0x28634f0);
}

// XP2 pending 0x2863560
GameCore::City::GreatWorkBuilding & GreatWorkBuilding::operator=(const GameCore::City::GreatWorkBuilding & rhs) {
    /* XP2 assembly
    0x2863560: push   rbx
    0x2863561: mov    rbx,rdi
    0x2863564: mov    eax,DWORD PTR [rsi]
    0x2863566: mov    DWORD PTR [rbx],eax
    0x2863568: add    rsi,0x8
    0x286356c: lea    rdi,[rbx+0x8]
    0x2863570: call   1e328d0 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2863575: mov    rax,rbx
    0x2863578: pop    rbx
    0x2863579: ret
    */
    xp2::unimplemented(0x2863560);
}

// XP2 pending 0x2868c30
GreatWorkBuilding::~GreatWorkBuilding() {
    /* XP2 assembly
    0x2868c30: add    rdi,0x8
    0x2868c34: jmp    1f21520 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2868c30);
}

} // namespace xp2::GameCore::City
