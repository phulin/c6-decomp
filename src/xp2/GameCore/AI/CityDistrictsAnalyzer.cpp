#include "xp2/GameCore/AI/CityDistrictsAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bc2b0
void CityDistrictsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc2b0: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bc2b7: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bc2c1: ret
    */
    xp2::unimplemented(0x20bc2b0);
}

// XP2 pending 0x20bc2d0
bool CityDistrictsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc2d0: push   rbp
    0x20bc2d1: push   r14
    0x20bc2d3: push   rbx
    0x20bc2d4: mov    rbx,rsi
    0x20bc2d7: mov    rdi,QWORD PTR [rbx+0x70]
    0x20bc2db: test   rdi,rdi
    0x20bc2de: je     20bc373
    0x20bc2e4: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20bc2e9: xor    r14d,r14d
    0x20bc2ec: xor    esi,esi
    0x20bc2ee: xor    edx,edx
    0x20bc2f0: xor    ecx,ecx
    0x20bc2f2: xor    r8d,r8d
    0x20bc2f5: xor    r9d,r9d
    0x20bc2f8: mov    rdi,rax
    0x20bc2fb: call   1fb89f0 <GameCore::City::Districts::GetNumDistricts(bool, bool, bool, bool, bool) const@plt>
    0x20bc300: mov    ebp,eax
    0x20bc302: cmp    DWORD PTR [rbx+0xd0],ebp
    0x20bc308: jge    20bc376
    0x20bc30a: nop    WORD PTR [rax+rax*1+0x0]
    0x20bc310: mov    rdi,QWORD PTR [rbx+0x70]
    0x20bc314: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20bc319: mov    esi,DWORD PTR [rbx+0xd0]
    0x20bc31f: lea    ecx,[rsi+0x1]
    0x20bc322: mov    DWORD PTR [rbx+0xd0],ecx
    0x20bc328: mov    rdi,rax
    0x20bc32b: call   1e74c80 <GameCore::City::Districts::GetDistrictByIndex(unsigned int) const@plt>
    0x20bc330: mov    QWORD PTR [rbx+0x78],rax
    0x20bc334: test   rax,rax
    0x20bc337: je     20bc360
    0x20bc339: mov    rdi,rax
    0x20bc33c: call   1fa72e0 <GameCore::District::Instance::GetPlot() const@plt>
    0x20bc341: mov    QWORD PTR [rbx+0x88],rax
    0x20bc348: cmp    QWORD PTR [rbx+0x78],0x0
    0x20bc34d: jne    20bc37e
    0x20bc34f: cmp    DWORD PTR [rbx+0xd0],ebp
    0x20bc355: jl     20bc310
    0x20bc357: jmp    20bc373
    0x20bc359: nop    DWORD PTR [rax+0x0]
    0x20bc360: mov    QWORD PTR [rbx+0x88],0x0
    0x20bc36b: cmp    DWORD PTR [rbx+0xd0],ebp
    0x20bc371: jl     20bc310
    0x20bc373: xor    r14d,r14d
    0x20bc376: mov    eax,r14d
    0x20bc379: pop    rbx
    0x20bc37a: pop    r14
    0x20bc37c: pop    rbp
    0x20bc37d: ret
    0x20bc37e: mov    r14b,0x1
    0x20bc381: jmp    20bc376
    */
    xp2::unimplemented(0x20bc2d0);
}

// XP2 pending 0x20bc390
void CityDistrictsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc390: mov    QWORD PTR [rsi+0x78],0x0
    0x20bc398: mov    QWORD PTR [rsi+0x88],0x0
    0x20bc3a3: ret
    */
    xp2::unimplemented(0x20bc390);
}

} // namespace xp2::GameCore::AI
