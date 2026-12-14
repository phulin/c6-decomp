#include "xp2/GameCore/Map/Route/Builder.hpp"

namespace xp2::GameCore::Map::Route {

// XP2 pending 0x2bcd8d0
void Builder::SetRoutePillaged(int iX, int iY, bool bPillaged) {
    /* XP2 assembly
    0x2bcd8d0: push   rbp
    0x2bcd8d1: push   r15
    0x2bcd8d3: push   r14
    0x2bcd8d5: push   rbx
    0x2bcd8d6: push   rax
    0x2bcd8d7: mov    r14d,ecx
    0x2bcd8da: mov    ebp,edx
    0x2bcd8dc: mov    ebx,esi
    0x2bcd8de: mov    r15,rdi
    0x2bcd8e1: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2bcd8e6: mov    rcx,QWORD PTR [rax]
    0x2bcd8e9: mov    rdi,rax
    0x2bcd8ec: mov    esi,ebx
    0x2bcd8ee: mov    edx,ebp
    0x2bcd8f0: call   QWORD PTR [rcx+0x60]
    0x2bcd8f3: mov    rdi,r15
    0x2bcd8f6: mov    rsi,rax
    0x2bcd8f9: mov    edx,r14d
    0x2bcd8fc: add    rsp,0x8
    0x2bcd900: pop    rbx
    0x2bcd901: pop    r14
    0x2bcd903: pop    r15
    0x2bcd905: pop    rbp
    0x2bcd906: jmp    1ee9fc0 <GameCore::Map::Route::Builder::SetRoutePillaged(GameCore::Map::Plot::Instance*, bool)@plt>
    */
    xp2::unimplemented(0x2bcd8d0);
}

// XP2 pending 0x2bce230
bool Builder::RestoreVisualState() {
    /* XP2 assembly
    0x2bce230: push   rbp
    0x2bce231: push   r14
    0x2bce233: push   rbx
    0x2bce234: mov    r14,rdi
    0x2bce237: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2bce23c: mov    rbx,rax
    0x2bce23f: mov    rdi,rbx
    0x2bce242: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2bce247: test   eax,eax
    0x2bce249: jle    2bce277
    0x2bce24b: xor    ebp,ebp
    0x2bce24d: nop    DWORD PTR [rax]
    0x2bce250: mov    rax,QWORD PTR [rbx]
    0x2bce253: mov    rdi,rbx
    0x2bce256: mov    esi,ebp
    0x2bce258: call   QWORD PTR [rax+0x58]
    0x2bce25b: xor    edx,edx
    0x2bce25d: mov    rdi,r14
    0x2bce260: mov    rsi,rax
    0x2bce263: call   1ee59e0 <GameCore::Map::Route::Builder::RestoreVisualState(GameCore::Map::Plot::Instance const*, bool)@plt>
    0x2bce268: add    ebp,0x1
    0x2bce26b: mov    rdi,rbx
    0x2bce26e: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2bce273: cmp    ebp,eax
    0x2bce275: jl     2bce250
    0x2bce277: mov    al,0x1
    0x2bce279: pop    rbx
    0x2bce27a: pop    r14
    0x2bce27c: pop    rbp
    0x2bce27d: ret
    */
    xp2::unimplemented(0x2bce230);
}

} // namespace xp2::GameCore::Map::Route
