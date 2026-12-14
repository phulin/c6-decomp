#include "xp2/GameCore/Map/River/Instance.hpp"

namespace xp2::GameCore::Map::River {

// XP2 pending 0x21d5a00
const GameCore::Map::River::PlotIndexVector & Instance::GetRiverFloodplains() const {
    /* XP2 assembly
    0x21d5a00: lea    rax,[rdi+0x28]
    0x21d5a04: ret
    */
    xp2::unimplemented(0x21d5a00);
}

// XP2 pending 0x2d61460
int Instance::GetEdgeCount() const {
    /* XP2 assembly
    0x2d61460: add    rdi,0x58
    0x2d61464: jmp    1f177d0 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::size() const@plt>
    */
    xp2::unimplemented(0x2d61460);
}

// XP2 pending 0x2d72510
GameCore::Map::River::PlotIndexVector & Instance::EditPlots() {
    /* XP2 assembly
    0x2d72510: lea    rax,[rdi+0x8]
    0x2d72514: ret
    */
    xp2::unimplemented(0x2d72510);
}

// XP2 pending 0x2de3ee0
void Instance::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x2de3ee0: push   r14
    0x2de3ee2: push   rbx
    0x2de3ee3: push   rax
    0x2de3ee4: mov    rbx,rsi
    0x2de3ee7: mov    r14,rdi
    0x2de3eea: lea    rsi,[rip+0x1b8d43]        # 2f9cc34 <GameCore::Map::River::RiverInstance_CurrentVersion>
    0x2de3ef1: mov    rdi,rbx
    0x2de3ef4: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2de3ef9: mov    rdi,rbx
    0x2de3efc: mov    rsi,r14
    0x2de3eff: call   1fa0a80 <Serialization::operator<<(Serialization::OStream&, GameCore::NamedRiverTypes const&)@plt>
    0x2de3f04: lea    rsi,[r14+0x4]
    0x2de3f08: mov    rdi,rbx
    0x2de3f0b: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2de3f10: lea    rsi,[r14+0x8]
    0x2de3f14: mov    rdi,rbx
    0x2de3f17: call   1f66240 <Serialization::OStream& Serialization::operator<< <int>(Serialization::OStream&, eastl::vector<int, eastl::allocator> const&)@plt>
    0x2de3f1c: lea    rsi,[r14+0x28]
    0x2de3f20: mov    rdi,rbx
    0x2de3f23: call   1f66240 <Serialization::OStream& Serialization::operator<< <int>(Serialization::OStream&, eastl::vector<int, eastl::allocator> const&)@plt>
    0x2de3f28: lea    rsi,[r14+0x48]
    0x2de3f2c: mov    rdi,rbx
    0x2de3f2f: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2de3f34: lea    rsi,[r14+0x50]
    0x2de3f38: mov    rdi,rbx
    0x2de3f3b: call   1efe430 <Serialization::OStream& Serialization::operator<< <Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>(Serialization::OStream&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2de3f40: lea    rsi,[r14+0x78]
    0x2de3f44: mov    rdi,rbx
    0x2de3f47: call   1ea76e0 <Serialization::OStream& Serialization::operator<< <GameCore::Map::River::Flood>(Serialization::OStream&, eastl::vector<GameCore::Map::River::Flood, eastl::allocator> const&)@plt>
    0x2de3f4c: lea    rsi,[r14+0x58]
    0x2de3f50: mov    rdi,rbx
    0x2de3f53: call   1f3aea0 <Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord>(Serialization::OStream&, eastl::vector<GameCore::PlotCoord, eastl::allocator> const&)@plt>
    0x2de3f58: lea    rsi,[r14+0x98]
    0x2de3f5f: mov    rdi,rbx
    0x2de3f62: call   1e59d30 <Serialization::OStream& Serialization::operator<< <FixedPointT<8u> >(Serialization::OStream&, eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x2de3f67: lea    rsi,[r14+0xb8]
    0x2de3f6e: mov    rdi,rbx
    0x2de3f71: add    rsp,0x8
    0x2de3f75: pop    rbx
    0x2de3f76: pop    r14
    0x2de3f78: jmp    1e59d30 <Serialization::OStream& Serialization::operator<< <FixedPointT<8u> >(Serialization::OStream&, eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    */
    xp2::unimplemented(0x2de3ee0);
}

// XP2 pending 0x2de3fa0
void Instance::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x2de3fa0: push   r14
    0x2de3fa2: push   rbx
    0x2de3fa3: sub    rsp,0x18
    0x2de3fa7: mov    r14,rsi
    0x2de3faa: mov    rbx,rdi
    0x2de3fad: lea    rsi,[rsp+0xc]
    0x2de3fb2: mov    rdi,r14
    0x2de3fb5: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2de3fba: mov    rdi,r14
    0x2de3fbd: mov    rsi,rbx
    0x2de3fc0: call   1f89290 <Serialization::operator>>(Serialization::IStream&, GameCore::NamedRiverTypes&)@plt>
    0x2de3fc5: lea    rsi,[rbx+0x4]
    0x2de3fc9: mov    rdi,r14
    0x2de3fcc: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2de3fd1: lea    rsi,[rbx+0x8]
    0x2de3fd5: mov    rdi,r14
    0x2de3fd8: call   1ea6ee0 <Serialization::IStream& Serialization::operator>><int>(Serialization::IStream&, eastl::vector<int, eastl::allocator>&)@plt>
    0x2de3fdd: lea    rsi,[rbx+0x28]
    0x2de3fe1: mov    rdi,r14
    0x2de3fe4: call   1ea6ee0 <Serialization::IStream& Serialization::operator>><int>(Serialization::IStream&, eastl::vector<int, eastl::allocator>&)@plt>
    0x2de3fe9: lea    rsi,[rbx+0x48]
    0x2de3fed: mov    rdi,r14
    0x2de3ff0: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2de3ff5: lea    rsi,[rbx+0x50]
    0x2de3ff9: mov    rdi,r14
    0x2de3ffc: call   1ed01b0 <Serialization::IStream& Serialization::operator>><Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>(Serialization::IStream&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)@plt>
    0x2de4001: lea    rsi,[rbx+0x78]
    0x2de4005: mov    rdi,r14
    0x2de4008: call   1e77400 <Serialization::IStream& Serialization::operator>><GameCore::Map::River::Flood>(Serialization::IStream&, eastl::vector<GameCore::Map::River::Flood, eastl::allocator>&)@plt>
    0x2de400d: cmp    DWORD PTR [rsp+0xc],0x4
    0x2de4012: jl     2de4020
    0x2de4014: lea    rsi,[rbx+0x58]
    0x2de4018: mov    rdi,r14
    0x2de401b: call   1ed0bc0 <Serialization::IStream& Serialization::operator>><GameCore::PlotCoord>(Serialization::IStream&, eastl::vector<GameCore::PlotCoord, eastl::allocator>&)@plt>
    0x2de4020: lea    rsi,[rbx+0x98]
    0x2de4027: mov    edx,DWORD PTR [rsp+0xc]
    0x2de402b: mov    DWORD PTR [rsp+0x14],0x2
    0x2de4033: lea    rcx,[rsp+0x14]
    0x2de4038: mov    rdi,r14
    0x2de403b: mov    r8,rsi
    0x2de403e: call   1fafcb0 <Serialization::IStream& Serialization::ReadVersioned<eastl::vector<FixedPointT<8u>, eastl::allocator>, eastl::vector<FixedPointT<8u>, eastl::allocator>&>(Serialization::IStream&, eastl::vector<FixedPointT<8u>, eastl::allocator>&, int, int&&, eastl::vector<FixedPointT<8u>, eastl::allocator>&)@plt>
    0x2de4043: add    rbx,0xb8
    0x2de404a: mov    edx,DWORD PTR [rsp+0xc]
    0x2de404e: mov    DWORD PTR [rsp+0x10],0x2
    0x2de4056: lea    rcx,[rsp+0x10]
    0x2de405b: mov    rdi,r14
    0x2de405e: mov    rsi,rbx
    0x2de4061: mov    r8,rbx
    0x2de4064: call   1fafcb0 <Serialization::IStream& Serialization::ReadVersioned<eastl::vector<FixedPointT<8u>, eastl::allocator>, eastl::vector<FixedPointT<8u>, eastl::allocator>&>(Serialization::IStream&, eastl::vector<FixedPointT<8u>, eastl::allocator>&, int, int&&, eastl::vector<FixedPointT<8u>, eastl::allocator>&)@plt>
    0x2de4069: add    rsp,0x18
    0x2de406d: pop    rbx
    0x2de406e: pop    r14
    0x2de4070: ret
    */
    xp2::unimplemented(0x2de3fa0);
}

// XP2 pending 0x2de9b90
Instance::~Instance() {
    /* XP2 assembly
    0x2de9b90: push   rbx
    0x2de9b91: mov    rbx,rdi
    0x2de9b94: lea    rdi,[rbx+0xb8]
    0x2de9b9b: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x2de9ba0: lea    rdi,[rbx+0x98]
    0x2de9ba7: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x2de9bac: lea    rdi,[rbx+0x78]
    0x2de9bb0: call   1f9b4d0 <eastl::vector<GameCore::Map::River::Flood, eastl::allocator>::~vector()@plt>
    0x2de9bb5: lea    rdi,[rbx+0x58]
    0x2de9bb9: call   1ec3d20 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::~vector()@plt>
    0x2de9bbe: lea    rdi,[rbx+0x50]
    0x2de9bc2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2de9bc7: lea    rdi,[rbx+0x28]
    0x2de9bcb: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2de9bd0: add    rbx,0x8
    0x2de9bd4: mov    rdi,rbx
    0x2de9bd7: pop    rbx
    0x2de9bd8: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x2de9b90);
}

// XP2 pending 0x2dea3e0
xp2::Type<"AutoVariableString"> Instance::toString() const {
    /* XP2 assembly
    0x2dea3e0: push   rbp
    0x2dea3e1: push   r15
    0x2dea3e3: push   r14
    0x2dea3e5: push   r12
    0x2dea3e7: push   rbx
    0x2dea3e8: mov    rbp,rsi
    0x2dea3eb: mov    rbx,rdi
    0x2dea3ee: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2dea3f3: mov    esi,0x100
    0x2dea3f8: mov    rdi,rbx
    0x2dea3fb: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2dea400: mov    r14d,DWORD PTR [rbp+0x0]
    0x2dea404: mov    r15d,DWORD PTR [rbp+0x4]
    0x2dea408: mov    r12d,DWORD PTR [rbp+0x48]
    0x2dea40c: add    rbp,0x50
    0x2dea410: mov    rdi,rbp
    0x2dea413: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2dea418: mov    rbp,rax
    0x2dea41b: lea    rsi,[rip+0x1b2b98]        # 2f9cfba <typeinfo name for GameCore::Map::River::Manager+0x34a>
    0x2dea422: xor    eax,eax
    0x2dea424: mov    rdi,rbx
    0x2dea427: mov    edx,r14d
    0x2dea42a: mov    ecx,r15d
    0x2dea42d: mov    r8d,r12d
    0x2dea430: mov    r9,rbp
    0x2dea433: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2dea438: mov    rax,rbx
    0x2dea43b: pop    rbx
    0x2dea43c: pop    r12
    0x2dea43e: pop    r14
    0x2dea440: pop    r15
    0x2dea442: pop    rbp
    0x2dea443: ret
    0x2dea444: mov    rbp,rax
    0x2dea447: mov    rdi,rbx
    0x2dea44a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2dea44f: mov    rdi,rbp
    0x2dea452: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dea3e0);
}

} // namespace xp2::GameCore::Map::River
