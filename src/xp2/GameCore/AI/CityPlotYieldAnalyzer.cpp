#include "xp2/GameCore/AI/CityPlotYieldAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bc3b0
void CityPlotYieldAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc3b0: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bc3b7: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bc3c1: ret
    */
    xp2::unimplemented(0x20bc3b0);
}

// XP2 pending 0x20bc3d0
bool CityPlotYieldAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc3d0: push   rbp
    0x20bc3d1: push   r15
    0x20bc3d3: push   r14
    0x20bc3d5: push   r12
    0x20bc3d7: push   rbx
    0x20bc3d8: sub    rsp,0x10
    0x20bc3dc: mov    rbx,rsi
    0x20bc3df: cmp    QWORD PTR [rbx+0x70],0x0
    0x20bc3e4: je     20bc465
    0x20bc3e6: call   1f67cc0 <GameCore::City::CityHexspace::GetNumPlots()@plt>
    0x20bc3eb: mov    r12d,eax
    0x20bc3ee: mov    esi,DWORD PTR [rbx+0xd0]
    0x20bc3f4: cmp    esi,r12d
    0x20bc3f7: jge    20bc465
    0x20bc3f9: lea    r14,[rsp+0x8]
    0x20bc3fe: mov    r15,rsp
    0x20bc401: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bc410: mov    rdi,QWORD PTR [rbx+0x70]
    0x20bc414: lea    eax,[rsi+0x1]
    0x20bc417: mov    DWORD PTR [rbx+0xd0],eax
    0x20bc41d: call   1f0bc30 <GameCore::City::CityHexspace::GetPlotFromCityIndex(GameCore::City::Instance const*, int)@plt>
    0x20bc422: mov    rbp,rax
    0x20bc425: test   rbp,rbp
    0x20bc428: je     20bc45a
    0x20bc42a: mov    rax,QWORD PTR [rbp+0x0]
    0x20bc42e: mov    rdi,rbp
    0x20bc431: call   QWORD PTR [rax+0x38]
    0x20bc434: mov    rdi,r14
    0x20bc437: mov    rsi,rax
    0x20bc43a: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x20bc43f: mov    rsi,QWORD PTR [rbx+0x70]
    0x20bc443: mov    rdi,r15
    0x20bc446: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x20bc44b: mov    rdi,r14
    0x20bc44e: mov    rsi,r15
    0x20bc451: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x20bc456: test   al,al
    0x20bc458: jne    20bc474
    0x20bc45a: mov    esi,DWORD PTR [rbx+0xd0]
    0x20bc460: cmp    esi,r12d
    0x20bc463: jl     20bc410
    0x20bc465: xor    eax,eax
    0x20bc467: add    rsp,0x10
    0x20bc46b: pop    rbx
    0x20bc46c: pop    r12
    0x20bc46e: pop    r14
    0x20bc470: pop    r15
    0x20bc472: pop    rbp
    0x20bc473: ret
    0x20bc474: mov    QWORD PTR [rbx+0x88],rbp
    0x20bc47b: mov    al,0x1
    0x20bc47d: jmp    20bc467
    */
    xp2::unimplemented(0x20bc3d0);
}

// XP2 pending 0x20bc480
void CityPlotYieldAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc480: mov    QWORD PTR [rsi+0x88],0x0
    0x20bc48b: ret
    */
    xp2::unimplemented(0x20bc480);
}

} // namespace xp2::GameCore::AI
