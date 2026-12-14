#include "xp2/GameCore/GameSummary/DataPoint.hpp"

namespace xp2::GameCore::GameSummary {

// XP2 pending 0x2a29eb0
DataPoint::DataPoint(const GameCore::GameSummary::DataPoint &) {
    /* XP2 assembly
    0x2a29eb0: push   r14
    0x2a29eb2: push   rbx
    0x2a29eb3: push   rax
    0x2a29eb4: mov    rbx,rsi
    0x2a29eb7: mov    r14,rdi
    0x2a29eba: movups xmm0,XMMWORD PTR [rbx]
    0x2a29ebd: movups XMMWORD PTR [r14],xmm0
    0x2a29ec1: lea    rdi,[r14+0x10]
    0x2a29ec5: lea    rsi,[rbx+0x10]
    0x2a29ec9: call   1ea72a0 <GameCore::Optional<int>::Optional(GameCore::Optional<int> const&)@plt>
    0x2a29ece: movups xmm0,XMMWORD PTR [rbx+0x18]
    0x2a29ed2: movups XMMWORD PTR [r14+0x18],xmm0
    0x2a29ed7: add    rsp,0x8
    0x2a29edb: pop    rbx
    0x2a29edc: pop    r14
    0x2a29ede: ret
    */
    xp2::unimplemented(0x2a29eb0);
}

// XP2 pending 0x2d355f0
int DataPoint::AdjustValue(int v) {
    /* XP2 assembly
    0x2d355f0: push   rbx
    0x2d355f1: sub    rsp,0x10
    0x2d355f5: mov    rbx,rdi
    0x2d355f8: mov    DWORD PTR [rsp+0x8],esi
    0x2d355fc: add    rbx,0x10
    0x2d35600: mov    rdi,rbx
    0x2d35603: call   1e70ee0 <GameCore::Optional<int>::operator bool() const@plt>
    0x2d35608: test   al,al
    0x2d3560a: je     2d35625
    0x2d3560c: mov    rdi,rbx
    0x2d3560f: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x2d35614: mov    ecx,DWORD PTR [rsp+0x8]
    0x2d35618: add    ecx,DWORD PTR [rax]
    0x2d3561a: mov    DWORD PTR [rsp+0xc],ecx
    0x2d3561e: lea    rsi,[rsp+0xc]
    0x2d35623: jmp    2d3562a
    0x2d35625: lea    rsi,[rsp+0x8]
    0x2d3562a: mov    rdi,rbx
    0x2d3562d: call   1e9f1b0 <GameCore::Optional<int>::Assign(int const&)@plt>
    0x2d35632: mov    rdi,rbx
    0x2d35635: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x2d3563a: mov    eax,DWORD PTR [rax]
    0x2d3563c: add    rsp,0x10
    0x2d35640: pop    rbx
    0x2d35641: ret
    */
    xp2::unimplemented(0x2d355f0);
}

// XP2 pending 0x2d37320
DataPoint::DataPoint() {
    /* XP2 assembly
    0x2d37320: push   rbx
    0x2d37321: mov    rbx,rdi
    0x2d37324: call   1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    0x2d37329: lea    rdi,[rbx+0x10]
    0x2d3732d: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2d37332: lea    rdi,[rbx+0x18]
    0x2d37336: call   1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    0x2d3733b: add    rbx,0x20
    0x2d3733f: mov    rdi,rbx
    0x2d37342: pop    rbx
    0x2d37343: jmp    1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    */
    xp2::unimplemented(0x2d37320);
}

// XP2 pending 0x2d38830
GameCore::GameSummary::DataPoint & DataPoint::operator=(GameCore::GameSummary::DataPoint &&) {
    /* XP2 assembly
    0x2d38830: push   r14
    0x2d38832: push   rbx
    0x2d38833: push   rax
    0x2d38834: mov    r14,rsi
    0x2d38837: mov    rbx,rdi
    0x2d3883a: movups xmm0,XMMWORD PTR [r14]
    0x2d3883e: movups XMMWORD PTR [rbx],xmm0
    0x2d38841: lea    rdi,[rbx+0x10]
    0x2d38845: lea    rsi,[r14+0x10]
    0x2d38849: call   1f829b0 <GameCore::Optional<int>::operator=(GameCore::Optional<int>&&)@plt>
    0x2d3884e: movups xmm0,XMMWORD PTR [r14+0x18]
    0x2d38853: movups XMMWORD PTR [rbx+0x18],xmm0
    0x2d38857: mov    rax,rbx
    0x2d3885a: add    rsp,0x8
    0x2d3885e: pop    rbx
    0x2d3885f: pop    r14
    0x2d38861: ret
    */
    xp2::unimplemented(0x2d38830);
}

} // namespace xp2::GameCore::GameSummary
