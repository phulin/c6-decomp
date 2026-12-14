#include "xp2/GameCore/AI/AiTarget.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20e2ed0
AiTarget::AiTarget(const GameCore::AI::AiTarget &) {
    /* XP2 assembly
    0x20e2ed0: push   r14
    0x20e2ed2: push   rbx
    0x20e2ed3: push   rax
    0x20e2ed4: mov    rbx,rsi
    0x20e2ed7: mov    r14,rdi
    0x20e2eda: mov    eax,DWORD PTR [rbx]
    0x20e2edc: mov    DWORD PTR [r14],eax
    0x20e2edf: lea    rdi,[r14+0x4]
    0x20e2ee3: lea    rsi,[rbx+0x4]
    0x20e2ee7: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20e2eec: lea    rdi,[r14+0x10]
    0x20e2ef0: lea    rsi,[rbx+0x10]
    0x20e2ef4: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x20e2ef9: mov    al,BYTE PTR [rbx+0x22]
    0x20e2efc: mov    BYTE PTR [r14+0x22],al
    0x20e2f00: movzx  eax,WORD PTR [rbx+0x20]
    0x20e2f04: mov    WORD PTR [r14+0x20],ax
    0x20e2f09: mov    rax,QWORD PTR [rbx+0x18]
    0x20e2f0d: mov    QWORD PTR [r14+0x18],rax
    0x20e2f11: add    rsp,0x8
    0x20e2f15: pop    rbx
    0x20e2f16: pop    r14
    0x20e2f18: ret
    */
    xp2::unimplemented(0x20e2ed0);
}

// XP2 pending 0x20e30d0
AiTarget::AiTarget(GameCore::AI::AiTarget &&) {
    /* XP2 assembly
    0x20e30d0: push   r14
    0x20e30d2: push   rbx
    0x20e30d3: push   rax
    0x20e30d4: mov    rbx,rsi
    0x20e30d7: mov    r14,rdi
    0x20e30da: mov    eax,DWORD PTR [rbx]
    0x20e30dc: mov    DWORD PTR [r14],eax
    0x20e30df: lea    rdi,[r14+0x4]
    0x20e30e3: lea    rsi,[rbx+0x4]
    0x20e30e7: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20e30ec: lea    rdi,[r14+0x10]
    0x20e30f0: lea    rsi,[rbx+0x10]
    0x20e30f4: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x20e30f9: mov    al,BYTE PTR [rbx+0x22]
    0x20e30fc: mov    BYTE PTR [r14+0x22],al
    0x20e3100: movzx  eax,WORD PTR [rbx+0x20]
    0x20e3104: mov    WORD PTR [r14+0x20],ax
    0x20e3109: mov    rax,QWORD PTR [rbx+0x18]
    0x20e310d: mov    QWORD PTR [r14+0x18],rax
    0x20e3111: add    rsp,0x8
    0x20e3115: pop    rbx
    0x20e3116: pop    r14
    0x20e3118: ret
    */
    xp2::unimplemented(0x20e30d0);
}

// XP2 pending 0x21a86f0
AiTarget::AiTarget() {
    /* XP2 assembly
    0x21a86f0: push   rbx
    0x21a86f1: mov    rbx,rdi
    0x21a86f4: mov    DWORD PTR [rbx],0xffffffff
    0x21a86fa: lea    rdi,[rbx+0x4]
    0x21a86fe: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21a8703: lea    rdi,[rbx+0x10]
    0x21a8707: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x21a870c: mov    WORD PTR [rbx+0x20],0x0
    0x21a8712: mov    QWORD PTR [rbx+0x18],0x0
    0x21a871a: mov    BYTE PTR [rbx+0x22],0x1
    0x21a871e: pop    rbx
    0x21a871f: ret
    */
    xp2::unimplemented(0x21a86f0);
}

} // namespace xp2::GameCore::AI
