#include "xp2/GameCore/Map/Terrain/NamedTerritory.hpp"

namespace xp2::GameCore::Map::Terrain {

// XP2 pending 0x2df2850
NamedTerritory::NamedTerritory() {
    /* XP2 assembly
    0x2df2850: add    rdi,0x10
    0x2df2854: jmp    1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    */
    xp2::unimplemented(0x2df2850);
}

// XP2 pending 0x2df2910
NamedTerritory::~NamedTerritory() {
    /* XP2 assembly
    0x2df2910: add    rdi,0x10
    0x2df2914: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    xp2::unimplemented(0x2df2910);
}

// XP2 pending 0x2df3210
xp2::Type<"AutoVariableString"> NamedTerritory::toString() const {
    /* XP2 assembly
    0x2df3210: push   rbp
    0x2df3211: push   r15
    0x2df3213: push   r14
    0x2df3215: push   r12
    0x2df3217: push   rbx
    0x2df3218: mov    rbp,rsi
    0x2df321b: mov    rbx,rdi
    0x2df321e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2df3223: mov    esi,0x100
    0x2df3228: mov    rdi,rbx
    0x2df322b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2df3230: mov    r14d,DWORD PTR [rbp+0x0]
    0x2df3234: mov    r15d,DWORD PTR [rbp+0x4]
    0x2df3238: mov    r12d,DWORD PTR [rbp+0x8]
    0x2df323c: add    rbp,0x10
    0x2df3240: mov    rdi,rbp
    0x2df3243: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2df3248: mov    rbp,rax
    0x2df324b: lea    rsi,[rip+0x1aa39d]        # 2f9d5ef <typeinfo name for GameCore::Map::Terrain::CoastalLowlandDataHandler::ClearCoastalFlooding(GameCore::City::Instance const*)::$_0+0x3bf>
    0x2df3252: xor    eax,eax
    0x2df3254: mov    rdi,rbx
    0x2df3257: mov    edx,r14d
    0x2df325a: mov    ecx,r15d
    0x2df325d: mov    r8d,r12d
    0x2df3260: mov    r9,rbp
    0x2df3263: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2df3268: mov    rax,rbx
    0x2df326b: pop    rbx
    0x2df326c: pop    r12
    0x2df326e: pop    r14
    0x2df3270: pop    r15
    0x2df3272: pop    rbp
    0x2df3273: ret
    0x2df3274: mov    rbp,rax
    0x2df3277: mov    rdi,rbx
    0x2df327a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2df327f: mov    rdi,rbp
    0x2df3282: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2df3210);
}

// XP2 pending 0x2df73b0
NamedTerritory::NamedTerritory(GameCore::Map::Terrain::NamedTerritory &&) {
    /* XP2 assembly
    0x2df73b0: mov    eax,DWORD PTR [rsi+0x8]
    0x2df73b3: mov    DWORD PTR [rdi+0x8],eax
    0x2df73b6: mov    rax,QWORD PTR [rsi]
    0x2df73b9: mov    QWORD PTR [rdi],rax
    0x2df73bc: add    rdi,0x10
    0x2df73c0: add    rsi,0x10
    0x2df73c4: jmp    1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    */
    xp2::unimplemented(0x2df73b0);
}

// XP2 pending 0x2df7510
GameCore::Map::Terrain::NamedTerritory & NamedTerritory::operator=(GameCore::Map::Terrain::NamedTerritory &&) {
    /* XP2 assembly
    0x2df7510: push   rbx
    0x2df7511: mov    rbx,rdi
    0x2df7514: mov    eax,DWORD PTR [rsi+0x8]
    0x2df7517: mov    DWORD PTR [rbx+0x8],eax
    0x2df751a: mov    rax,QWORD PTR [rsi]
    0x2df751d: mov    QWORD PTR [rbx],rax
    0x2df7520: lea    rdi,[rbx+0x10]
    0x2df7524: add    rsi,0x10
    0x2df7528: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2df752d: mov    rax,rbx
    0x2df7530: pop    rbx
    0x2df7531: ret
    */
    xp2::unimplemented(0x2df7510);
}

// XP2 pending 0x2df8420
GameCore::Map::Terrain::NamedTerritory & NamedTerritory::operator=(const GameCore::Map::Terrain::NamedTerritory &) {
    /* XP2 assembly
    0x2df8420: push   rbx
    0x2df8421: mov    rbx,rdi
    0x2df8424: mov    eax,DWORD PTR [rsi+0x8]
    0x2df8427: mov    DWORD PTR [rbx+0x8],eax
    0x2df842a: mov    rax,QWORD PTR [rsi]
    0x2df842d: mov    QWORD PTR [rbx],rax
    0x2df8430: lea    rdi,[rbx+0x10]
    0x2df8434: add    rsi,0x10
    0x2df8438: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2df843d: mov    rax,rbx
    0x2df8440: pop    rbx
    0x2df8441: ret
    */
    xp2::unimplemented(0x2df8420);
}

// XP2 pending 0x2df84e0
NamedTerritory::NamedTerritory(const GameCore::Map::Terrain::NamedTerritory &) {
    /* XP2 assembly
    0x2df84e0: mov    eax,DWORD PTR [rsi+0x8]
    0x2df84e3: mov    DWORD PTR [rdi+0x8],eax
    0x2df84e6: mov    rax,QWORD PTR [rsi]
    0x2df84e9: mov    QWORD PTR [rdi],rax
    0x2df84ec: add    rdi,0x10
    0x2df84f0: add    rsi,0x10
    0x2df84f4: jmp    1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    */
    xp2::unimplemented(0x2df84e0);
}

} // namespace xp2::GameCore::Map::Terrain
