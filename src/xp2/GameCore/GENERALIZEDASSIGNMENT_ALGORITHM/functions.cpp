#include "xp2/GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/functions.hpp"

namespace xp2::GameCore::GENERALIZEDASSIGNMENT_ALGORITHM {

// XP2 pending 0x2d48310
xp2::Type<"GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector"> generalized_assignment(unsigned int N, unsigned int M, xp2::Type<"GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::SetupFunction"> setup, xp2::Type<"GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::ProfitFunction"> profit, xp2::Type<"GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::LookupFunction"> weight, xp2::Type<"GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::CapacityFunction"> capacity, xp2::Type<"GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::AssignFunction"> assign, xp2::Type<"GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::KnapsackFunction"> singleKnapsack, unsigned int maxPasses) {
    /* XP2 assembly
    0x2d48310: push   rbp
    0x2d48311: push   r15
    0x2d48313: push   r14
    0x2d48315: push   r13
    0x2d48317: push   r12
    0x2d48319: push   rbx
    0x2d4831a: sub    rsp,0xe8
    0x2d48321: mov    QWORD PTR [rsp+0x80],r9
    0x2d48329: mov    QWORD PTR [rsp+0x10],r8
    0x2d4832e: mov    rbp,rcx
    0x2d48331: mov    r15d,edx
    0x2d48334: mov    ebx,esi
    0x2d48336: mov    r12,rdi
    0x2d48339: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2d4833e: mov    DWORD PTR [rsp+0x60],0xffffffff
    0x2d48346: lea    rdx,[rsp+0x60]
    0x2d4834b: mov    rdi,r12
    0x2d4834e: mov    DWORD PTR [rsp+0x4],ebx
    0x2d48352: mov    esi,ebx
    0x2d48354: call   1f5bff0 <eastl::vector<int, eastl::allocator>::assign(unsigned int, int const&)@plt>
    0x2d48359: lea    rdi,[rsp+0x60]
    0x2d4835e: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2d48363: mov    DWORD PTR [rsp+0x40],0x0
    0x2d4836b: lea    rdi,[rsp+0x60]
    0x2d48370: lea    rdx,[rsp+0x40]
    0x2d48375: mov    esi,DWORD PTR [rsp+0x4]
    0x2d48379: call   1f5bff0 <eastl::vector<int, eastl::allocator>::assign(unsigned int, int const&)@plt>
    0x2d4837e: lea    rdi,[rsp+0x40]
    0x2d48383: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2d48388: mov    DWORD PTR [rsp+0x20],0x0
    0x2d48390: lea    rdi,[rsp+0x40]
    0x2d48395: lea    rdx,[rsp+0x20]
    0x2d4839a: mov    esi,DWORD PTR [rsp+0x4]
    0x2d4839e: call   1f5bff0 <eastl::vector<int, eastl::allocator>::assign(unsigned int, int const&)@plt>
    0x2d483a3: lea    rdi,[rsp+0x20]
    0x2d483a8: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2d483ad: mov    DWORD PTR [rsp+0x88],0x0
    0x2d483b8: lea    rdi,[rsp+0x20]
    0x2d483bd: lea    rdx,[rsp+0x88]
    0x2d483c5: mov    esi,r15d
    0x2d483c8: call   1f5bff0 <eastl::vector<int, eastl::allocator>::assign(unsigned int, int const&)@plt>
    0x2d483cd: mov    rdi,rbp
    0x2d483d0: mov    rsi,r12
    0x2d483d3: call   1e00040 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::operator()(eastl::vector<int, eastl::allocator>&) const@plt>
    0x2d483d8: test   r15d,r15d
    0x2d483db: je     2d48410
    0x2d483dd: mov    r14,QWORD PTR [rsp+0x120]
    0x2d483e5: xor    ebx,ebx
    0x2d483e7: lea    r13,[rsp+0x20]
    0x2d483ec: nop    DWORD PTR [rax+0x0]
    0x2d483f0: mov    rdi,r14
    0x2d483f3: mov    esi,ebx
    0x2d483f5: call   1f400b0 <std::__1::function<unsigned int (unsigned int)>::operator()(unsigned int) const@plt>
    0x2d483fa: mov    ebp,eax
    0x2d483fc: mov    rdi,r13
    0x2d483ff: mov    esi,ebx
    0x2d48401: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2d48406: mov    DWORD PTR [rax],ebp
    0x2d48408: add    ebx,0x1
    0x2d4840b: cmp    ebx,r15d
    0x2d4840e: jb     2d483f0
    0x2d48410: mov    eax,DWORD PTR [rsp+0x138]
    0x2d48417: test   eax,eax
    0x2d48419: je     2d486bb
    0x2d4841f: mov    r13b,0x1
    0x2d48422: mov    DWORD PTR [rsp+0xc],0x0
    0x2d4842a: xor    ecx,ecx
    0x2d4842c: test   r13b,0x1
    0x2d48430: je     2d48438
    0x2d48432: mov    r13d,0x0
    0x2d48438: je     2d486b0
    0x2d4843e: test   r15d,r15d
    0x2d48441: je     2d486b0
    0x2d48447: xor    r14d,r14d
    0x2d4844a: xor    r13d,r13d
    0x2d4844d: mov    DWORD PTR [rsp+0x1c],ecx
    0x2d48451: mov    DWORD PTR [rsp+0x8],r13d
    0x2d48456: cmp    DWORD PTR [rsp+0x4],0x0
    0x2d4845b: je     2d48532
    0x2d48461: xor    r13d,r13d
    0x2d48464: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d48470: mov    rdi,r12
    0x2d48473: mov    esi,r13d
    0x2d48476: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2d4847b: cmp    DWORD PTR [rax],0xffffffff
    0x2d4847e: je     2d48490
    0x2d48480: mov    rdi,r12
    0x2d48483: mov    esi,r13d
    0x2d48486: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2d4848b: cmp    DWORD PTR [rax],r14d
    0x2d4848e: jne    2d484b0
    0x2d48490: mov    ecx,0xffffffff
    0x2d48495: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d4849a: mov    esi,r13d
    0x2d4849d: mov    edx,r14d
    0x2d484a0: call   1f9bd50 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::operator()(unsigned int, unsigned int, int) const@plt>
    0x2d484a5: mov    ebp,eax
    0x2d484a7: jmp    2d484f0
    0x2d484a9: nop    DWORD PTR [rax+0x0]
    0x2d484b0: mov    rdi,r12
    0x2d484b3: mov    esi,r13d
    0x2d484b6: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2d484bb: mov    ecx,DWORD PTR [rax]
    0x2d484bd: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d484c2: mov    esi,r13d
    0x2d484c5: mov    edx,r14d
    0x2d484c8: call   1f9bd50 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::operator()(unsigned int, unsigned int, int) const@plt>
    0x2d484cd: mov    ebp,eax
    0x2d484cf: mov    rdi,r12
    0x2d484d2: mov    esi,r13d
    0x2d484d5: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2d484da: mov    edx,DWORD PTR [rax]
    0x2d484dc: mov    ecx,0xffffffff
    0x2d484e1: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d484e6: mov    esi,r13d
    0x2d484e9: call   1f9bd50 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::operator()(unsigned int, unsigned int, int) const@plt>
    0x2d484ee: sub    ebp,eax
    0x2d484f0: lea    rdi,[rsp+0x60]
    0x2d484f5: mov    esi,r13d
    0x2d484f8: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2d484fd: mov    DWORD PTR [rax],ebp
    0x2d484ff: mov    rdi,QWORD PTR [rsp+0x80]
    0x2d48507: mov    esi,r13d
    0x2d4850a: mov    edx,r14d
    0x2d4850d: call   1f3b6e0 <std::__1::function<unsigned int (unsigned int, unsigned int)>::operator()(unsigned int, unsigned int) const@plt>
    0x2d48512: mov    ebx,eax
    0x2d48514: lea    rdi,[rsp+0x40]
    0x2d48519: mov    esi,r13d
    0x2d4851c: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2d48521: mov    DWORD PTR [rax],ebx
    0x2d48523: add    r13d,0x1
    0x2d48527: cmp    r13d,DWORD PTR [rsp+0x4]
    0x2d4852c: jb     2d48470
    0x2d48532: lea    rbx,[rsp+0xc8]
    0x2d4853a: mov    rdi,rbx
    0x2d4853d: lea    rsi,[rsp+0x40]
    0x2d48542: call   1ed5530 <eastl::vector<int, eastl::allocator>::vector(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2d48547: lea    rbp,[rsp+0xa8]
    0x2d4854f: mov    rdi,rbp
    0x2d48552: lea    rsi,[rsp+0x60]
    0x2d48557: call   1ed5530 <eastl::vector<int, eastl::allocator>::vector(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2d4855c: lea    rdi,[rsp+0x20]
    0x2d48561: mov    esi,r14d
    0x2d48564: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2d48569: mov    r8d,DWORD PTR [rax]
    0x2d4856c: lea    r13,[rsp+0x88]
    0x2d48574: mov    rdi,r13
    0x2d48577: mov    rsi,QWORD PTR [rsp+0x130]
    0x2d4857f: mov    rdx,rbx
    0x2d48582: mov    rcx,rbp
    0x2d48585: call   1f21c00 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::operator()(eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int) const@plt>
    0x2d4858a: mov    rdi,rbp
    0x2d4858d: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d48592: mov    rdi,rbx
    0x2d48595: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d4859a: mov    rdi,r13
    0x2d4859d: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2d485a2: mov    ebx,eax
    0x2d485a4: mov    rdi,r12
    0x2d485a7: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2d485ac: cmp    ebx,eax
    0x2d485ae: jne    2d48671
    0x2d485b4: mov    rdi,r13
    0x2d485b7: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2d485bc: mov    bpl,0x1
    0x2d485bf: test   eax,eax
    0x2d485c1: mov    rbx,r13
    0x2d485c4: je     2d4867c
    0x2d485ca: xor    ebp,ebp
    0x2d485cc: mov    r13d,DWORD PTR [rsp+0x8]
    0x2d485d1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d485e0: mov    rdi,rbx
    0x2d485e3: mov    esi,ebp
    0x2d485e5: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2d485ea: cmp    DWORD PTR [rax],0x0
    0x2d485ed: je     2d48659
    0x2d485ef: mov    rdi,r12
    0x2d485f2: mov    esi,ebp
    0x2d485f4: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2d485f9: cmp    DWORD PTR [rax],r14d
    0x2d485fc: je     2d48659
    0x2d485fe: mov    rdi,r12
    0x2d48601: mov    esi,ebp
    0x2d48603: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2d48608: mov    rdi,rbx
    0x2d4860b: mov    ebx,DWORD PTR [rax]
    0x2d4860d: mov    esi,ebp
    0x2d4860f: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2d48614: mov    r8d,DWORD PTR [rax]
    0x2d48617: mov    rdi,QWORD PTR [rsp+0x128]
    0x2d4861f: mov    esi,ebp
    0x2d48621: mov    edx,r14d
    0x2d48624: mov    ecx,ebx
    0x2d48626: call   1e6c620 <std::__1::function<int (unsigned int, int, int, int)>::operator()(unsigned int, int, int, int) const@plt>
    0x2d4862b: mov    ebx,eax
    0x2d4862d: mov    rdi,r12
    0x2d48630: mov    esi,ebp
    0x2d48632: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2d48637: mov    DWORD PTR [rax],r14d
    0x2d4863a: mov    r13b,0x1
    0x2d4863d: test   ebx,ebx
    0x2d4863f: js     2d48651
    0x2d48641: mov    rdi,r12
    0x2d48644: mov    esi,ebx
    0x2d48646: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2d4864b: mov    DWORD PTR [rax],0xffffffff
    0x2d48651: lea    rbx,[rsp+0x88]
    0x2d48659: add    ebp,0x1
    0x2d4865c: mov    rdi,rbx
    0x2d4865f: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2d48664: cmp    ebp,eax
    0x2d48666: jb     2d485e0
    0x2d4866c: mov    bpl,0x1
    0x2d4866f: jmp    2d48681
    0x2d48671: mov    al,0x1
    0x2d48673: mov    DWORD PTR [rsp+0xc],eax
    0x2d48677: xor    ebp,ebp
    0x2d48679: mov    rbx,r13
    0x2d4867c: mov    r13d,DWORD PTR [rsp+0x8]
    0x2d48681: mov    rdi,rbx
    0x2d48684: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d48689: test   bpl,bpl
    0x2d4868c: je     2d486ee
    0x2d4868e: add    r14d,0x1
    0x2d48692: cmp    r14d,r15d
    0x2d48695: mov    eax,DWORD PTR [rsp+0x138]
    0x2d4869c: mov    ecx,DWORD PTR [rsp+0x1c]
    0x2d486a0: jb     2d48451
    0x2d486a6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2d486b0: add    ecx,0x1
    0x2d486b3: cmp    ecx,eax
    0x2d486b5: jb     2d4842c
    0x2d486bb: lea    rdi,[rsp+0x20]
    0x2d486c0: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d486c5: lea    rdi,[rsp+0x40]
    0x2d486ca: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d486cf: lea    rdi,[rsp+0x60]
    0x2d486d4: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d486d9: mov    rax,r12
    0x2d486dc: add    rsp,0xe8
    0x2d486e3: pop    rbx
    0x2d486e4: pop    r12
    0x2d486e6: pop    r13
    0x2d486e8: pop    r14
    0x2d486ea: pop    r15
    0x2d486ec: pop    rbp
    0x2d486ed: ret
    0x2d486ee: lea    rdi,[rsp+0x20]
    0x2d486f3: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d486f8: lea    rdi,[rsp+0x40]
    0x2d486fd: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d48702: lea    rdi,[rsp+0x60]
    0x2d48707: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d4870c: test   BYTE PTR [rsp+0xc],0x1
    0x2d48711: jne    2d486d9
    0x2d48713: mov    rdi,r12
    0x2d48716: jmp    2d486d4
    0x2d48718: jmp    2d48771
    0x2d4871a: jmp    2d48771
    0x2d4871c: mov    rbp,rax
    0x2d4871f: jmp    2d4877e
    0x2d48721: mov    rbp,rax
    0x2d48724: jmp    2d4877e
    0x2d48726: mov    rbp,rax
    0x2d48729: jmp    2d48788
    0x2d4872b: mov    rbp,rax
    0x2d4872e: jmp    2d48788
    0x2d48730: jmp    2d48732
    0x2d48732: mov    rbp,rax
    0x2d48735: jmp    2d48792
    0x2d48737: mov    rbp,rax
    0x2d4873a: lea    rdi,[rsp+0xa8]
    0x2d48742: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d48747: jmp    2d4874c
    0x2d48749: mov    rbp,rax
    0x2d4874c: lea    rdi,[rsp+0xc8]
    0x2d48754: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d48759: jmp    2d48774
    0x2d4875b: jmp    2d48771
    0x2d4875d: mov    rbp,rax
    0x2d48760: lea    rdi,[rsp+0x88]
    0x2d48768: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d4876d: jmp    2d48774
    0x2d4876f: jmp    2d48771
    0x2d48771: mov    rbp,rax
    0x2d48774: lea    rdi,[rsp+0x20]
    0x2d48779: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d4877e: lea    rdi,[rsp+0x40]
    0x2d48783: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d48788: lea    rdi,[rsp+0x60]
    0x2d4878d: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d48792: mov    rdi,r12
    0x2d48795: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d4879a: mov    rdi,rbp
    0x2d4879d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d48310);
}

} // namespace xp2::GameCore::GENERALIZEDASSIGNMENT_ALGORITHM
