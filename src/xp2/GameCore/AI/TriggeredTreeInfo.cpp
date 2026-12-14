#include "xp2/GameCore/AI/TriggeredTreeInfo.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x21036b0
TriggeredTreeInfo::TriggeredTreeInfo() {
    /* XP2 assembly
    0x21036b0: push   r14
    0x21036b2: push   rbx
    0x21036b3: push   rax
    0x21036b4: mov    rbx,rdi
    0x21036b7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21036bc: lea    rdi,[rbx+0x8]
    0x21036c0: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21036c5: mov    DWORD PTR [rbx+0x10],0x3
    0x21036cc: add    rsp,0x8
    0x21036d0: pop    rbx
    0x21036d1: pop    r14
    0x21036d3: ret
    0x21036d4: mov    r14,rax
    0x21036d7: mov    rdi,rbx
    0x21036da: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21036df: mov    rdi,r14
    0x21036e2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21036b0);
}

// XP2 pending 0x2103710
TriggeredTreeInfo::~TriggeredTreeInfo() {
    /* XP2 assembly
    0x2103710: push   rbx
    0x2103711: mov    rbx,rdi
    0x2103714: lea    rdi,[rbx+0x8]
    0x2103718: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x210371d: mov    rdi,rbx
    0x2103720: pop    rbx
    0x2103721: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    xp2::unimplemented(0x2103710);
}

// XP2 pending 0x2112060
GameCore::AI::TriggeredTreeInfo & TriggeredTreeInfo::operator=(const GameCore::AI::TriggeredTreeInfo &) {
    /* XP2 assembly
    0x2112060: push   r14
    0x2112062: push   rbx
    0x2112063: push   rax
    0x2112064: mov    r14,rsi
    0x2112067: mov    rbx,rdi
    0x211206a: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x211206f: lea    rdi,[rbx+0x8]
    0x2112073: lea    rsi,[r14+0x8]
    0x2112077: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x211207c: mov    eax,DWORD PTR [r14+0x10]
    0x2112080: mov    DWORD PTR [rbx+0x10],eax
    0x2112083: mov    rax,rbx
    0x2112086: add    rsp,0x8
    0x211208a: pop    rbx
    0x211208b: pop    r14
    0x211208d: ret
    */
    xp2::unimplemented(0x2112060);
}

// XP2 pending 0x26e8bd0
TriggeredTreeInfo::TriggeredTreeInfo(const GameCore::AI::TriggeredTreeInfo &) {
    /* XP2 assembly
    0x26e8bd0: push   r14
    0x26e8bd2: push   rbx
    0x26e8bd3: push   rax
    0x26e8bd4: mov    rbx,rsi
    0x26e8bd7: mov    r14,rdi
    0x26e8bda: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26e8bdf: lea    rdi,[r14+0x8]
    0x26e8be3: lea    rsi,[rbx+0x8]
    0x26e8be7: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26e8bec: mov    eax,DWORD PTR [rbx+0x10]
    0x26e8bef: mov    DWORD PTR [r14+0x10],eax
    0x26e8bf3: add    rsp,0x8
    0x26e8bf7: pop    rbx
    0x26e8bf8: pop    r14
    0x26e8bfa: ret
    0x26e8bfb: mov    rbx,rax
    0x26e8bfe: mov    rdi,r14
    0x26e8c01: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26e8c06: mov    rdi,rbx
    0x26e8c09: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26e8bd0);
}

// XP2 pending 0x26e8c90
TriggeredTreeInfo::TriggeredTreeInfo(GameCore::AI::TriggeredTreeInfo &&) {
    /* XP2 assembly
    0x26e8c90: push   r14
    0x26e8c92: push   rbx
    0x26e8c93: push   rax
    0x26e8c94: mov    rbx,rsi
    0x26e8c97: mov    r14,rdi
    0x26e8c9a: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x26e8c9f: lea    rdi,[r14+0x8]
    0x26e8ca3: lea    rsi,[rbx+0x8]
    0x26e8ca7: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x26e8cac: mov    eax,DWORD PTR [rbx+0x10]
    0x26e8caf: mov    DWORD PTR [r14+0x10],eax
    0x26e8cb3: add    rsp,0x8
    0x26e8cb7: pop    rbx
    0x26e8cb8: pop    r14
    0x26e8cba: ret
    0x26e8cbb: mov    rbx,rax
    0x26e8cbe: mov    rdi,r14
    0x26e8cc1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26e8cc6: mov    rdi,rbx
    0x26e8cc9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26e8c90);
}

} // namespace xp2::GameCore::AI
