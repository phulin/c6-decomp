#include "xp2/GameCore/Rules/Manager.hpp"

namespace xp2::GameCore::Rules {

// XP2 pending 0x2bec250
// XP2 pending 0x2bec2a0
Manager::~Manager() {
    /* XP2 assembly
    0x2bec250: push   r14
    0x2bec252: push   rbx
    0x2bec253: push   rax
    0x2bec254: mov    rbx,rdi
    0x2bec257: mov    rax,QWORD PTR [rip+0xf1b9fa]        # 3b07c58 <vtable for GameCore::Rules::Manager+0x24450>
    0x2bec25e: add    rax,0x10
    0x2bec262: mov    QWORD PTR [rbx],rax
    0x2bec265: call   1e00ea0 <GameCore::Rules::Manager::Uninitialize()@plt>
    0x2bec26a: add    rbx,0x8
    0x2bec26e: mov    rdi,rbx
    0x2bec271: add    rsp,0x8
    0x2bec275: pop    rbx
    0x2bec276: pop    r14
    0x2bec278: jmp    1e87b20 <std::__1::__vector_base<GameCore::Rules::Manager::Entry, std::__1::allocator<GameCore::Rules::Manager::Entry> >::~__vector_base()@plt>
    0x2bec27d: mov    r14,rax
    0x2bec280: add    rbx,0x8
    0x2bec284: mov    rdi,rbx
    0x2bec287: call   1e87b20 <std::__1::__vector_base<GameCore::Rules::Manager::Entry, std::__1::allocator<GameCore::Rules::Manager::Entry> >::~__vector_base()@plt>
    0x2bec28c: mov    rdi,r14
    0x2bec28f: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2bec2a0: push   rbx
    0x2bec2a1: mov    rbx,rdi
    0x2bec2a4: call   1ebbe60 <GameCore::Rules::Manager::~Manager()@plt>
    0x2bec2a9: mov    rdi,rbx
    0x2bec2ac: pop    rbx
    0x2bec2ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2bec250);
}

// XP2 pending 0x2bec650
void Manager::Create() {
    /* XP2 assembly
    0x2bec650: push   rbx
    0x2bec651: cmp    QWORD PTR [rip+0x101a147],0x0        # 3c067a0 <GameCore::Rules::ms_pkInstance>
    0x2bec659: je     2bec65d
    0x2bec65b: pop    rbx
    0x2bec65c: ret
    0x2bec65d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2bec662: lea    rdx,[rip+0x3817d1]        # 2f6de3a <typeinfo name for GameCore::Rules::Manager+0x1a>
    0x2bec669: mov    edi,0x20
    0x2bec66e: mov    ecx,0xcf
    0x2bec673: mov    r8d,0x33
    0x2bec679: xor    r9d,r9d
    0x2bec67c: mov    esi,eax
    0x2bec67e: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2bec683: mov    rbx,rax
    0x2bec686: mov    rdi,rbx
    0x2bec689: call   1e880d0 <GameCore::Rules::Manager::Manager()@plt>
    0x2bec68e: mov    QWORD PTR [rip+0x101a10b],rbx        # 3c067a0 <GameCore::Rules::ms_pkInstance>
    0x2bec695: pop    rbx
    0x2bec696: ret
    */
    xp2::unimplemented(0x2bec650);
}

// XP2 pending 0x2bec830
Manager::Manager() {
    /* XP2 assembly
    0x2bec830: mov    rax,QWORD PTR [rip+0xf1b421]        # 3b07c58 <vtable for GameCore::Rules::Manager+0x24450>
    0x2bec837: add    rax,0x10
    0x2bec83b: mov    QWORD PTR [rdi],rax
    0x2bec83e: xorps  xmm0,xmm0
    0x2bec841: movups XMMWORD PTR [rdi+0x8],xmm0
    0x2bec845: mov    QWORD PTR [rdi+0x18],0x0
    0x2bec84d: ret
    */
    xp2::unimplemented(0x2bec830);
}

// XP2 pending 0x2bec7e0
Manager::Entry::Entry() {
    /* XP2 assembly
    0x2bec7e0: push   rbx
    0x2bec7e1: mov    rbx,rdi
    0x2bec7e4: mov    QWORD PTR [rbx],0x0
    0x2bec7eb: mov    DWORD PTR [rbx+0x8],0x0
    0x2bec7f2: lea    rdi,[rbx+0x10]
    0x2bec7f6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2bec7fb: mov    QWORD PTR [rbx+0x40],0x0
    0x2bec803: pop    rbx
    0x2bec804: ret
    */
    xp2::unimplemented(0x2bec7e0);
}

// XP2 pending 0x2bec810
Manager::Entry::~Entry() {
    /* XP2 assembly
    0x2bec810: push   rbx
    0x2bec811: mov    rbx,rdi
    0x2bec814: lea    rdi,[rbx+0x20]
    0x2bec818: call   1e6a730 <std::__1::function<GameCore::Rules::IInstance* ()>::~function()@plt>
    0x2bec81d: add    rbx,0x10
    0x2bec821: mov    rdi,rbx
    0x2bec824: pop    rbx
    0x2bec825: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    xp2::unimplemented(0x2bec810);
}

// XP2 pending 0x2becb40
Manager::Entry::Entry(Manager::Entry &&) {
    /* XP2 assembly
    0x2becb40: push   r14
    0x2becb42: push   rbx
    0x2becb43: push   rax
    0x2becb44: mov    r14,rsi
    0x2becb47: mov    rbx,rdi
    0x2becb4a: mov    eax,DWORD PTR [r14+0x8]
    0x2becb4e: mov    DWORD PTR [rbx+0x8],eax
    0x2becb51: mov    rax,QWORD PTR [r14]
    0x2becb54: mov    QWORD PTR [rbx],rax
    0x2becb57: lea    rdi,[rbx+0x10]
    0x2becb5b: lea    rsi,[r14+0x10]
    0x2becb5f: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2becb64: add    rbx,0x20
    0x2becb68: add    r14,0x20
    0x2becb6c: mov    rdi,rbx
    0x2becb6f: mov    rsi,r14
    0x2becb72: add    rsp,0x8
    0x2becb76: pop    rbx
    0x2becb77: pop    r14
    0x2becb79: jmp    1ea4670 <std::__1::function<GameCore::Rules::IInstance* ()>::function(std::__1::function<GameCore::Rules::IInstance* ()>&&)@plt>
    */
    xp2::unimplemented(0x2becb40);
}

} // namespace xp2::GameCore::Rules
