#include "xp2/GameCore/Game/GreatWork.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x29074c0
GreatWork::GreatWork(const GameCore::Game::GreatWork &) {
    /* XP2 assembly
    0x29074c0: mov    eax,DWORD PTR [rsi+0x8]
    0x29074c3: mov    DWORD PTR [rdi+0x8],eax
    0x29074c6: mov    rax,QWORD PTR [rsi]
    0x29074c9: mov    QWORD PTR [rdi],rax
    0x29074cc: add    rdi,0x10
    0x29074d0: add    rsi,0x10
    0x29074d4: jmp    1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    */
    xp2::unimplemented(0x29074c0);
}

// XP2 pending 0x29074e0
GreatWork::~GreatWork() {
    /* XP2 assembly
    0x29074e0: add    rdi,0x10
    0x29074e4: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    xp2::unimplemented(0x29074e0);
}

// XP2 pending 0x2977600
xp2::Type<"AutoVariableString"> GreatWork::toString() const {
    /* XP2 assembly
    0x2977600: push   rbp
    0x2977601: push   r15
    0x2977603: push   r14
    0x2977605: push   r12
    0x2977607: push   rbx
    0x2977608: mov    rbp,rsi
    0x297760b: mov    rbx,rdi
    0x297760e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2977613: mov    esi,0x200
    0x2977618: mov    rdi,rbx
    0x297761b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2977620: mov    r14d,DWORD PTR [rbp+0x0]
    0x2977624: mov    r15d,DWORD PTR [rbp+0x4]
    0x2977628: mov    r12d,DWORD PTR [rbp+0x8]
    0x297762c: add    rbp,0x10
    0x2977630: mov    rdi,rbp
    0x2977633: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2977638: mov    rbp,rax
    0x297763b: lea    rsi,[rip+0x5bfcda]        # 2f3731c <typeinfo name for GameCore::Game::Culture+0x9c>
    0x2977642: xor    eax,eax
    0x2977644: mov    rdi,rbx
    0x2977647: mov    edx,r14d
    0x297764a: mov    ecx,r15d
    0x297764d: mov    r8d,r12d
    0x2977650: mov    r9,rbp
    0x2977653: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2977658: mov    rax,rbx
    0x297765b: pop    rbx
    0x297765c: pop    r12
    0x297765e: pop    r14
    0x2977660: pop    r15
    0x2977662: pop    rbp
    0x2977663: ret
    0x2977664: mov    rbp,rax
    0x2977667: mov    rdi,rbx
    0x297766a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x297766f: mov    rdi,rbp
    0x2977672: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2977600);
}

// XP2 pending 0x297e890
GreatWork::GreatWork(GameCore::Game::GreatWork &&) {
    /* XP2 assembly
    0x297e890: mov    eax,DWORD PTR [rsi+0x8]
    0x297e893: mov    DWORD PTR [rdi+0x8],eax
    0x297e896: mov    rax,QWORD PTR [rsi]
    0x297e899: mov    QWORD PTR [rdi],rax
    0x297e89c: add    rdi,0x10
    0x297e8a0: add    rsi,0x10
    0x297e8a4: jmp    1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    */
    xp2::unimplemented(0x297e890);
}

// XP2 pending 0x297e9f0
GameCore::Game::GreatWork & GreatWork::operator=(GameCore::Game::GreatWork &&) {
    /* XP2 assembly
    0x297e9f0: push   rbx
    0x297e9f1: mov    rbx,rdi
    0x297e9f4: mov    eax,DWORD PTR [rsi+0x8]
    0x297e9f7: mov    DWORD PTR [rbx+0x8],eax
    0x297e9fa: mov    rax,QWORD PTR [rsi]
    0x297e9fd: mov    QWORD PTR [rbx],rax
    0x297ea00: lea    rdi,[rbx+0x10]
    0x297ea04: add    rsi,0x10
    0x297ea08: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x297ea0d: mov    rax,rbx
    0x297ea10: pop    rbx
    0x297ea11: ret
    */
    xp2::unimplemented(0x297e9f0);
}

// XP2 pending 0x297f030
GameCore::Game::GreatWork & GreatWork::operator=(const GameCore::Game::GreatWork &) {
    /* XP2 assembly
    0x297f030: push   rbx
    0x297f031: mov    rbx,rdi
    0x297f034: mov    eax,DWORD PTR [rsi+0x8]
    0x297f037: mov    DWORD PTR [rbx+0x8],eax
    0x297f03a: mov    rax,QWORD PTR [rsi]
    0x297f03d: mov    QWORD PTR [rbx],rax
    0x297f040: lea    rdi,[rbx+0x10]
    0x297f044: add    rsi,0x10
    0x297f048: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x297f04d: mov    rax,rbx
    0x297f050: pop    rbx
    0x297f051: ret
    */
    xp2::unimplemented(0x297f030);
}

} // namespace xp2::GameCore::Game
