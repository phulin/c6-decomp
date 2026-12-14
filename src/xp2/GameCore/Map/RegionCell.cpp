#include "xp2/GameCore/Map/RegionCell.hpp"

namespace xp2::GameCore::Map {

// XP2 pending 0x2cf4d90
RegionCell::~RegionCell() {
    /* XP2 assembly
    0x2cf4d90: push   rbx
    0x2cf4d91: mov    rbx,rdi
    0x2cf4d94: lea    rdi,[rbx+0x50]
    0x2cf4d98: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2cf4d9d: lea    rdi,[rbx+0x30]
    0x2cf4da1: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2cf4da6: add    rbx,0x10
    0x2cf4daa: mov    rdi,rbx
    0x2cf4dad: pop    rbx
    0x2cf4dae: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x2cf4d90);
}

// XP2 pending 0x2cf4ec0
void RegionCell::Log(GameCore::Interfaces::ILogFile1 * log) {
    /* XP2 assembly
    0x2cf4ec0: push   rbp
    0x2cf4ec1: push   r15
    0x2cf4ec3: push   r14
    0x2cf4ec5: push   r13
    0x2cf4ec7: push   r12
    0x2cf4ec9: push   rbx
    0x2cf4eca: sub    rsp,0x528
    0x2cf4ed1: mov    rbx,rsi
    0x2cf4ed4: mov    rbp,rdi
    0x2cf4ed7: test   rbx,rbx
    0x2cf4eda: je     2cf515f
    0x2cf4ee0: mov    rax,QWORD PTR [rbx]
    0x2cf4ee3: mov    rdi,rbx
    0x2cf4ee6: call   QWORD PTR [rax+0x38]
    0x2cf4ee9: test   al,al
    0x2cf4eeb: je     2cf515f
    0x2cf4ef1: lea    rdi,[rsp+0x48]
    0x2cf4ef6: call   1e194c0 <String::Buffer<128u, (String::Encoding)0>::Buffer()@plt>
    0x2cf4efb: lea    rdi,[rsp+0x300]
    0x2cf4f03: call   1e65b30 <eastl::fixed_string<char, 512, true, eastl::allocator>::fixed_string()@plt>
    0x2cf4f08: mov    QWORD PTR [rsp+0x40],rbx
    0x2cf4f0d: lea    rdi,[rsp+0xd8]
    0x2cf4f15: call   1e65b30 <eastl::fixed_string<char, 512, true, eastl::allocator>::fixed_string()@plt>
    0x2cf4f1a: mov    QWORD PTR [rsp+0x8],rbp
    0x2cf4f1f: lea    rbp,[rbp+0x30]
    0x2cf4f23: mov    rdi,rbp
    0x2cf4f26: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x2cf4f2b: mov    rbx,rax
    0x2cf4f2e: mov    rdi,rbp
    0x2cf4f31: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x2cf4f36: mov    r13,rax
    0x2cf4f39: cmp    rbx,r13
    0x2cf4f3c: je     2cf4f98
    0x2cf4f3e: lea    r12,[rip+0x268713]        # 2f5d658 <Serialization::CurrentVersion+0x15c>
    0x2cf4f45: lea    rbp,[rsp+0x48]
    0x2cf4f4a: lea    r14,[rsp+0x300]
    0x2cf4f52: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2cf4f60: mov    edx,DWORD PTR [rbx]
    0x2cf4f62: xor    eax,eax
    0x2cf4f64: mov    rdi,rbp
    0x2cf4f67: mov    rsi,r12
    0x2cf4f6a: call   1e1de80 <String::Buffer<128u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2cf4f6f: mov    rdi,rbp
    0x2cf4f72: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2cf4f77: mov    r15,rax
    0x2cf4f7a: mov    rdi,rbp
    0x2cf4f7d: call   1e297d0 <String::Buffer<128u, (String::Encoding)0>::GetLength() const@plt>
    0x2cf4f82: mov    rdi,r14
    0x2cf4f85: mov    rsi,r15
    0x2cf4f88: mov    edx,eax
    0x2cf4f8a: call   1e83d20 <eastl::basic_string<char, eastl::fixed_vector_allocator<1ul, 512ul, 1ul, 0ul, true, eastl::allocator> >::append(char const*, unsigned int)@plt>
    0x2cf4f8f: add    rbx,0x4
    0x2cf4f93: cmp    r13,rbx
    0x2cf4f96: jne    2cf4f60
    0x2cf4f98: lea    rdi,[rsp+0x20]
    0x2cf4f9d: call   1f19330 <GameCore::TPlotCoord2<FixedPointT<8u> >::TPlotCoord2()@plt>
    0x2cf4fa2: lea    rdi,[rsp+0x28]
    0x2cf4fa7: lea    rdx,[rsp+0x20]
    0x2cf4fac: xor    ecx,ecx
    0x2cf4fae: mov    r15,QWORD PTR [rsp+0x8]
    0x2cf4fb3: mov    rsi,r15
    0x2cf4fb6: call   1ed17d0 <GameCore::Map::CoordToPlot(GameCore::TPlotCoord2<FixedPointT<8u> > const&, GameCore::TPlotCoord2<FixedPointT<8u> >&, bool)@plt>
    0x2cf4fbb: mov    esi,DWORD PTR [rsp+0x28]
    0x2cf4fbf: mov    rdi,rsp
    0x2cf4fc2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2cf4fc7: lea    rdi,[rsp+0x18]
    0x2cf4fcc: lea    rsi,[rsp+0x20]
    0x2cf4fd1: mov    rdx,rsp
    0x2cf4fd4: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2cf4fd9: mov    esi,DWORD PTR [rsp+0x2c]
    0x2cf4fdd: lea    rdi,[rsp+0x10]
    0x2cf4fe2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2cf4fe7: lea    rsi,[rsp+0x24]
    0x2cf4fec: mov    rdi,rsp
    0x2cf4fef: lea    rdx,[rsp+0x10]
    0x2cf4ff4: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2cf4ff9: lea    r14,[r15+0x50]
    0x2cf4ffd: mov    rdi,r14
    0x2cf5000: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2cf5005: test   eax,eax
    0x2cf5007: je     2cf507e
    0x2cf5009: lea    r12,[rip+0x28e6c8]        # 2f836d8 <RecycledIDContainerVersion_Current+0x18>
    0x2cf5010: lea    r13,[rsp+0x48]
    0x2cf5015: xor    ebp,ebp
    0x2cf5017: nop    WORD PTR [rax+rax*1+0x0]
    0x2cf5020: mov    rdi,r14
    0x2cf5023: mov    esi,ebp
    0x2cf5025: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf502a: mov    ebx,DWORD PTR [rax]
    0x2cf502c: add    ebp,0x1
    0x2cf502f: mov    rdi,r14
    0x2cf5032: mov    esi,ebp
    0x2cf5034: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf5039: mov    ecx,DWORD PTR [rax]
    0x2cf503b: xor    eax,eax
    0x2cf503d: mov    rdi,r13
    0x2cf5040: mov    rsi,r12
    0x2cf5043: mov    edx,ebx
    0x2cf5045: call   1e1de80 <String::Buffer<128u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2cf504a: mov    rdi,r13
    0x2cf504d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2cf5052: mov    rbx,rax
    0x2cf5055: mov    rdi,r13
    0x2cf5058: call   1e297d0 <String::Buffer<128u, (String::Encoding)0>::GetLength() const@plt>
    0x2cf505d: lea    rdi,[rsp+0xd8]
    0x2cf5065: mov    rsi,rbx
    0x2cf5068: mov    edx,eax
    0x2cf506a: call   1e83d20 <eastl::basic_string<char, eastl::fixed_vector_allocator<1ul, 512ul, 1ul, 0ul, true, eastl::allocator> >::append(char const*, unsigned int)@plt>
    0x2cf506f: mov    rdi,r14
    0x2cf5072: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2cf5077: add    ebp,0x1
    0x2cf507a: cmp    ebp,eax
    0x2cf507c: jb     2cf5020
    0x2cf507e: cmp    BYTE PTR [r15+0x70],0x0
    0x2cf5083: lea    rax,[rip+0x107cc8]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2cf508a: lea    r13,[rip+0x1059c9]        # 2dfaa5a <_fini+0xa86>
    0x2cf5091: cmove  r13,rax
    0x2cf5095: cmp    BYTE PTR [r15+0x71],0x0
    0x2cf509a: lea    rbp,[rip+0x28e63f]        # 2f836e0 <RecycledIDContainerVersion_Current+0x20>
    0x2cf50a1: cmove  rbp,rax
    0x2cf50a5: mov    r12,QWORD PTR [rsp+0x40]
    0x2cf50aa: mov    rax,QWORD PTR [r12]
    0x2cf50ae: mov    rbx,r15
    0x2cf50b1: mov    r15,QWORD PTR [rax+0x10]
    0x2cf50b5: lea    rdi,[rsp+0x18]
    0x2cf50ba: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2cf50bf: cvtss2sd xmm0,xmm0
    0x2cf50c3: movsd  QWORD PTR [rsp+0x38],xmm0
    0x2cf50c9: mov    rdi,rsp
    0x2cf50cc: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2cf50d1: cvtss2sd xmm0,xmm0
    0x2cf50d5: movsd  QWORD PTR [rsp+0x30],xmm0
    0x2cf50db: add    rbx,0x8
    0x2cf50df: mov    rdi,rbx
    0x2cf50e2: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2cf50e7: cvtss2sd xmm0,xmm0
    0x2cf50eb: movsd  QWORD PTR [rsp+0x8],xmm0
    0x2cf50f1: lea    rdi,[rsp+0x300]
    0x2cf50f9: call   1f79860 <eastl::basic_string<char, eastl::fixed_vector_allocator<1ul, 512ul, 1ul, 0ul, true, eastl::allocator> >::c_str() const@plt>
    0x2cf50fe: mov    r14,rax
    0x2cf5101: lea    rdi,[rsp+0xd8]
    0x2cf5109: call   1f79860 <eastl::basic_string<char, eastl::fixed_vector_allocator<1ul, 512ul, 1ul, 0ul, true, eastl::allocator> >::c_str() const@plt>
    0x2cf510e: mov    r9,rax
    0x2cf5111: lea    rsi,[rip+0x28e5ce]        # 2f836e6 <RecycledIDContainerVersion_Current+0x26>
    0x2cf5118: mov    al,0x3
    0x2cf511a: mov    rdi,r12
    0x2cf511d: movsd  xmm0,QWORD PTR [rsp+0x38]
    0x2cf5123: movsd  xmm1,QWORD PTR [rsp+0x30]
    0x2cf5129: movsd  xmm2,QWORD PTR [rsp+0x8]
    0x2cf512f: mov    rdx,r14
    0x2cf5132: mov    rcx,r13
    0x2cf5135: mov    r8,rbp
    0x2cf5138: call   r15
    0x2cf513b: lea    rdi,[rsp+0xd8]
    0x2cf5143: call   1fb4670 <eastl::basic_string<char, eastl::fixed_vector_allocator<1ul, 512ul, 1ul, 0ul, true, eastl::allocator> >::~basic_string()@plt>
    0x2cf5148: lea    rdi,[rsp+0x300]
    0x2cf5150: call   1fb4670 <eastl::basic_string<char, eastl::fixed_vector_allocator<1ul, 512ul, 1ul, 0ul, true, eastl::allocator> >::~basic_string()@plt>
    0x2cf5155: lea    rdi,[rsp+0x48]
    0x2cf515a: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2cf515f: add    rsp,0x528
    0x2cf5166: pop    rbx
    0x2cf5167: pop    r12
    0x2cf5169: pop    r13
    0x2cf516b: pop    r14
    0x2cf516d: pop    r15
    0x2cf516f: pop    rbp
    0x2cf5170: ret
    0x2cf5171: jmp    2cf5187
    0x2cf5173: jmp    2cf5187
    0x2cf5175: jmp    2cf5187
    0x2cf5177: mov    rbx,rax
    0x2cf517a: jmp    2cf5197
    0x2cf517c: mov    rbx,rax
    0x2cf517f: jmp    2cf51a4
    0x2cf5181: jmp    2cf5187
    0x2cf5183: jmp    2cf5187
    0x2cf5185: jmp    2cf5187
    0x2cf5187: mov    rbx,rax
    0x2cf518a: lea    rdi,[rsp+0xd8]
    0x2cf5192: call   1fb4670 <eastl::basic_string<char, eastl::fixed_vector_allocator<1ul, 512ul, 1ul, 0ul, true, eastl::allocator> >::~basic_string()@plt>
    0x2cf5197: lea    rdi,[rsp+0x300]
    0x2cf519f: call   1fb4670 <eastl::basic_string<char, eastl::fixed_vector_allocator<1ul, 512ul, 1ul, 0ul, true, eastl::allocator> >::~basic_string()@plt>
    0x2cf51a4: lea    rdi,[rsp+0x48]
    0x2cf51a9: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2cf51ae: mov    rdi,rbx
    0x2cf51b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2cf4ec0);
}

} // namespace xp2::GameCore::Map
