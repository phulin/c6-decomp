#include "xp2/GameEffects/PlotGoodyHutReference.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x23de1d0
PlotGoodyHutReference::PlotGoodyHutReference() {
    /* XP2 assembly
    0x23de1d0: mov    QWORD PTR [rdi],0x0
    0x23de1d7: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x23de1de: ret
    */
    xp2::unimplemented(0x23de1d0);
}

// XP2 pending 0x23de1e0
PlotGoodyHutReference::PlotGoodyHutReference(const GameCore::Map::Plot::Instance * plot, GameCore::GoodyHutTypes goody) {
    /* XP2 assembly
    0x23de1e0: mov    QWORD PTR [rdi],rsi
    0x23de1e3: mov    DWORD PTR [rdi+0x8],edx
    0x23de1e6: ret
    */
    xp2::unimplemented(0x23de1e0);
}

// XP2 pending 0x23de1f0
bool PlotGoodyHutReference::operator==(const GameEffects::PlotGoodyHutReference & other) const {
    /* XP2 assembly
    0x23de1f0: mov    rax,QWORD PTR [rsi]
    0x23de1f3: cmp    rax,QWORD PTR [rdi]
    0x23de1f6: je     23de1fb
    0x23de1f8: xor    eax,eax
    0x23de1fa: ret
    0x23de1fb: mov    eax,DWORD PTR [rsi+0x8]
    0x23de1fe: cmp    eax,DWORD PTR [rdi+0x8]
    0x23de201: sete   al
    0x23de204: ret
    */
    xp2::unimplemented(0x23de1f0);
}

// XP2 pending 0x23de210
bool PlotGoodyHutReference::operator<(const GameEffects::PlotGoodyHutReference & other) const {
    /* XP2 assembly
    0x23de210: push   r14
    0x23de212: push   rbx
    0x23de213: push   rax
    0x23de214: mov    r14,rsi
    0x23de217: mov    rbx,rdi
    0x23de21a: mov    rdi,QWORD PTR [rbx]
    0x23de21d: mov    rsi,QWORD PTR [r14]
    0x23de220: call   1e4f140 <bool GameEffects::Index_LessThan<GameCore::Map::Plot::Instance>(GameCore::Map::Plot::Instance const*, GameCore::Map::Plot::Instance const*)@plt>
    0x23de225: test   al,al
    0x23de227: je     23de235
    0x23de229: mov    eax,DWORD PTR [rbx+0x8]
    0x23de22c: cmp    eax,DWORD PTR [r14+0x8]
    0x23de230: setl   al
    0x23de233: jmp    23de237
    0x23de235: xor    eax,eax
    0x23de237: add    rsp,0x8
    0x23de23b: pop    rbx
    0x23de23c: pop    r14
    0x23de23e: ret
    */
    xp2::unimplemented(0x23de210);
}

// XP2 pending 0x242f410
GameEffects::PlotGoodyHutReference PlotGoodyHutReference::Create(const GameCore::Map::Plot::Instance * plot, GameCore::GoodyHutTypes eAbility) {
    /* XP2 assembly
    0x242f410: sub    rsp,0x18
    0x242f414: mov    eax,esi
    0x242f416: mov    rcx,rdi
    0x242f419: lea    rdi,[rsp+0x8]
    0x242f41e: mov    rsi,rcx
    0x242f421: mov    edx,eax
    0x242f423: call   1f82070 <GameEffects::PlotGoodyHutReference::PlotGoodyHutReference(GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes)@plt>
    0x242f428: mov    rax,QWORD PTR [rsp+0x8]
    0x242f42d: mov    edx,DWORD PTR [rsp+0x10]
    0x242f431: add    rsp,0x18
    0x242f435: ret
    */
    xp2::unimplemented(0x242f410);
}

} // namespace xp2::GameEffects
