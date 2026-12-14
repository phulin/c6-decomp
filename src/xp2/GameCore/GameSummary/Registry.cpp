#include "xp2/GameCore/GameSummary/Registry.hpp"

namespace xp2::GameCore::GameSummary {

// XP2 pending 0x2645910
void Registry<xp2::Type<"GameCore::GameSummary::IDataProvider">>::Register(xp2::Specialization<"GameCore::GameSummary::GeneralPlayerDataProvider">) {
    /* XP2 assembly
    0x2645910: push   r14
    0x2645912: push   rbx
    0x2645913: push   rax
    0x2645914: call   1ea98c0 <GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::GetTypes()@plt>
    0x2645919: mov    r14,rax
    0x264591c: mov    edi,0x28
    0x2645921: call   1e72570 <operator new(unsigned long)@plt>
    0x2645926: mov    rbx,rax
    0x2645929: xorps  xmm0,xmm0
    0x264592c: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2645930: movaps XMMWORD PTR [rbx],xmm0
    0x2645933: mov    QWORD PTR [rbx+0x20],0x0
    0x264593b: mov    rdi,rbx
    0x264593e: call   1f4ba30 <GameCore::GameSummary::GeneralPlayerDataProvider::GeneralPlayerDataProvider()@plt>
    0x2645943: mov    QWORD PTR [rsp],rbx
    0x2645947: mov    rax,QWORD PTR [r14+0x8]
    0x264594b: cmp    rax,QWORD PTR [r14+0x10]
    0x264594f: jae    264595f
    0x2645951: mov    rcx,QWORD PTR [rsp]
    0x2645955: mov    QWORD PTR [rax],rcx
    0x2645958: add    QWORD PTR [r14+0x8],0x8
    0x264595d: jmp    264596a
    0x264595f: mov    rsi,rsp
    0x2645962: mov    rdi,r14
    0x2645965: call   1efe050 <void std::__1::vector<std::__1::unique_ptr<GameCore::GameSummary::IDataProvider, std::__1::default_delete<GameCore::GameSummary::IDataProvider> >, std::__1::allocator<std::__1::unique_ptr<GameCore::GameSummary::IDataProvider, std::__1::default_delete<GameCore::GameSummary::IDataProvider> > > >::__emplace_back_slow_path<GameCore::GameSummary::GeneralPlayerDataProvider*>(GameCore::GameSummary::GeneralPlayerDataProvider*&&)@plt>
    0x264596a: add    rsp,0x8
    0x264596e: pop    rbx
    0x264596f: pop    r14
    0x2645971: ret
    */
    xp2::unimplemented(0x2645910);
}

// XP2 pending 0x2645980
xp2::Type<"GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::Types"> & Registry<xp2::Type<"GameCore::GameSummary::IDataProvider">>::GetTypes() {
    /* XP2 assembly
    0x2645980: push   rax
    0x2645981: mov    rax,QWORD PTR [rip+0x14c3150]        # 3b08ad8 <guard variable for GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::GetTypes()::ms_types-0xf8b58>
    0x2645988: mov    al,BYTE PTR [rax]
    0x264598a: test   al,al
    0x264598c: je     2645997
    0x264598e: mov    rax,QWORD PTR [rip+0x14cc223]        # 3b11bb8 <GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::GetTypes()::ms_types-0xefa60>
    0x2645995: pop    rcx
    0x2645996: ret
    0x2645997: mov    rdi,QWORD PTR [rip+0x14c313a]        # 3b08ad8 <guard variable for GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::GetTypes()::ms_types-0xf8b58>
    0x264599e: call   1e7ece0 <__cxa_guard_acquire@plt>
    0x26459a3: test   eax,eax
    0x26459a5: je     264598e
    0x26459a7: xorps  xmm0,xmm0
    0x26459aa: mov    rsi,QWORD PTR [rip+0x14cc207]        # 3b11bb8 <GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::GetTypes()::ms_types-0xefa60>
    0x26459b1: movups XMMWORD PTR [rsi],xmm0
    0x26459b4: mov    QWORD PTR [rsi+0x10],0x0
    0x26459bc: mov    rdi,QWORD PTR [rip+0x14dbfdd]        # 3b219a0 <std::__1::__vector_base<std::__1::unique_ptr<GameCore::GameSummary::IDataProvider, std::__1::default_delete<GameCore::GameSummary::IDataProvider> >, std::__1::allocator<std::__1::unique_ptr<GameCore::GameSummary::IDataProvider, std::__1::default_delete<GameCore::GameSummary::IDataProvider> > > >::~__vector_base()+0x14dbfa0>
    0x26459c3: lea    rdx,[rip+0x15b98f6]        # 3bff2c0 <__dso_handle>
    0x26459ca: call   1f47140 <__cxa_atexit@plt>
    0x26459cf: mov    rdi,QWORD PTR [rip+0x14c3102]        # 3b08ad8 <guard variable for GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::GetTypes()::ms_types-0xf8b58>
    0x26459d6: call   1fb1160 <__cxa_guard_release@plt>
    0x26459db: jmp    264598e
    */
    xp2::unimplemented(0x2645980);
}

// XP2 pending 0x2dcba40
void Registry<xp2::Type<"GameCore::GameSummary::IDataProvider">>::Register(xp2::Specialization<"GameCore::GameSummary::XP1PlayerDataProvider">) {
    /* XP2 assembly
    0x2dcba40: push   r14
    0x2dcba42: push   rbx
    0x2dcba43: push   rax
    0x2dcba44: call   1ea98c0 <GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::GetTypes()@plt>
    0x2dcba49: mov    r14,rax
    0x2dcba4c: mov    edi,0x28
    0x2dcba51: call   1e72570 <operator new(unsigned long)@plt>
    0x2dcba56: mov    rbx,rax
    0x2dcba59: xorps  xmm0,xmm0
    0x2dcba5c: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2dcba60: movaps XMMWORD PTR [rbx],xmm0
    0x2dcba63: mov    QWORD PTR [rbx+0x20],0x0
    0x2dcba6b: mov    rdi,rbx
    0x2dcba6e: call   1ed4fc0 <GameCore::GameSummary::XP1PlayerDataProvider::XP1PlayerDataProvider()@plt>
    0x2dcba73: mov    QWORD PTR [rsp],rbx
    0x2dcba77: mov    rax,QWORD PTR [r14+0x8]
    0x2dcba7b: cmp    rax,QWORD PTR [r14+0x10]
    0x2dcba7f: jae    2dcba8f
    0x2dcba81: mov    rcx,QWORD PTR [rsp]
    0x2dcba85: mov    QWORD PTR [rax],rcx
    0x2dcba88: add    QWORD PTR [r14+0x8],0x8
    0x2dcba8d: jmp    2dcba9a
    0x2dcba8f: mov    rsi,rsp
    0x2dcba92: mov    rdi,r14
    0x2dcba95: call   1f77490 <void std::__1::vector<std::__1::unique_ptr<GameCore::GameSummary::IDataProvider, std::__1::default_delete<GameCore::GameSummary::IDataProvider> >, std::__1::allocator<std::__1::unique_ptr<GameCore::GameSummary::IDataProvider, std::__1::default_delete<GameCore::GameSummary::IDataProvider> > > >::__emplace_back_slow_path<GameCore::GameSummary::XP1PlayerDataProvider*>(GameCore::GameSummary::XP1PlayerDataProvider*&&)@plt>
    0x2dcba9a: add    rsp,0x8
    0x2dcba9e: pop    rbx
    0x2dcba9f: pop    r14
    0x2dcbaa1: ret
    */
    xp2::unimplemented(0x2dcba40);
}

// XP2 pending 0x2dd1960
void Registry<xp2::Type<"GameCore::GameSummary::IDataProvider">>::Register(xp2::Specialization<"GameCore::GameSummary::XP2PlayerDataProvider">) {
    /* XP2 assembly
    0x2dd1960: push   r14
    0x2dd1962: push   rbx
    0x2dd1963: push   rax
    0x2dd1964: call   1ea98c0 <GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::GetTypes()@plt>
    0x2dd1969: mov    r14,rax
    0x2dd196c: mov    edi,0x28
    0x2dd1971: call   1e72570 <operator new(unsigned long)@plt>
    0x2dd1976: mov    rbx,rax
    0x2dd1979: xorps  xmm0,xmm0
    0x2dd197c: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2dd1980: movaps XMMWORD PTR [rbx],xmm0
    0x2dd1983: mov    QWORD PTR [rbx+0x20],0x0
    0x2dd198b: mov    rdi,rbx
    0x2dd198e: call   1f9c6f0 <GameCore::GameSummary::XP2PlayerDataProvider::XP2PlayerDataProvider()@plt>
    0x2dd1993: mov    QWORD PTR [rsp],rbx
    0x2dd1997: mov    rax,QWORD PTR [r14+0x8]
    0x2dd199b: cmp    rax,QWORD PTR [r14+0x10]
    0x2dd199f: jae    2dd19af
    0x2dd19a1: mov    rcx,QWORD PTR [rsp]
    0x2dd19a5: mov    QWORD PTR [rax],rcx
    0x2dd19a8: add    QWORD PTR [r14+0x8],0x8
    0x2dd19ad: jmp    2dd19ba
    0x2dd19af: mov    rsi,rsp
    0x2dd19b2: mov    rdi,r14
    0x2dd19b5: call   1e052c0 <void std::__1::vector<std::__1::unique_ptr<GameCore::GameSummary::IDataProvider, std::__1::default_delete<GameCore::GameSummary::IDataProvider> >, std::__1::allocator<std::__1::unique_ptr<GameCore::GameSummary::IDataProvider, std::__1::default_delete<GameCore::GameSummary::IDataProvider> > > >::__emplace_back_slow_path<GameCore::GameSummary::XP2PlayerDataProvider*>(GameCore::GameSummary::XP2PlayerDataProvider*&&)@plt>
    0x2dd19ba: add    rsp,0x8
    0x2dd19be: pop    rbx
    0x2dd19bf: pop    r14
    0x2dd19c1: ret
    */
    xp2::unimplemented(0x2dd1960);
}

} // namespace xp2::GameCore::GameSummary
