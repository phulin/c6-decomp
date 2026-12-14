#include "xp2/GameEffects/UnitGoodyHutReference.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x23de160
UnitGoodyHutReference::UnitGoodyHutReference() {
    /* XP2 assembly
    0x23de160: mov    QWORD PTR [rdi],0x0
    0x23de167: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x23de16e: ret
    */
    xp2::unimplemented(0x23de160);
}

// XP2 pending 0x23de170
UnitGoodyHutReference::UnitGoodyHutReference(GameEffects::UnitReference unit, GameCore::GoodyHutTypes goody) {
    /* XP2 assembly
    0x23de170: mov    QWORD PTR [rdi],rsi
    0x23de173: mov    DWORD PTR [rdi+0x8],edx
    0x23de176: ret
    */
    xp2::unimplemented(0x23de170);
}

// XP2 pending 0x23de180
bool UnitGoodyHutReference::operator==(const GameEffects::UnitGoodyHutReference & other) const {
    /* XP2 assembly
    0x23de180: mov    rax,QWORD PTR [rsi]
    0x23de183: cmp    rax,QWORD PTR [rdi]
    0x23de186: je     23de18b
    0x23de188: xor    eax,eax
    0x23de18a: ret
    0x23de18b: mov    eax,DWORD PTR [rsi+0x8]
    0x23de18e: cmp    eax,DWORD PTR [rdi+0x8]
    0x23de191: sete   al
    0x23de194: ret
    */
    xp2::unimplemented(0x23de180);
}

// XP2 pending 0x23de1a0
bool UnitGoodyHutReference::operator<(const GameEffects::UnitGoodyHutReference & other) const {
    /* XP2 assembly
    0x23de1a0: push   r14
    0x23de1a2: push   rbx
    0x23de1a3: push   rax
    0x23de1a4: mov    r14,rsi
    0x23de1a7: mov    rbx,rdi
    0x23de1aa: mov    rdi,QWORD PTR [rbx]
    0x23de1ad: mov    rsi,QWORD PTR [r14]
    0x23de1b0: call   1f82de0 <bool GameEffects::ComponentID_LessThan<GameCore::Unit::Instance>(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)@plt>
    0x23de1b5: test   al,al
    0x23de1b7: je     23de1c5
    0x23de1b9: mov    eax,DWORD PTR [rbx+0x8]
    0x23de1bc: cmp    eax,DWORD PTR [r14+0x8]
    0x23de1c0: setl   al
    0x23de1c3: jmp    23de1c7
    0x23de1c5: xor    eax,eax
    0x23de1c7: add    rsp,0x8
    0x23de1cb: pop    rbx
    0x23de1cc: pop    r14
    0x23de1ce: ret
    */
    xp2::unimplemented(0x23de1a0);
}

// XP2 pending 0x242f330
GameEffects::UnitGoodyHutReference UnitGoodyHutReference::Create(GameCore::Unit::Instance * unit, GameCore::GoodyHutTypes eAbility) {
    /* XP2 assembly
    0x242f330: sub    rsp,0x18
    0x242f334: mov    eax,esi
    0x242f336: mov    rcx,rdi
    0x242f339: lea    rdi,[rsp+0x8]
    0x242f33e: mov    rsi,rcx
    0x242f341: mov    edx,eax
    0x242f343: call   1ebf930 <GameEffects::UnitGoodyHutReference::UnitGoodyHutReference(GameCore::Unit::Instance*, GameCore::GoodyHutTypes)@plt>
    0x242f348: mov    rax,QWORD PTR [rsp+0x8]
    0x242f34d: mov    edx,DWORD PTR [rsp+0x10]
    0x242f351: add    rsp,0x18
    0x242f355: ret
    */
    xp2::unimplemented(0x242f330);
}

} // namespace xp2::GameEffects
