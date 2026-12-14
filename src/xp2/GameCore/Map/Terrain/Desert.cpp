#include "xp2/GameCore/Map/Terrain/Desert.hpp"

namespace xp2::GameCore::Map::Terrain {

// XP2 pending 0x2df27f0
Desert::Desert() {
    /* XP2 assembly
    0x2df27f0: add    rdi,0x10
    0x2df27f4: jmp    1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    */
    xp2::unimplemented(0x2df27f0);
}

// XP2 pending 0x2df2830
Desert::~Desert() {
    /* XP2 assembly
    0x2df2830: add    rdi,0x10
    0x2df2834: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    xp2::unimplemented(0x2df2830);
}

// XP2 pending 0x2df3110
xp2::Type<"AutoVariableString"> Desert::toString() const {
    /* XP2 assembly
    0x2df3110: push   rbp
    0x2df3111: push   r15
    0x2df3113: push   r14
    0x2df3115: push   r12
    0x2df3117: push   rbx
    0x2df3118: mov    rbp,rsi
    0x2df311b: mov    rbx,rdi
    0x2df311e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2df3123: mov    esi,0x100
    0x2df3128: mov    rdi,rbx
    0x2df312b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2df3130: mov    r14d,DWORD PTR [rbp+0x0]
    0x2df3134: mov    r15d,DWORD PTR [rbp+0x4]
    0x2df3138: mov    r12d,DWORD PTR [rbp+0x8]
    0x2df313c: add    rbp,0x10
    0x2df3140: mov    rdi,rbp
    0x2df3143: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2df3148: mov    rbp,rax
    0x2df314b: lea    rsi,[rip+0x1aa3fe]        # 2f9d550 <typeinfo name for GameCore::Map::Terrain::CoastalLowlandDataHandler::ClearCoastalFlooding(GameCore::City::Instance const*)::$_0+0x320>
    0x2df3152: xor    eax,eax
    0x2df3154: mov    rdi,rbx
    0x2df3157: mov    edx,r14d
    0x2df315a: mov    ecx,r15d
    0x2df315d: mov    r8d,r12d
    0x2df3160: mov    r9,rbp
    0x2df3163: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2df3168: mov    rax,rbx
    0x2df316b: pop    rbx
    0x2df316c: pop    r12
    0x2df316e: pop    r14
    0x2df3170: pop    r15
    0x2df3172: pop    rbp
    0x2df3173: ret
    0x2df3174: mov    rbp,rax
    0x2df3177: mov    rdi,rbx
    0x2df317a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2df317f: mov    rdi,rbp
    0x2df3182: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2df3110);
}

// XP2 pending 0x2df4910
Desert::Desert(GameCore::Map::Terrain::Desert &&) {
    /* XP2 assembly
    0x2df4910: mov    eax,DWORD PTR [rsi+0x8]
    0x2df4913: mov    DWORD PTR [rdi+0x8],eax
    0x2df4916: mov    rax,QWORD PTR [rsi]
    0x2df4919: mov    QWORD PTR [rdi],rax
    0x2df491c: add    rdi,0x10
    0x2df4920: add    rsi,0x10
    0x2df4924: jmp    1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    */
    xp2::unimplemented(0x2df4910);
}

// XP2 pending 0x2df4a70
GameCore::Map::Terrain::Desert & Desert::operator=(GameCore::Map::Terrain::Desert &&) {
    /* XP2 assembly
    0x2df4a70: push   rbx
    0x2df4a71: mov    rbx,rdi
    0x2df4a74: mov    eax,DWORD PTR [rsi+0x8]
    0x2df4a77: mov    DWORD PTR [rbx+0x8],eax
    0x2df4a7a: mov    rax,QWORD PTR [rsi]
    0x2df4a7d: mov    QWORD PTR [rbx],rax
    0x2df4a80: lea    rdi,[rbx+0x10]
    0x2df4a84: add    rsi,0x10
    0x2df4a88: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2df4a8d: mov    rax,rbx
    0x2df4a90: pop    rbx
    0x2df4a91: ret
    */
    xp2::unimplemented(0x2df4a70);
}

// XP2 pending 0x2df7d00
GameCore::Map::Terrain::Desert & Desert::operator=(const GameCore::Map::Terrain::Desert &) {
    /* XP2 assembly
    0x2df7d00: push   rbx
    0x2df7d01: mov    rbx,rdi
    0x2df7d04: mov    eax,DWORD PTR [rsi+0x8]
    0x2df7d07: mov    DWORD PTR [rbx+0x8],eax
    0x2df7d0a: mov    rax,QWORD PTR [rsi]
    0x2df7d0d: mov    QWORD PTR [rbx],rax
    0x2df7d10: lea    rdi,[rbx+0x10]
    0x2df7d14: add    rsi,0x10
    0x2df7d18: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2df7d1d: mov    rax,rbx
    0x2df7d20: pop    rbx
    0x2df7d21: ret
    */
    xp2::unimplemented(0x2df7d00);
}

// XP2 pending 0x2df7dc0
Desert::Desert(const GameCore::Map::Terrain::Desert &) {
    /* XP2 assembly
    0x2df7dc0: mov    eax,DWORD PTR [rsi+0x8]
    0x2df7dc3: mov    DWORD PTR [rdi+0x8],eax
    0x2df7dc6: mov    rax,QWORD PTR [rsi]
    0x2df7dc9: mov    QWORD PTR [rdi],rax
    0x2df7dcc: add    rdi,0x10
    0x2df7dd0: add    rsi,0x10
    0x2df7dd4: jmp    1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    */
    xp2::unimplemented(0x2df7dc0);
}

} // namespace xp2::GameCore::Map::Terrain
