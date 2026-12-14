#include "xp2/GameCore/Trade/Edge.hpp"

namespace xp2::GameCore::Trade {

// XP2 pending 0x2bf8150
void Edge::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2bf8150: push   r14
    0x2bf8152: push   rbx
    0x2bf8153: push   rax
    0x2bf8154: mov    rbx,rsi
    0x2bf8157: mov    r14,rdi
    0x2bf815a: mov    DWORD PTR [rsp+0x4],0x3
    0x2bf8162: lea    rsi,[rsp+0x4]
    0x2bf8167: mov    rdi,rbx
    0x2bf816a: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2bf816f: lea    rsi,[r14+0x98]
    0x2bf8176: mov    rdi,rbx
    0x2bf8179: call   1e1c9c0 <Serialization::OStream& operator<< <int, GameCore::Trade::Edge>(Serialization::OStream&, FAutoVariable<int, GameCore::Trade::Edge> const&)@plt>
    0x2bf817e: lea    rsi,[r14+0xb0]
    0x2bf8185: mov    rdi,rbx
    0x2bf8188: call   1f8bef0 <Serialization::OStream& operator<< <GameCore::Trade::Route, GameCore::Trade::Edge>(Serialization::OStream&, FAutoVariable<GameCore::Trade::Route, GameCore::Trade::Edge> const&)@plt>
    0x2bf818d: lea    rsi,[r14+0x130]
    0x2bf8194: mov    rdi,rbx
    0x2bf8197: call   1e559a0 <Serialization::OStream& operator<< <bool, GameCore::Trade::Edge>(Serialization::OStream&, FAutoVariable<bool, GameCore::Trade::Edge> const&)@plt>
    0x2bf819c: lea    rsi,[r14+0x148]
    0x2bf81a3: mov    rdi,rbx
    0x2bf81a6: call   1e1c9c0 <Serialization::OStream& operator<< <int, GameCore::Trade::Edge>(Serialization::OStream&, FAutoVariable<int, GameCore::Trade::Edge> const&)@plt>
    0x2bf81ab: lea    rsi,[r14+0x160]
    0x2bf81b2: mov    rdi,rbx
    0x2bf81b5: call   1e1c9c0 <Serialization::OStream& operator<< <int, GameCore::Trade::Edge>(Serialization::OStream&, FAutoVariable<int, GameCore::Trade::Edge> const&)@plt>
    0x2bf81ba: lea    rsi,[r14+0x178]
    0x2bf81c1: mov    rdi,rbx
    0x2bf81c4: call   1ec5a90 <Serialization::OStream& operator<< <eastl::vector<int, eastl::allocator>, GameCore::Trade::Edge>(Serialization::OStream&, FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Trade::Edge> const&)@plt>
    0x2bf81c9: lea    rsi,[r14+0x1a8]
    0x2bf81d0: mov    rdi,rbx
    0x2bf81d3: call   1e1c9c0 <Serialization::OStream& operator<< <int, GameCore::Trade::Edge>(Serialization::OStream&, FAutoVariable<int, GameCore::Trade::Edge> const&)@plt>
    0x2bf81d8: lea    rsi,[r14+0x1c0]
    0x2bf81df: mov    rdi,rbx
    0x2bf81e2: call   1e559a0 <Serialization::OStream& operator<< <bool, GameCore::Trade::Edge>(Serialization::OStream&, FAutoVariable<bool, GameCore::Trade::Edge> const&)@plt>
    0x2bf81e7: lea    rsi,[r14+0x1d8]
    0x2bf81ee: mov    rdi,rbx
    0x2bf81f1: call   1f22eb0 <Serialization::OStream& operator<< <GameCore::Trade::Vertex, GameCore::Trade::Edge>(Serialization::OStream&, FAutoVariable<GameCore::Trade::Vertex, GameCore::Trade::Edge> const&)@plt>
    0x2bf81f6: lea    rsi,[r14+0x1f8]
    0x2bf81fd: mov    rdi,rbx
    0x2bf8200: call   1f22eb0 <Serialization::OStream& operator<< <GameCore::Trade::Vertex, GameCore::Trade::Edge>(Serialization::OStream&, FAutoVariable<GameCore::Trade::Vertex, GameCore::Trade::Edge> const&)@plt>
    0x2bf8205: add    rsp,0x8
    0x2bf8209: pop    rbx
    0x2bf820a: pop    r14
    0x2bf820c: ret
    */
    xp2::unimplemented(0x2bf8150);
}

// XP2 pending 0x2bf83c0
void Edge::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2bf83c0: push   r15
    0x2bf83c2: push   r14
    0x2bf83c4: push   rbx
    0x2bf83c5: sub    rsp,0x230
    0x2bf83cc: mov    r14,rsi
    0x2bf83cf: mov    rbx,rdi
    0x2bf83d2: mov    rsi,rsp
    0x2bf83d5: mov    rdi,r14
    0x2bf83d8: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2bf83dd: lea    rsi,[rbx+0x98]
    0x2bf83e4: mov    rdi,r14
    0x2bf83e7: call   1f73c30 <Serialization::IStream& operator>><int, GameCore::Trade::Edge>(Serialization::IStream&, FAutoVariable<int, GameCore::Trade::Edge>&)@plt>
    0x2bf83ec: lea    rsi,[rbx+0xb0]
    0x2bf83f3: mov    rdi,r14
    0x2bf83f6: call   1f31430 <Serialization::IStream& operator>><GameCore::Trade::Route, GameCore::Trade::Edge>(Serialization::IStream&, FAutoVariable<GameCore::Trade::Route, GameCore::Trade::Edge>&)@plt>
    0x2bf83fb: lea    rsi,[rbx+0x130]
    0x2bf8402: mov    rdi,r14
    0x2bf8405: call   1e9a240 <Serialization::IStream& operator>><bool, GameCore::Trade::Edge>(Serialization::IStream&, FAutoVariable<bool, GameCore::Trade::Edge>&)@plt>
    0x2bf840a: lea    rsi,[rbx+0x148]
    0x2bf8411: mov    rdi,r14
    0x2bf8414: call   1f73c30 <Serialization::IStream& operator>><int, GameCore::Trade::Edge>(Serialization::IStream&, FAutoVariable<int, GameCore::Trade::Edge>&)@plt>
    0x2bf8419: lea    rsi,[rbx+0x160]
    0x2bf8420: mov    rdi,r14
    0x2bf8423: call   1f73c30 <Serialization::IStream& operator>><int, GameCore::Trade::Edge>(Serialization::IStream&, FAutoVariable<int, GameCore::Trade::Edge>&)@plt>
    0x2bf8428: lea    rsi,[rbx+0x178]
    0x2bf842f: mov    rdi,r14
    0x2bf8432: call   1e2d300 <Serialization::IStream& operator>><eastl::vector<int, eastl::allocator>, GameCore::Trade::Edge>(Serialization::IStream&, FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Trade::Edge>&)@plt>
    0x2bf8437: cmp    DWORD PTR [rsp],0x2
    0x2bf843b: jne    2bf8472
    0x2bf843d: lea    r15,[rsp+0x8]
    0x2bf8442: mov    rdi,r15
    0x2bf8445: call   1ec33b0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >::Vector()@plt>
    0x2bf844a: mov    edx,DWORD PTR [rsp]
    0x2bf844d: mov    DWORD PTR [rsp+0x4],0x2
    0x2bf8455: lea    rcx,[rsp+0x4]
    0x2bf845a: mov    rdi,r14
    0x2bf845d: mov    rsi,r15
    0x2bf8460: mov    r8,r15
    0x2bf8463: call   1f4d5a0 <Serialization::IStream& Serialization::ReadVersioned<Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >, Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >&>(Serialization::IStream&, Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >&, int, int&&, Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >&)@plt>
    0x2bf8468: lea    rdi,[rsp+0x8]
    0x2bf846d: call   1e157c0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >::~Vector()@plt>
    0x2bf8472: lea    rsi,[rbx+0x1a8]
    0x2bf8479: mov    rdi,r14
    0x2bf847c: call   1f73c30 <Serialization::IStream& operator>><int, GameCore::Trade::Edge>(Serialization::IStream&, FAutoVariable<int, GameCore::Trade::Edge>&)@plt>
    0x2bf8481: lea    rsi,[rbx+0x1c0]
    0x2bf8488: mov    rdi,r14
    0x2bf848b: call   1e9a240 <Serialization::IStream& operator>><bool, GameCore::Trade::Edge>(Serialization::IStream&, FAutoVariable<bool, GameCore::Trade::Edge>&)@plt>
    0x2bf8490: lea    rsi,[rbx+0x1d8]
    0x2bf8497: mov    rdi,r14
    0x2bf849a: call   1fa7fc0 <Serialization::IStream& operator>><GameCore::Trade::Vertex, GameCore::Trade::Edge>(Serialization::IStream&, FAutoVariable<GameCore::Trade::Vertex, GameCore::Trade::Edge>&)@plt>
    0x2bf849f: add    rbx,0x1f8
    0x2bf84a6: mov    rdi,r14
    0x2bf84a9: mov    rsi,rbx
    0x2bf84ac: call   1fa7fc0 <Serialization::IStream& operator>><GameCore::Trade::Vertex, GameCore::Trade::Edge>(Serialization::IStream&, FAutoVariable<GameCore::Trade::Vertex, GameCore::Trade::Edge>&)@plt>
    0x2bf84b1: add    rsp,0x230
    0x2bf84b8: pop    rbx
    0x2bf84b9: pop    r14
    0x2bf84bb: pop    r15
    0x2bf84bd: ret
    0x2bf84be: mov    rbx,rax
    0x2bf84c1: lea    rdi,[rsp+0x8]
    0x2bf84c6: call   1e157c0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >::~Vector()@plt>
    0x2bf84cb: mov    rdi,rbx
    0x2bf84ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bf83c0);
}

// XP2 pending 0x2bf8c30
Edge::~Edge() {
    /* XP2 assembly
    0x2bf8c30: push   rbx
    0x2bf8c31: mov    rbx,rdi
    0x2bf8c34: lea    rdi,[rbx+0x1f8]
    0x2bf8c3b: call   1f7c4d0 <FAutoVariable<GameCore::Trade::Vertex, GameCore::Trade::Edge>::~FAutoVariable()@plt>
    0x2bf8c40: lea    rdi,[rbx+0x1d8]
    0x2bf8c47: call   1f7c4d0 <FAutoVariable<GameCore::Trade::Vertex, GameCore::Trade::Edge>::~FAutoVariable()@plt>
    0x2bf8c4c: lea    rdi,[rbx+0x1c0]
    0x2bf8c53: call   1f670e0 <FAutoVariable<bool, GameCore::Trade::Edge>::~FAutoVariable()@plt>
    0x2bf8c58: lea    rdi,[rbx+0x1a8]
    0x2bf8c5f: call   1e48d50 <FAutoVariable<int, GameCore::Trade::Edge>::~FAutoVariable()@plt>
    0x2bf8c64: lea    rdi,[rbx+0x178]
    0x2bf8c6b: call   1e3c650 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Trade::Edge>::~FAutoVariable()@plt>
    0x2bf8c70: lea    rdi,[rbx+0x160]
    0x2bf8c77: call   1e48d50 <FAutoVariable<int, GameCore::Trade::Edge>::~FAutoVariable()@plt>
    0x2bf8c7c: lea    rdi,[rbx+0x148]
    0x2bf8c83: call   1e48d50 <FAutoVariable<int, GameCore::Trade::Edge>::~FAutoVariable()@plt>
    0x2bf8c88: lea    rdi,[rbx+0x130]
    0x2bf8c8f: call   1f670e0 <FAutoVariable<bool, GameCore::Trade::Edge>::~FAutoVariable()@plt>
    0x2bf8c94: lea    rdi,[rbx+0xb0]
    0x2bf8c9b: call   1e79f90 <FAutoVariable<GameCore::Trade::Route, GameCore::Trade::Edge>::~FAutoVariable()@plt>
    0x2bf8ca0: lea    rdi,[rbx+0x98]
    0x2bf8ca7: call   1e48d50 <FAutoVariable<int, GameCore::Trade::Edge>::~FAutoVariable()@plt>
    0x2bf8cac: mov    rdi,rbx
    0x2bf8caf: pop    rbx
    0x2bf8cb0: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    xp2::unimplemented(0x2bf8c30);
}

} // namespace xp2::GameCore::Trade
