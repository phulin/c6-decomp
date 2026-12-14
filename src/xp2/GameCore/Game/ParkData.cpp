#include "xp2/GameCore/Game/ParkData.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x2a04a80
ParkData::ParkData(GameCore::PlayerTypes eFounder, GameCore::PlotCoord kBaseTile) {
    /* XP2 assembly
    0x2a04a80: push   r15
    0x2a04a82: push   r14
    0x2a04a84: push   rbx
    0x2a04a85: mov    rbx,rdi
    0x2a04a88: mov    DWORD PTR [rbx],esi
    0x2a04a8a: lea    r14,[rbx+0x8]
    0x2a04a8e: mov    rdi,r14
    0x2a04a91: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2a04a96: lea    r15,[rbx+0x28]
    0x2a04a9a: mov    rdi,r15
    0x2a04a9d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2a04aa2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2a04aa7: mov    rdi,rax
    0x2a04aaa: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2a04aaf: mov    DWORD PTR [rbx+0x4],eax
    0x2a04ab2: pop    rbx
    0x2a04ab3: pop    r14
    0x2a04ab5: pop    r15
    0x2a04ab7: ret
    0x2a04ab8: mov    rbx,rax
    0x2a04abb: mov    rdi,r15
    0x2a04abe: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a04ac3: jmp    2a04ac8
    0x2a04ac5: mov    rbx,rax
    0x2a04ac8: mov    rdi,r14
    0x2a04acb: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2a04ad0: mov    rdi,rbx
    0x2a04ad3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a04a80);
}

// XP2 pending 0x2a04ae0
xp2::Type<"AutoVariableString"> ParkData::toString() const {
    /* XP2 assembly
    0x2a04ae0: push   rbp
    0x2a04ae1: push   r15
    0x2a04ae3: push   r14
    0x2a04ae5: push   rbx
    0x2a04ae6: push   rax
    0x2a04ae7: mov    rbp,rsi
    0x2a04aea: mov    rbx,rdi
    0x2a04aed: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a04af2: mov    esi,0x200
    0x2a04af7: mov    rdi,rbx
    0x2a04afa: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a04aff: mov    r14d,DWORD PTR [rbp+0x0]
    0x2a04b03: mov    r15d,DWORD PTR [rbp+0x4]
    0x2a04b07: add    rbp,0x28
    0x2a04b0b: mov    rdi,rbp
    0x2a04b0e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a04b13: mov    rbp,rax
    0x2a04b16: lea    rsi,[rip+0x54d993]        # 2f524b0 <typeinfo name for GameCore::Game::NationalParks+0x20>
    0x2a04b1d: xor    eax,eax
    0x2a04b1f: mov    rdi,rbx
    0x2a04b22: mov    edx,r14d
    0x2a04b25: mov    ecx,r15d
    0x2a04b28: mov    r8,rbp
    0x2a04b2b: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a04b30: mov    rax,rbx
    0x2a04b33: add    rsp,0x8
    0x2a04b37: pop    rbx
    0x2a04b38: pop    r14
    0x2a04b3a: pop    r15
    0x2a04b3c: pop    rbp
    0x2a04b3d: ret
    0x2a04b3e: mov    rbp,rax
    0x2a04b41: mov    rdi,rbx
    0x2a04b44: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a04b49: mov    rdi,rbp
    0x2a04b4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a04ae0);
}

// XP2 pending 0x2a091d0
ParkData::~ParkData() {
    /* XP2 assembly
    0x2a091d0: push   rbx
    0x2a091d1: mov    rbx,rdi
    0x2a091d4: lea    rdi,[rbx+0x28]
    0x2a091d8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a091dd: add    rbx,0x8
    0x2a091e1: mov    rdi,rbx
    0x2a091e4: pop    rbx
    0x2a091e5: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x2a091d0);
}

// XP2 pending 0x2a0a5e0
GameCore::Game::ParkData & ParkData::operator=(GameCore::Game::ParkData &&) {
    /* XP2 assembly
    0x2a0a5e0: push   r14
    0x2a0a5e2: push   rbx
    0x2a0a5e3: push   rax
    0x2a0a5e4: mov    rbx,rsi
    0x2a0a5e7: mov    r14,rdi
    0x2a0a5ea: mov    rax,QWORD PTR [rbx]
    0x2a0a5ed: mov    QWORD PTR [r14],rax
    0x2a0a5f0: lea    rdi,[r14+0x8]
    0x2a0a5f4: lea    rsi,[rbx+0x8]
    0x2a0a5f8: call   1e57ce0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator>&&)@plt>
    0x2a0a5fd: lea    rdi,[r14+0x28]
    0x2a0a601: add    rbx,0x28
    0x2a0a605: mov    rsi,rbx
    0x2a0a608: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2a0a60d: mov    rax,r14
    0x2a0a610: add    rsp,0x8
    0x2a0a614: pop    rbx
    0x2a0a615: pop    r14
    0x2a0a617: ret
    */
    xp2::unimplemented(0x2a0a5e0);
}

// XP2 pending 0x2a0ac30
GameCore::Game::ParkData & ParkData::operator=(const GameCore::Game::ParkData &) {
    /* XP2 assembly
    0x2a0ac30: push   r14
    0x2a0ac32: push   rbx
    0x2a0ac33: push   rax
    0x2a0ac34: mov    rbx,rsi
    0x2a0ac37: mov    r14,rdi
    0x2a0ac3a: mov    rax,QWORD PTR [rbx]
    0x2a0ac3d: mov    QWORD PTR [r14],rax
    0x2a0ac40: lea    rdi,[r14+0x8]
    0x2a0ac44: lea    rsi,[rbx+0x8]
    0x2a0ac48: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2a0ac4d: lea    rdi,[r14+0x28]
    0x2a0ac51: add    rbx,0x28
    0x2a0ac55: mov    rsi,rbx
    0x2a0ac58: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2a0ac5d: mov    rax,r14
    0x2a0ac60: add    rsp,0x8
    0x2a0ac64: pop    rbx
    0x2a0ac65: pop    r14
    0x2a0ac67: ret
    */
    xp2::unimplemented(0x2a0ac30);
}

// XP2 pending 0x2a816a0
String::Basic ParkData::GetName() const {
    /* XP2 assembly
    0x2a816a0: push   rbx
    0x2a816a1: mov    rbx,rdi
    0x2a816a4: add    rsi,0x28
    0x2a816a8: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2a816ad: mov    rax,rbx
    0x2a816b0: pop    rbx
    0x2a816b1: ret
    */
    xp2::unimplemented(0x2a816a0);
}

} // namespace xp2::GameCore::Game
