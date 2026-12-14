#include "xp2/GameCore/Map/Feature/Volcano.hpp"

namespace xp2::GameCore::Map::Feature {

// XP2 pending 0x2dd9430
// XP2 pending 0x2dd9a20
Volcano::~Volcano() {
    /* XP2 assembly
    0x2dd9430: push   rbx
    0x2dd9431: mov    rbx,rdi
    0x2dd9434: mov    rax,QWORD PTR [rip+0xd35dbd]        # 3b0f1f8 <vtable for GameCore::Map::Feature::Volcano+0xa5e0>
    0x2dd943b: add    rax,0x10
    0x2dd943f: mov    QWORD PTR [rbx],rax
    0x2dd9442: sub    rdi,0xffffffffffffff80
    0x2dd9446: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x2dd944b: lea    rdi,[rbx+0x60]
    0x2dd944f: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x2dd9454: lea    rdi,[rbx+0x40]
    0x2dd9458: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2dd945d: lea    rdi,[rbx+0x20]
    0x2dd9461: call   1fa2e90 <eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator>::~vector()@plt>
    0x2dd9466: lea    rdi,[rbx+0x18]
    0x2dd946a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2dd946f: mov    rdi,rbx
    0x2dd9472: pop    rbx
    0x2dd9473: jmp    1eab700 <GameCore::Map::Feature::IVolcano::~IVolcano()@plt>
    */
    /* XP2 assembly
    0x2dd9a20: push   rbx
    0x2dd9a21: mov    rbx,rdi
    0x2dd9a24: call   1eee8b0 <GameCore::Map::Feature::Volcano::~Volcano()@plt>
    0x2dd9a29: mov    rdi,rbx
    0x2dd9a2c: pop    rbx
    0x2dd9a2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dd9430);
}

// XP2 pending 0x2dd9940
xp2::Type<"AutoVariableString"> Volcano::toString() const {
    /* XP2 assembly
    0x2dd9940: push   rbp
    0x2dd9941: push   r15
    0x2dd9943: push   r14
    0x2dd9945: push   r13
    0x2dd9947: push   r12
    0x2dd9949: push   rbx
    0x2dd994a: push   rax
    0x2dd994b: mov    rbp,rsi
    0x2dd994e: mov    rbx,rdi
    0x2dd9951: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2dd9956: mov    esi,0x100
    0x2dd995b: mov    rdi,rbx
    0x2dd995e: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2dd9963: mov    r14d,DWORD PTR [rbp+0x8]
    0x2dd9967: mov    r15d,DWORD PTR [rbp+0xc]
    0x2dd996b: mov    r12d,DWORD PTR [rbp+0x10]
    0x2dd996f: mov    r13d,DWORD PTR [rbp+0x14]
    0x2dd9973: add    rbp,0x18
    0x2dd9977: mov    rdi,rbp
    0x2dd997a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2dd997f: mov    QWORD PTR [rsp],rax
    0x2dd9983: lea    rsi,[rip+0x1c2eed]        # 2f9c877 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x527>
    0x2dd998a: xor    eax,eax
    0x2dd998c: mov    rdi,rbx
    0x2dd998f: mov    edx,r14d
    0x2dd9992: mov    ecx,r15d
    0x2dd9995: mov    r8d,r12d
    0x2dd9998: mov    r9d,r13d
    0x2dd999b: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2dd99a0: mov    rax,rbx
    0x2dd99a3: add    rsp,0x8
    0x2dd99a7: pop    rbx
    0x2dd99a8: pop    r12
    0x2dd99aa: pop    r13
    0x2dd99ac: pop    r14
    0x2dd99ae: pop    r15
    0x2dd99b0: pop    rbp
    0x2dd99b1: ret
    0x2dd99b2: mov    rbp,rax
    0x2dd99b5: mov    rdi,rbx
    0x2dd99b8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2dd99bd: mov    rdi,rbp
    0x2dd99c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dd9940);
}

// XP2 pending 0x2ddd1c0
GameCore::Map::Feature::Volcano & Volcano::operator=(GameCore::Map::Feature::Volcano &&) {
    /* XP2 assembly
    0x2ddd1c0: push   r14
    0x2ddd1c2: push   rbx
    0x2ddd1c3: push   rax
    0x2ddd1c4: mov    rbx,rsi
    0x2ddd1c7: mov    r14,rdi
    0x2ddd1ca: call   1e78920 <GameCore::Map::Feature::IVolcano::operator=(GameCore::Map::Feature::IVolcano const&)@plt>
    0x2ddd1cf: movups xmm0,XMMWORD PTR [rbx+0x8]
    0x2ddd1d3: movups XMMWORD PTR [r14+0x8],xmm0
    0x2ddd1d8: lea    rdi,[r14+0x18]
    0x2ddd1dc: lea    rsi,[rbx+0x18]
    0x2ddd1e0: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2ddd1e5: lea    rdi,[r14+0x20]
    0x2ddd1e9: lea    rsi,[rbx+0x20]
    0x2ddd1ed: call   1ec3490 <eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator>::operator=(eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator>&&)@plt>
    0x2ddd1f2: lea    rdi,[r14+0x40]
    0x2ddd1f6: lea    rsi,[rbx+0x40]
    0x2ddd1fa: call   1e57ce0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator>&&)@plt>
    0x2ddd1ff: lea    rdi,[r14+0x60]
    0x2ddd203: lea    rsi,[rbx+0x60]
    0x2ddd207: call   1f8e360 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator>&&)@plt>
    0x2ddd20c: mov    rdi,r14
    0x2ddd20f: sub    rdi,0xffffffffffffff80
    0x2ddd213: sub    rbx,0xffffffffffffff80
    0x2ddd217: mov    rsi,rbx
    0x2ddd21a: call   1f8e360 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator>&&)@plt>
    0x2ddd21f: mov    rax,r14
    0x2ddd222: add    rsp,0x8
    0x2ddd226: pop    rbx
    0x2ddd227: pop    r14
    0x2ddd229: ret
    */
    xp2::unimplemented(0x2ddd1c0);
}

// XP2 pending 0x2de2e00
GameCore::Map::Feature::Volcano & Volcano::operator=(const GameCore::Map::Feature::Volcano &) {
    /* XP2 assembly
    0x2de2e00: push   r14
    0x2de2e02: push   rbx
    0x2de2e03: push   rax
    0x2de2e04: mov    rbx,rsi
    0x2de2e07: mov    r14,rdi
    0x2de2e0a: call   1e78920 <GameCore::Map::Feature::IVolcano::operator=(GameCore::Map::Feature::IVolcano const&)@plt>
    0x2de2e0f: movups xmm0,XMMWORD PTR [rbx+0x8]
    0x2de2e13: movups XMMWORD PTR [r14+0x8],xmm0
    0x2de2e18: lea    rdi,[r14+0x18]
    0x2de2e1c: lea    rsi,[rbx+0x18]
    0x2de2e20: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2de2e25: lea    rdi,[r14+0x20]
    0x2de2e29: lea    rsi,[rbx+0x20]
    0x2de2e2d: call   1f00df0 <eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator>::operator=(eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator> const&)@plt>
    0x2de2e32: lea    rdi,[r14+0x40]
    0x2de2e36: lea    rsi,[rbx+0x40]
    0x2de2e3a: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2de2e3f: lea    rdi,[r14+0x60]
    0x2de2e43: lea    rsi,[rbx+0x60]
    0x2de2e47: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x2de2e4c: mov    rdi,r14
    0x2de2e4f: sub    rdi,0xffffffffffffff80
    0x2de2e53: sub    rbx,0xffffffffffffff80
    0x2de2e57: mov    rsi,rbx
    0x2de2e5a: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x2de2e5f: mov    rax,r14
    0x2de2e62: add    rsp,0x8
    0x2de2e66: pop    rbx
    0x2de2e67: pop    r14
    0x2de2e69: ret
    */
    xp2::unimplemented(0x2de2e00);
}

} // namespace xp2::GameCore::Map::Feature
