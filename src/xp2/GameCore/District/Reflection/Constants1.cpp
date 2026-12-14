#include "xp2/GameCore/District/Reflection/Constants1.hpp"

namespace xp2::GameCore::District::Reflection {

// XP2 pending 0x2726770
Constants1::Constants1() {
    /* XP2 assembly
    0x2726770: add    rdi,0x4
    0x2726774: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    xp2::unimplemented(0x2726770);
}

// XP2 pending 0x2726b60
Constants1::Constants1(GameCore::District::Reflection::Constants1 &&) {
    /* XP2 assembly
    0x2726b60: push   r14
    0x2726b62: push   rbx
    0x2726b63: push   rax
    0x2726b64: mov    rbx,rsi
    0x2726b67: mov    r14,rdi
    0x2726b6a: mov    eax,DWORD PTR [rbx]
    0x2726b6c: mov    DWORD PTR [r14],eax
    0x2726b6f: lea    rdi,[r14+0x4]
    0x2726b73: lea    rsi,[rbx+0x4]
    0x2726b77: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2726b7c: mov    al,BYTE PTR [rbx+0x10]
    0x2726b7f: mov    BYTE PTR [r14+0x10],al
    0x2726b83: mov    eax,DWORD PTR [rbx+0xc]
    0x2726b86: mov    DWORD PTR [r14+0xc],eax
    0x2726b8a: add    rsp,0x8
    0x2726b8e: pop    rbx
    0x2726b8f: pop    r14
    0x2726b91: ret
    */
    xp2::unimplemented(0x2726b60);
}

// XP2 pending 0x27274f0
Constants1::Constants1(const GameCore::District::Reflection::Constants1 &) {
    /* XP2 assembly
    0x27274f0: push   r14
    0x27274f2: push   rbx
    0x27274f3: push   rax
    0x27274f4: mov    rbx,rsi
    0x27274f7: mov    r14,rdi
    0x27274fa: mov    eax,DWORD PTR [rbx]
    0x27274fc: mov    DWORD PTR [r14],eax
    0x27274ff: lea    rdi,[r14+0x4]
    0x2727503: lea    rsi,[rbx+0x4]
    0x2727507: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x272750c: mov    al,BYTE PTR [rbx+0x10]
    0x272750f: mov    BYTE PTR [r14+0x10],al
    0x2727513: mov    eax,DWORD PTR [rbx+0xc]
    0x2727516: mov    DWORD PTR [r14+0xc],eax
    0x272751a: add    rsp,0x8
    0x272751e: pop    rbx
    0x272751f: pop    r14
    0x2727521: ret
    */
    xp2::unimplemented(0x27274f0);
}

} // namespace xp2::GameCore::District::Reflection
