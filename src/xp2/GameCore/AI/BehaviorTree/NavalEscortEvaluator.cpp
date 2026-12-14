#include "xp2/GameCore/AI/BehaviorTree/NavalEscortEvaluator.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x2702db0
NavalEscortEvaluator::NavalEscortEvaluator(unsigned int numNeeded, const GameCore::PlotCoord & center, int range) {
    /* XP2 assembly
    0x2702db0: push   rbp
    0x2702db1: push   r15
    0x2702db3: push   r14
    0x2702db5: push   rbx
    0x2702db6: push   rax
    0x2702db7: mov    r14d,ecx
    0x2702dba: mov    r15,rdx
    0x2702dbd: mov    ebp,esi
    0x2702dbf: mov    rbx,rdi
    0x2702dc2: call   1dfe380 <GameCore::AI::Control::UnitEvaluator::UnitEvaluator()@plt>
    0x2702dc7: mov    rax,QWORD PTR [rip+0x141a502]        # 3b1d2d0 <vtable for GameCore::AI::BehaviorTree::NavalEscortEvaluator+0x68c28>
    0x2702dce: add    rax,0x10
    0x2702dd2: mov    QWORD PTR [rbx],rax
    0x2702dd5: mov    DWORD PTR [rbx+0x8],ebp
    0x2702dd8: lea    rdi,[rbx+0xc]
    0x2702ddc: mov    rsi,r15
    0x2702ddf: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2702de4: mov    DWORD PTR [rbx+0x14],r14d
    0x2702de8: add    rsp,0x8
    0x2702dec: pop    rbx
    0x2702ded: pop    r14
    0x2702def: pop    r15
    0x2702df1: pop    rbp
    0x2702df2: ret
    */
    xp2::unimplemented(0x2702db0);
}

// XP2 pending 0x2702f30
bool NavalEscortEvaluator::ChooseUnitsFrom(xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & availableUnits) {
    /* XP2 assembly
    0x2702f30: push   rbp
    0x2702f31: push   r15
    0x2702f33: push   r14
    0x2702f35: push   r13
    0x2702f37: push   r12
    0x2702f39: push   rbx
    0x2702f3a: sub    rsp,0x38
    0x2702f3e: mov    r12,rsi
    0x2702f41: mov    r14,rdi
    0x2702f44: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2702f49: mov    QWORD PTR [rsp+0x18],rax
    0x2702f4e: lea    rbx,[rsp+0x20]
    0x2702f53: mov    rdi,rbx
    0x2702f56: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2702f5b: mov    rdi,r12
    0x2702f5e: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2702f63: mov    esi,eax
    0x2702f65: mov    rdi,rbx
    0x2702f68: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2702f6d: mov    rdi,r12
    0x2702f70: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2702f75: mov    rbx,rax
    0x2702f78: mov    rdi,r12
    0x2702f7b: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2702f80: mov    r13,rax
    0x2702f83: cmp    rbx,r13
    0x2702f86: je     270303d
    0x2702f8c: lea    rax,[r14+0xc]
    0x2702f90: mov    QWORD PTR [rsp+0x10],rax
    0x2702f95: xor    r15d,r15d
    0x2702f98: nop    DWORD PTR [rax+rax*1+0x0]
    0x2702fa0: mov    rdi,QWORD PTR [rbx]
    0x2702fa3: mov    QWORD PTR [rsp+0x8],rdi
    0x2702fa8: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2702fad: test   eax,eax
    0x2702faf: jne    2703030
    0x2702fb1: mov    rdi,QWORD PTR [rsp+0x8]
    0x2702fb6: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2702fbb: mov    rdi,rax
    0x2702fbe: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x2702fc3: cmp    eax,0x1
    0x2702fc6: jne    2703030
    0x2702fc8: mov    rdi,QWORD PTR [rsp+0x8]
    0x2702fcd: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x2702fd2: cmp    eax,0x3
    0x2702fd5: jne    2703030
    0x2702fd7: mov    rdi,QWORD PTR [rsp+0x8]
    0x2702fdc: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2702fe1: mov    rdi,QWORD PTR [rsp+0x18]
    0x2702fe6: mov    rsi,rax
    0x2702fe9: mov    rdx,QWORD PTR [rsp+0x10]
    0x2702fee: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2702ff3: mov    ebp,eax
    0x2702ff5: mov    eax,DWORD PTR [r14+0x14]
    0x2702ff9: test   eax,eax
    0x2702ffb: js     2703001
    0x2702ffd: cmp    ebp,eax
    0x2702fff: jge    2703030
    0x2703001: lea    rdi,[rsp+0x20]
    0x2703006: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270300b: cmp    ebp,r15d
    0x270300e: jl     2703016
    0x2703010: cmp    eax,DWORD PTR [r14+0x8]
    0x2703014: jae    2703030
    0x2703016: lea    rdi,[rsp+0x20]
    0x270301b: lea    rsi,[rsp+0x8]
    0x2703020: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x2703025: cmp    ebp,r15d
    0x2703028: cmovge r15d,ebp
    0x270302c: nop    DWORD PTR [rax+0x0]
    0x2703030: add    rbx,0x8
    0x2703034: cmp    r13,rbx
    0x2703037: jne    2702fa0
    0x270303d: lea    rbx,[rsp+0x20]
    0x2703042: mov    rdi,rbx
    0x2703045: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270304a: mov    rdi,r12
    0x270304d: mov    rsi,rbx
    0x2703050: call   1fb5450 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2703055: mov    rdi,r12
    0x2703058: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270305d: test   eax,eax
    0x270305f: setne  bl
    0x2703062: lea    rdi,[rsp+0x20]
    0x2703067: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270306c: mov    eax,ebx
    0x270306e: add    rsp,0x38
    0x2703072: pop    rbx
    0x2703073: pop    r12
    0x2703075: pop    r13
    0x2703077: pop    r14
    0x2703079: pop    r15
    0x270307b: pop    rbp
    0x270307c: ret
    0x270307d: jmp    2703083
    0x270307f: jmp    2703083
    0x2703081: jmp    2703083
    0x2703083: mov    rbx,rax
    0x2703086: lea    rdi,[rsp+0x20]
    0x270308b: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2703090: mov    rdi,rbx
    0x2703093: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2702f30);
}

} // namespace xp2::GameCore::AI::BehaviorTree
