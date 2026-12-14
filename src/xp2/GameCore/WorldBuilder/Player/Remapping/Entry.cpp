#include "xp2/GameCore/WorldBuilder/Player/Remapping/Entry.hpp"

namespace xp2::GameCore::WorldBuilder::Player::Remapping {

// XP2 pending 0x2d6f000
Entry::~Entry() {
    /* XP2 assembly
    0x2d6f000: push   rbx
    0x2d6f001: mov    rbx,rdi
    0x2d6f004: lea    rdi,[rbx+0x18]
    0x2d6f008: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d6f00d: lea    rdi,[rbx+0x10]
    0x2d6f011: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d6f016: add    rbx,0x8
    0x2d6f01a: mov    rdi,rbx
    0x2d6f01d: pop    rbx
    0x2d6f01e: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    xp2::unimplemented(0x2d6f000);
}

// XP2 pending 0x2d6f0c0
GameCore::WorldBuilder::Player::Remapping::Entry & Entry::operator=(const GameCore::WorldBuilder::Player::Remapping::Entry &) {
    /* XP2 assembly
    0x2d6f0c0: push   r14
    0x2d6f0c2: push   rbx
    0x2d6f0c3: push   rax
    0x2d6f0c4: mov    rbx,rsi
    0x2d6f0c7: mov    r14,rdi
    0x2d6f0ca: mov    rax,QWORD PTR [rbx]
    0x2d6f0cd: mov    QWORD PTR [r14],rax
    0x2d6f0d0: lea    rdi,[r14+0x8]
    0x2d6f0d4: lea    rsi,[rbx+0x8]
    0x2d6f0d8: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2d6f0dd: lea    rdi,[r14+0x10]
    0x2d6f0e1: lea    rsi,[rbx+0x10]
    0x2d6f0e5: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2d6f0ea: lea    rdi,[r14+0x18]
    0x2d6f0ee: add    rbx,0x18
    0x2d6f0f2: mov    rsi,rbx
    0x2d6f0f5: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2d6f0fa: mov    rax,r14
    0x2d6f0fd: add    rsp,0x8
    0x2d6f101: pop    rbx
    0x2d6f102: pop    r14
    0x2d6f104: ret
    */
    xp2::unimplemented(0x2d6f0c0);
}

// XP2 pending 0x2d6f2f0
Entry::Entry(const GameCore::WorldBuilder::Player::Remapping::Entry &) {
    /* XP2 assembly
    0x2d6f2f0: push   r15
    0x2d6f2f2: push   r14
    0x2d6f2f4: push   r12
    0x2d6f2f6: push   rbx
    0x2d6f2f7: push   rax
    0x2d6f2f8: mov    r12,rsi
    0x2d6f2fb: mov    rbx,rdi
    0x2d6f2fe: mov    rax,QWORD PTR [r12]
    0x2d6f302: mov    QWORD PTR [rbx],rax
    0x2d6f305: lea    r14,[rbx+0x8]
    0x2d6f309: lea    rsi,[r12+0x8]
    0x2d6f30e: mov    rdi,r14
    0x2d6f311: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2d6f316: lea    r15,[rbx+0x10]
    0x2d6f31a: lea    rsi,[r12+0x10]
    0x2d6f31f: mov    rdi,r15
    0x2d6f322: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2d6f327: add    rbx,0x18
    0x2d6f32b: add    r12,0x18
    0x2d6f32f: mov    rdi,rbx
    0x2d6f332: mov    rsi,r12
    0x2d6f335: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2d6f33a: add    rsp,0x8
    0x2d6f33e: pop    rbx
    0x2d6f33f: pop    r12
    0x2d6f341: pop    r14
    0x2d6f343: pop    r15
    0x2d6f345: ret
    0x2d6f346: mov    rbx,rax
    0x2d6f349: mov    rdi,r15
    0x2d6f34c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d6f351: jmp    2d6f356
    0x2d6f353: mov    rbx,rax
    0x2d6f356: mov    rdi,r14
    0x2d6f359: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d6f35e: mov    rdi,rbx
    0x2d6f361: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d6f2f0);
}

// XP2 pending 0x2d70b80
Entry::Entry() {
    /* XP2 assembly
    0x2d70b80: push   r15
    0x2d70b82: push   r14
    0x2d70b84: push   rbx
    0x2d70b85: mov    rbx,rdi
    0x2d70b88: lea    r14,[rbx+0x8]
    0x2d70b8c: mov    rdi,r14
    0x2d70b8f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2d70b94: lea    r15,[rbx+0x10]
    0x2d70b98: mov    rdi,r15
    0x2d70b9b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2d70ba0: add    rbx,0x18
    0x2d70ba4: mov    rdi,rbx
    0x2d70ba7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2d70bac: pop    rbx
    0x2d70bad: pop    r14
    0x2d70baf: pop    r15
    0x2d70bb1: ret
    0x2d70bb2: mov    rbx,rax
    0x2d70bb5: mov    rdi,r15
    0x2d70bb8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d70bbd: jmp    2d70bc2
    0x2d70bbf: mov    rbx,rax
    0x2d70bc2: mov    rdi,r14
    0x2d70bc5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d70bca: mov    rdi,rbx
    0x2d70bcd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d70b80);
}

} // namespace xp2::GameCore::WorldBuilder::Player::Remapping
