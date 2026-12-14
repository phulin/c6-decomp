#include "xp2/GameCore/Map/Terrain/MountainRange.hpp"

namespace xp2::GameCore::Map::Terrain {

// XP2 pending 0x2df2790
MountainRange::MountainRange() {
    /* XP2 assembly
    0x2df2790: add    rdi,0x10
    0x2df2794: jmp    1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    */
    xp2::unimplemented(0x2df2790);
}

// XP2 pending 0x2df27d0
MountainRange::~MountainRange() {
    /* XP2 assembly
    0x2df27d0: add    rdi,0x10
    0x2df27d4: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    xp2::unimplemented(0x2df27d0);
}

// XP2 pending 0x2df3190
xp2::Type<"AutoVariableString"> MountainRange::toString() const {
    /* XP2 assembly
    0x2df3190: push   rbp
    0x2df3191: push   r15
    0x2df3193: push   r14
    0x2df3195: push   r12
    0x2df3197: push   rbx
    0x2df3198: mov    rbp,rsi
    0x2df319b: mov    rbx,rdi
    0x2df319e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2df31a3: mov    esi,0x100
    0x2df31a8: mov    rdi,rbx
    0x2df31ab: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2df31b0: mov    r14d,DWORD PTR [rbp+0x0]
    0x2df31b4: mov    r15d,DWORD PTR [rbp+0x4]
    0x2df31b8: mov    r12d,DWORD PTR [rbp+0x8]
    0x2df31bc: add    rbp,0x10
    0x2df31c0: mov    rdi,rbp
    0x2df31c3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2df31c8: mov    rbp,rax
    0x2df31cb: lea    rsi,[rip+0x1aa3ca]        # 2f9d59c <typeinfo name for GameCore::Map::Terrain::CoastalLowlandDataHandler::ClearCoastalFlooding(GameCore::City::Instance const*)::$_0+0x36c>
    0x2df31d2: xor    eax,eax
    0x2df31d4: mov    rdi,rbx
    0x2df31d7: mov    edx,r14d
    0x2df31da: mov    ecx,r15d
    0x2df31dd: mov    r8d,r12d
    0x2df31e0: mov    r9,rbp
    0x2df31e3: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2df31e8: mov    rax,rbx
    0x2df31eb: pop    rbx
    0x2df31ec: pop    r12
    0x2df31ee: pop    r14
    0x2df31f0: pop    r15
    0x2df31f2: pop    rbp
    0x2df31f3: ret
    0x2df31f4: mov    rbp,rax
    0x2df31f7: mov    rdi,rbx
    0x2df31fa: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2df31ff: mov    rdi,rbp
    0x2df3202: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2df3190);
}

// XP2 pending 0x2df5e60
MountainRange::MountainRange(GameCore::Map::Terrain::MountainRange &&) {
    /* XP2 assembly
    0x2df5e60: mov    eax,DWORD PTR [rsi+0x8]
    0x2df5e63: mov    DWORD PTR [rdi+0x8],eax
    0x2df5e66: mov    rax,QWORD PTR [rsi]
    0x2df5e69: mov    QWORD PTR [rdi],rax
    0x2df5e6c: add    rdi,0x10
    0x2df5e70: add    rsi,0x10
    0x2df5e74: jmp    1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    */
    xp2::unimplemented(0x2df5e60);
}

// XP2 pending 0x2df5fc0
GameCore::Map::Terrain::MountainRange & MountainRange::operator=(GameCore::Map::Terrain::MountainRange &&) {
    /* XP2 assembly
    0x2df5fc0: push   rbx
    0x2df5fc1: mov    rbx,rdi
    0x2df5fc4: mov    eax,DWORD PTR [rsi+0x8]
    0x2df5fc7: mov    DWORD PTR [rbx+0x8],eax
    0x2df5fca: mov    rax,QWORD PTR [rsi]
    0x2df5fcd: mov    QWORD PTR [rbx],rax
    0x2df5fd0: lea    rdi,[rbx+0x10]
    0x2df5fd4: add    rsi,0x10
    0x2df5fd8: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2df5fdd: mov    rax,rbx
    0x2df5fe0: pop    rbx
    0x2df5fe1: ret
    */
    xp2::unimplemented(0x2df5fc0);
}

// XP2 pending 0x2df8090
GameCore::Map::Terrain::MountainRange & MountainRange::operator=(const GameCore::Map::Terrain::MountainRange &) {
    /* XP2 assembly
    0x2df8090: push   rbx
    0x2df8091: mov    rbx,rdi
    0x2df8094: mov    eax,DWORD PTR [rsi+0x8]
    0x2df8097: mov    DWORD PTR [rbx+0x8],eax
    0x2df809a: mov    rax,QWORD PTR [rsi]
    0x2df809d: mov    QWORD PTR [rbx],rax
    0x2df80a0: lea    rdi,[rbx+0x10]
    0x2df80a4: add    rsi,0x10
    0x2df80a8: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2df80ad: mov    rax,rbx
    0x2df80b0: pop    rbx
    0x2df80b1: ret
    */
    xp2::unimplemented(0x2df8090);
}

// XP2 pending 0x2df8150
MountainRange::MountainRange(const GameCore::Map::Terrain::MountainRange &) {
    /* XP2 assembly
    0x2df8150: mov    eax,DWORD PTR [rsi+0x8]
    0x2df8153: mov    DWORD PTR [rdi+0x8],eax
    0x2df8156: mov    rax,QWORD PTR [rsi]
    0x2df8159: mov    QWORD PTR [rdi],rax
    0x2df815c: add    rdi,0x10
    0x2df8160: add    rsi,0x10
    0x2df8164: jmp    1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    */
    xp2::unimplemented(0x2df8150);
}

} // namespace xp2::GameCore::Map::Terrain
