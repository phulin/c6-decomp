#include "xp2/GameCore/AI/Planning/UnitPlanningJob.hpp"

namespace xp2::GameCore::AI::Planning {

// XP2 pending 0x21b9ce0
void UnitPlanningJob::Intialize(GameCore::AI::Planning::InstanceArray * planners, GameCore::AI::Planning::PlannerInUseVector * availablePlanners) {
    /* XP2 assembly
    0x21b9ce0: mov    QWORD PTR [rdi+0x28],rsi
    0x21b9ce4: mov    QWORD PTR [rdi+0x30],rdx
    0x21b9ce8: ret
    */
    xp2::unimplemented(0x21b9ce0);
}

// XP2 pending 0x21bc630
UnitPlanningJob::UnitPlanningJob() {
    /* XP2 assembly
    0x21bc630: push   rbx
    0x21bc631: mov    rbx,rdi
    0x21bc634: call   1f4b010 <Platform::Job::Job()@plt>
    0x21bc639: mov    rax,QWORD PTR [rip+0x194fb98]        # 3b0c1d8 <vtable for GameCore::AI::Planning::UnitPlanningJob+0xea110>
    0x21bc640: add    rax,0x10
    0x21bc644: mov    QWORD PTR [rbx],rax
    0x21bc647: xorps  xmm0,xmm0
    0x21bc64a: movups XMMWORD PTR [rbx+0x28],xmm0
    0x21bc64e: pop    rbx
    0x21bc64f: ret
    */
    xp2::unimplemented(0x21bc630);
}

// XP2 pending 0x21bc6c0
UnitPlanningJob::UnitPlanningJob(GameCore::AI::Planning::UnitPlanningJob &&) {
    /* XP2 assembly
    0x21bc6c0: push   r14
    0x21bc6c2: push   rbx
    0x21bc6c3: push   rax
    0x21bc6c4: mov    r14,rsi
    0x21bc6c7: mov    rbx,rdi
    0x21bc6ca: call   1ea7950 <Platform::Job::Job(Platform::Job const&)@plt>
    0x21bc6cf: mov    rax,QWORD PTR [rip+0x194fb02]        # 3b0c1d8 <vtable for GameCore::AI::Planning::UnitPlanningJob+0xea110>
    0x21bc6d6: add    rax,0x10
    0x21bc6da: mov    QWORD PTR [rbx],rax
    0x21bc6dd: movups xmm0,XMMWORD PTR [r14+0x28]
    0x21bc6e2: movups XMMWORD PTR [rbx+0x28],xmm0
    0x21bc6e6: add    rsp,0x8
    0x21bc6ea: pop    rbx
    0x21bc6eb: pop    r14
    0x21bc6ed: ret
    */
    xp2::unimplemented(0x21bc6c0);
}

// XP2 pending 0x21bc6f0
UnitPlanningJob::~UnitPlanningJob() {
    /* XP2 assembly
    0x21bc6f0: push   rbx
    0x21bc6f1: mov    rbx,rdi
    0x21bc6f4: call   1e147b0 <Platform::Job::~Job()@plt>
    0x21bc6f9: mov    rdi,rbx
    0x21bc6fc: pop    rbx
    0x21bc6fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x21bc6f0);
}

// XP2 pending 0x21bc710
void UnitPlanningJob::Execute(const uint32_t nThreadID) {
    /* XP2 assembly
    0x21bc710: push   r15
    0x21bc712: push   r14
    0x21bc714: push   rbx
    0x21bc715: mov    r14,rdi
    0x21bc718: mov    rdi,QWORD PTR [r14+0x30]
    0x21bc71c: call   1f02930 <Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21bc721: test   eax,eax
    0x21bc723: je     21bc76c
    0x21bc725: mov    r15d,eax
    0x21bc728: xor    ebx,ebx
    0x21bc72a: nop    WORD PTR [rax+rax*1+0x0]
    0x21bc730: mov    rdi,QWORD PTR [r14+0x30]
    0x21bc734: mov    rsi,rbx
    0x21bc737: call   1f0d830 <Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x21bc73c: mov    esi,0x1
    0x21bc741: xor    edx,edx
    0x21bc743: mov    rdi,rax
    0x21bc746: call   1e98080 <_InterlockedCompareExchange@plt>
    0x21bc74b: test   eax,eax
    0x21bc74d: jne    21bc763
    0x21bc74f: mov    rdi,QWORD PTR [r14+0x28]
    0x21bc753: mov    rsi,rbx
    0x21bc756: call   1ec57d0 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x21bc75b: mov    rdi,rax
    0x21bc75e: call   1eec400 <GameCore::AI::Planning::Instance::Execute()@plt>
    0x21bc763: add    rbx,0x1
    0x21bc767: cmp    r15,rbx
    0x21bc76a: jne    21bc730
    0x21bc76c: pop    rbx
    0x21bc76d: pop    r14
    0x21bc76f: pop    r15
    0x21bc771: ret
    */
    xp2::unimplemented(0x21bc710);
}

} // namespace xp2::GameCore::AI::Planning
