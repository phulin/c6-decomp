#include "xp2/GameCore/Map/Improvement/Builder.hpp"

namespace xp2::GameCore::Map::Improvement {

// XP2 pending 0x2a39530
void Builder::SetImprovementPillaged(int iX, int iY, bool bPillaged, GameCore::PlayerTypes ePillagingPlayer) {
    /* XP2 assembly
    0x2a39530: push   rbp
    0x2a39531: push   r15
    0x2a39533: push   r14
    0x2a39535: push   rbx
    0x2a39536: push   rax
    0x2a39537: mov    r14d,r8d
    0x2a3953a: mov    r15d,ecx
    0x2a3953d: mov    ebx,edx
    0x2a3953f: mov    ebp,esi
    0x2a39541: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2a39546: mov    rcx,QWORD PTR [rax]
    0x2a39549: mov    rdi,rax
    0x2a3954c: mov    esi,ebp
    0x2a3954e: mov    edx,ebx
    0x2a39550: call   QWORD PTR [rcx+0x60]
    0x2a39553: mov    rsi,rax
    0x2a39556: mov    edx,r15d
    0x2a39559: mov    ecx,r14d
    0x2a3955c: add    rsp,0x8
    0x2a39560: pop    rbx
    0x2a39561: pop    r14
    0x2a39563: pop    r15
    0x2a39565: pop    rbp
    0x2a39566: jmp    1e1c4e0 <GameCore::Map::Improvement::Builder::SetImprovementPillaged(GameCore::Map::Plot::Instance*, bool, GameCore::PlayerTypes)@plt>
    */
    xp2::unimplemented(0x2a39530);
}

// XP2 pending 0x2a3d000
int Builder::GetNumImprovements(GameCore::ImprovementTypes eImprovement, GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const {
    /* XP2 assembly
    0x2a3d000: push   rbp
    0x2a3d001: push   r15
    0x2a3d003: push   r14
    0x2a3d005: push   r13
    0x2a3d007: push   r12
    0x2a3d009: push   rbx
    0x2a3d00a: push   rax
    0x2a3d00b: mov    r15d,ecx
    0x2a3d00e: mov    r13d,edx
    0x2a3d011: mov    DWORD PTR [rsp+0x4],esi
    0x2a3d015: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2a3d01a: mov    rbx,rax
    0x2a3d01d: mov    rdi,rbx
    0x2a3d020: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2a3d025: xor    r12d,r12d
    0x2a3d028: test   eax,eax
    0x2a3d02a: jle    2a3d091
    0x2a3d02c: xor    ebp,ebp
    0x2a3d02e: xchg   ax,ax
    0x2a3d030: mov    rax,QWORD PTR [rbx]
    0x2a3d033: mov    rdi,rbx
    0x2a3d036: mov    esi,ebp
    0x2a3d038: call   QWORD PTR [rax+0x58]
    0x2a3d03b: mov    r14,rax
    0x2a3d03e: cmp    r13d,0xffffffff
    0x2a3d042: je     2a3d051
    0x2a3d044: mov    rdi,r14
    0x2a3d047: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2a3d04c: cmp    eax,r13d
    0x2a3d04f: jne    2a3d082
    0x2a3d051: cmp    r15d,0xffffffff
    0x2a3d055: je     2a3d06e
    0x2a3d057: mov    rdi,r14
    0x2a3d05a: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2a3d05f: mov    edi,r13d
    0x2a3d062: mov    esi,eax
    0x2a3d064: call   1fb8520 <GameCore::Map::Resource::Manager::GetVisibleResource(GameCore::PlayerTypes, GameCore::ResourceTypes)@plt>
    0x2a3d069: cmp    eax,r15d
    0x2a3d06c: jne    2a3d082
    0x2a3d06e: mov    rdi,r14
    0x2a3d071: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2a3d076: xor    ecx,ecx
    0x2a3d078: cmp    eax,DWORD PTR [rsp+0x4]
    0x2a3d07c: sete   cl
    0x2a3d07f: add    r12d,ecx
    0x2a3d082: add    ebp,0x1
    0x2a3d085: mov    rdi,rbx
    0x2a3d088: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2a3d08d: cmp    ebp,eax
    0x2a3d08f: jl     2a3d030
    0x2a3d091: mov    eax,r12d
    0x2a3d094: add    rsp,0x8
    0x2a3d098: pop    rbx
    0x2a3d099: pop    r12
    0x2a3d09b: pop    r13
    0x2a3d09d: pop    r14
    0x2a3d09f: pop    r15
    0x2a3d0a1: pop    rbp
    0x2a3d0a2: ret
    */
    xp2::unimplemented(0x2a3d000);
}

// XP2 pending 0x2a3d100
bool Builder::RestoreVisualState() {
    /* XP2 assembly
    0x2a3d100: push   rbp
    0x2a3d101: push   rbx
    0x2a3d102: push   rax
    0x2a3d103: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2a3d108: mov    rbx,rax
    0x2a3d10b: mov    rdi,rbx
    0x2a3d10e: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2a3d113: test   eax,eax
    0x2a3d115: jle    2a3d142
    0x2a3d117: xor    ebp,ebp
    0x2a3d119: nop    DWORD PTR [rax+0x0]
    0x2a3d120: mov    rax,QWORD PTR [rbx]
    0x2a3d123: mov    rdi,rbx
    0x2a3d126: mov    esi,ebp
    0x2a3d128: call   QWORD PTR [rax+0x58]
    0x2a3d12b: mov    rsi,rax
    0x2a3d12e: call   1eda000 <GameCore::Map::Improvement::Builder::RestoreVisualState(GameCore::Map::Plot::Instance const*)@plt>
    0x2a3d133: add    ebp,0x1
    0x2a3d136: mov    rdi,rbx
    0x2a3d139: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2a3d13e: cmp    ebp,eax
    0x2a3d140: jl     2a3d120
    0x2a3d142: mov    al,0x1
    0x2a3d144: add    rsp,0x8
    0x2a3d148: pop    rbx
    0x2a3d149: pop    rbp
    0x2a3d14a: ret
    */
    xp2::unimplemented(0x2a3d100);
}

} // namespace xp2::GameCore::Map::Improvement
